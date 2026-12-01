#pragma once
// D2CMP sprite, DC6, tile library and COF layouts

#include "D2Check.h"
#include "D2CelContext.h"
#include "D2CmpTileColor.h"
#include "D2Structs.h"

struct D2CelFileStrc;
struct D2CelStrc;
struct D2GlideTileStrc;
struct D2CelBlockStrc;
struct D2CmpTileNodeStrc;
struct D2CofDataStrc;
struct D2SpriteCacheNodeStrc;
struct AsyncData;
struct D2CmpGfxHashEntryStrc;
struct D2TileLibraryEntryStrc;
struct D2CmpSpriteEntryStrc;
struct D2CmpSpriteFileStrc;
struct D2CmpLoadDescStrc;
struct D2CmpDC6HeaderStrc;
struct D2CmpTileStrc;
struct D2CmpBitCursorStrc;
struct D2CofNodeStrc;
struct D2CofInfoStrc;
struct D2CofLayerStrc;

struct D2CmpGfxHashEntryStrc
{
    unsigned int nIndex; // 0x00
    int nSub; // 0x04
    int nKey1; // 0x08
    int nKey2; // 0x0C
    int nKey3; // 0x10
    int nKey4; // 0x14
    int nKey5; // 0x18
    int nValue; // 0x1C
    union
    {
        int nArg; // 0x20
        D2CmpSpriteEntryStrc* pInfo; // 0x20
    };
    D2SpriteCacheNodeStrc* pHolder; // 0x24
    D2CmpGfxHashEntryStrc* pPrev; // 0x28
    D2CmpGfxHashEntryStrc* pNext; // 0x2C
};

// One cel of a cel file: its size and offsets, the block D2CMP caches its pixels in, and the coded data.
struct D2CelStrc
{
    int bFlip; // 0x00
    int nWidth; // 0x04
    int nHeight; // 0x08
    int nXOffset; // 0x0C
    int nYOffset; // 0x10
    unsigned int nDataSize; // 0x14
    D2CelBlockStrc* pBlockPixelData; // 0x18
    unsigned int nLength; // 0x1C
    unsigned char data[1]; // 0x20
};

// A sprite entry's frames (at 0x20 of D2CmpSpriteEntryStrc): the frames it loaded, their offsets in the file, the
// asynchronous read that holds them and the cache node that owns the entry. The DCC loader's callback gets this part.
struct D2CmpDC6HeaderStrc
{
    unsigned char nFlags; // 0x00
    unsigned char nFrames; // 0x01
    unsigned char nFirstFrame; // 0x02
    unsigned char nDirections; // 0x03
    unsigned char nFramesPerDirection; // 0x04
    unsigned char pad0x05; // 0x05
    unsigned short pad0x06; // 0x06
    int bFramesInitialized; // 0x08
    int aOffsets[33]; // 0x0C
    AsyncData* pAsync; // 0x90
    D2SpriteCacheNodeStrc* pHolder; // 0x94
};

struct D2CmpSpriteEntryStrc
{
    int nType; // 0x00
    int nArg04; // 0x04
    int nArg08; // 0x08
    int nArg0C; // 0x0C
    int nArg10; // 0x10
    int nArg14; // 0x14
    int nArg18; // 0x18
    int nArg1C; // 0x1C
    D2CmpDC6HeaderStrc tHeader; // 0x20
};

struct D2CmpLoadDescStrc
{
    void* pfnCallback; // 0x00
    D2CmpSpriteFileStrc* pFile; // 0x04
    D2CmpDC6HeaderStrc* pEntry; // 0x08
    int nFirstFrame; // 0x0C
    int nFrames; // 0x10
    int nResult; // 0x14
    int nSize; // 0x18
};

