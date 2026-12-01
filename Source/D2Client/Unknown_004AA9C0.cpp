#include "D2StateIds.h"
#include "D2StatIds.h"
#include "D2Client.h"
#include "D2ClientFuncs.h"
#include "D2Structs.h"
#include "D2DataTbls.h"
#include "D2Txt.h"
#include "D2CelContext.h"
#include "D2Records.h"
#include "D2Unicode.h"
#include "D2StormTypes.h"
#include "D2ClientUiRecords.h"
#include "FogApi.h"
#include "D2CommonApi.h"
#include "D2LangApi.h"
#include "StormApi.h"
#include "D2CommonApi2.h"
#include "D2GfxApi.h"
#include "D2WinApi2.h"
#include "D2ClientDecls.h"
#include "D2ClientApi.h"
struct D2SkillStrc;

#ifndef D2_SIZE_T
#define D2_SIZE_T unsigned int
#endif
extern "C" void* __cdecl memset(void* pDst, int nValue, D2_SIZE_T nSize);                              // 0x00681EF0
extern "C" __declspec(dllimport) int __cdecl wsprintfA(char* szBuffer, const char* szFormat, ...);           // 0x006CC468

extern const unsigned int gdwBitMasks[];                                                                          // 0x006CE268
extern "C" const char gszFormatD[];                                                                // 0x006D57BC
extern int gnSkillPage;                                                                               // 0x00724BEC
extern int gnTabSelection;                                                                         // 0x00724CE0
int gbSkillTabPressed; // 0x007C0C38
extern "C" { int gbSkillPointsHighlight; }                                                                            // 0x007C0C3C
int gbInSkillPanelDraw; // 0x007C0C44
int gbSkillPanelDrawn; // 0x007C0C4C
int gaSkillButtonFrame[128];                                                                             // 0x007C0838
int gaSkillButtonState[128]; // 0x007C0A38

void __fastcall TEXT_DrawCenteredText(int nLeft, int nY, int nRight, const Unicode* wszText, int nColor); // 0x004A7080
#define BITARRAY_CHECK(pBytes, nBit) ((pBytes)[(nBit) >> 3] & gdwBitMasks[(nBit) & 7])

static inline D2SkillsTxt* SKILLTREE_GetSkillsTxtRecord(int nSkillId)
{
    if (nSkillId >= 0 && nSkillId < sgptDataTables->nSkillsTxtRecordCount)
    {
        return &sgptDataTables->pSkillsTxt[nSkillId];
    }
    return 0;
}

static inline D2SkillDescTxt* SKILLTREE_GetSkillDescTxtRecord(int nSkillDesc)
{
    if (nSkillDesc >= 0 && nSkillDesc < sgptDataTables->nSkillDescTxtRecordCount)
    {
        return &sgptDataTables->pSkillDescTxt[nSkillDesc];
    }
    return 0;
}

static inline D2SkillDescTxt* SKILLTREE_GetSkillDescRec(int nSkillId)
{
    D2SkillsTxt* pSkillsTxt = SKILLTREE_GetSkillsTxtRecord(nSkillId);
    if (pSkillsTxt)
    {
        return SKILLTREE_GetSkillDescTxtRecord(pSkillsTxt->wSkillDesc);
    }
    return 0;
}

#define D2_ASSERT(expr, line) if (!(expr)) { FOG_DisplayHalt("", FOG_GetReturnAddress(), line); exit(-1); }

struct D2UiCelFileStrc;

extern "C" const char gszEmptyAssertText; // 0x006CC837



extern "C" __declspec(noreturn) void __cdecl exit(int nCode); // 0x00681E09


extern D2UiCelFileStrc gaPanelCels[7]; // 0x00724BF0




// 0x004AA900
int __cdecl SKILLTREE_IsSkillPointsHighlighted()
{
    D2UnitStrc* pPlayer = CUNIT_GetPlayerUnit();
    if (pPlayer && STATES_CheckState(pPlayer, STATE_UNINTERRUPTABLE))
    {
        return 1;
    }
    return gbSkillPointsHighlight;
}

// 0x004AA920
void __cdecl SKILLTREE_LoadPanelCel()
{
    char* szPath = gaPanelCels[gnCharClass].szPath;
    D2_ASSERT(szPath, 136);
    gaPanelCels[gnCharClass].pCelFile = GAME_LoadUiCelFile(szPath);
}

// 0x004AA980
void __cdecl SKILLTREE_FreePanelCel()
{
    if (gaPanelCels[gnCharClass].pCelFile)
    {
        ARCHIVE_FreeClientCellFile(gaPanelCels[gnCharClass].pCelFile);
        gaPanelCels[gnCharClass].pCelFile = 0;
    }
}

// 0x004AA9C0
static int SKILLTREE_GetSkillRowY(unsigned char nRow)
{
    if (nRow == 1)
        return gnScreenHeight + gnPanelOffsetY - 0x1A2;
    if (nRow == 2)
        return gnScreenHeight + gnPanelOffsetY - 0x15E;
    if (nRow == 3)
        return gnScreenHeight + gnPanelOffsetY - 0x11A;
    if (nRow == 4)
        return gnScreenHeight + gnPanelOffsetY - 0xD6;
    if (nRow == 5)
        return gnScreenHeight + gnPanelOffsetY - 0x91;
    if (nRow == 6)
        return gnScreenHeight + gnPanelOffsetY - 0x4D;
    return 0;
}

// 0x004AAA50
static inline int SKILLTREE_GetSkillColumnX(unsigned char nColumn)
{
    if (nColumn == 1)
        return gnScreenWidth - gnPanelOffsetX - 0x131;
    if (nColumn == 2)
        return gnScreenWidth - gnPanelOffsetX - 0xEC;
    if (nColumn == 3)
        return gnScreenWidth - gnPanelOffsetX - 0xA7;
    return 0;
}

