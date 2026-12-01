#include "D2Lang.h"
#include "D2LangTypes.h"
#include "D2Unicode.h"

extern "C" const char* gData_00730A64[15] = { // 0x00730A64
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

struct UnicodeZ;
struct UnicodeChar;
struct D2LangCharSetStrc;


struct UnicodeZ
{
    unsigned short wChar;

    UnicodeZ() : wChar(0) {}
};

struct UnicodeChar
{
    unsigned short wChar;

    UnicodeChar();                                                                                          // 0x0042F530
};

extern "C" char* __cdecl strcpy(char* szDest, const char* szSource);
extern "C" unsigned int __cdecl strlen(const char* szString);
static bool UNICODE_EndsWithCharOf(const char* szChars, const Unicode* pText); // 0x005271A0

// 0x00527090
bool D2LangCharSetStrc::ContainsChar(const Unicode* pChar) const
{
    Unicode wszChars[20] = {};
    int i;
    for (i = 0; i < 20 && szChars[i] != '\0'; ++i)
    {
        wszChars[i].wChar = (unsigned char)szChars[i];
    }
    if (szChars[i] != '\0')
    {
        wszChars[i - 1].wChar = 0;
    }
    else
    {
        wszChars[i].wChar = 0;
    }
    const int nLength = UNICODE_StrLen(wszChars);
    for (int j = 0; j < nLength; ++j)
    {
        if (pChar->wChar == wszChars[j].wChar)
        {
            return true;
        }
    }
    return false;
}

// 0x005271A0
static bool UNICODE_EndsWithCharOf(const char* szChars, const Unicode* pText)
{
    Unicode wszChars[20] = {};
    int i;
    for (i = 0; i < 20 && szChars[i] != '\0'; ++i)
    {
        wszChars[i].wChar = (unsigned char)szChars[i];
    }
    if (szChars[i] != '\0')
    {
        wszChars[i - 1].wChar = 0;
    }
    else
    {
        wszChars[i].wChar = 0;
    }
    const int nLength = UNICODE_StrLen(wszChars);
    const int nTextLength = UNICODE_StrLen(pText);
    for (int j = 0; j < nLength; ++j)
    {
        if (pText[nTextLength - 1].wChar == wszChars[j].wChar)
        {
            return true;
        }
    }
    return false;
}

static inline void win2UnicodeInline(Unicode* pDst, const char* szSrc, int nMaxLength)
{
    int i;
    for (i = 0; i < nMaxLength && szSrc[i] != '\0'; ++i)
    {
        pDst[i].wChar = (unsigned char)szSrc[i];
    }
    if (szSrc[i] != '\0')
    {
        pDst[i - 1].wChar = 0;
    }
    else
    {
        pDst[i].wChar = 0;
    }
}

// 0x005272B0
void __fastcall UNICODE_FormatText(Unicode* pDst, const Unicode* pOwner, const Unicode* pItem, int nMaxLength, int nLanguage)
{
    const int nOwnerLength = UNICODE_StrLen(pOwner);
    const int nItemLength = UNICODE_StrLen(pItem);
    if (nItemLength + nOwnerLength + 5 > nMaxLength)
    {
        if (nItemLength < nMaxLength)
            Unicode::strcpy(pDst, pItem);
        return;
    }

    UnicodeZ wszSuffix[10];
    char szSuffix[10];
    switch (nLanguage)
    {
    case 0:
    case 12:
        Unicode::strcpy(pDst, pOwner);
        if (UNICODE_EndsWithCharOf("s", pOwner))
            strcpy(szSuffix, "' ");
        else
            strcpy(szSuffix, "'s ");
        Unicode::win2Unicode((Unicode*)wszSuffix, szSuffix, strlen(szSuffix));
        Unicode::strcat(pDst, (Unicode*)wszSuffix);
        Unicode::strcat(pDst, pItem);
        break;

    case 1:
        Unicode::strcpy(pDst, pItem);
        strcpy(szSuffix, " de ");
        Unicode::win2Unicode((Unicode*)wszSuffix, szSuffix, strlen(szSuffix));
        Unicode::strcat(pDst, (Unicode*)wszSuffix);
        Unicode::strcat(pDst, pOwner);
        break;

    case 2:
        Unicode::strcpy(pDst, pOwner);
        if (UNICODE_EndsWithCharOf("sz", pOwner))
            strcpy(szSuffix, "' ");
        else
            strcpy(szSuffix, "s ");
        Unicode::win2Unicode((Unicode*)wszSuffix, szSuffix, strlen(szSuffix));
        Unicode::strcat(pDst, (Unicode*)wszSuffix);
        Unicode::strcat(pDst, pItem);
        break;

    case 3:
        Unicode::strcpy(pDst, pItem);
        if (((const D2LangCharSetStrc*)"aeiou")->ContainsChar(pOwner))
            strcpy(szSuffix, " d'");
        else
            strcpy(szSuffix, " de ");
        Unicode::win2Unicode((Unicode*)wszSuffix, szSuffix, strlen(szSuffix));
        Unicode::strcat(pDst, (Unicode*)wszSuffix);
        Unicode::strcat(pDst, pOwner);
        break;

    case 5:
        Unicode::strcpy(pDst, pItem);
        strcpy(szSuffix, " di ");
        Unicode::win2Unicode((Unicode*)wszSuffix, szSuffix, strlen(szSuffix));
        Unicode::strcat(pDst, (Unicode*)wszSuffix);
        Unicode::strcat(pDst, pOwner);
        break;

    case 10:
    {
        UnicodeChar wszChar[2];
        char szChar[2];
        Unicode::strcpy(pDst, pItem);
        strcpy(szChar, "(");
        Unicode::win2Unicode((Unicode*)wszChar, szChar, 2);
        Unicode::strcat(pDst, (Unicode*)wszChar);
        Unicode::strcat(pDst, pOwner);
        strcpy(szChar, ")");
        Unicode::win2Unicode((Unicode*)wszChar, szChar, 2);
        Unicode::strcat(pDst, (Unicode*)wszChar);
        strcpy(szChar, " ");
        Unicode::win2Unicode((Unicode*)wszChar, szChar, 2);
        Unicode::strcat(pDst, (Unicode*)wszChar);
        break;
    }

    default:
    {
        UnicodeZ wszChar[2];
        char szChar[2];
        strcpy(szChar, "(");
        win2UnicodeInline((Unicode*)wszChar, szChar, 2);
        Unicode::strcpy(pDst, (Unicode*)wszChar);
        Unicode::strcat(pDst, pOwner);
        strcpy(szChar, ")");
        win2UnicodeInline((Unicode*)wszChar, szChar, 2);
        Unicode::strcat(pDst, (Unicode*)wszChar);
        strcpy(szChar, " ");
        win2UnicodeInline((Unicode*)wszChar, szChar, 2);
        Unicode::strcat(pDst, (Unicode*)wszChar);
        Unicode::strcat(pDst, pItem);
        break;
    }
    }
}
