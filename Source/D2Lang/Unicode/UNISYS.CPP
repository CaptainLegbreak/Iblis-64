#include "D2Lang.h"

#include "D2LangTypes.h"
#include "D2Unicode.h"
#include "StormApi2.h"

extern "C" int __cdecl strncmp(const char* szLeft, const char* szRight, size_t nCount);
#ifndef D2_SIZE_T
#define D2_SIZE_T unsigned int
#endif
extern "C" char* __cdecl strncpy(char* szDest, const char* szSource, D2_SIZE_T nCount);
extern "C" char* __cdecl strtok(char* szText, const char* szDelim);
extern "C" void* __cdecl memcpy(void* pDst, const void* pSrc, D2_SIZE_T nSize);
extern "C" char* __cdecl strcpy(char* szDest, const char* szSource);
extern "C" D2_SIZE_T __cdecl strlen(const char* szString);

void* __fastcall ARCHIVE_AllocateBufferAndReadFile(void* hArchive, const char* szFileName, unsigned int* pnSize, const char* szFile, int nLine); // 0x00517079

extern "C" const char gszNewline[];                                                                // 0x006FFCB0

struct D2LangCharRangeStrc
{
    unsigned short wLow;
    unsigned short wHigh;

    void UNISYS_SetFromBytes(const unsigned char* pBytes); // 0x005276A0
};

char gszCodePageName[0x28];                                                                        // 0x00882AF8
static unsigned short gnCharMapCount;                                                                   // 0x00882B20
static unsigned char gnLeadByteRangeCount;                                                              // 0x00882B22
D2LangCharMapEntryStrc* gpCharMap;                                                                 // 0x00882B24
D2LangByteRangeStrc* gpLeadByteRanges;                                                             // 0x00882B28
unsigned short* gpCharMapIndex;                                                                    // 0x00882B2C

// 0x00527660
void __cdecl operator delete[](void* pMemory)
{
    if (pMemory)
    {
        SMemFree(pMemory, "delete[]", -1, 0);
    }
}

// 0x00527680
void* __cdecl operator new[](size_t nSize)
{
    return SMemAlloc(nSize, "new[]", -1, 0);
}

// 0x005276A0
void D2LangCharRangeStrc::UNISYS_SetFromBytes(const unsigned char* pBytes)
{
    wLow = pBytes[0];
    wHigh = pBytes[2];
}

// 0x005276C0
int D2LangByteRangeStrc::UNISYS_Contains(unsigned char nValue) const
{
    if (nLow <= nValue && nValue <= nHigh)
        return 1;
    return 0;
}

// 0x005276E0
static int UNISYS_IsLeadByte(unsigned char nByte)
{
    if (nByte < 0x20)
    {
        return 0;
    }
    for (int i = 0; i < gnLeadByteRangeCount; ++i)
    {
        if (gpLeadByteRanges[i].nLow <= nByte && nByte <= gpLeadByteRanges[i].nHigh)
        {
            return 0;
        }
    }
    return 1;
}

// 0x00527720
void __cdecl UNISYS_FreeCodePageTables()
{
    if (gpLeadByteRanges)
    {
        SMemFree(gpLeadByteRanges, "delete[]", -1, 0);
        gpLeadByteRanges = 0;
    }
    if (gpCharMap)
    {
        SMemFree(gpCharMap, "delete[]", -1, 0);
        gpCharMap = 0;
    }
    if (gpCharMapIndex)
    {
        SMemFree(gpCharMapIndex, "delete[]", -1, 0);
        gpCharMapIndex = 0;
    }
}