// 0x004AAAE0
void __stdcall SKILLTREE_DrawPagedPanel(void* pCellFile, int nPage)
{
    D2GfxDataStrc tContext;
    memset(&tContext, 0, sizeof(tContext));
    tContext.pCelFile = pCellFile;
    tContext.nDirection = 0;
    tContext.nFrame = 0;
    TEXTURE_CelDraw(&tContext, gnScreenWidth - gnPanelOffsetX - 320, gnScreenHeight + gnPanelOffsetY - 224, -1, 5, 0);
    tContext.nFrame = 1;
    TEXTURE_CelDraw(&tContext, gnScreenWidth - gnPanelOffsetX - 64, gnScreenHeight + gnPanelOffsetY - 224, -1, 5, 0);
    tContext.nFrame = 2;
    TEXTURE_CelDraw(&tContext, gnScreenWidth - gnPanelOffsetX - 320, gnScreenHeight + gnPanelOffsetY - 48, -1, 5, 0);
    tContext.nFrame = 3;
    TEXTURE_CelDraw(&tContext, gnScreenWidth - gnPanelOffsetX - 64, gnScreenHeight + gnPanelOffsetY - 48, -1, 5, 0);
    tContext.nFrame = 4 * nPage;
    TEXTURE_CelDraw(&tContext, gnScreenWidth - gnPanelOffsetX - 320, gnScreenHeight + gnPanelOffsetY - 224, -1, 5, 0);
    tContext.nFrame = 4 * nPage + 1;
    TEXTURE_CelDraw(&tContext, gnScreenWidth - gnPanelOffsetX - 64, gnScreenHeight + gnPanelOffsetY - 224, -1, 5, 0);
    tContext.nFrame = 4 * nPage + 2;
    TEXTURE_CelDraw(&tContext, gnScreenWidth - gnPanelOffsetX - 320, gnScreenHeight + gnPanelOffsetY - 48, -1, 5, 0);
    tContext.nFrame = 4 * nPage + 3;
    TEXTURE_CelDraw(&tContext, gnScreenWidth - gnPanelOffsetX - 64, gnScreenHeight + gnPanelOffsetY - 48, -1, 5, 0);
}

#define TEXT(y, id) SKILLTREE_DrawText(D2LANG_GetStringFromTblIndex(id), y)


// 0x004AAAA0
static inline void __stdcall SKILLTREE_DrawText(const Unicode* wszText, int nY)
{
    const int nTextY = gnScreenHeight + gnPanelOffsetY + nY - 0x1E0;
    TEXT_DrawCenteredText(gnAutomapWidth - gnPanelOffsetX - 0x5A, nTextY, gnAutomapWidth - gnPanelOffsetX, wszText, 0);
}

// 0x004AACE0
void __cdecl SKILLTREE_DrawTexts()
{
    TEXT(0x19, 0x1083);
    TEXT(0x25, 0x1084);
    TEXT(0x31, 0x1085);

    if (gnCharClass == 0)
    {
        TEXT(0x96, 0x1088);
        TEXT(0xA2, 0x1089);
        TEXT(0xAE, 0x1086);
        TEXT(0x102, 0x108A);
        TEXT(0x10E, 0x108B);
        TEXT(0x11A, 0x1086);
        TEXT(0x167, 0x108C);
        TEXT(0x173, 0x108D);
        TEXT(0x17F, 0x1086);
    }
    else if (gnCharClass == 3)
    {
        TEXT(0x9C, 0x108E);
        TEXT(0xA8, 0x108F);
        TEXT(0x108, 0x1090);
        TEXT(0x114, 0x108F);
        TEXT(0x172, 0x1091);
        TEXT(0x17E, 0x1086);
    }
    else if (gnCharClass == 2)
    {
        TEXT(0x9C, 0x1092);
        TEXT(0xA8, 0x1087);
        TEXT(0x102, 0x1093);
        TEXT(0x10E, 0x1094);
        TEXT(0x11A, 0x1087);
        TEXT(0x178, 0x1095);
    }
    else if (gnCharClass == 4)
    {
        TEXT(0xA2, 0x1096);
        TEXT(0x108, 0x1097);
        TEXT(0x114, 0x1098);
        TEXT(0x172, 0x1097);
        TEXT(0x17E, 0x1086);
    }
    else if (gnCharClass == 1)
    {
        TEXT(0x9C, 0x1099);
        TEXT(0xA8, 0x1087);
        TEXT(0x108, 0x109A);
        TEXT(0x114, 0x1087);
        TEXT(0x172, 0x109B);
        TEXT(0x17E, 0x1087);
    }
    else if (gnCharClass == 6)
    {
        TEXT(0x96, 0x57F4);
        TEXT(0xA2, 0x57F5);
        TEXT(0x108, 0x57F2);
        TEXT(0x114, 0x57F3);
        TEXT(0x172, 0x57F1);
    }
    else if (gnCharClass == 5)
    {
        TEXT(0xA2, 0x57F0);
        TEXT(0x108, 0x57EE);
        TEXT(0x114, 0x57EF);
        TEXT(0x172, 0x57ED);
    }
}

unsigned char gbColor; // 0x007C0C50

// 0x004AB2F0
void __cdecl SKILLTREE_SetBlackColor()
{
    gbColor = PALETTE_FindPaletteIndex(0, 0, 0);
}