struct D2CmpTileStrc
{
    int nMinX; // 0x00
    int nMaxY; // 0x04
    int nMaxX; // 0x08
    int nMinY; // 0x0C
    int nLightDirection; // 0x10
    short nRoofHeight; // 0x14
    unsigned short nMaterialFlags; // 0x16
    int unused0x18[3]; // 0x18
    int nOrientation; // 0x24
    int nIndex; // 0x28
    int nSubIndex; // 0x2C
    int nRarity; // 0x30
    union
    {
        int nOwnerId; // 0x34
        D2CmpColorStrc tColor; // 0x34
    };
    union
    {
        struct
        {
            int unused0x38[6]; // 0x38
            unsigned char unused0x50; // 0x50
            unsigned char nType; // 0x51
            unsigned short unused0x52; // 0x52
        };
        D2CmpTileInfoStrc tInfo; // 0x38
    };
    int nCount; // 0x54
    D2CmpTileNodeStrc* pNodes; // 0x58
    D2CmpTileStrc* pNext; // 0x5C
};

struct D2CmpBitCursorStrc
{
    unsigned int* pStart; // 0x00
    unsigned int* pData; // 0x04
    int nBits; // 0x08
    int nBitPos; // 0x0C

    unsigned char* GetBytePtr()
    {
        return (unsigned char*)pData + (nBitPos + 7) / 8;
    }

    void AlignToByte()
    {
        const unsigned int nPos = (nBitPos + 7) & ~7u;
        nBitPos = nPos & 0x1F;
        pData += nPos / 32;
    }

    void AlignToByteEnd()
    {
        const unsigned int nPos = (nBitPos + 7) & ~7u;
        pData += nPos / 32;
        nBitPos = nPos & 0x1F;
    }

    void AdvanceBits(int nCount)
    {
        int nPos = nBitPos + nCount;
        nBitPos = nPos & 0x1F;
        pData += nPos / 32;
    }

    unsigned char* sub_0060B180_GetBytePtr();
    void CodecSkipBits(int nBits);
    void sub_0060B1D0_AlignToByte();
    int GetBitPos(); // 0x0060B1F0
};

struct D2CofNodeStrc
{
    int nRefCount; // 0x00
    unsigned int nMode; // 0x04
    unsigned int nClass; // 0x08
    unsigned int dwWeaponClass; // 0x0C
    unsigned int dwCofSize; // 0x10
    D2CofDataStrc* pCofData; // 0x14
    D2CofNodeStrc* pNext; // 0x18
    D2CofNodeStrc* pPrev; // 0x1C
};

struct D2CofInfoStrc
{
    D2CofNodeStrc* pCofNode; // 0x00
    D2CofInfoStrc* pNext; // 0x04
};

struct D2CofLayerStrc
{
    unsigned char nComponent; // 0x00
    unsigned char bShadow; // 0x01
    unsigned char bSelectable; // 0x02
    unsigned char nOverrideTransLvl; // 0x03
    unsigned char nNewTransLvl; // 0x04
    char szWeaponClass[4]; // 0x05
};

struct D2CofDataStrc
{
    unsigned char nLayers; // 0x00
    unsigned char nFramesPerDirection; // 0x01
    unsigned char nDirections; // 0x02
    unsigned char nVersion; // 0x03
    unsigned int unused0x04; // 0x04
    unsigned int nBoxLeft; // 0x08
    unsigned int nBoxRight; // 0x0C
    unsigned int nBoxTop; // 0x10
    unsigned int nBoxBottom; // 0x14
    unsigned int nAnimSpeed; // 0x18
    D2CofLayerStrc pLayers[1]; // 0x1C
};

D2_CHECK_SIZE(D2CmpColorStrc, 0x4);
D2_CHECK_SIZE(D2CmpTileInfoStrc, 0x19);
D2_CHECK_SIZE(D2CmpGfxHashEntryStrc, 0x30);
D2_CHECK_SIZE(D2CmpSpriteEntryStrc, 0xB8);
D2_CHECK_SIZE(D2CmpLoadDescStrc, 0x1C);
D2_CHECK_SIZE(D2CmpDC6HeaderStrc, 0x98);
D2_CHECK_SIZE(D2CmpTileStrc, 0x60);
D2_CHECK_SIZE(D2CmpBitCursorStrc, 0x10);
D2_CHECK_SIZE(D2CofNodeStrc, 0x20);
D2_CHECK_SIZE(D2CofInfoStrc, 0x8);
D2_CHECK_SIZE(D2CofLayerStrc, 0x9);
D2_CHECK_SIZE(D2CofDataStrc, 0x28);
