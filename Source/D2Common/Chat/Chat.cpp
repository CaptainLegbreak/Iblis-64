#include "D2LangApi.h"
#include "D2LanguageNames.h"

struct D2PoolSystemStrc;
struct D2HoverTextStrc;

#ifndef D2_SIZE_T
#define D2_SIZE_T unsigned int
#endif
typedef D2_SIZE_T size_t;

struct D2HoverTextStrc
{
    unsigned int dwDisplayTime;
    unsigned int dwExpireTime;
    unsigned char nLangId;
    unsigned char pad0x09[3];
    int bUsed;
    char szMsg[256];
};

void* __fastcall FOG_AllocPool(D2PoolSystemStrc* pMemPool, int nSize, const char* szFile, int nLine, int n0); // 0x0040B430
int __fastcall FOG_FreePool(D2PoolSystemStrc* pMemPool, void* pFree, const char* szFile, int nLine, int n0); // 0x0040B480
extern "C" size_t __cdecl strlen(const char* szString);
extern "C" char* __cdecl strcpy(char* szDest, const char* szSource);
extern "C" char* __cdecl strncpy(char* szDest, const char* szSource, size_t nCount); // 0x00687330

// 0x00661110
D2HoverTextStrc* __stdcall CHAT_AllocHoverMsg(D2PoolSystemStrc* pMemPool, const char* szText, int nTimeout)
{
    const int nTextLength = strlen(szText);
    if (!nTextLength)
    {
        return 0;
    }

    const int nLength = nTextLength >= 255 ? 255 - 1 : nTextLength;

    D2HoverTextStrc* pHoverMsg = (D2HoverTextStrc*)FOG_AllocPool(pMemPool, sizeof(D2HoverTextStrc), ".\\Chat\\Chat.cpp", 50, 0);
    pHoverMsg->dwDisplayTime = 8 * nLength + 125;
    pHoverMsg->dwExpireTime = pHoverMsg->dwDisplayTime + nTimeout;
    pHoverMsg->bUsed = 0;
    strncpy(pHoverMsg->szMsg, szText, nLength + 1);
    pHoverMsg->szMsg[nLength + 1] = '\0';
    pHoverMsg->nLangId = STRTABLE_GetLanguage();
    return pHoverMsg;
}

// 0x006611A0
void __stdcall CHAT_FreeHoverMsg(D2PoolSystemStrc* pMemPool, D2HoverTextStrc* pHoverMsg)
{
    if (pHoverMsg)
    {
        FOG_FreePool(pMemPool, pHoverMsg, ".\\Chat\\Chat.cpp", 68, 0);
    }
}

// 0x006611C0
unsigned int __stdcall CHAT_GetDisplayTimeFromHoverMsg(D2HoverTextStrc* pHoverMsg)
{
    return pHoverMsg->dwDisplayTime;
}

// 0x006611D0
unsigned int __stdcall CHAT_GetTimeoutFromHoverMsg(D2HoverTextStrc* pHoverMsg)
{
    return pHoverMsg->dwExpireTime;
}

// 0x006611E0
void __stdcall CHAT_CopyHoverMsgToBuffer(D2HoverTextStrc* pHoverMsg, char* szMessage)
{
    strcpy(szMessage, pHoverMsg->szMsg);
}

// 0x00661200
int __stdcall CHAT_GetUsedFromHoverMsg(D2HoverTextStrc* pHoverMsg)
{
    return pHoverMsg->bUsed;
}

// 0x00661210
void __stdcall CHAT_SetUsedInHoverMsg(D2HoverTextStrc* pHoverMsg, int bUsed)
{
    pHoverMsg->bUsed = bUsed;
}

// 0x00661220
unsigned char __stdcall CHAT_GetLangIdFromHoverMsg(D2HoverTextStrc* pHoverMsg)
{
    return pHoverMsg->nLangId;
}

// 0x00661230
void __stdcall CHAT_SetLangIdInHoverMsg(D2HoverTextStrc* pHoverMsg, unsigned char nLangId)
{
    pHoverMsg->nLangId = nLangId;
}

