/*
 * Smacker decoder for Iblis-64. Ported from FFmpeg 7.1 (libavformat/smacker.c, libavcodec/smacker.c),
 * Copyright (c) 2006 Konstantin Shishkov. LGPL 2.1 or later; see SmackerDecoder.h and x64/video/NOTICE.md.
 */
#include "SmackerDecoder.h"

#include <string.h>

namespace iblis
{

namespace
{

const int kTreeMaxDepth = 27; // FFmpeg: SMKTREE_DECODE_MAX_RECURSION, FFMIN(32, 3 * SMKTREE_BITS)
const int kBigTreeMaxDepth = 500;
const int32_t kNode = (int32_t)0x80000000u;

const uint8_t kSmkPal[64] = {
    0x00, 0x04, 0x08, 0x0C, 0x10, 0x14, 0x18, 0x1C, 0x20, 0x24, 0x28, 0x2C, 0x30, 0x34, 0x38, 0x3C,
    0x41, 0x45, 0x49, 0x4D, 0x51, 0x55, 0x59, 0x5D, 0x61, 0x65, 0x69, 0x6D, 0x71, 0x75, 0x79, 0x7D,
    0x82, 0x86, 0x8A, 0x8E, 0x92, 0x96, 0x9A, 0x9E, 0xA2, 0xA6, 0xAA, 0xAE, 0xB2, 0xB6, 0xBA, 0xBE,
    0xC3, 0xC7, 0xCB, 0xCF, 0xD3, 0xD7, 0xDB, 0xDF, 0xE3, 0xE7, 0xEB, 0xEF, 0xF3, 0xF7, 0xFB, 0xFF};

const int kBlockRuns[64] = {
    1,  2,  3,  4,  5,  6,  7,  8,  9,  10, 11, 12, 13, 14, 15, 16, 17,  18,  19,  20,   21,   22,
    23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39,  40,  41,  42,   43,   44,
    45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 128, 256, 512, 1024, 2048};

inline uint32_t RL32(const uint8_t* p) { return p[0] | (p[1] << 8) | (p[2] << 16) | ((uint32_t)p[3] << 24); }

} // namespace

// FFmpeg's little-endian bit reader: bits are taken from the low end of each byte first; past the end it reads
// zeros (FFmpeg's input padding), and Left() goes negative.
struct SmackerDecoder::Bits
{
    const uint8_t* p;
    int64_t nBits;
    int64_t nPos;
    Bits(const uint8_t* pData, uint32_t nSize) : p(pData), nBits((int64_t)nSize * 8), nPos(0) {}
    int64_t Left() const { return nBits - nPos; }
    unsigned Bit()
    {
        const unsigned b = nPos < nBits ? (p[nPos >> 3] >> (nPos & 7)) & 1 : 0;
        ++nPos;
        return b;
    }
    unsigned Get(int n)
    {
        unsigned v = 0;
        for (int i = 0; i < n; ++i)
            v |= Bit() << i;
        return v;
    }
};

// smacker_decode_tree: a leaf is bit 0 and 8 bits of value, a node bit 1 and its two subtrees. Each node is three
// ints in aNodes: the value (a leaf) or -1, then the two children's nodes (0-branch first) or -1. FFmpeg gives the
// leaves codes in this order, so walking the tree bit by bit reads the same codes.
int SmackerDecoder::ByteTreeNode(Bits& gb, ByteTree& t, int nDepth)
{
    if (nDepth > kTreeMaxDepth)
        return -2;
    const int nIndex = (int)t.aNodes.size() / 3;
    t.aNodes.push_back(-1);
    t.aNodes.push_back(-1);
    t.aNodes.push_back(-1);
    if (!gb.Bit())
    {
        int nLeaves = 0;
        for (size_t i = 0; i < t.aNodes.size(); i += 3)
            nLeaves += t.aNodes[i] >= 0;
        if (nLeaves >= 256 || gb.Left() < 8)
            return -2;
        t.aNodes[nIndex * 3] = (int32_t)gb.Get(8);
        return nIndex;
    }
    const int nLeft = ByteTreeNode(gb, t, nDepth + 1);
    if (nLeft < 0)
        return nLeft;
    const int nRight = ByteTreeNode(gb, t, nDepth + 1);
    if (nRight < 0)
        return nRight;
    t.aNodes[nIndex * 3 + 1] = nLeft;
    t.aNodes[nIndex * 3 + 2] = nRight;
    return nIndex;
}

// A tree with one leaf reads no bits (FFmpeg keeps its value instead of a table).
bool SmackerDecoder::ReadByteTree(Bits& gb, ByteTree& t)
{
    t.aNodes.clear();
    if (ByteTreeNode(gb, t, 0) < 0)
        return false;
    t.bOne = t.aNodes.size() == 3;
    t.nOnly = t.bOne ? (uint8_t)t.aNodes[0] : 0;
    return true;
}

int SmackerDecoder::GetByte(Bits& gb, const ByteTree& t)
{
    if (t.bOne)
        return t.nOnly;
    int n = 0;
    while (t.aNodes[n * 3] < 0)
        n = t.aNodes[n * 3 + 1 + gb.Bit()];
    return t.aNodes[n * 3];
}

// smacker_decode_bigtree
int SmackerDecoder::BigTreeNode(Bits& gb, BigTree& t, ByteTree* pTrees, const int* pEscapes, int& nCurrent, int nLength, int nDepth)
{
    if (nDepth > kBigTreeMaxDepth || nCurrent >= nLength || gb.Left() <= 0)
        return -1;
    if (!gb.Bit())
    {
        const int i1 = GetByte(gb, pTrees[0]);
        const int i2 = GetByte(gb, pTrees[1]);
        int nVal = i1 | (i2 << 8);
        if (nVal == pEscapes[0])
        {
            t.aLast[0] = nCurrent;
            nVal = 0;
        }
        else if (nVal == pEscapes[1])
        {
            t.aLast[1] = nCurrent;
            nVal = 0;
        }
        else if (nVal == pEscapes[2])
        {
            t.aLast[2] = nCurrent;
            nVal = 0;
        }
        t.aValues[nCurrent++] = nVal;
        return 1;
    }
    const int nAt = nCurrent++;
    int r = BigTreeNode(gb, t, pTrees, pEscapes, nCurrent, nLength, nDepth + 1);
    if (r < 0)
        return r;
    t.aValues[nAt] = kNode | r;
    r++;
    const int rNew = BigTreeNode(gb, t, pTrees, pEscapes, nCurrent, nLength, nDepth + 1);
    if (rNew < 0)
        return rNew;
    return r + rNew;
}

// smacker_decode_header_tree (and, for a tree the file leaves out, decode_header_trees' two-entry table)
bool SmackerDecoder::ReadBigTree(Bits& gb, BigTree& t, uint32_t nSize)
{
    if (!gb.Bit())
    {
        t.aValues.assign(2, 0);
        t.aLast[0] = t.aLast[1] = t.aLast[2] = 1;
        return true;
    }
    if (nSize >= 0xFFFFFFFFu >> 4)
        return false;
    ByteTree aTrees[2];
    for (int i = 0; i < 2; ++i)
    {
        if (!gb.Bit())
        {
            aTrees[i].bOne = true; // FFmpeg: "Skipping ... bytes tree", the value 0
            aTrees[i].nOnly = 0;
            continue;
        }
        if (!ReadByteTree(gb, aTrees[i]))
            return false;
        gb.Bit();
    }
    int aEscapes[3];
    aEscapes[0] = (int)gb.Get(16);
    aEscapes[1] = (int)gb.Get(16);
    aEscapes[2] = (int)gb.Get(16);
    t.aLast[0] = t.aLast[1] = t.aLast[2] = -1;
    const int nLength = (int)((nSize + 3) >> 2);
    t.aValues.assign((size_t)nLength + 3, 0);
    int nCurrent = 0;
    if (BigTreeNode(gb, t, aTrees, aEscapes, nCurrent, nLength, 0) < 0)
        return false;
    gb.Bit();
    for (int k = 0; k < 3; ++k)
        if (t.aLast[k] == -1)
            t.aLast[k] = nCurrent++;
    return true;
}

// smk_get_code: the tree walked bit by bit, then the last three codes kept
int SmackerDecoder::GetCode(Bits& gb, BigTree& t)
{
    int32_t* pTable = t.aValues.data();
    int32_t* p = pTable;
    while (*p & kNode)
    {
        if (gb.Left() < 1)
            return -1;
        if (gb.Bit())
            p += (*p) & ~kNode;
        p++;
    }
    const int32_t v = *p;
    if (v != pTable[t.aLast[0]])
    {
        pTable[t.aLast[2]] = pTable[t.aLast[1]];
        pTable[t.aLast[1]] = pTable[t.aLast[0]];
        pTable[t.aLast[0]] = v;
    }
    return v;
}

bool SmackerDecoder::Open(BinkReadFn pfRead, void* pUser)
{
    m_pfRead = pfRead;
    m_pUser = pUser;
    uint8_t aHead[104];
    if (!pfRead(pUser, 0, aHead, sizeof(aHead)))
        return false;
    if (memcmp(aHead, "SMK2", 4) && memcmp(aHead, "SMK4", 4))
        return false;
    m_nVersion = aHead[3] == '4' ? 4 : 2;
    m_nWidth = RL32(aHead + 4);
    m_nHeight = RL32(aHead + 8);
    m_nFrames = RL32(aHead + 12);
    const int32_t nPts = (int32_t)RL32(aHead + 16);
    m_nFlags = RL32(aHead + 20);
    if (m_nFlags & 1) // a ring frame
        m_nFrames++;
    if (!m_nWidth || !m_nHeight || m_nWidth > 32768 || m_nHeight > 32768 || m_nFrames > 0xFFFFFF || (m_nWidth & 3) || (m_nHeight & 3))
        return false;
    // Smacker's time base is 1/100000 s: a negative value is in it, a positive one in milliseconds
    m_nFrameTime = nPts < 0 ? (uint32_t)-nPts : nPts > 0 ? (uint32_t)nPts * 100 : 10000;
    const uint32_t nTreeSize = RL32(aHead + 52);
    uint32_t aTreeSizes[4];
    for (int i = 0; i < 4; ++i)
        aTreeSizes[i] = RL32(aHead + 56 + 4 * i);
    for (int i = 0; i < 7; ++i)
    {
        const uint32_t nRate = aHead[72 + 4 * i] | (aHead[73 + 4 * i] << 8) | (aHead[74 + 4 * i] << 16);
        const uint8_t nFlag = aHead[75 + 4 * i];
        if (!nRate || m_nAudioRate)
            continue;
        if (i != 0 || (nFlag & 0x0C)) // the first track only; Bink audio in a Smacker file isn't played
            break;
        m_nAudioRate = nRate;
        m_nAudioChannels = (nFlag & 0x10) ? 2 : 1;
        m_nAudioFlags = nFlag;
    }
    // the frame sizes, the frame flags, then the trees
    std::vector<uint8_t> aTables((size_t)m_nFrames * 5 + nTreeSize);
    if (!aTables.empty() && !pfRead(pUser, 104, aTables.data(), (uint32_t)aTables.size()))
        return false;
    m_aSize.resize(m_nFrames);
    m_aFlags.resize(m_nFrames);
    m_aPos.resize(m_nFrames);
    uint64_t nPos = 104 + aTables.size();
    for (uint32_t i = 0; i < m_nFrames; ++i)
    {
        m_aSize[i] = RL32(aTables.data() + 4 * i);
        m_aFlags[i] = aTables[(size_t)m_nFrames * 4 + i];
        m_aPos[i] = nPos;
        nPos += m_aSize[i] & ~3u;
    }
    std::vector<uint8_t> aTrees(aTables.begin() + (size_t)m_nFrames * 5, aTables.end());
    Bits gb(aTrees.data(), (uint32_t)aTrees.size());
    if (!ReadBigTree(gb, m_tMmap, aTreeSizes[0]) || !ReadBigTree(gb, m_tMclr, aTreeSizes[1]) || !ReadBigTree(gb, m_tFull, aTreeSizes[2])
        || !ReadBigTree(gb, m_tType, aTreeSizes[3]) || gb.Left() < 0)
        return false;
    m_aPixels.assign((size_t)m_nWidth * m_nHeight, 0);
    memset(m_aPal, 0, sizeof(m_aPal));
    m_nNextFrame = 0;
    return true;
}

bool SmackerDecoder::DecodeFrame(uint32_t nFrame)
{
    if (nFrame != m_nNextFrame || nFrame >= m_nFrames)
        return false;
    m_nNextFrame++;
    uint32_t nSize = m_aSize[nFrame] & ~3u;
    m_aPacket.resize(nSize);
    if (nSize && !m_pfRead(m_pUser, m_aPos[nFrame], m_aPacket.data(), nSize))
        return false;
    const uint8_t* p = m_aPacket.data();
    const uint8_t* pEnd = p + nSize;
    const uint8_t nFlags = m_aFlags[nFrame];
    if (nFlags & 1) // the palette changes (smacker_read_packet)
    {
        if (p >= pEnd)
            return false;
        const uint32_t nPalSize = (uint32_t)p[0] * 4;
        if (nPalSize > (uint32_t)(pEnd - p) || !nPalSize)
            return false;
        const uint8_t* q = p + 1;
        const uint8_t* qEnd = p + nPalSize;
        uint8_t aOld[768];
        memcpy(aOld, m_aPal, 768);
        uint8_t* pal = m_aPal;
        int sz = 0;
        while (sz < 256)
        {
            const int t = q < qEnd ? *q++ : 0;
            if (t & 0x80)
            {
                sz += (t & 0x7F) + 1;
                pal += ((t & 0x7F) + 1) * 3;
            }
            else if (t & 0x40)
            {
                int nOff = q < qEnd ? *q++ : 0;
                int j = (t & 0x3F) + 1;
                if (nOff + j > 0x100)
                    return false;
                nOff *= 3;
                while (j-- && sz < 256)
                {
                    *pal++ = aOld[nOff + 0];
                    *pal++ = aOld[nOff + 1];
                    *pal++ = aOld[nOff + 2];
                    sz++;
                    nOff += 3;
                }
            }
            else
            {
                *pal++ = kSmkPal[t];
                *pal++ = kSmkPal[(q < qEnd ? *q++ : 0) & 0x3F];
                *pal++ = kSmkPal[(q < qEnd ? *q++ : 0) & 0x3F];
                sz++;
            }
        }
        p += nPalSize;
    }
    for (int i = 0; i < 7; ++i) // the audio tracks
    {
        if (!((nFlags >> 1) & (1 << i)))
            continue;
        if (pEnd - p < 4)
            return false;
        const uint32_t nPart = RL32(p);
        if (nPart < 4 || nPart > (uint32_t)(pEnd - p))
            return false;
        if (i == 0 && m_nAudioRate)
            DecodeAudio(p + 4, nPart - 4);
        p += nPart;
    }
    return DecodeVideo(p, (uint32_t)(pEnd - p), nFrame == 0 || (m_aSize[nFrame] & 1));
}

// decode_frame: 4 x 4 blocks drawn over the frame before
bool SmackerDecoder::DecodeVideo(const uint8_t* pData, uint32_t nSize, bool)
{
    if (!nSize)
        return false;
    BigTree* aTrees[4] = {&m_tMmap, &m_tMclr, &m_tFull, &m_tType};
    for (BigTree* t : aTrees)
        t->aValues[t->aLast[0]] = t->aValues[t->aLast[1]] = t->aValues[t->aLast[2]] = 0;
    Bits gb(pData, nSize);
    const int bw = (int)m_nWidth >> 2, bh = (int)m_nHeight >> 2;
    const int nBlocks = bw * bh;
    const int nStride = (int)m_nWidth;
    uint8_t* pPic = m_aPixels.data();
    int blk = 0;
    while (blk < nBlocks)
    {
        const int nType = GetCode(gb, m_tType);
        if (nType < 0)
            return false;
        int nRun = kBlockRuns[(nType >> 2) & 0x3F];
        switch (nType & 3)
        {
        case 0: // mono
            while (nRun-- && blk < nBlocks)
            {
                const int clr = GetCode(gb, m_tMclr);
                int map = GetCode(gb, m_tMmap);
                uint8_t* out = pPic + (blk / bw) * (nStride * 4) + (blk % bw) * 4;
                const uint8_t hi = (uint8_t)(clr >> 8), lo = (uint8_t)clr;
                for (int i = 0; i < 4; ++i)
                {
                    out[0] = (map & 1) ? hi : lo;
                    out[1] = (map & 2) ? hi : lo;
                    out[2] = (map & 4) ? hi : lo;
                    out[3] = (map & 8) ? hi : lo;
                    map >>= 4;
                    out += nStride;
                }
                blk++;
            }
            break;
        case 1: // full
        {
            int nMode = 0;
            if (m_nVersion == 4)
            {
                if (gb.Left() < 1)
                    return false;
                if (gb.Bit())
                    nMode = 1;
                else if (gb.Bit())
                    nMode = 2;
            }
            while (nRun-- && blk < nBlocks)
            {
                uint8_t* out = pPic + (blk / bw) * (nStride * 4) + (blk % bw) * 4;
                uint16_t pix;
                switch (nMode)
                {
                case 0:
                    for (int i = 0; i < 4; ++i)
                    {
                        pix = (uint16_t)GetCode(gb, m_tFull);
                        out[2] = (uint8_t)pix;
                        out[3] = (uint8_t)(pix >> 8);
                        pix = (uint16_t)GetCode(gb, m_tFull);
                        out[0] = (uint8_t)pix;
                        out[1] = (uint8_t)(pix >> 8);
                        out += nStride;
                    }
                    break;
                case 1:
                    for (int k = 0; k < 2; ++k)
                    {
                        pix = (uint16_t)GetCode(gb, m_tFull);
                        for (int r = 0; r < 2; ++r)
                        {
                            out[0] = out[1] = (uint8_t)pix;
                            out[2] = out[3] = (uint8_t)(pix >> 8);
                            out += nStride;
                        }
                    }
                    break;
                case 2:
                    for (int i = 0; i < 2; ++i)
                    {
                        const uint16_t pix2 = (uint16_t)GetCode(gb, m_tFull);
                        const uint16_t pix1 = (uint16_t)GetCode(gb, m_tFull);
                        for (int r = 0; r < 2; ++r)
                        {
                            out[0] = (uint8_t)pix1;
                            out[1] = (uint8_t)(pix1 >> 8);
                            out[2] = (uint8_t)pix2;
                            out[3] = (uint8_t)(pix2 >> 8);
                            out += nStride;
                        }
                    }
                    break;
                }
                blk++;
            }
            break;
        }
        case 2: // skip
            while (nRun-- && blk < nBlocks)
                blk++;
            break;
        case 3: // fill
        {
            const uint8_t nColor = (uint8_t)(nType >> 8);
            while (nRun-- && blk < nBlocks)
            {
                uint8_t* out = pPic + (blk / bw) * (nStride * 4) + (blk % bw) * 4;
                for (int i = 0; i < 4; ++i)
                {
                    memset(out, nColor, 4);
                    out += nStride;
                }
                blk++;
            }
            break;
        }
        }
    }
    return true;
}

// smka_decode_frame (packed), or the track's plain PCM
bool SmackerDecoder::DecodeAudio(const uint8_t* pData, uint32_t nSize)
{
    const bool b16 = (m_nAudioFlags & 0x20) != 0;
    if (!(m_nAudioFlags & 0x80)) // unpacked: PCM, unsigned 8-bit or signed 16-bit little-endian
    {
        if (b16)
            for (uint32_t i = 0; i + 1 < nSize; i += 2)
                m_aAudio.push_back((float)(int16_t)(pData[i] | (pData[i + 1] << 8)) / 32768.0f);
        else
            for (uint32_t i = 0; i < nSize; ++i)
                m_aAudio.push_back(((float)pData[i] - 128.0f) / 128.0f);
        return true;
    }
    if (nSize <= 4)
        return false;
    uint32_t nUnpacked = RL32(pData);
    if (nUnpacked > (1u << 24))
        return false;
    Bits gb(pData + 4, nSize - 4);
    if (!gb.Bit())
        return true; // no data
    const int nStereo = (int)gb.Bit();
    const int nBits = (int)gb.Bit();
    if (nStereo != (m_nAudioChannels != 1) || nBits != (int)b16)
        return false;
    const uint32_t nChannels = (uint32_t)m_nAudioChannels;
    if (nUnpacked % (nChannels * (nBits + 1)))
        return false;
    ByteTree aTrees[4];
    for (int i = 0; i < (1 << (nBits + nStereo)); ++i)
    {
        gb.Bit();
        if (!ReadByteTree(gb, aTrees[i]))
            return false;
        gb.Bit();
    }
    unsigned pred[2] = {0, 0};
    if (nBits) // 16-bit: wraps rather than clips, as the codec does
    {
        for (int i = nStereo; i >= 0; --i)
        {
            const unsigned v = gb.Get(16);
            pred[i] = ((v & 0xFF) << 8) | (v >> 8);
        }
        for (int i = 0; i <= nStereo; ++i)
            m_aAudio.push_back((float)(int16_t)pred[i] / 32768.0f);
        const uint32_t nSamples = nUnpacked / 2;
        const bool bAny = !aTrees[0].bOne || !aTrees[1].bOne || !aTrees[2 * nStereo].bOne || !aTrees[2 * nStereo + 1].bOne;
        uint32_t i = (uint32_t)nStereo + 1;
        if (bAny)
        {
            for (; i < nSamples; ++i)
            {
                unsigned idx = 2 * (i & (unsigned)nStereo);
                if (gb.Left() < 0)
                    return false;
                unsigned val = (unsigned)GetByte(gb, aTrees[idx]);
                val |= (unsigned)GetByte(gb, aTrees[++idx]) << 8;
                pred[idx / 2] += val;
                m_aAudio.push_back((float)(int16_t)pred[idx / 2] / 32768.0f);
            }
        }
        else if (nStereo)
        {
            const unsigned val = 256 * aTrees[1].nOnly + aTrees[0].nOnly;
            const unsigned val2 = 256 * aTrees[3].nOnly + aTrees[2].nOnly;
            for (; i < nSamples; i += 2)
            {
                pred[0] += val;
                pred[1] += val2;
                m_aAudio.push_back((float)(int16_t)pred[0] / 32768.0f);
                m_aAudio.push_back((float)(int16_t)pred[1] / 32768.0f);
            }
        }
        else
        {
            const unsigned val = 256 * aTrees[1].nOnly + aTrees[0].nOnly;
            for (; i < nSamples; ++i)
            {
                pred[0] += val;
                m_aAudio.push_back((float)(int16_t)pred[0] / 32768.0f);
            }
        }
    }
    else // 8-bit
    {
        for (int i = nStereo; i >= 0; --i)
            pred[i] = gb.Get(8);
        for (int i = 0; i <= nStereo; ++i)
            m_aAudio.push_back(((float)(uint8_t)pred[i] - 128.0f) / 128.0f);
        for (uint32_t i = (uint32_t)nStereo + 1; i < nUnpacked; ++i)
        {
            const unsigned idx = i & (unsigned)nStereo;
            if (gb.Left() < 0)
                return false;
            pred[idx] += (unsigned)GetByte(gb, aTrees[idx]);
            m_aAudio.push_back(((float)(uint8_t)pred[idx] - 128.0f) / 128.0f);
        }
    }
    return true;
}

} // namespace iblis
