#include "D2Multi.h"
#include "D2MsgRecord.h"
#include "D2ClientTypes.h"
#include "D2FogTypes.h"
#include "D2Structs.h"
#include "D2DataTbls.h"
#include "D2Drlg.h"
#include "D2LevelTxt.h"
#include "D2StormTypes.h"
#include "D2Unicode.h"
#include "D2MultiTypes.h"
#include "D2Win32Types.h"
#include "D2Win32System.h"
#include "D2MultiCharSave.h"
#include "D2SaveHeader.h"
#include "FogApi.h"
#include "StormApi.h"
#include "FogApi.h"
#include "FogApi2.h"
struct _iobuf;

typedef struct _iobuf FILE;

extern "C" const char gszEmptyAssertText_006CC837; // 0x006CC837



extern "C" __declspec(noreturn) void __cdecl exit(int nCode); // 0x00681E09


extern "C" FILE* __cdecl fopen(const char* szFileName, const char* szMode); // 0x0068239A

#ifndef D2_SIZE_T
#define D2_SIZE_T unsigned int
#endif
extern "C" D2_SIZE_T __cdecl fread(void* pBuffer, D2_SIZE_T nSize, D2_SIZE_T nCount, FILE* pFile); // 0x00684782

extern "C" int __cdecl fclose(FILE* pFile); // 0x00681FDC

extern "C" void* __cdecl memcpy(void* pDst, const void* pSrc, D2_SIZE_T nSize);



extern const char gtCharSaveId[]; // 0x0070CCC8

unsigned int __stdcall FOG_ComputeChecksum(const unsigned char* pData, unsigned int nSize); // 0x00411130
extern "C" const char gszSaveFormat_006D4230[]; // 0x006D4230
extern D2CharSaveHeaderStrc gtCharSaveHeader; // 0x0077AC10
extern unsigned int gdwHeaderHash_0077AD64; // 0x0077AD64
unsigned int gdwHeaderHash_0077AD64 = SStrHash("Header", 0, 0);
extern unsigned int gdwGameTimeHash_0077AD60; // 0x0077AD60
unsigned int gdwGameTimeHash_0077AD60 = SStrHash("Game Time", 0, 0);

// 0x0043C8A0
int __fastcall sub_0043C8A0_ReadSaveSummary(const char* szName, unsigned char* pOut)
{
    int bResult = 0;
    if (!szName[0])
    {
        FOG_DisplayHalt("", FOG_GetReturnAddress(), 0xE9);
        exit(-1);
    }

    char szSaveDir[0x400];
    FOG_GetSavePath(szSaveDir, 0x400);

    char szPath[500];
    sprintf(szPath, "%s%s.d2s", szSaveDir, szName);
    FILE* pFile = fopen(szPath, "rb");
    if (!pFile)
        return 0;

    unsigned char aBuffer[0x2000];
    unsigned int nRead = fread(aBuffer, 1, 0x2000, pFile);
    const D2SaveHeaderStrc* pHeader = (const D2SaveHeaderStrc*)aBuffer;
    if (nRead >= 8 && pHeader->dwHeaderMagic == 0xAA55AA55)
    {
        unsigned int nVersion = pHeader->dwVersion;
        const unsigned char* pComponents;
        unsigned char nLevel;
        unsigned short nFlags;
        unsigned char nClass;
        const unsigned char* pCompColors;

        if (nVersion <= 0x5B)
        {
            if (nRead < 0x82 || nVersion < 0x47)
                goto close_dialog;
            pComponents = aBuffer + 0x26;
            pCompColors = aBuffer + 0x36;
            nClass = aBuffer[0x22];
            nLevel = aBuffer[0x24];
            nFlags = *(unsigned short*)(aBuffer + 0x18);
        }
        else
        {
            if (nRead < 0x14F || nVersion > 0x60)
                goto close_dialog;
            pComponents = pHeader->nComponent;
            pCompColors = pHeader->nCompColor;
            nClass = pHeader->nClass;
            nLevel = pHeader->nLevel;
            nFlags = (unsigned short)pHeader->dwSaveFlags;
        }

        FOG_Encode14BitsToString(pOut, 0xE);
        pOut += 2;
        if (!pComponents[0])
        {
            for (int i = 0; i < 11; ++i)
                *pOut++ = gtCharSaveId[i];
        }
        else
        {
            memcpy(pOut, pComponents, 11);
            pOut += 11;
        }
        *pOut++ = nClass + 1;
        memcpy(pOut, pCompColors, 11);
        pOut += 11;
        *pOut++ = nLevel;
        FOG_Encode14BitsToString(pOut, nFlags);
        pOut += 2;
        FOG_Encode14BitsToString(pOut, 0);
        pOut += 2;
        *pOut++ = 0xFF;
        *pOut++ = 0xFF;
        *pOut = 0xFF;
        pOut[1] = 0;
        bResult = 1;
    }

close_dialog:
    fclose(pFile);
    return bResult;
}

// 0x0043CAA0
int __fastcall CHATDLG_UpdateSaveFlags(const char* szName)
{
    D2CharSaveFileStrc tSave;
    char szDir[0x400];
    char szPath[0x1F4];
    unsigned long dwFlags;
    unsigned long dwWritten;
    unsigned long dwRead;

    FOG_GetSavePath(szDir, 0x400);
    sprintf(szPath, "%s%s.d2s", szDir, szName);

    void* hFile = FOG_CreateFileA(szPath, 0xC0000000, 0, 0, 3, 0x8000000, 0);
    if (!hFile)
        return 0;

    FOG_ReadFile(hFile, &tSave, 0x2000, &dwRead, 0);
    if (dwRead < 8)
        return 0;
    if (tSave.dwMagic != 0xAA55AA55)
        return 0;

    int nResult;
    if (tSave.dwVersion <= 0x5B)
    {
        if (dwRead < 0x82)
            return 0;
        dwFlags = tSave.dwOldFlags | 0x20;
        FOG_SetFilePointer(hFile, 0x18, 0, 0);
        nResult = FOG_WriteFile(hFile, &dwFlags, 4, &dwWritten, 0);
    }
    else
    {
        if (dwRead < 0x14F)
            return 0;
        tSave.dwFlags |= 0x20;
        tSave.dwChecksum = 0;
        tSave.dwChecksum = FOG_ComputeChecksum((const unsigned char*)&tSave, dwRead);
        FOG_SetFilePointer(hFile, 0, 0, 0);
        nResult = FOG_WriteFile(hFile, &tSave, dwRead, &dwWritten, 0);
    }

    FOG_CloseFile(hFile);
    return nResult;
}
extern "C" const char* gData_0070CC8C[15] = { // 0x0070CC8C
    "English",
    "Spanish",
    "German",
    "French",
    "Portuguese",
    "Italian",
    "Japanese",
    "Korean",
    "Simplified Chinese",
    "Traditional Chinese",
    "Polish",
    "Russian",
    "English with Korean Chat",
    "Unknown",
    "14"
};
