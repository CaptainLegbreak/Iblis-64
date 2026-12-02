/*
 * Bink 1 decoder for Iblis-64 (container, video revisions c..i, RDFT audio).
 *
 * Ported from FFmpeg 7.1 (libavformat/bink.c, libavcodec/bink.c, binkdsp.c, binkaudio.c):
 *   Copyright (c) 2007-2011 Peter Ross <pross@xvid.org>
 *   Copyright (c) 2009 Konstantin Shishkov
 *   Copyright (c) 2009 Daniel Verkamp
 * Changes for Iblis-64 (c) 2026: one C++ class, no libav dependencies, revision 'b' and DCT audio left out.
 *
 * This file is free software; you can redistribute it and/or modify it under the terms of the GNU Lesser
 * General Public License as published by the Free Software Foundation; either version 2.1 of the License, or
 * (at your option) any later version. Iblis-64 as a whole is GPLv3; see x64/video/NOTICE.md.
 */
#include "BinkDecoder.h"
#include "BinkData.h"

#include <math.h>
#include <string.h>

namespace iblis
{

namespace
{

enum Sources
{
    SRC_BLOCK_TYPES = 0,
    SRC_SUB_BLOCK_TYPES,
    SRC_COLORS,
    SRC_PATTERN,
    SRC_X_OFF,
    SRC_Y_OFF,
    SRC_INTRA_DC,
    SRC_INTER_DC,
    SRC_RUN,
    NB_SRC
};

enum BlockTypes
{
    SKIP_BLOCK = 0,
    SCALED_BLOCK,
    MOTION_BLOCK,
    RUN_BLOCK,
    RESIDUE_BLOCK,
    INTRA_BLOCK,
    FILL_BLOCK,
    INTER_BLOCK,
    PATTERN_BLOCK,
    RAW_BLOCK,
};

const uint32_t BINK_FLAG_ALPHA = 0x00100000;
const int DC_START_BITS = 11;
const int ERR = -1;
const uint8_t kRleLens[4] = { 4, 8, 12, 32 };
const uint8_t kAudioRleLens[16] = { 2, 3, 4, 5, 6, 8, 9, 10, 11, 12, 13, 14, 15, 16, 32, 64 };
const uint16_t kCriticalFreqs[25] = {
    100, 200, 300, 400, 510, 630, 770, 920, 1080, 1270, 1480, 1720, 2000,
    2320, 2700, 3150, 3700, 4400, 5300, 6400, 7700, 9500, 12000, 15500, 24500,
};
const size_t kPad = 16; // zero bytes after every packet: the bit reader loads 8 bytes at a time

inline uint32_t RL32(const uint8_t* p) { return p[0] | (p[1] << 8) | (p[2] << 16) | ((uint32_t)p[3] << 24); }
inline uint16_t RL16(const uint8_t* p) { return (uint16_t)(p[0] | (p[1] << 8)); }
inline int Log2(unsigned int v) { int n = 0; while (v >>= 1) ++n; return n; }

// The 16 Huffman trees, as lookup tables indexed by the next bits read LSB first (FFmpeg's VLC_INIT_LE).
struct VlcTable
{
    int nBits;
    uint8_t aSym[1 << 8];
    uint8_t aLen[1 << 8];
};
VlcTable gaTrees[16];
bool gbTreesBuilt = false;

void BuildTrees()
{
    if (gbTreesBuilt)
        return;
    for (int i = 0; i < 16; ++i)
    {
        VlcTable& t = gaTrees[i];
        t.nBits = bink_tree_lens[i][15];
        for (int j = 0; j < 16; ++j)
        {
            const int nLen = bink_tree_lens[i][j];
            for (int nFill = 0; nFill < (1 << (t.nBits - nLen)); ++nFill)
            {
                const int nIndex = bink_tree_bits[i][j] | (nFill << nLen);
                t.aSym[nIndex] = (uint8_t)j;
                t.aLen[nIndex] = (uint8_t)nLen;
            }
        }
    }
    gbTreesBuilt = true;
}

} // namespace

// FFmpeg's checked little-endian bit reader: bits come LSB first, and the position never passes the end by more
// than 8 bits (reads past the end give zeros from the padding).
struct BinkDecoder::Bits
{
    const uint8_t* pBuf;
    int nSize;
    int nSizePlus8;
    int nIndex;