// 0x004AB310
void __stdcall SKILLTREE_DrawTabHoverText(int nMode)
{
    const int nX = sub_00468730();
    const int nY = sub_00468740();
    int bHover = 0;
    int bShow1082 = 0;
    int bShow1081 = 0;
    int bShow1080 = 0;
    int nBoxY = 0;

LOOP:
    gbColor = PALETTE_FindPaletteIndex(0, 0, 0);
    if (nX >= gnScreenWidth - gnPanelOffsetX - 0x59 && nX <= gnScreenWidth - gnPanelOffsetX + 1)
    {
        if (nMode == 1)
        {
            if (nY <= gnScreenHeight + gnPanelOffsetY - 0x9C && nY >= gnScreenHeight + gnPanelOffsetY - 0x108)
            {
                bShow1081 = 1;
                if (nMode != 1) goto LOOP;
                goto Box1081;
            }
            else if (nY <= gnScreenHeight + gnPanelOffsetY - 0x108 && nY >= gnScreenHeight + gnPanelOffsetY - 0x174)
            {
            Show1080:
                bShow1080 = 1;
                nBoxY = gnScreenHeight + gnPanelOffsetY - 0x174;
                bHover = 1;
                goto Done;
            }
            if (nMode != 1) goto LOOP;
            goto Done;
        }
        else if (nMode == 2)
        {
            if (nY <= gnScreenHeight + gnPanelOffsetY - 0x108 && nY >= gnScreenHeight + gnPanelOffsetY - 0x174)
            {
                goto Show1080;
            }
            else if (nY <= gnScreenHeight + gnPanelOffsetY - 0x30 && nY >= gnScreenHeight + gnPanelOffsetY - 0x9C)
            {
                bShow1082 = 1;
                if (nMode != 2) goto LOOP;
                goto Box1082;
            }
        }
        else if (nMode == 3)
        {
            if (nY <= gnScreenHeight + gnPanelOffsetY - 0x9C && nY >= gnScreenHeight + gnPanelOffsetY - 0x108)
            {
                bShow1081 = 1;
            Box1081:
                nBoxY = gnScreenHeight + gnPanelOffsetY - 0x108;
                bHover = 1;
                goto Done;
            }
            else if (nY <= gnScreenHeight + gnPanelOffsetY - 0x30 && nY >= gnScreenHeight + gnPanelOffsetY - 0x9C)
            {
                bShow1082 = 1;
            Box1082:
                nBoxY = gnScreenHeight + gnPanelOffsetY - 0x9C;
                bHover = 1;
                goto Done;
            }
        }
    }
Done:
    D2Win_10127_SetFont(1);
    if (!bHover)
    {
        return;
    }

    AUTOMAP_DrawFramedBox(gnScreenWidth - gnPanelOffsetX - 0x59, nBoxY + 5, 0x5A, 0x14, gbColor, 6);
    if (bShow1082)
    {
        TEXT_DrawCenteredText(gnScreenWidth - gnPanelOffsetX - 0x59, nBoxY + 0x14, 0x5A, D2LANG_GetStringFromTblIndex(0x1082), 0);
    }
    if (bShow1081)
    {
        TEXT_DrawCenteredText(gnScreenWidth - gnPanelOffsetX - 0x59, nBoxY + 0x14, 0x5A, D2LANG_GetStringFromTblIndex(0x1081), 0);
    }
    if (bShow1080)
    {
        TEXT_DrawCenteredText(gnScreenWidth - gnPanelOffsetX - 0x59, nBoxY + 0x14, 0x5A, D2LANG_GetStringFromTblIndex(0x1080), 0);
    }
}

// 0x004AB530
void __cdecl SKILLTREE_DrawTabCel()
{
    int nX = gaSkillTabX[gnCharClass][gnSkillPage];
    if (nX == -149)
    {
        gnTabSelection = 1;
    }
    else if (nX == -220)
    {
        gnTabSelection = 2;
    }
    else if (nX == -305)
    {
        gnTabSelection = 3;
    }
    nX += gnScreenWidth - gnPanelOffsetX;

    D2GfxDataStrc tContext;
    memset(&tContext, 0, sizeof(tContext));
    tContext.pCelFile = sub_00454600();
    tContext.nFrame = (gbSkillTabPressed != 0) + 10;
    tContext.nDirection = 0;
    TEXTURE_CelDraw(&tContext, nX, gnScreenHeight + gnPanelOffsetY - 63, -1, 5, 0);
}

// 0x004AB5F0
static inline int __stdcall SKILLTREE_IsMouseInRect(int nX, int nY, int nWidth, int nHeight)
{
    const int nMouseX = sub_00468730();
    const int nMouseY = sub_00468740();
    if (nMouseX >= nX && nMouseX <= nX + nWidth && nMouseY >= nY - nHeight && nMouseY <= nY)
        return 1;
    return 0;
}

// 0x004AB630
void __cdecl SKILLTREE_DrawTabHint()
{
    if (gnTabSelection == 1)
    {
        if (SKILLTREE_IsMouseInRect(gnScreenWidth - gnPanelOffsetX - 0x95, gnScreenHeight + gnPanelOffsetY - 0x3F, 0x22, 0x22))
            D2Win_10129_DrawFramedText(D2LANG_GetStringFromTblIndex(0x1030), gnScreenWidth - gnPanelOffsetX - 0x86, gnScreenHeight + gnPanelOffsetY - 0x62, 0, 1);
    }
    else if (gnTabSelection == 2)
    {
        if (SKILLTREE_IsMouseInRect(gnScreenWidth - gnPanelOffsetX - 0xDC, gnScreenHeight + gnPanelOffsetY - 0x3F, 0x22, 0x22))
            D2Win_10129_DrawFramedText(D2LANG_GetStringFromTblIndex(0x1030), gnScreenWidth - gnPanelOffsetX - 0xCD, gnScreenHeight + gnPanelOffsetY - 0x62, 0, 1);
    }
    else if (gnTabSelection == 3)
    {
        if (SKILLTREE_IsMouseInRect(gnScreenWidth - gnPanelOffsetX - 0x131, gnScreenHeight + gnPanelOffsetY - 0x3F, 0x22, 0x22))
            D2Win_10129_DrawFramedText(D2LANG_GetStringFromTblIndex(0x1030), gnScreenWidth - gnPanelOffsetX - 0x122, gnScreenHeight + gnPanelOffsetY - 0x62, 0, 1);
    }
}

extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount(); // 0x006CC260

unsigned long gdwSkillTreeClickTick; // 0x007C0C54

// 0x004AB7B0
int __cdecl SKILLTREE_CheckClickDelay()
{
    unsigned long dwTick = GetTickCount();
    if (dwTick - gdwSkillTreeClickTick > 1000)
    {
        gdwSkillTreeClickTick = dwTick;
        return 1;
    }
    return 0;
}

// 0x004AB7E0
void __stdcall SKILLTREE_OnLButtonDown(SMSGHANDLER_PARAMS* pMsg)
{
    const int nMouseX = pMsg->nXpos;
    int nMouseY = pMsg->nYpos;
    if (AUTOMAP_IsCursorOverMiniPanelButton(pMsg))
        return;

    D2UnitStrc* pPlayer = CUNIT_GetPlayerUnit();
    if (!pPlayer)
        return;

    const int nClassId = pPlayer->dwClassId;
    if (nMouseY > gnScreenHeight - 0x30)
        return;

    if (!gbSkillPanelDrawn)
    {
        GAME_ResetMouseButtons();
        pMsg->bReturn = 1;
        pMsg->lResult = 0;
        SMsgBreakHandlerChain(pMsg);
        return;
    }

    if (nMouseX > gnScreenWidth - gnPanelOffsetX - 0x140 && nMouseX < gnScreenWidth - gnPanelOffsetX - 0x58)
    {
        if (STATLIST_GetUnitBaseStat(pPlayer, STAT_SKILLPTS, 0) <= 0)
        {
            for (int i = 0; i < SKILLS_GetPlayerSkillCount(nClassId); ++i)
            {
                const int nSkillId = SKILLS_GetClassSkillId(nClassId, i);
                D2SkillsTxt* pSkillsTxt = SCMD_GetSkillsTxtRecord(nSkillId);
                if (!pSkillsTxt)
                    continue;

                D2SkillDescTxt* pDesc = TEXT_GetSkillDescTxtRecord(nSkillId);
                if (!pDesc)
                    continue;

                if (gnSkillPage == pDesc->nSkillPage)
                {
                    const int nY = SKILLTREE_GetSkillRowY(pDesc->nSkillRow);
                    if (nMouseY > nY - 0x30 && nMouseY < nY)
                    {
                        const int nX = SKILLTREE_GetSkillColumnX(pDesc->nSkillColumn);
                        if (nMouseX > nX && nMouseX < nX + 0x30 && !gaSkillButtonState[i] && !BITARRAY_CHECK(pSkillsTxt->nFlags, 4))
                        {
                            MSG_SendTwoDwords(0x3C, pSkillsTxt->nSkillId, -1);
                            UI_SetUIVar(4, 1, 0);
                            continue;
                        }
                    }
                }

                pMsg->bReturn = 1;
                pMsg->lResult = 0;
                SMsgBreakHandlerChain(pMsg);
            }

            pMsg->bReturn = 1;
            pMsg->lResult = 0;
            SMsgBreakHandlerChain(pMsg);
        }
    }

    if (nMouseX >= gnScreenWidth - gnPanelOffsetX - 0x58)
    {
        if (nMouseX <= gnScreenWidth - gnPanelOffsetX)
        {
            const int nOldPage = gnSkillPage;
            if (nMouseY > gnScreenHeight + gnPanelOffsetY - 0x174 && nMouseY < gnScreenHeight + gnPanelOffsetY - 0x109)
                gnSkillPage = 3;
            if (nMouseY > gnScreenHeight + gnPanelOffsetY - 0x108 && nMouseY < gnScreenHeight + gnPanelOffsetY - 0x9D)
                gnSkillPage = 2;
            if (nMouseY > gnScreenHeight + gnPanelOffsetY - 0x9C && nMouseY < gnScreenHeight - 0x31)
                gnSkillPage = 1;
            if (gnSkillPage != nOldPage)
                SOUNDINST_PlaySound(6, 0, 0, 0, 0);
        }

        pMsg->bReturn = 1;
        pMsg->lResult = 0;
        SMsgBreakHandlerChain(pMsg);
    }

    if (gnTabSelection == 1)
    {
        if (SKILLTREE_IsMouseInRect(gnScreenWidth - gnPanelOffsetX - 0x95, gnScreenHeight + gnPanelOffsetY - 0x3F, 0x22, 0x22))
        {
            SOUNDINST_PlaySound(4, 0, 0, 0, 0);
            gbSkillTabPressed = 1;
        }
    }
    else if (gnTabSelection == 2)
    {
        if (SKILLTREE_IsMouseInRect(gnScreenWidth - gnPanelOffsetX - 0xDC, gnScreenHeight + gnPanelOffsetY - 0x3F, 0x22, 0x22))
        {
            SOUNDINST_PlaySound(4, 0, 0, 0, 0);
            gbSkillTabPressed = 1;
        }
    }
    else if (gnTabSelection == 3)
    {
        if (SKILLTREE_IsMouseInRect(gnScreenWidth - gnPanelOffsetX - 0x131, gnScreenHeight + gnPanelOffsetY - 0x3F, 0x22, 0x22))
        {
            SOUNDINST_PlaySound(4, 0, 0, 0, 0);
            gbSkillTabPressed = 1;
        }
    }

    if (nMouseX > gnScreenWidth - gnPanelOffsetX - 0x140 && nMouseX < gnScreenWidth - gnPanelOffsetX - 0x58)
    {
        if (STATLIST_GetUnitBaseStat(pPlayer, STAT_SKILLPTS, 0) > 0)
        {
            for (int i = 0; i < SKILLS_GetPlayerSkillCount(nClassId); ++i)
            {
                const int nSkillId = SKILLS_GetClassSkillId(nClassId, i);
                if (!SCMD_GetSkillsTxtRecord(nSkillId))
                    continue;

                D2SkillDescTxt* pDesc = TEXT_GetSkillDescTxtRecord(nSkillId);
                if (!pDesc)
                    continue;

                if (gnSkillPage != pDesc->nSkillPage)
                    continue;

                const int nY = SKILLTREE_GetSkillRowY(pDesc->nSkillRow);
                if (nMouseY <= nY - 0x30 || nMouseY >= nY)
                    continue;

                const int nX = SKILLTREE_GetSkillColumnX(pDesc->nSkillColumn);
                if (nMouseX <= nX || nMouseX >= nX + 0x30 || gaSkillButtonState[i])
                    continue;

                gaSkillButtonState[i] = 1;
                gaSkillButtonFrame[i] = 3;
                CURSOR_HandleButtonDown(pMsg);
                pMsg->bReturn = 1;
                pMsg->lResult = 0;
                SOUNDINST_PlaySound(5, 0, 0, 0, 0);
                SMsgBreakHandlerChain(pMsg);
                return;
            }

            pMsg->bReturn = 1;
            pMsg->lResult = 0;
            SMsgBreakHandlerChain(pMsg);
            return;
        }

        pMsg->bReturn = 1;
        pMsg->lResult = 0;
        SMsgBreakHandlerChain(pMsg);
        return;
    }

    pMsg->bReturn = 0;
}