// 0x00527790
int __fastcall UNISYS_LoadSysMap(void* hArchive, const char* szPath)
{
    char szName[0x28];
    unsigned char* pData = (unsigned char*)ARCHIVE_AllocateBufferAndReadFile(hArchive, szPath, 0, ".\\Unicode\\UNISYS.CPP", 0x61);
    if (strncmp((const char*)pData, "KAMAP\n", 5))
    {
        FOG_Free(pData, ".\\Unicode\\UNISYS.CPP", 0x65, 0);
        return 0;
    }

    unsigned char* pCursor = pData + 6;
    int nLen = 0;
    int bFound = 0;
    do
    {
        if (pCursor[nLen] != 0x1A)
        {
            ++nLen;
        }
        else
        {
            bFound = 1;
        }

        if (nLen >= 0x28)
        {
            FOG_Free(pData, ".\\Unicode\\UNISYS.CPP", 0x79, 0);
            return 0;
        }
    }
    while (!bFound);

    strncpy(szName, (const char*)pCursor, nLen + 1);
    szName[nLen + 1] = 0;
    strtok(szName, gszNewline);

    pCursor += nLen + 5;
    unsigned short* pMapCount = (unsigned short*)pCursor;
    pCursor += 2;
    unsigned char* pRangeCount = pCursor;
    pCursor += 1;

    delete[] gpLeadByteRanges;
    D2LangByteRangeStrc* pRanges = new D2LangByteRangeStrc[*pRangeCount];
    gpLeadByteRanges = pRanges;
    if (!pRanges)
    {
        FOG_Free(pData, ".\\Unicode\\UNISYS.CPP", 0x91, 0);
        return 0;
    }

    memcpy(pRanges, pCursor, *pRangeCount * sizeof(D2LangByteRangeStrc));
    pCursor += *pRangeCount * sizeof(D2LangByteRangeStrc);

    delete[] gpCharMap;
    D2LangCharMapEntryStrc* pCharMap = new D2LangCharMapEntryStrc[*pMapCount];
    gpCharMap = pCharMap;
    if (!pCharMap)
    {
        FOG_Free(pData, ".\\Unicode\\UNISYS.CPP", 0x9E, 0);
        return 0;
    }

    for (int i = 0; i < *pMapCount; ++i)
    {
        pCharMap[i].wValue = pCursor[0];
        pCharMap[i].wChar = pCursor[2];
        pCursor += 4;
    }

    delete[] gpCharMapIndex;
    unsigned short* pIndex = new unsigned short[*pMapCount];
    gpCharMapIndex = pIndex;
    if (!pIndex)
    {
        FOG_Free(pData, ".\\Unicode\\UNISYS.CPP", 0xB0, 0);
        return 0;
    }

    for (int i = 0; i < *pMapCount; ++i)
    {
        pIndex[i] = *(unsigned short*)pCursor;
        pCursor += 2;
    }

    gnCharMapCount = *pMapCount;
    gnLeadByteRangeCount = *pRangeCount;
    strcpy(gszCodePageName, szName);
    FOG_Free(pData, ".\\Unicode\\UNISYS.CPP", 0xBE, 0);
    return 1;
}

static __forceinline int UNISYS_FindCharMapIndex(const D2LangCharMapEntryStrc* pMap, unsigned short wChar)
{
    int nLow = 0;
    int nHigh = gnCharMapCount - 1;
    if (wChar < pMap[gpCharMapIndex[0]].wValue)
        return -1;
    if (wChar > pMap[gpCharMapIndex[nHigh]].wValue)
        return -1;
    if (wChar == pMap[gpCharMapIndex[nHigh]].wValue)
        return nHigh;
    int nMid = nHigh >> 1;
    do
    {
        if (wChar < pMap[gpCharMapIndex[nMid]].wValue)
            nHigh = nMid;
        else
            nLow = nMid;
        nMid = (nHigh + nLow) >> 1;
    } while (nHigh - nLow > 1);
    if (pMap[gpCharMapIndex[nMid]].wValue != wChar)
        return -1;
    return nMid;
}

// 0x00527A50
static int UNISYS_MapCodePageChar(unsigned short wChar)
{
    if (wChar < 0x20)
        return wChar;
    const int nIndex = UNISYS_FindCharMapIndex(gpCharMap, wChar);
    if (nIndex < 0)
        return -1;
    return gpCharMap[gpCharMapIndex[nIndex]].wChar;
}

// 0x00527AE0
int __cdecl UNISYS_CompareKey(const void* pLeft, const void* pRight)
{
    return ((const D2LangCharMapEntryStrc*)pLeft)->wChar - ((const D2LangCharMapEntryStrc*)pRight)->wChar;
}

