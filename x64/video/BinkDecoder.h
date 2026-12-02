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
#ifndef IBLIS_BINKDECODER_H
#define IBLIS_BINKDECODER_H

#include <stdint.h>
#include <vector>

namespace iblis
{

// Reads nSize bytes at byte offset nPos of the movie; true when all were read.
typedef bool (*BinkReadFn)(void* pUser, uint64_t nPos, void* pDst, uint32_t nSize);

class BinkDecoder
{
public:
    BinkDecoder();
    ~BinkDecoder();

    // Reads the header and the frame index. False when the file is not a Bink 1 movie this decoder plays.
    bool Open(BinkReadFn pfRead, void* pUser);

    // Decodes frame nFrame (0-based, in order: Bink frames are predicted from the one before). The picture is
    // then in Plane(); the frame's audio (first track) is appended to the sample queue.
    bool DecodeFrame(uint32_t nFrame);

    uint32_t Width() const { return m_nWidth; }
    uint32_t Height() const { return m_nHeight; }
    uint32_t Frames() const { return m_nFrames; }
    uint32_t FpsNum() const { return m_nFpsNum; }
    uint32_t FpsDen() const { return m_nFpsDen; }
    int Revision() const { return m_nRevision; }

    // Plane 0 = Y, 1 = U (Cb), 2 = V (Cr), 3 = alpha; 4:2:0, limited ("TV") range.
    const uint8_t* Plane(int nPlane) const { return m_pCur[nPlane]; }
    int Stride(int nPlane) const { return m_nStride[nPlane]; }

    // Audio of the first track, as decoded: interleaved float samples in [-1, 1].
    bool HasAudio() const { return m_nAudioRate != 0; }
    uint32_t AudioRate() const { return m_nAudioRate; }
    int AudioChannels() const { return m_nAudioChannels; }
    std::vector<float>& AudioQueue() { return m_aAudio; }

    struct Bits; // the bit reader (FFmpeg's little-endian get_bits)

private:
    struct Tree
    {
        int nVlc;
        uint8_t aSyms[16];
    };
    struct Bundle
    {
        int nLen;
        Tree tTree;
        uint8_t* pData;
        uint8_t* pEnd;
        uint8_t* pDec;
        uint8_t* pPtr;
    };

    bool ReadPacket(uint32_t nFrame);
    bool DecodeVideo(const uint8_t* pData, uint32_t nSize);
    int DecodePlane(Bits& gb, int nPlane, int bChroma);
    int ReadTree(Bits& gb, Tree* pTree);
    int ReadBundle(Bits& gb, int nBundle);
    int ReadBlockTypes(Bits& gb, Bundle* b);
    int ReadColors(Bits& gb, Bundle* b);
    int ReadPatterns(Bits& gb, Bundle* b);
    int ReadMotion(Bits& gb, Bundle* b);
    int ReadRuns(Bits& gb, Bundle* b);
    int ReadDcs(Bits& gb, Bundle* b, int nStartBits, int bSigned);
    int GetValue(int nBundle);
    int ReadDctCoeffs(Bits& gb, int32_t aBlock[64], int* pCount, int aIdx[64]);
    int GetHuff(Bits& gb, const Tree& t);
    void InitLengths(int nWidth, int nBw);
    bool InitAudio();
    bool DecodeAudio(const uint8_t* pData, uint32_t nSize);
    int DecodeAudioBlock(Bits& gb, float* pOut);
    void InverseRdft(float* pCoeffs, float* pOut);

    BinkReadFn m_pfRead;
    void* m_pUser;

    uint32_t m_nFileSize;
    uint32_t m_nFrames;
    uint32_t m_nWidth;
    uint32_t m_nHeight;
    uint32_t m_nFpsNum;
    uint32_t m_nFpsDen;
    uint32_t m_nFlags;
    int m_nRevision;
    int m_bAlpha;
    int m_bSwapPlanes;
    uint32_t m_nTracks;
    std::vector<uint32_t> m_aIndex; // frame offsets, m_nFrames + 1 entries (keyframe bit cleared)
    std::vector<uint8_t> m_aPacket;

    // video
    std::vector<uint8_t> m_aPlaneMem[2];
    uint8_t* m_pCur[4];
    uint8_t* m_pLast[4];
    int m_nStride[4];
    int m_bHaveLast;
    uint32_t m_nNextFrame;
    std::vector<uint8_t> m_aBundleMem;
    Bundle m_aBundle[9];
    Tree m_aColHigh[16];
    int m_nColLast;

    // audio (RDFT)
    uint32_t m_nAudioRate;
    int m_nAudioChannels;
    int m_nFrameLen;
    int m_nOverlap;
    int m_nBlockSize;
    int m_nBands;
    float m_fRoot;
    unsigned int m_aBands[26];
    float m_aQuant[96];
    float m_aPrevious[4096 / 16];
    int m_bFirstAudio;
    std::vector<float> m_aAudio;
    std::vector<double> m_aFft; // 2 * frame length (complex work buffer)
    std::vector<double> m_aTwiddle; // cos, sin pairs for the frame length
};

} // namespace iblis

#endif // IBLIS_BINKDECODER_H