// 0x004ABC30
void __stdcall SKILLTREE_OnLButtonUp(SMSGHANDLER_PARAMS* pMsg)
{
    const int nMouseX = pMsg->nXpos;
    const int nMouseY = pMsg->nYpos;
    D2UnitStrc* pPlayer = CUNIT_GetPlayerUnit();
    if (!pPlayer)
        return;

    const int nClassId = pPlayer->dwClassId;
    CURSOR_HandleButtonUp(pMsg);
    if (AUTOMAP_IsCursorOverMiniPanelButton(pMsg))
        return;

    if (!gbSkillPanelDrawn)
    {
        GAME_ResetMouseButtons();
        pMsg->bReturn = 1;
        pMsg->lResult = 0;
        SMsgBreakHandlerChain(pMsg);
        return;
    }

    if (gbSkillTabPressed)
    {
        gbSkillTabPressed = 0;
        if (gnTabSelection == 1)
        {
            if (SKILLTREE_IsMouseInRect(gnScreenWidth - gnPanelOffsetX - 0x95, gnScreenHeight + gnPanelOffsetY - 0x3F, 0x22, 0x22))
                UI_SetUIVar(4, 2, 0);
        }
        else if (gnTabSelection == 2)
        {
            if (SKILLTREE_IsMouseInRect(gnScreenWidth - gnPanelOffsetX - 0xDC, gnScreenHeight + gnPanelOffsetY - 0x3F, 0x22, 0x22))
                UI_SetUIVar(4, 2, 0);
        }
        else if (gnTabSelection == 3)
        {
            if (SKILLTREE_IsMouseInRect(gnScreenWidth - gnPanelOffsetX - 0x131, gnScreenHeight + gnPanelOffsetY - 0x3F, 0x22, 0x22))
                UI_SetUIVar(4, 2, 0);
        }

        pMsg->bReturn = 1;
        pMsg->lResult = 0;
        SMsgBreakHandlerChain(pMsg);
        return;
    }

    if (nMouseX > gnScreenWidth / 2)
    {
        const int nNewSkills = STATLIST_GetUnitBaseStat(pPlayer, STAT_SKILLPTS, 0);
        if (nNewSkills > 0)
        {
            for (int i = 0; i < SKILLS_GetPlayerSkillCount(nClassId); ++i)
            {
                const int nSkillId = SKILLS_GetClassSkillId(nClassId, i);
                D2SkillsTxt* pSkillsTxt = SCMD_GetSkillsTxtRecord(nSkillId);
                if (!pSkillsTxt)
                    continue;

                D2SkillDescTxt* pDesc = TEXT_GetSkillDescTxtRecord(nSkillId);
                if (!pDesc)
                    continue;

                if (gnSkillPage == pDesc->nSkillPage)
                {
                    const int nY = SKILLTREE_GetSkillRowY(pDesc->nSkillRow);
                    if (nMouseY > nY - 0x30 && nMouseY < nY)
                    {
                        const int nX = SKILLTREE_GetSkillColumnX(pDesc->nSkillColumn);
                        if (nMouseX > nX && nMouseX < nX + 0x30 && gaSkillButtonState[i] == 1)
                        {
                            if (pSkillsTxt->dwSkPoints != -1)
                            {
                                int nLevel = 0;
                                D2SkillStrc* pSkill = SKILLS_GetSkillById(pPlayer, nSkillId, -1);
                                if (pSkill)
                                    nLevel = SKILLS_GetSkillLevel(pPlayer, pSkill, 0);

                                if (SKILLS_EvaluateSkillFormula(pPlayer, pSkillsTxt->dwSkPoints, nSkillId, nLevel) > nNewSkills)
                                    goto LDone;
                            }

                            {
                                int nLevel = 0;
                                D2SkillStrc* pSkill = SKILLS_GetSkillById(pPlayer, nSkillId, -1);
                                if (pSkill)
                                    nLevel = SKILLS_GetSkillLevel(pPlayer, pSkill, 0);

                                if (nLevel <= SPELLSEL_GetSkillMaxLevel(pSkillsTxt->nSkillId) && !SKILLTREE_IsSkillPointsHighlighted())
                                {
                                    MSG_SendWord(0x3B, nSkillId);
                                    gbSkillPointsHighlight = 0;
                                }
                            }

LDone:
                            gaSkillButtonState[i] = 0;
                            gaSkillButtonFrame[i] = 0;
                            pMsg->bReturn = 1;
                            pMsg->lResult = 0;
                            SMsgBreakHandlerChain(pMsg);
                            return;
                        }
                    }
                }

                if (gaSkillButtonState[i] != -1)
                {
                    gaSkillButtonState[i] = 0;
                    gaSkillButtonFrame[i] = 0;
                }
            }
        }

        GAME_ResetMouseButtons();
        pMsg->bReturn = 1;
        pMsg->lResult = 0;
        SMsgBreakHandlerChain(pMsg);
        return;
    }

    pMsg->bReturn = 0;
}

