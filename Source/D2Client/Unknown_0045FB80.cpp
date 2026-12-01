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
#include "D2CommonApi.h"
#include "D2LangApi.h"
#include "D2CommonApi2.h"
#include "D2GfxApi.h"
#include "D2WinApi2.h"
#include "D2ClientDecls.h"
#include "D2ClientApi.h"

#ifndef D2_SIZE_T
#define D2_SIZE_T unsigned int
#endif
extern "C" void* __cdecl memset(void* pDst, int nValue, D2_SIZE_T nSize);
extern "C" __declspec(dllimport) int __cdecl wsprintfA(char* szBuffer, const char* szFormat, ...);

extern D2DataTablesStrc* sgptDataTables;
extern const unsigned int gdwBitMasks[];
extern "C" const char gszFormatD[];
extern int gnSkillPage;
extern int gnTabSelection;
extern int gbSkillTabPressed;
extern "C" int gbSkillPointsHighlight;
extern int gaSkillButtonFrame[];
extern int gaSkillButtonState[];

void __stdcall SMsgBreakHandlerChain(SMSGHANDLER_PARAMS* pMsg); // 0x00420290
D2UnitStrc* __cdecl CUNIT_GetPlayerUnit();
void __fastcall TEXT_DrawCenteredText(int nLeft, int nY, int nRight, const Unicode* wszText, int nColor); // 0x004A7080
int __fastcall SOUNDINST_PlaySound(int nSoundId, int nArg1, int nArg2, int nArg3, int nArg4);
void __fastcall sub_00502280_SetPopUpText(const Unicode* wszText, int nX, int nY, int nArg4, int nArg5); // 0x00502280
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

int SKILLTREE_GetSkillColumnX(unsigned char nColumn); // 0x004AAA50

// 0x0045FB80
static int __stdcall SKILLTREE_IsMouseInRect(int nX, int nY, int nWidth, int nHeight)
{
    const int nMouseX = sub_00468730();
    const int nMouseY = sub_00468740();
    if (nMouseX >= nX && nMouseX <= nX + nWidth && nMouseY >= nY - nHeight && nMouseY <= nY)
        return 1;
    return 0;
}

void __cdecl SKILLTREE_DrawTabHint()
{
    if (gnTabSelection == 1)
    {
        if (SKILLTREE_IsMouseInRect(gnScreenWidth - gnPanelOffsetX - 0x95, gnScreenHeight + gnPanelOffsetY - 0x3F, 0x22, 0x22))
            sub_00502280_SetPopUpText(D2LANG_GetStringFromTblIndex(0x1030), gnScreenWidth - gnPanelOffsetX - 0x86, gnScreenHeight + gnPanelOffsetY - 0x62, 0, 1);
    }
    else if (gnTabSelection == 2)
    {
        if (SKILLTREE_IsMouseInRect(gnScreenWidth - gnPanelOffsetX - 0xDC, gnScreenHeight + gnPanelOffsetY - 0x3F, 0x22, 0x22))
            sub_00502280_SetPopUpText(D2LANG_GetStringFromTblIndex(0x1030), gnScreenWidth - gnPanelOffsetX - 0xCD, gnScreenHeight + gnPanelOffsetY - 0x62, 0, 1);
    }
    else if (gnTabSelection == 3)
    {
        if (SKILLTREE_IsMouseInRect(gnScreenWidth - gnPanelOffsetX - 0x131, gnScreenHeight + gnPanelOffsetY - 0x3F, 0x22, 0x22))
            sub_00502280_SetPopUpText(D2LANG_GetStringFromTblIndex(0x1030), gnScreenWidth - gnPanelOffsetX - 0x122, gnScreenHeight + gnPanelOffsetY - 0x62, 0, 1);
    }
}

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
LNotHandled:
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

        goto LNotHandled;
    }

    pMsg->bReturn = 0;
}

void __stdcall SKILLTREE_DrawSkillIcon(int nSkillId, D2SkillsTxt* pSkillsTxt, int nSkillLevel, int nState, int nMode)
{
    D2SkillDescTxt* pDesc;
    int nFrame;
    int nY;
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

    if (!BITARRAY_CHECK(pSkillsTxt->nFlags, 10))
        nMode = 1;

    D2UnitStrc* pPlayer = CUNIT_GetPlayerUnit();
    const int nBaseLevel = SKILLS_GetSkillLevel(pPlayer, SKILLS_GetSkillById(pPlayer, nSkillId, -1), 0);
    if (!nBaseLevel && SKILLS_GetBonusSkillLevelFromSkillId(pPlayer, nSkillId) && nState != -1)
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
        Unicode wszLevel[10];
        char szLevel[12];
        wsprintfA(szLevel, gszFormatD, nSkillLevel);
        UNICODE_ToUnicode(wszLevel, szLevel, 9);
        if (nSkillLevel > 9)
        {
            D2Win_10127_SetFont(4);
            nX -= 4;
        }
        else
        {
            D2Win_10127_SetFont(1);
        }

        const int nBonusLevel = SKILLS_GetBonusSkillLevelFromSkillId(CUNIT_GetPlayerUnit(), nSkillId);
        int nColor = 0;
        if (nBonusLevel > 0)
            nColor = 3;
        else if (nBonusLevel < 0)
            nColor = 1;

        D2Win_10117_DrawText(wszLevel, nX + 0x30, nY + 0xC, nColor, 0);
    }
}