    void Init(const uint8_t* p, uint32_t nBytes)
    {
        pBuf = p;
        nSize = (int)nBytes * 8;
        nSizePlus8 = nSize + 8;
        nIndex = 0;
    }
    uint32_t Peek(int n) const
    {
        uint64_t v;
        memcpy(&v, pBuf + (nIndex >> 3), 8);
        return (uint32_t)((v >> (nIndex & 7)) & ((1ull << n) - 1));
    }
    void Skip(int n)
    {
        nIndex = nIndex + n < nSizePlus8 ? nIndex + n : nSizePlus8;
    }
    uint32_t Get(int n)
    {
        if (!n)
            return 0;
        const uint32_t v = Peek(n);
        Skip(n);
        return v;
    }
    int Get1() { return (int)Get(1); }
    int Left() const { return nSize - nIndex; }
    int Count() const { return nIndex; }
};

BinkDecoder::BinkDecoder()
    : m_pfRead(0), m_pUser(0), m_nFileSize(0), m_nFrames(0), m_nWidth(0), m_nHeight(0), m_nFpsNum(0), m_nFpsDen(0),
      m_nFlags(0), m_nRevision(0), m_bAlpha(0), m_bSwapPlanes(0), m_nTracks(0), m_bHaveLast(0), m_nNextFrame(0),
      m_nColLast(0), m_nAudioRate(0), m_nAudioChannels(0), m_nFrameLen(0), m_nOverlap(0), m_nBlockSize(0),
      m_nBands(0), m_fRoot(0), m_bFirstAudio(1)
{
    memset(m_pCur, 0, sizeof(m_pCur));
    memset(m_pLast, 0, sizeof(m_pLast));
    memset(m_nStride, 0, sizeof(m_nStride));
    memset(m_aBundle, 0, sizeof(m_aBundle));
    memset(m_aColHigh, 0, sizeof(m_aColHigh));
    memset(m_aBands, 0, sizeof(m_aBands));
    memset(m_aQuant, 0, sizeof(m_aQuant));
    memset(m_aPrevious, 0, sizeof(m_aPrevious));
}

BinkDecoder::~BinkDecoder()
{
}

bool BinkDecoder::Open(BinkReadFn pfRead, void* pUser)
{
    m_pfRead = pfRead;
    m_pUser = pUser;

    uint8_t aHeader[44];
    if (!pfRead(pUser, 0, aHeader, sizeof(aHeader)))
        return false;
    if (aHeader[0] != 'B' || aHeader[1] != 'I' || aHeader[2] != 'K')
        return false;
    m_nRevision = aHeader[3];
    if (m_nRevision < 'c' || m_nRevision > 'i') // 'b' and 'k' are not used by 1.14d's movies
        return false;

    m_nFileSize = RL32(aHeader + 4) + 8;
    m_nFrames = RL32(aHeader + 8);
    if (!m_nFrames || m_nFrames > 1000000 || RL32(aHeader + 12) > m_nFileSize)
        return false;
    m_nWidth = RL32(aHeader + 20);
    m_nHeight = RL32(aHeader + 24);
    m_nFpsNum = RL32(aHeader + 28);
    m_nFpsDen = RL32(aHeader + 32);
    m_nFlags = RL32(aHeader + 36);
    m_nTracks = RL32(aHeader + 40);
    if (!m_nWidth || m_nWidth > 7680 || !m_nHeight || m_nHeight > 4800 || !m_nFpsNum || !m_nFpsDen
        || m_nTracks > 256)
        return false;

    uint64_t nPos = sizeof(aHeader);
    if (m_nTracks)
    {
        // max decoded sizes, then (rate, flags) per track, then track ids
        std::vector<uint8_t> aTracks(m_nTracks * 12);
        if (!pfRead(pUser, nPos, aTracks.data(), (uint32_t)aTracks.size()))
            return false;
        nPos += aTracks.size();
        const uint8_t* pInfo = aTracks.data() + m_nTracks * 4;
        const uint16_t nFlags = RL16(pInfo + 2);
        if (!(nFlags & 0x1000)) // RDFT audio (DCT audio is not used by 1.14d's movies)
        {
            m_nAudioRate = RL16(pInfo);
            m_nAudioChannels = (nFlags & 0x2000) ? 2 : 1;
        }
    }

    std::vector<uint8_t> aIndex(m_nFrames * 4);
    if (!pfRead(pUser, nPos, aIndex.data(), (uint32_t)aIndex.size()))
        return false;
    m_aIndex.resize(m_nFrames + 1);
    for (uint32_t i = 0; i < m_nFrames; ++i)
        m_aIndex[i] = RL32(aIndex.data() + i * 4) & ~1u;
    m_aIndex[m_nFrames] = m_nFileSize;
    for (uint32_t i = 0; i < m_nFrames; ++i)
        if (m_aIndex[i + 1] <= m_aIndex[i])
            return false;

    m_bAlpha = (m_nFlags & BINK_FLAG_ALPHA) != 0;
    m_bSwapPlanes = m_nRevision >= 'h';

    // Planes as FFmpeg lays out a 4:2:0 frame: width and height aligned to 16 (32 rows), strides to 64 bytes.
    // Room is kept for the 16x16 blocks that pass the right and bottom edges.
    const int nAlignedW = (int)((m_nWidth + 15) & ~15u);
    const int nAlignedH = (int)((m_nHeight + 31) & ~31u);
    const int nLumaStride = (nAlignedW + 63) & ~63;
    const int nChromaStride = (nAlignedW / 2 + 63) & ~63;
    const int nPlanes = m_bAlpha ? 4 : 3;
    size_t nPlaneSize[4];
    size_t nTotal = 0;
    for (int p = 0; p < nPlanes; ++p)
    {
        const int bChroma = p == 1 || p == 2;
        m_nStride[p] = bChroma ? nChromaStride : nLumaStride;
        nPlaneSize[p] = (size_t)m_nStride[p] * ((bChroma ? nAlignedH / 2 : nAlignedH) + 16) + 16;
        nTotal += nPlaneSize[p];
    }
    for (int f = 0; f < 2; ++f)
    {
        m_aPlaneMem[f].assign(nTotal, 0);
        uint8_t* p = m_aPlaneMem[f].data();
        for (int i = 0; i < nPlanes; ++i)
        {
            (f ? m_pLast : m_pCur)[i] = p;
            p += nPlaneSize[i];
        }
    }

    const int nBw = (int)(m_nWidth + 7) >> 3;
    const int nBh = (int)(m_nHeight + 7) >> 3;
    m_aBundleMem.assign((size_t)nBw * nBh * 64 * 10, 0);
    for (int i = 0; i < NB_SRC; ++i)
    {
        m_aBundle[i].pData = m_aBundleMem.data() + (size_t)i * nBw * nBh * 64;
        m_aBundle[i].pEnd = m_aBundle[i].pData + (size_t)nBw * nBh * 64;
    }

    BuildTrees();
    if (m_nAudioRate && !InitAudio())
        m_nAudioRate = 0;
    m_nNextFrame = 0;
    m_bHaveLast = 0;
    return true;
}

bool BinkDecoder::ReadPacket(uint32_t nFrame)
{
    const uint32_t nSize = m_aIndex[nFrame + 1] - m_aIndex[nFrame];
    m_aPacket.resize(nSize + kPad);
    if (!m_pfRead(m_pUser, m_aIndex[nFrame], m_aPacket.data(), nSize))
        return false;
    memset(m_aPacket.data() + nSize, 0, kPad);
    return true;
}

bool BinkDecoder::DecodeFrame(uint32_t nFrame)
{
    if (nFrame >= m_nFrames || nFrame != m_nNextFrame)
        return false;
    if (!ReadPacket(nFrame))
        return false;
    const uint32_t nSize = m_aIndex[nFrame + 1] - m_aIndex[nFrame];
    uint32_t nPos = 0;
    // One audio packet per track (size, then data), then the video packet.
    for (uint32_t t = 0; t < m_nTracks; ++t)
    {
        if (nPos + 4 > nSize)
            return false;
        const uint32_t nAudio = RL32(m_aPacket.data() + nPos);
        if (nAudio + 4ull > nSize - nPos)
            return false;
        nPos += 4;
        if (t == 0 && m_nAudioRate && nAudio >= 4)
        {
            // decode from a padded copy, as the reader needs zero bytes after the data
            std::vector<uint8_t> aAudio(m_aPacket.begin() + nPos, m_aPacket.begin() + nPos + nAudio);
            aAudio.resize(nAudio + kPad, 0);
            DecodeAudio(aAudio.data(), nAudio);
        }
        nPos += nAudio;
    }
    m_nNextFrame = nFrame + 1;
    return DecodeVideo(m_aPacket.data() + nPos, nSize - nPos);
}

// ---------------------------------------------------------------------------------------------------- video ---

void BinkDecoder::InitLengths(int nWidth, int nBw)
{
    nWidth = (nWidth + 7) & ~7;
    m_aBundle[SRC_BLOCK_TYPES].nLen = Log2((nWidth >> 3) + 511) + 1;
    m_aBundle[SRC_SUB_BLOCK_TYPES].nLen = Log2((nWidth >> 4) + 511) + 1;
    m_aBundle[SRC_COLORS].nLen = Log2(nBw * 64 + 511) + 1;
    m_aBundle[SRC_INTRA_DC].nLen = m_aBundle[SRC_INTER_DC].nLen = m_aBundle[SRC_X_OFF].nLen =
        m_aBundle[SRC_Y_OFF].nLen = Log2((nWidth >> 3) + 511) + 1;
    m_aBundle[SRC_PATTERN].nLen = Log2((nBw << 3) + 511) + 1;
    m_aBundle[SRC_RUN].nLen = Log2(nBw * 48 + 511) + 1;
}

int BinkDecoder::GetHuff(Bits& gb, const Tree& t)
{
    const VlcTable& v = gaTrees[t.nVlc];
    const uint32_t nIndex = gb.Peek(v.nBits);
    gb.Skip(v.aLen[nIndex]);
    return t.aSyms[v.aSym[nIndex]];
}

int BinkDecoder::ReadTree(Bits& gb, Tree* pTree)
{
    uint8_t aTmp1[16] = { 0 }, aTmp2[16];
    uint8_t* pIn = aTmp1;
    uint8_t* pOut = aTmp2;

    if (gb.Left() < 4)
        return ERR;
    pTree->nVlc = (int)gb.Get(4);
    if (!pTree->nVlc)
    {
        for (int i = 0; i < 16; ++i)
            pTree->aSyms[i] = (uint8_t)i;
        return 0;
    }
    if (gb.Get1())
    {
        int nLen = (int)gb.Get(3);
        for (int i = 0; i <= nLen; ++i)
        {
            pTree->aSyms[i] = (uint8_t)gb.Get(4);
            aTmp1[pTree->aSyms[i]] = 1;
        }
        for (int i = 0; i < 16 && nLen < 16 - 1; ++i)
            if (!aTmp1[i])
                pTree->aSyms[++nLen] = (uint8_t)i;
    }
    else
    {
        const int nLen = (int)gb.Get(2);
        for (int i = 0; i < 16; ++i)
            pIn[i] = (uint8_t)i;
        for (int i = 0; i <= nLen; ++i)
        {
            const int nSize = 1 << i;
            for (int t = 0; t < 16; t += nSize << 1)
            {
                // merge two lists of nSize, picking from the second when a bit is set
                uint8_t* pDst = pOut + t;
                uint8_t* pSrc = pIn + t;
                uint8_t* pSrc2 = pSrc + nSize;
                int nSize1 = nSize, nSize2 = nSize;
                do
                {
                    if (!gb.Get1())
                    {
                        *pDst++ = *pSrc++;
                        nSize1--;
                    }
                    else
                    {
                        *pDst++ = *pSrc2++;
                        nSize2--;
                    }
                } while (nSize1 && nSize2);
                while (nSize1--)
                    *pDst++ = *pSrc++;
                while (nSize2--)
                    *pDst++ = *pSrc2++;
            }
            uint8_t* pSwap = pIn;
            pIn = pOut;
            pOut = pSwap;
        }
        memcpy(pTree->aSyms, pIn, 16);
    }
    return 0;
}

int BinkDecoder::ReadBundle(Bits& gb, int nBundle)
{
    if (nBundle == SRC_COLORS)
    {
        for (int i = 0; i < 16; ++i)
            if (ReadTree(gb, &m_aColHigh[i]) < 0)
                return ERR;
        m_nColLast = 0;
    }
    if (nBundle != SRC_INTRA_DC && nBundle != SRC_INTER_DC)
        if (ReadTree(gb, &m_aBundle[nBundle].tTree) < 0)
            return ERR;
    m_aBundle[nBundle].pDec = m_aBundle[nBundle].pPtr = m_aBundle[nBundle].pData;
    return 0;
}

// The common start of each bundle read: nothing to do once the bundle is exhausted or ahead of use.
#define CHECK_READ_VAL(gb, b, t)                         \
    if (!(b)->pDec || ((b)->pDec > (b)->pPtr))           \
        return 0;                                        \
    t = (int)(gb).Get((b)->nLen);                        \
    if (!t)                                              \
    {                                                    \
        (b)->pDec = 0;                                   \
        return 0;                                        \
    }

int BinkDecoder::ReadRuns(Bits& gb, Bundle* b)
{
    int t;
    CHECK_READ_VAL(gb, b, t);
    const uint8_t* pDecEnd = b->pDec + t;
    if (pDecEnd > b->pEnd)
        return ERR;
    if (gb.Left() < 1)
        return ERR;
    if (gb.Get1())
    {
        const int v = (int)gb.Get(4);
        memset(b->pDec, v, t);
        b->pDec += t;
    }
    else
    {
        while (b->pDec < pDecEnd)
            *b->pDec++ = (uint8_t)GetHuff(gb, b->tTree);
    }
    return 0;
}

int BinkDecoder::ReadMotion(Bits& gb, Bundle* b)
{
    int t;
    CHECK_READ_VAL(gb, b, t);
    const uint8_t* pDecEnd = b->pDec + t;
    if (pDecEnd > b->pEnd)
        return ERR;
    if (gb.Left() < 1)
        return ERR;
    if (gb.Get1())
    {
        int v = (int)gb.Get(4);
        if (v)
        {
            const int nSign = -gb.Get1();
            v = (v ^ nSign) - nSign;
        }
        memset(b->pDec, v, t);
        b->pDec += t;
    }
    else
    {
        while (b->pDec < pDecEnd)
        {
            int v = GetHuff(gb, b->tTree);
            if (v)
            {
                const int nSign = -gb.Get1();
                v = (v ^ nSign) - nSign;
            }
            *b->pDec++ = (uint8_t)v;
        }
    }
    return 0;
}

int BinkDecoder::ReadBlockTypes(Bits& gb, Bundle* b)
{
    int t;
    int nLast = 0;
    CHECK_READ_VAL(gb, b, t);
    const uint8_t* pDecEnd = b->pDec + t;
    if (pDecEnd > b->pEnd)
        return ERR;
    if (gb.Left() < 1)
        return ERR;
    if (gb.Get1())
    {
        const int v = (int)gb.Get(4);
        memset(b->pDec, v, t);
        b->pDec += t;
    }
    else
    {
        while (b->pDec < pDecEnd)
        {
            const int v = GetHuff(gb, b->tTree);
            if (v < 12)
            {
                nLast = v;
                *b->pDec++ = (uint8_t)v;
            }
            else
            {
                const int nRun = kRleLens[v - 12];
                if (pDecEnd - b->pDec < nRun)
                    return ERR;
                memset(b->pDec, nLast, nRun);
                b->pDec += nRun;
            }
        }
    }
    return 0;
}

int BinkDecoder::ReadPatterns(Bits& gb, Bundle* b)
{
    int t;
    CHECK_READ_VAL(gb, b, t);
    const uint8_t* pDecEnd = b->pDec + t;
    if (pDecEnd > b->pEnd)
        return ERR;
    while (b->pDec < pDecEnd)
    {
        if (gb.Left() < 2)
            return ERR;
        int v = GetHuff(gb, b->tTree);
        v |= GetHuff(gb, b->tTree) << 4;
        *b->pDec++ = (uint8_t)v;
    }
    return 0;
}

int BinkDecoder::ReadColors(Bits& gb, Bundle* b)
{
    int t;
    CHECK_READ_VAL(gb, b, t);
    const uint8_t* pDecEnd = b->pDec + t;
    if (pDecEnd > b->pEnd)
        return ERR;
    if (gb.Left() < 1)
        return ERR;
    if (gb.Get1())
    {
        m_nColLast = GetHuff(gb, m_aColHigh[m_nColLast]);
        int v = GetHuff(gb, b->tTree);
        v = (m_nColLast << 4) | v;
        if (m_nRevision < 'i')
        {
            const int nSign = ((int8_t)v) >> 7;
            v = ((v & 0x7F) ^ nSign) - nSign;
            v += 0x80;
        }
        memset(b->pDec, v, t);
        b->pDec += t;
    }
    else
    {
        while (b->pDec < pDecEnd)
        {
            if (gb.Left() < 2)
                return ERR;
            m_nColLast = GetHuff(gb, m_aColHigh[m_nColLast]);
            int v = GetHuff(gb, b->tTree);
            v = (m_nColLast << 4) | v;
            if (m_nRevision < 'i')
            {
                const int nSign = ((int8_t)v) >> 7;
                v = ((v & 0x7F) ^ nSign) - nSign;
                v += 0x80;
            }
            *b->pDec++ = (uint8_t)v;
        }
    }
    return 0;
}

int BinkDecoder::ReadDcs(Bits& gb, Bundle* b, int nStartBits, int bSigned)
{
    int nLen;
    int16_t* pDst = (int16_t*)b->pDec;
    int16_t* pDstEnd = (int16_t*)b->pEnd;

    CHECK_READ_VAL(gb, b, nLen);
    if (gb.Left() < nStartBits - bSigned)
        return ERR;
    int v = (int)gb.Get(nStartBits - bSigned);
    if (v && bSigned)
    {
        const int nSign = -gb.Get1();
        v = (v ^ nSign) - nSign;
    }
    if (pDstEnd - pDst < 1)
        return ERR;
    *pDst++ = (int16_t)v;
    nLen--;
    for (int i = 0; i < nLen; i += 8)
    {
        const int nLen2 = nLen - i < 8 ? nLen - i : 8;
        if (pDstEnd - pDst < nLen2)
            return ERR;
        const int nBsize = (int)gb.Get(4);
        if (nBsize)
        {
            for (int j = 0; j < nLen2; ++j)
            {
                int v2 = (int)gb.Get(nBsize);
                if (v2)
                {
                    const int nSign = -gb.Get1();
                    v2 = (v2 ^ nSign) - nSign;
                }
                v += v2;
                *pDst++ = (int16_t)v;
                if (v < -32768 || v > 32767)
                    return ERR;
            }
        }
        else
        {
            for (int j = 0; j < nLen2; ++j)
                *pDst++ = (int16_t)v;
        }
    }
    b->pDec = (uint8_t*)pDst;
    return 0;
}

int BinkDecoder::GetValue(int nBundle)
{
    if (nBundle < SRC_X_OFF || nBundle == SRC_RUN)
        return *m_aBundle[nBundle].pPtr++;
    if (nBundle == SRC_X_OFF || nBundle == SRC_Y_OFF)
        return (int8_t)*m_aBundle[nBundle].pPtr++;
    int16_t v;
    memcpy(&v, m_aBundle[nBundle].pPtr, 2);
    m_aBundle[nBundle].pPtr += 2;
    return v;
}

int BinkDecoder::ReadDctCoeffs(Bits& gb, int32_t aBlock[64], int* pCount, int aIdx[64])
{
    int aCoefList[128];
    int aModeList[128];
    int nListStart = 64, nListEnd = 64;
    int nCount = 0;

    if (gb.Left() < 4)
        return ERR;

    aCoefList[nListEnd] = 4;  aModeList[nListEnd++] = 0;
    aCoefList[nListEnd] = 24; aModeList[nListEnd++] = 0;
    aCoefList[nListEnd] = 44; aModeList[nListEnd++] = 0;
    aCoefList[nListEnd] = 1;  aModeList[nListEnd++] = 3;
    aCoefList[nListEnd] = 2;  aModeList[nListEnd++] = 3;
    aCoefList[nListEnd] = 3;  aModeList[nListEnd++] = 3;

    for (int nBits = (int)gb.Get(4) - 1; nBits >= 0; nBits--)
    {
        int nPos = nListStart;
        while (nPos < nListEnd)
        {
            if (!(aModeList[nPos] | aCoefList[nPos]) || !gb.Get1())
            {
                nPos++;
                continue;
            }
            int nCoef = aCoefList[nPos];
            const int nMode = aModeList[nPos];
            int t, nSign;
            switch (nMode)
            {
            case 0:
                aCoefList[nPos] = nCoef + 4;
                aModeList[nPos] = 1;
                // fall through
            case 2:
                if (nMode == 2)
                {
                    aCoefList[nPos] = 0;
                    aModeList[nPos++] = 0;
                }
                for (int i = 0; i < 4; ++i, ++nCoef)
                {
                    if (gb.Get1())
                    {
                        aCoefList[--nListStart] = nCoef;
                        aModeList[nListStart] = 3;
                    }
                    else
                    {
                        if (!nBits)
                        {
                            t = 1 - (gb.Get1() << 1);
                        }
                        else
                        {
                            t = (int)gb.Get(nBits) | 1 << nBits;
                            nSign = -gb.Get1();
                            t = (t ^ nSign) - nSign;
                        }
                        aBlock[bink_scan[nCoef]] = t;
                        aIdx[nCount++] = nCoef;
                    }
                }
                break;
            case 1:
                aModeList[nPos] = 2;
                for (int i = 0; i < 3; ++i)
                {
                    nCoef += 4;
                    aCoefList[nListEnd] = nCoef;
                    aModeList[nListEnd++] = 2;
                }
                break;
            case 3:
                if (!nBits)
                {
                    t = 1 - (gb.Get1() << 1);
                }
                else
                {
                    t = (int)gb.Get(nBits) | 1 << nBits;
                    nSign = -gb.Get1();
                    t = (t ^ nSign) - nSign;
                }
                aBlock[bink_scan[nCoef]] = t;
                aIdx[nCount++] = nCoef;
                aCoefList[nPos] = 0;
                aModeList[nPos++] = 0;
                break;
            }
        }
    }

    const int nQuant = (int)gb.Get(4);
    *pCount = nCount;
    return nQuant;
}

static void UnquantizeDct(int32_t aBlock[64], const int32_t aQuant[64], int nCount, const int aIdx[64])
{
    aBlock[0] = (int)(aBlock[0] * (uint32_t)aQuant[0]) >> 11;
    for (int i = 0; i < nCount; ++i)
    {
        const int nIdx = aIdx[i];
        aBlock[bink_scan[nIdx]] = (int)(aBlock[bink_scan[nIdx]] * (uint32_t)aQuant[nIdx]) >> 11;
    }
}

static int ReadResidue(BinkDecoder::Bits& gb, int16_t aBlock[64], int nMasks);

// binkdsp.c
#define A1 2896 /* (1/sqrt(2))<<12 */
#define A2 2217
#define A3 3784
#define A4 -5352
#define MUL(X, Y) ((int)((unsigned)(X) * (Y)) >> 11)
#define IDCT_TRANSFORM(dest, s0, s1, s2, s3, s4, s5, s6, s7, d0, d1, d2, d3, d4, d5, d6, d7, munge, src) \
    {                                                                                                     \
        const int a0 = (src)[s0] + (src)[s4];                                                             \
        const int a1 = (src)[s0] - (src)[s4];                                                             \
        const int a2 = (src)[s2] + (src)[s6];                                                             \
        const int a3 = MUL(A1, (src)[s2] - (src)[s6]);                                                    \
        const int a4 = (src)[s5] + (src)[s3];                                                             \
        const int a5 = (src)[s5] - (src)[s3];                                                             \
        const int a6 = (src)[s1] + (src)[s7];                                                             \
        const int a7 = (src)[s1] - (src)[s7];                                                             \
        const int b0 = a4 + a6;                                                                           \
        const int b1 = MUL(A3, a5 + a7);                                                                  \
        const int b2 = MUL(A4, a5) - b0 + b1;                                                             \
        const int b3 = MUL(A1, a6 - a4) - b2;                                                             \
        const int b4 = MUL(A2, a7) + b3 - b1;                                                             \
        (dest)[d0] = munge(a0 + a2 + b0);                                                                 \
        (dest)[d1] = munge(a1 + a3 - a2 + b2);                                                            \
        (dest)[d2] = munge(a1 - a3 + a2 + b3);                                                            \
        (dest)[d3] = munge(a0 - a2 - b4);                                                                 \
        (dest)[d4] = munge(a0 - a2 + b4);                                                                 \
        (dest)[d5] = munge(a1 - a3 + a2 - b3);                                                            \
        (dest)[d6] = munge(a1 + a3 - a2 - b2);                                                            \
        (dest)[d7] = munge(a0 + a2 - b0);                                                                 \
    }
#define MUNGE_NONE(x) (x)
#define IDCT_COL(dest, src) IDCT_TRANSFORM(dest, 0, 8, 16, 24, 32, 40, 48, 56, 0, 8, 16, 24, 32, 40, 48, 56, MUNGE_NONE, src)
#define MUNGE_ROW(x) (((x) + 0x7F) >> 8)
#define IDCT_ROW(dest, src) IDCT_TRANSFORM(dest, 0, 1, 2, 3, 4, 5, 6, 7, 0, 1, 2, 3, 4, 5, 6, 7, MUNGE_ROW, src)

static inline void IdctCol(int* pDest, const int32_t* pSrc)
{
    if ((pSrc[8] | pSrc[16] | pSrc[24] | pSrc[32] | pSrc[40] | pSrc[48] | pSrc[56]) == 0)
        pDest[0] = pDest[8] = pDest[16] = pDest[24] = pDest[32] = pDest[40] = pDest[48] = pDest[56] = pSrc[0];
    else
        IDCT_COL(pDest, pSrc);
}

static void IdctAdd(uint8_t* pDest, int nStride, int32_t* pBlock)
{
    int aTemp[64];
    for (int i = 0; i < 8; ++i)
        IdctCol(&aTemp[i], &pBlock[i]);
    for (int i = 0; i < 8; ++i)
        IDCT_ROW((&pBlock[8 * i]), (&aTemp[8 * i]));
    for (int i = 0; i < 8; ++i, pDest += nStride, pBlock += 8)
        for (int j = 0; j < 8; ++j)
            pDest[j] = (uint8_t)(pDest[j] + pBlock[j]);
}

static void IdctPut(uint8_t* pDest, int nStride, int32_t* pBlock)
{
    int aTemp[64];
    for (int i = 0; i < 8; ++i)
        IdctCol(&aTemp[i], &pBlock[i]);
    for (int i = 0; i < 8; ++i)
    {
        uint8_t* d = &pDest[i * nStride];
        const int* s = &aTemp[8 * i];
#define PUT_ROW(x) ((uint8_t)(((x) + 0x7F) >> 8))
        IDCT_TRANSFORM(d, 0, 1, 2, 3, 4, 5, 6, 7, 0, 1, 2, 3, 4, 5, 6, 7, PUT_ROW, s);
#undef PUT_ROW
    }
}

static void ScaleBlock(const uint8_t* pSrc, uint8_t* pDst, int nStride)
{
    for (int j = 0; j < 8; ++j)
    {
        uint8_t* d1 = pDst + 2 * j * nStride;
        uint8_t* d2 = d1 + nStride;
        for (int i = 0; i < 8; ++i)
            d1[2 * i] = d1[2 * i + 1] = d2[2 * i] = d2[2 * i + 1] = pSrc[i];
        pSrc += 8;
    }
}

static void AddPixels8(uint8_t* pPixels, const int16_t* pBlock, int nStride)
{
    for (int i = 0; i < 8; ++i)
    {
        for (int j = 0; j < 8; ++j)
            pPixels[j] = (uint8_t)(pPixels[j] + pBlock[j]);
        pPixels += nStride;
        pBlock += 8;
    }
}

static void PutPixels8(uint8_t* pDst, const uint8_t* pSrc, int nStride)
{
    for (int i = 0; i < 8; ++i)
        memcpy(pDst + i * nStride, pSrc + i * nStride, 8);
}

static void Fill(uint8_t* pDst, int v, int nStride, int nSize)
{
    for (int i = 0; i < nSize; ++i)
        memset(pDst + i * nStride, v, nSize);
}

static int ReadResidue(BinkDecoder::Bits& gb, int16_t aBlock[64], int nMasks)
{
    int aCoefList[128];
    int aModeList[128];
    int nListStart = 64, nListEnd = 64;
    int aNz[64];
    int nNz = 0;

    aCoefList[nListEnd] = 4;  aModeList[nListEnd++] = 0;
    aCoefList[nListEnd] = 24; aModeList[nListEnd++] = 0;
    aCoefList[nListEnd] = 44; aModeList[nListEnd++] = 0;
    aCoefList[nListEnd] = 0;  aModeList[nListEnd++] = 2;

    for (int nMask = 1 << gb.Get(3); nMask; nMask >>= 1)
    {
        for (int i = 0; i < nNz; ++i)
        {
            if (!gb.Get1())
                continue;
            if (aBlock[aNz[i]] < 0)
                aBlock[aNz[i]] = (int16_t)(aBlock[aNz[i]] - nMask);
            else
                aBlock[aNz[i]] = (int16_t)(aBlock[aNz[i]] + nMask);
            if (--nMasks < 0)
                return 0;
        }
        int nPos = nListStart;
        while (nPos < nListEnd)
        {
            if (!(aCoefList[nPos] | aModeList[nPos]) || !gb.Get1())
            {
                nPos++;
                continue;
            }
            int nCoef = aCoefList[nPos];
            const int nMode = aModeList[nPos];
            int nSign;
            switch (nMode)
            {
            case 0:
                aCoefList[nPos] = nCoef + 4;
                aModeList[nPos] = 1;
                // fall through
            case 2:
                if (nMode == 2)
                {
                    aCoefList[nPos] = 0;
                    aModeList[nPos++] = 0;
                }
                for (int i = 0; i < 4; ++i, ++nCoef)
                {
                    if (gb.Get1())
                    {
                        aCoefList[--nListStart] = nCoef;
                        aModeList[nListStart] = 3;
                    }
                    else
                    {
                        aNz[nNz++] = bink_scan[nCoef];
                        nSign = -gb.Get1();
                        aBlock[bink_scan[nCoef]] = (int16_t)((nMask ^ nSign) - nSign);
                        if (--nMasks < 0)
                            return 0;
                    }
                }
                break;
            case 1:
                aModeList[nPos] = 2;
                for (int i = 0; i < 3; ++i)
                {
                    nCoef += 4;
                    aCoefList[nListEnd] = nCoef;
                    aModeList[nListEnd++] = 2;
                }
                break;
            case 3:
                aNz[nNz++] = bink_scan[nCoef];
                nSign = -gb.Get1();
                aBlock[bink_scan[nCoef]] = (int16_t)((nMask ^ nSign) - nSign);
                aCoefList[nPos] = 0;
                aModeList[nPos++] = 0;
                if (--nMasks < 0)
                    return 0;
                break;
            }
        }
    }
    return 0;
}

int BinkDecoder::DecodePlane(Bits& gb, int nPlane, int bChroma)
{
    int16_t aBlock[64];
    uint8_t aUblock[64];
    int32_t aDct[64];
    int aCoord[64], aIdx[64];
    int nCount, v, aCol[2];
    const uint8_t* pScan;

    const int nStride = m_nStride[nPlane];
    const int nBw = bChroma ? (int)(m_nWidth + 15) >> 4 : (int)(m_nWidth + 7) >> 3;
    const int nBh = bChroma ? (int)(m_nHeight + 15) >> 4 : (int)(m_nHeight + 7) >> 3;
    const int nWidth = (int)m_nWidth >> bChroma;

    InitLengths(nWidth > 8 ? nWidth : 8, nBw);
    for (int i = 0; i < NB_SRC; ++i)
        if (ReadBundle(gb, i) < 0)
            return ERR;

    uint8_t* pFrame = m_pCur[nPlane];
    uint8_t* pRefStart = m_bHaveLast ? m_pLast[nPlane] : pFrame;
    uint8_t* pRefEnd = pRefStart + (nBw - 1 + nStride * (nBh - 1)) * 8;

    for (int i = 0; i < 64; ++i)
        aCoord[i] = (i & 7) + (i >> 3) * nStride;

    for (int by = 0; by < nBh; ++by)
    {
        if (ReadBlockTypes(gb, &m_aBundle[SRC_BLOCK_TYPES]) < 0
            || ReadBlockTypes(gb, &m_aBundle[SRC_SUB_BLOCK_TYPES]) < 0
            || ReadColors(gb, &m_aBundle[SRC_COLORS]) < 0
            || ReadPatterns(gb, &m_aBundle[SRC_PATTERN]) < 0
            || ReadMotion(gb, &m_aBundle[SRC_X_OFF]) < 0
            || ReadMotion(gb, &m_aBundle[SRC_Y_OFF]) < 0
            || ReadDcs(gb, &m_aBundle[SRC_INTRA_DC], DC_START_BITS, 0) < 0
            || ReadDcs(gb, &m_aBundle[SRC_INTER_DC], DC_START_BITS, 1) < 0
            || ReadRuns(gb, &m_aBundle[SRC_RUN]) < 0)
            return ERR;

        uint8_t* pDst = pFrame + 8 * by * nStride;
        uint8_t* pPrev = pRefStart + 8 * by * nStride;
        for (int bx = 0; bx < nBw; ++bx, pDst += 8, pPrev += 8)
        {
            int nBlk = GetValue(SRC_BLOCK_TYPES);
            // a 16x16 block type on an odd line or column belongs to a block already decoded
            if (((by & 1) || (bx & 1)) && nBlk == SCALED_BLOCK)
            {
                bx++;
                pDst += 8;
                pPrev += 8;
                continue;
            }
            switch (nBlk)
            {
            case SKIP_BLOCK:
                PutPixels8(pDst, pPrev, nStride);
                break;
            case SCALED_BLOCK:
            {
                nBlk = GetValue(SRC_SUB_BLOCK_TYPES);
                switch (nBlk)
                {
                case RUN_BLOCK:
                {
                    if (gb.Left() < 4)
                        return ERR;
                    pScan = bink_patterns[gb.Get(4)];
                    int i = 0;
                    do
                    {
                        const int nRun = GetValue(SRC_RUN) + 1;
                        i += nRun;
                        if (i > 64)
                            return ERR;
                        if (gb.Get1())
                        {
                            v = GetValue(SRC_COLORS);
                            for (int j = 0; j < nRun; ++j)
                                aUblock[*pScan++] = (uint8_t)v;
                        }
                        else
                        {
                            for (int j = 0; j < nRun; ++j)
                                aUblock[*pScan++] = (uint8_t)GetValue(SRC_COLORS);
                        }
                    } while (i < 63);
                    if (i == 63)
                        aUblock[*pScan++] = (uint8_t)GetValue(SRC_COLORS);
                    break;
                }
                case INTRA_BLOCK:
                {
                    memset(aDct, 0, sizeof(aDct));
                    aDct[0] = GetValue(SRC_INTRA_DC);
                    const int nQuant = ReadDctCoeffs(gb, aDct, &nCount, aIdx);
                    if (nQuant < 0)
                        return ERR;
                    UnquantizeDct(aDct, bink_intra_quant[nQuant], nCount, aIdx);
                    IdctPut(aUblock, 8, aDct);
                    break;
                }
                case FILL_BLOCK:
                    v = GetValue(SRC_COLORS);
                    Fill(pDst, v, nStride, 16);
                    break;
                case PATTERN_BLOCK:
                    for (int i = 0; i < 2; ++i)
                        aCol[i] = GetValue(SRC_COLORS);
                    for (int j = 0; j < 8; ++j)
                    {
                        v = GetValue(SRC_PATTERN);
                        for (int i = 0; i < 8; ++i, v >>= 1)
                            aUblock[i + j * 8] = (uint8_t)aCol[v & 1];
                    }
                    break;
                case RAW_BLOCK:
                    for (int j = 0; j < 8; ++j)
                        for (int i = 0; i < 8; ++i)
                            aUblock[i + j * 8] = (uint8_t)GetValue(SRC_COLORS);
                    break;
                default:
                    return ERR;
                }
                if (nBlk != FILL_BLOCK)
                    ScaleBlock(aUblock, pDst, nStride);
                bx++;
                pDst += 8;
                pPrev += 8;
                break;
            }
            case MOTION_BLOCK:
            case RESIDUE_BLOCK:
            case INTER_BLOCK:
            {
                const int nX = GetValue(SRC_X_OFF);
                const int nY = GetValue(SRC_Y_OFF);
                uint8_t* pRef = pPrev + nX + nY * nStride;
                if (pRef < pRefStart || pRef > pRefEnd)
                    return ERR;
                PutPixels8(pDst, pRef, nStride);
                if (nBlk == RESIDUE_BLOCK)
                {
                    memset(aBlock, 0, sizeof(aBlock));
                    v = (int)gb.Get(7);
                    ReadResidue(gb, aBlock, v);
                    AddPixels8(pDst, aBlock, nStride);
                }
                else if (nBlk == INTER_BLOCK)
                {
                    memset(aDct, 0, sizeof(aDct));
                    aDct[0] = GetValue(SRC_INTER_DC);
                    const int nQuant = ReadDctCoeffs(gb, aDct, &nCount, aIdx);
                    if (nQuant < 0)
                        return ERR;
                    UnquantizeDct(aDct, bink_inter_quant[nQuant], nCount, aIdx);
                    IdctAdd(pDst, nStride, aDct);
                }
                break;
            }
            case RUN_BLOCK:
            {
                pScan = bink_patterns[gb.Get(4)];
                int i = 0;
                do
                {
                    const int nRun = GetValue(SRC_RUN) + 1;
                    i += nRun;
                    if (i > 64)
                        return ERR;
                    if (gb.Get1())
                    {
                        v = GetValue(SRC_COLORS);
                        for (int j = 0; j < nRun; ++j)
                            pDst[aCoord[*pScan++]] = (uint8_t)v;
                    }
                    else
                    {
                        for (int j = 0; j < nRun; ++j)
                            pDst[aCoord[*pScan++]] = (uint8_t)GetValue(SRC_COLORS);
                    }
                } while (i < 63);
                if (i == 63)
                    pDst[aCoord[*pScan++]] = (uint8_t)GetValue(SRC_COLORS);
                break;
            }
            case INTRA_BLOCK:
            {
                memset(aDct, 0, sizeof(aDct));
                aDct[0] = GetValue(SRC_INTRA_DC);
                const int nQuant = ReadDctCoeffs(gb, aDct, &nCount, aIdx);
                if (nQuant < 0)
                    return ERR;
                UnquantizeDct(aDct, bink_intra_quant[nQuant], nCount, aIdx);
                IdctPut(pDst, nStride, aDct);
                break;
            }
            case FILL_BLOCK:
                v = GetValue(SRC_COLORS);
                Fill(pDst, v, nStride, 8);
                break;
            case PATTERN_BLOCK:
                for (int i = 0; i < 2; ++i)
                    aCol[i] = GetValue(SRC_COLORS);
                for (int i = 0; i < 8; ++i)
                {
                    v = GetValue(SRC_PATTERN);
                    for (int j = 0; j < 8; ++j, v >>= 1)
                        pDst[i * nStride + j] = (uint8_t)aCol[v & 1];
                }
                break;
            case RAW_BLOCK:
                for (int i = 0; i < 8; ++i)
                    memcpy(pDst + i * nStride, m_aBundle[SRC_COLORS].pPtr + i * 8, 8);
                m_aBundle[SRC_COLORS].pPtr += 64;
                break;
            default:
                return ERR;
            }
        }
    }

    if (gb.Count() & 0x1F) // the next plane starts on a 32-bit boundary
        gb.Skip(32 - (gb.Count() & 0x1F));
    return 0;
}

bool BinkDecoder::DecodeVideo(const uint8_t* pData, uint32_t nSize)
{
    // The frame decoded last becomes the reference; the one before it is overwritten.
    if (m_bHaveLast || m_nNextFrame > 1)
    {
        for (int i = 0; i < 4; ++i)
        {
            uint8_t* p = m_pLast[i];
            m_pLast[i] = m_pCur[i];
            m_pCur[i] = p;
        }
        m_bHaveLast = 1;
    }
    Bits gb;
    gb.Init(pData, nSize);
    if (m_bAlpha)
    {
        if (m_nRevision >= 'i')
            gb.Skip(32);
        if (DecodePlane(gb, 3, 0) < 0)
            return false;
    }
    if (m_nRevision >= 'i')
        gb.Skip(32);
    for (int nPlane = 0; nPlane < 3; ++nPlane)
    {
        const int nIdx = (!nPlane || !m_bSwapPlanes) ? nPlane : (nPlane ^ 3);
        if (DecodePlane(gb, nIdx, nPlane != 0) < 0)
            return false;
        if (gb.Left() <= 0)
            break;
    }
    return true;
}

// ---------------------------------------------------------------------------------------------------- audio ---

bool BinkDecoder::InitAudio()
{
    int nRate = (int)m_nAudioRate;
    int nFrameLenBits = nRate < 22050 ? 9 : nRate < 44100 ? 10 : 11;
    // RDFT audio is interleaved: the transform covers all channels
    nRate *= m_nAudioChannels;
    nFrameLenBits += Log2((unsigned)m_nAudioChannels);
    m_nFrameLen = 1 << nFrameLenBits;
    m_nOverlap = m_nFrameLen / 16;
    m_nBlockSize = m_nFrameLen - m_nOverlap;
    const int nHalf = (int)((nRate + 1LL) / 2);
    m_fRoot = (float)(2.0 / (sqrt((double)m_nFrameLen) * 32768.0));
    for (int i = 0; i < 96; ++i)
        m_aQuant[i] = expf(i * 0.15289164787221953823f) * m_fRoot;
    for (m_nBands = 1; m_nBands < 25; m_nBands++)
        if (nHalf <= kCriticalFreqs[m_nBands - 1])
            break;
    m_aBands[0] = 2;
    for (int i = 1; i < m_nBands; ++i)
        m_aBands[i] = (kCriticalFreqs[i - 1] * m_nFrameLen / nHalf) & ~1;
    m_aBands[m_nBands] = m_nFrameLen;
    m_bFirstAudio = 1;

    m_aFft.assign((size_t)m_nFrameLen * 2, 0.0);
    m_aTwiddle.resize((size_t)m_nFrameLen);
    for (int k = 0; k < m_nFrameLen / 2; ++k)
    {
        const double a = 2.0 * 3.14159265358979323846 * k / m_nFrameLen;
        m_aTwiddle[2 * k] = cos(a);
        m_aTwiddle[2 * k + 1] = sin(a);
    }
    return m_nFrameLen <= 4096;
}

static float GetFloat(BinkDecoder::Bits& gb)
{
    const int nPower = (int)gb.Get(5);
    float f = ldexpf((float)gb.Get(23), nPower - 23);
    if (gb.Get1())
        f = -f;
    return f;
}

// Inverse real DFT of pCoeffs (N/2 + 1 complex values, re/im pairs) into N real samples, as FFmpeg's
// av_tx inverse RDFT with scale 0.5: x[n] = 0.5 * sum over k of X[k] e^(+2 pi i k n / N), X Hermitian.
void BinkDecoder::InverseRdft(float* pCoeffs, float* pOut)
{
    const int N = m_nFrameLen;
    double* a = m_aFft.data();
    for (int k = 0; k <= N / 2; ++k)
    {
        a[2 * k] = pCoeffs[2 * k];
        a[2 * k + 1] = pCoeffs[2 * k + 1];
    }
    for (int k = 1; k < N / 2; ++k)
    {
        a[2 * (N - k)] = pCoeffs[2 * k];
        a[2 * (N - k) + 1] = -pCoeffs[2 * k + 1];
    }
    // bit reversal
    for (int i = 1, j = 0; i < N; ++i)
    {
        int nBit = N >> 1;
        for (; j & nBit; nBit >>= 1)
            j ^= nBit;
        j ^= nBit;
        if (i < j)
        {
            double t = a[2 * i]; a[2 * i] = a[2 * j]; a[2 * j] = t;
            t = a[2 * i + 1]; a[2 * i + 1] = a[2 * j + 1]; a[2 * j + 1] = t;
        }
    }
    // radix-2 butterflies with e^(+i...)
    for (int nLen = 2; nLen <= N; nLen <<= 1)
    {
        const int nStep = N / nLen;
        for (int i = 0; i < N; i += nLen)
        {
            for (int j = 0; j < nLen / 2; ++j)
            {
                const double c = m_aTwiddle[2 * j * nStep];
                const double s = m_aTwiddle[2 * j * nStep + 1];
                double* u = a + 2 * (i + j);
                double* w = a + 2 * (i + j + nLen / 2);
                const double vr = w[0] * c - w[1] * s;
                const double vi = w[0] * s + w[1] * c;
                w[0] = u[0] - vr;
                w[1] = u[1] - vi;
                u[0] += vr;
                u[1] += vi;
            }
        }
    }
    for (int n = 0; n < N; ++n)
        pOut[n] = (float)(0.5 * a[2 * n]);
}

int BinkDecoder::DecodeAudioBlock(Bits& gb, float* pOut)
{
    float aQuant[25];
    float aCoeffs[4098];

    if (gb.Left() < 58)
        return ERR;
    aCoeffs[0] = GetFloat(gb) * m_fRoot;
    aCoeffs[1] = GetFloat(gb) * m_fRoot;
    if (gb.Left() < m_nBands * 8)
        return ERR;
    for (int i = 0; i < m_nBands; ++i)
    {
        const int nValue = (int)gb.Get(8);
        aQuant[i] = m_aQuant[nValue < 95 ? nValue : 95];
    }

    int k = 0;
    float q = aQuant[0];
    int i = 2;
    while (i < m_nFrameLen)
    {
        int j;
        if (gb.Get1())
            j = i + kAudioRleLens[gb.Get(4)] * 8;
        else
            j = i + 8;
        if (j > m_nFrameLen)
            j = m_nFrameLen;
        const int nWidth = (int)gb.Get(4);
        if (nWidth == 0)
        {
            memset(aCoeffs + i, 0, (j - i) * sizeof(float));
            i = j;
            while ((int)m_aBands[k] < i)
                q = aQuant[k++];
        }
        else
        {
            while (i < j)
            {
                if ((int)m_aBands[k] == i)
                    q = aQuant[k++];
                const int nCoeff = (int)gb.Get(nWidth);
                if (nCoeff)
                    aCoeffs[i] = gb.Get1() ? -q * nCoeff : q * nCoeff;
                else
                    aCoeffs[i] = 0.0f;
                i++;
            }
        }
    }

    for (int n = 2; n < m_nFrameLen; n += 2)
        aCoeffs[n + 1] *= -1;
    aCoeffs[m_nFrameLen + 0] = aCoeffs[1];
    aCoeffs[m_nFrameLen + 1] = aCoeffs[1] = 0;
    InverseRdft(aCoeffs, pOut);

    const int nCount = m_nOverlap;
    if (!m_bFirstAudio)
    {
        for (int n = 0; n < m_nOverlap; ++n)
            pOut[n] = (m_aPrevious[n] * (nCount - n) + pOut[n] * n) / nCount;
    }
    memcpy(m_aPrevious, &pOut[m_nFrameLen - m_nOverlap], m_nOverlap * sizeof(float));
    m_bFirstAudio = 0;
    return 0;
}

bool BinkDecoder::DecodeAudio(const uint8_t* pData, uint32_t nSize)
{
    Bits gb;
    gb.Init(pData, nSize);
    gb.Skip(32); // the decoded size
    std::vector<float> aOut((size_t)m_nFrameLen);
    while (gb.Left() > 0)
    {
        if (DecodeAudioBlock(gb, aOut.data()) < 0)
            return false;
        m_aAudio.insert(m_aAudio.end(), aOut.begin(), aOut.begin() + m_nBlockSize);
        const int n = (-gb.Count()) & 31; // blocks are 32-bit aligned
        if (n)
            gb.Skip(n);
    }
    return true;
}

} // namespace iblis