// 0x004ABF60
static void __stdcall SKILLTREE_DrawSkillIcon(int nSkillId, D2SkillsTxt* pSkillsTxt, int nSkillLevel, int nState, int nMode)
{
    D2SkillDescTxt* pDesc;
    int nY;
    int nFrame;
    int nX;
    int nMouseX;
    int nMouseY;
    void* pCellFile;

    pDesc = SKILLTREE_GetSkillDescRec(nSkillId);
    if (!pDesc)
        return;

    nY = SKILLTREE_GetSkillRowY(pDesc->nSkillRow);
    nX = SKILLTREE_GetSkillColumnX(pDesc->nSkillColumn);
    nMouseX = sub_00468730();
    nMouseY = sub_00468740();
    pCellFile = SPELLSEL_GetSkillIconCel(0);
    nFrame = pDesc->nIconCel;
    if (nState == 1)
        ++nFrame;

    if (nMouseX > nX && nMouseX < nX + 0x30 && nMouseY > nY - 0x30 && nMouseY < nY)
        nMode = 3;

    if (!(gdwBitMasks[10 & 7] & pSkillsTxt->nFlags[10 >> 3]))
        nMode = 1;

    D2UnitStrc* pPlayer = CUNIT_GetPlayerUnit();
    const int nBaseLevel = SKILLS_GetSkillLevel(pPlayer, SKILLS_GetSkillById(pPlayer, nSkillId, -1), 0);
    const int nBonus = SKILLS_GetBonusSkillLevelFromSkillId(pPlayer, nSkillId);
    if (!nBaseLevel && nBonus && nState != -1)
        nMode = 3;

    D2GfxDataStrc tCel;
    memset(&tCel, 0, sizeof(tCel));
    tCel.pCelFile = pCellFile;
    tCel.nDirection = 0;
    tCel.nFrame = nFrame;
    TEXTURE_CelDrawColor(&tCel, nX, nY, -1, 5, nMode);

    if (nMouseX > nX && nMouseX < nX + 0x30 && nMouseY > nY - 0x30 && nMouseY < nY)
    {
        if (nState != -1)
            SKILLDESC_ShowSkillPopup(CUNIT_GetPlayerUnit(), nSkillId, nSkillLevel, 0, nX, nY);
        else
            SKILLDESC_ShowSkillPopupB(CUNIT_GetPlayerUnit(), nSkillId, nSkillLevel, 0, nX, nY);
    }

    if (nBaseLevel || nSkillLevel)
    {
        unsigned int adwText[5];
        unsigned short* const pwText = (unsigned short*)adwText;
        pwText[0] = 0;
        pwText[1] = 0;
        pwText[2] = 0;
        pwText[3] = 0;
        pwText[4] = 0;
        pwText[5] = 0;
        pwText[6] = 0;
        pwText[7] = 0;
        pwText[8] = 0;
        pwText[9] = 0;
        unsigned int adwLevel[3];
        wsprintfA((char*)adwLevel, gszFormatD, nSkillLevel);
        UNICODE_ToUnicode((Unicode*)adwText, (const char*)adwLevel, 9);
        if (nSkillLevel > 9)
        {
            D2Win_10127_SetFont(4);
            nX -= 4;
        }
        else
        {
            D2Win_10127_SetFont(1);
        }

        int nColor = 0;
        D2UnitStrc* const pPlayerUnit = CUNIT_GetPlayerUnit();
        const int nBonusLevel = SKILLS_GetBonusSkillLevelFromSkillId(pPlayerUnit, nSkillId);
        if (nBonusLevel > 0)
            nColor = 3;
        else if (nBonusLevel < 0)
            nColor = 1;

        D2Win_10117_DrawText((const Unicode*)adwText, nX + 0x30, nY + 0xC, nColor, 0);
    }
}

// 0x004ABF10
void __cdecl SKILLTREE_ClearSkillStates()
{
    D2UnitStrc* pPlayer = CUNIT_GetPlayerUnit();
    if (pPlayer)
    {
        for (int i = 0; i < SKILLS_GetPlayerSkillCount(GAME_GetUnitClassId(pPlayer)); ++i)
        {
            if (gaSkillButtonState[i] == 1)
            {
                gaSkillButtonState[i] = 0;
            }
        }
    }
}