// 0x00527B00
static int UNISYS_MapUnicodeChar(unsigned short wChar)
{
    if (wChar < 0x20)
    {
        return wChar;
    }
    D2LangCharMapEntryStrc tKey;
    tKey.wChar = wChar;
    const D2LangCharMapEntryStrc* pEntry = (const D2LangCharMapEntryStrc*)bsearch(&tKey, gpCharMap, gnCharMapCount, sizeof(D2LangCharMapEntryStrc), UNISYS_CompareKey);
    if (!pEntry)
    {
        return -1;
    }
    return pEntry->wValue;
}

// 0x00527B50
Unicode* __fastcall UNISYS_CodePageToUnicode(Unicode* pDest, const char* szSrc, int nCount)
{
    if (!gpCharMapIndex)
    {
        return Unicode::win2Unicode(pDest, szSrc, nCount);
    }
    int i = 0;
    for (; i < nCount; ++i)
    {
        const unsigned char nByte = *szSrc;
        if (!nByte)
        {
            goto terminate;
        }
        unsigned short wChar;
        if (UNISYS_IsLeadByte(nByte))
        {
            wChar = (unsigned short)((nByte << 8) | (unsigned char)szSrc[1]);
            szSrc += 2;
        }
        else
        {
            wChar = nByte;
            ++szSrc;
        }
        const int nUnicode = UNISYS_MapCodePageChar(wChar);
        if (nUnicode < 0)
        {
            --i;
        }
        else
        {
            pDest[i].wChar = nUnicode;
        }
    }
    if (*szSrc)
    {
        return pDest;
    }
terminate:
    if (i < nCount)
    {
        pDest[i].wChar = 0;
    }
    return pDest;
}

// 0x00527BE0
char* __fastcall UNISYS_UnicodeToCodePage(char* szDest, const Unicode* pSrc, int nCount)
{
    if (!gpCharMap)
    {
        return UNICODE_ToAscii(szDest, pSrc, nCount);
    }
    int i = 0;
    for (; i < nCount; ++pSrc)
    {
        if (!pSrc->wChar)
        {
            goto terminate;
        }
        const int nCodePage = UNISYS_MapUnicodeChar(pSrc->wChar);
        if (nCodePage < 0)
        {
            continue;
        }
        if ((nCodePage & 0xFF00) || UNISYS_IsLeadByte((unsigned char)nCodePage))
        {
            szDest[i++] = (char)((unsigned short)nCodePage >> 8);
        }
        szDest[i++] = (char)nCodePage;
    }
    if (pSrc->wChar)
    {
        return szDest;
    }
terminate:
    if (i < nCount)
    {
        szDest[i] = 0;
    }
    return szDest;
}

// 0x00527CA0
int __fastcall UNISYS_GetCodePageLength(const Unicode* pSrc, int nCount)
{
    if (!gpCharMap)
    {
        return UNICODE_StrLen(pSrc);
    }
    int nLength = 0;
    for (int i = 0; i < nCount; ++i)
    {
        if (!pSrc[i].wChar)
        {
            goto terminate;
        }
        const int nCodePage = UNISYS_MapUnicodeChar(pSrc[i].wChar);
        if (nCodePage < 0)
        {
            continue;
        }
        if ((nCodePage & 0xFF00) || UNISYS_IsLeadByte((unsigned char)nCodePage))
        {
            nLength += 2;
        }
        else
        {
            nLength += 1;
        }
    }
terminate:
    return nLength;
}

// 0x00527D50
int __fastcall UNISYS_GetCodePageCharCount(const char* szSrc, int nCount)
{
    if (!gpCharMapIndex)
    {
        return strlen(szSrc);
    }
    int nLength = 0;
    for (int i = 0; i < nCount; ++nLength)
    {
        const unsigned char nByte = szSrc[i];
        if (!nByte)
        {
            break;
        }
        if (UNISYS_IsLeadByte(nByte))
        {
            i += 2;
        }
        else
        {
            i += 1;
        }
    }
    return nLength;
}
