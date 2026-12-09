/*
 * Smacker decoder for Iblis-64 (container, video SMK2 and SMK4, Smacker audio of the first track).
 *
 * Ported from FFmpeg 7.1 (libavformat/smacker.c, libavcodec/smacker.c):
 *   Copyright (c) 2006 Konstantin Shishkov
 * Changes for Iblis-64 (c) 2026: one C++ class, no libav dependencies; the Huffman trees are walked as Smacker
 * stores them instead of being turned into VLC tables (the same codes: FFmpeg builds its tables from the trees'
 * leaves in order); only the first audio track is decoded, and Bink audio inside a Smacker file is left out.
 *
 * This file is free software; you can redistribute it and/or modify it under the terms of the GNU Lesser
 * General Public License as published by the Free Software Foundation; either version 2.1 of the License, or
 * (at your option) any later version. Iblis-64 as a whole is GPLv3; see x64/video/NOTICE.md.
 */
#ifndef IBLIS_SMACKERDECODER_H
#define IBLIS_SMACKERDECODER_H

#include "BinkDecoder.h" // BinkReadFn

#include <stdint.h>
#include <vector>

namespace iblis
{

class SmackerDecoder
{
public:
    // Reads the header, the frame sizes and the trees. False when the file is not a Smacker movie this plays.
    bool Open(BinkReadFn pfRead, void* pUser);

    // Decodes frame nFrame (0-based, in order: frames are drawn over the one before). The picture is then in
    // Pixels() (palette indexes, Width() per row) with Palette() (RGB triples); the frame's audio (first track) is
    // appended to the sample queue.
    bool DecodeFrame(uint32_t nFrame);

    uint32_t Width() const { return m_nWidth; }
    uint32_t Height() const { return m_nHeight; }
    uint32_t Frames() const { return m_nFrames; }
    uint32_t FpsNum() const { return 100000; }
    uint32_t FpsDen() const { return m_nFrameTime; } // in 1/100000 s
    int Version() const { return m_nVersion; }        // 2 or 4

    const uint8_t* Pixels() const { return m_aPixels.data(); }
    const uint8_t* Palette() const { return m_aPal; }

    // Audio of the first track, as decoded: interleaved float samples in [-1, 1].
    bool HasAudio() const { return m_nAudioRate != 0; }
    uint32_t AudioRate() const { return m_nAudioRate; }
    int AudioChannels() const { return m_nAudioChannels; }
    std::vector<float>& AudioQueue() { return m_aAudio; }

    struct Bits; // the bit reader (FFmpeg's little-endian get_bits)

private:
    // A Smacker byte tree: nodes in an array, each a leaf (nValue) or two children (0 branch first)
    struct ByteTree
    {
        std::vector<int32_t> aNodes; // >= 0: a leaf's value; < 0: an inner node, its children at ~v and ~v + 1
        uint8_t nOnly = 0;           // the value when the tree has a single leaf (no bits read)
        bool bOne = true;
    };
    struct BigTree
    {
        std::vector<int32_t> aValues; // FFmpeg's recode table
        int aLast[3];
    };

    bool ReadByteTree(Bits& gb, ByteTree& t);
    int ByteTreeNode(Bits& gb, ByteTree& t, int nDepth);
    static int GetByte(Bits& gb, const ByteTree& t);
    bool ReadBigTree(Bits& gb, BigTree& t, uint32_t nSize);
    int BigTreeNode(Bits& gb, BigTree& t, ByteTree* pTrees, const int* pEscapes, int& nCurrent, int nLength, int nDepth);
    static int GetCode(Bits& gb, BigTree& t);
    bool DecodeVideo(const uint8_t* pData, uint32_t nSize, bool bKey);
    bool DecodeAudio(const uint8_t* pData, uint32_t nSize);

    BinkReadFn m_pfRead = nullptr;
    void* m_pUser = nullptr;

    uint32_t m_nWidth = 0, m_nHeight = 0, m_nFrames = 0, m_nFrameTime = 0, m_nFlags = 0;
    int m_nVersion = 2;
    std::vector<uint32_t> m_aSize;  // each frame's size (its low bit: a key frame)
    std::vector<uint8_t> m_aFlags;  // each frame's flags (1: a palette; 2 << n: audio track n)
    std::vector<uint64_t> m_aPos;   // each frame's offset in the file
    uint32_t m_nNextFrame = 0;

    BigTree m_tMmap, m_tMclr, m_tFull, m_tType;
    std::vector<uint8_t> m_aPixels;
    uint8_t m_aPal[768] = {};
    std::vector<uint8_t> m_aPacket;

    uint32_t m_nAudioRate = 0;
    int m_nAudioChannels = 0;
    uint8_t m_nAudioFlags = 0;
    std::vector<float> m_aAudio;
};

} // namespace iblis

#endif // IBLIS_SMACKERDECODER_H