// 0x004AC200
void __cdecl SKILLTREE_Refresh()
{
    D2UnitStrc* pPlayer = CUNIT_GetPlayerUnit();
    if (!pPlayer)
    {
        return;
    }

    const int nClass = pPlayer->dwClassId;
    char szText[12];
    Unicode wszText[10];
    wszText[0] = 0;
    wszText[1] = 0;
    wszText[2] = 0;
    wszText[3] = 0;
    wszText[4] = 0;
    wszText[5] = 0;
    wszText[6] = 0;
    wszText[7] = 0;
    wszText[8] = 0;
    wszText[9] = 0;
    wsprintfA(szText, "%i", STATLIST_GetUnitBaseStat(pPlayer, STAT_SKILLPTS, 0));
    UNICODE_ToUnicode(wszText, szText, 9);

    D2UnitStrc* pUnit = CUNIT_GetPlayerUnit();
    if ((pUnit && STATES_CheckState(pUnit, STATE_UNINTERRUPTABLE)) || gbSkillPointsHighlight)
    {
        D2Win_10117_DrawText(wszText, gnScreenWidth - gnPanelOffsetX - 0x34, gnScreenHeight + gnPanelOffsetY - 0x190, 1, 0);
    }
    else
    {
        D2Win_10117_DrawText(wszText, gnScreenWidth - gnPanelOffsetX - 0x34, gnPanelOffsetY + gnScreenHeight - 0x190, 0, 0);
    }

    int bCanLearn;
    int nLevel;
    const int nPoints = STATLIST_GetUnitBaseStat(pPlayer, STAT_SKILLPTS, 0);
    for (int i = 0; i < SKILLS_GetPlayerSkillCount(nClass); ++i)
    {
        const int nSkillId = SKILLS_GetClassSkillId(nClass, i);
        D2SkillsTxt* pSkillsTxtRecord = SKILLTREE_GetSkillsTxtRecord(nSkillId);
        if (!pSkillsTxtRecord)
        {
            continue;
        }

        D2SkillDescTxt* pSkillDescTxtRecord = SKILLTREE_GetSkillDescRec(nSkillId);
        if (!pSkillDescTxtRecord || gnSkillPage != pSkillDescTxtRecord->nSkillPage)
        {
            continue;
        }

        if (SKILLS_CheckRequiredSkills(pPlayer, nSkillId))
        {
            bCanLearn = 1;
            nLevel = 0;
            D2SkillStrc* pSkill = SKILLS_GetSkillById(pPlayer, nSkillId, -1);
            if (pSkill)
            {
                nLevel = SKILLS_GetSkillLevel(pPlayer, pSkill, 0);
            }

            if (nLevel >= SPELLSEL_GetSkillMaxLevel(pSkillsTxtRecord->nSkillId))
            {
                bCanLearn = 0;
            }

            if (!SKILLS_CheckRequiredAttributes(pPlayer, nSkillId))
            {
                bCanLearn = 0;
            }

            int nRequired = 1;
            if (pSkillsTxtRecord->dwSkPoints != -1)
            {
                nRequired = SKILLS_EvaluateSkillFormula(pPlayer, pSkillsTxtRecord->dwSkPoints, nSkillId, nLevel);
            }

            if (nPoints >= nRequired && bCanLearn)
            {
                if (gaSkillButtonState[i] != 1)
                {
                    gaSkillButtonState[i] = 0;
                    gaSkillButtonFrame[i] = 0;
                }
            }
            else
            {
                gaSkillButtonState[i] = -1;
                gaSkillButtonFrame[i] = 5;
            }

            int nBaseLevel = 0;
            if (pSkill)
            {
                nBaseLevel = SKILLS_GetSkillLevel(pPlayer, pSkill, 1);
            }
            SKILLTREE_DrawSkillIcon(nSkillId, pSkillsTxtRecord, nBaseLevel, gaSkillButtonState[i], gaSkillButtonFrame[i]);
        }
        else
        {
            gaSkillButtonState[i] = -1;
            gaSkillButtonFrame[i] = 5;
            int nBaseLevel;
            D2SkillStrc* pSkill = SKILLS_GetSkillById(pPlayer, pSkillsTxtRecord->nSkillId, -1);
            if (pSkill && (nBaseLevel = SKILLS_GetSkillLevel(pPlayer, pSkill, 1)))
            {
                SKILLTREE_DrawSkillIcon(nSkillId, pSkillsTxtRecord, nBaseLevel, gaSkillButtonState[i], gaSkillButtonFrame[i]);
            }
            else
            {
                SKILLTREE_DrawSkillIcon(nSkillId, pSkillsTxtRecord, 0, gaSkillButtonState[i], gaSkillButtonFrame[i]);
            }
        }
    }
}

// 0x004AC4D0
void __cdecl SKILLTREE_Draw()
{
    D2UnitStrc* pPlayer = CUNIT_GetPlayerUnit();
    if (!pPlayer)
        return;

    if (!gbInSkillPanelDraw)
    {
        Unicode wszText[10];
        char szText[12];
        wsprintfA(szText, "%d", gbInSkillPanelDraw);
        UNICODE_ToUnicode(wszText, szText, 9);
        const int nX = gnScreenWidth - gnPanelOffsetX;
        TEXT_DrawCenteredText(nX - 0x41, gnScreenHeight + gnPanelOffsetY - 0x190, nX - 0x19, wszText, 0);
    }

    for (int i = 0; i < SKILLS_GetPlayerSkillCount(GAME_GetUnitClassId(pPlayer)); ++i)
    {
        const int nSkillId = SKILLS_GetClassSkillId(GAME_GetUnitClassId(pPlayer), i);
        D2SkillsTxt* pSkillsTxt = SKILLTREE_GetSkillsTxtRecord(nSkillId);
        if (!pSkillsTxt)
        {
            continue;
        }

        D2SkillDescTxt* pDesc = SKILLTREE_GetSkillDescRec(nSkillId);
        if (!pDesc || gnSkillPage != pDesc->nSkillPage)
        {
            continue;
        }

        gaSkillButtonState[i] = -1;
        gaSkillButtonFrame[i] = 5;
        int nSkillLevel = 0;
        D2SkillStrc* pSkill = SKILLS_GetSkillById(pPlayer, nSkillId, -1);
        if (pSkill)
        {
            nSkillLevel = SKILLS_GetSkillLevel(pPlayer, pSkill, 1);
            if (nSkillLevel > 0)
            {
                gaSkillButtonState[i] = 0;
                gaSkillButtonFrame[i] = 0;
            }
        }
        SKILLTREE_DrawSkillIcon(nSkillId, pSkillsTxt, nSkillLevel, gaSkillButtonState[i], gaSkillButtonFrame[i]);
    }
}

void __stdcall SKILLTREE_DrawTabHoverText(int nValue); // 0x004AB310


void __cdecl SKILLTREE_Refresh(); // 0x004AC200

int gnGlobal_007C0C40; // 0x007C0C40

// 0x004AC690
void __cdecl SKILLTREE_DrawPanel()
{
    D2UnitStrc* pPlayer = CUNIT_GetPlayerUnit();
    D2Win_10127_SetFont(1);
    gbSkillPanelDrawn = 1;
    SKILLTREE_DrawPagedPanel(gaPanelCels[gnCharClass].pCelFile, gnSkillPage);
    SKILLTREE_DrawTexts();
    if (STATLIST_GetUnitBaseStat(pPlayer, STAT_SKILLPTS, 0) > 0)
    {
        gnGlobal_007C0C40 = 1;
        gbInSkillPanelDraw = 1;
        SKILLTREE_Refresh();
    }
    else
    {
        gnGlobal_007C0C40 = 0;
        gbInSkillPanelDraw = 0;
        SKILLTREE_Draw();
    }
    SKILLTREE_DrawTabCel();
    SKILLTREE_DrawTabHint();
    SKILLTREE_DrawTabHoverText(gnSkillPage);
}

#pragma pack(push, 1)
struct d2data_00724BF0_t
{
    unsigned char b0[240];
};
#pragma pack(pop)

#pragma pack(push, 1)
struct d2data_00724BB0_t
{
    const void* p0;
    const void* p1;
    const void* p2;
    const void* p3;
    const void* p4;
    const void* p5;
    const void* p6;
    const void* p7;
    const void* p8;
    const void* p9;
    const void* p10;
    const void* p11;
    const void* p12;
    const void* p13;
    const void* p14;
};
#pragma pack(pop)

extern "C" struct d2data_00724BF0_t gData_00724BF0; // 0x00724BF0
extern "C" struct d2data_00724BB0_t gData_00724BB0; // 0x00724BB0

extern int gnTabSelection = 1; // 0x00724CE0

extern int gaSkillTabX[7][3] = {
    { 0, -149, -220 },
    { -305, -305, -305 },
    { -149, -305, -149 },
    { -305, -305, -220 },
    { -305, -149, -305 },
    { -149, -149, -149 },
    { -149, -220, -149 }
}; // 0x00724CE4

extern int gData_00724D38 = -305; // 0x00724D38

extern "C" struct d2data_00724BF0_t gData_00724BF0 = {
    {
        0x00, 0x00, 0x00, 0x00, 0x53, 0x70, 0x65, 0x6C, 0x6C, 0x73, 0x5C, 0x73, 0x6B, 0x6C, 0x74, 0x72,
        0x65, 0x65, 0x5F, 0x61, 0x5F, 0x62, 0x61, 0x63, 0x6B, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x53, 0x70, 0x65, 0x6C, 0x6C, 0x73, 0x5C, 0x73, 0x6B, 0x6C,
        0x74, 0x72, 0x65, 0x65, 0x5F, 0x73, 0x5F, 0x62, 0x61, 0x63, 0x6B, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x53, 0x70, 0x65, 0x6C, 0x6C, 0x73, 0x5C, 0x73,
        0x6B, 0x6C, 0x74, 0x72, 0x65, 0x65, 0x5F, 0x6E, 0x5F, 0x62, 0x61, 0x63, 0x6B, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x53, 0x70, 0x65, 0x6C, 0x6C, 0x73,
        0x5C, 0x73, 0x6B, 0x6C, 0x74, 0x72, 0x65, 0x65, 0x5F, 0x70, 0x5F, 0x62, 0x61, 0x63, 0x6B, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x53, 0x70, 0x65, 0x6C,
        0x6C, 0x73, 0x5C, 0x73, 0x6B, 0x6C, 0x74, 0x72, 0x65, 0x65, 0x5F, 0x62, 0x5F, 0x62, 0x61, 0x63,
        0x6B, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x53, 0x70,
        0x65, 0x6C, 0x6C, 0x73, 0x5C, 0x73, 0x6B, 0x6C, 0x74, 0x72, 0x65, 0x65, 0x5F, 0x64, 0x5F, 0x62,
        0x61, 0x63, 0x6B, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x53, 0x70, 0x65, 0x6C, 0x6C, 0x73, 0x5C, 0x73, 0x6B, 0x6C, 0x74, 0x72, 0x65, 0x65, 0x5F, 0x69,
        0x5F, 0x62, 0x61, 0x63, 0x6B
    }
}; // 0x00724BF0
#pragma comment(linker, "/alternatename:?gaPanelCels@@3PAUD2UiCelFileStrc@@A=_gData_00724BF0")

extern int gnSkillPage = 1; // 0x00724BEC

extern "C" struct d2data_00724BB0_t gData_00724BB0 = {
    (const void*)"English",
    (const void*)"Spanish",
    (const void*)"German",
    (const void*)"French",
    (const void*)"Portuguese",
    (const void*)"Italian",
    (const void*)"Japanese",
    (const void*)"Korean",
    (const void*)"Simplified Chinese",
    (const void*)"Traditional Chinese",
    (const void*)"Polish",
    (const void*)"Russian",
    (const void*)"English with Korean Chat",
    (const void*)"Unknown",
    (const void*)"14"
}; // 0x00724BB0
