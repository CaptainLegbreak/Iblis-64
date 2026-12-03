// NPCMENU_ShowMainMenu (0x4B5C60) sits in npcmenu.cpp's run but stays a piece of its own. It needs /EHsc (the
// `new ListBoxWrapper` keeps an exception state), which npcmenu.cpp builds equal with too. Joined into
// npcmenu.cpp after 0x4B5C20, at the end of the file, or with its declarations at the top, every other npcmenu.cpp
// function stays equal and this one differs only in order: the original saves esi before clearing eax for the
// wszGold zeroing (push esi; xor eax, eax at +0xCB), npcmenu.cpp's build clears eax first. The declarations it
// uses are the same in both files, so the difference comes from npcmenu.cpp's surroundings, not this code.

#include "D2StatIds.h"
#include "D2Client.h"
#include "D2ClientFuncs.h"
#include "D2Unicode.h"
#include "D2LangApi.h"
#include "D2CommonApi.h"
#include "StormApi2.h"
#include "D2CommonApi3.h"
#include "D2ClientDecls.h"


class UIWidget
{
public:
    static void* operator new(size_t nSize)
    {
        return SMemAlloc(nSize, "new", -1, 0);
    }

    virtual ~UIWidget();
    virtual void Draw() = 0;
    virtual int OnMouseWheel(SMSGHANDLER_PARAMS* pMsg) = 0;
    virtual int OnLButtonDown(SMSGHANDLER_PARAMS* pMsg) = 0;
    virtual int OnLButtonUp(SMSGHANDLER_PARAMS* pMsg) = 0;
    virtual int MsgSlot05(SMSGHANDLER_PARAMS* pMsg) = 0;
    virtual int OnKeyDown(SMSGHANDLER_PARAMS* pMsg) = 0;
    virtual int MsgSlot07(SMSGHANDLER_PARAMS* pMsg) = 0;
    virtual int MsgSlot08(SMSGHANDLER_PARAMS* pMsg) = 0;
    virtual int OnKeyRight(SMSGHANDLER_PARAMS* pMsg) = 0;
    virtual int OnKeyLeft(SMSGHANDLER_PARAMS* pMsg) = 0;
    virtual int GetValue() = 0;

    int unk0x04;
};

class ListBoxImplementation;

class ListBoxWrapper : public UIWidget
{
public:
    ListBoxWrapper(int nX, int nY, int nWidth, int nHeight, int nArg10, int nArg14, int nArg18, int nArg1C,
        int nArg20);                                                                                        // 0x004BF8F0
    virtual ~ListBoxWrapper();
    virtual void Draw();
    virtual int OnMouseWheel(SMSGHANDLER_PARAMS* pMsg);
    virtual int OnLButtonDown(SMSGHANDLER_PARAMS* pMsg);
    virtual int OnLButtonUp(SMSGHANDLER_PARAMS* pMsg);
    virtual int MsgSlot05(SMSGHANDLER_PARAMS* pMsg);
    virtual int OnKeyDown(SMSGHANDLER_PARAMS* pMsg);
    virtual int MsgSlot07(SMSGHANDLER_PARAMS* pMsg);
    virtual int MsgSlot08(SMSGHANDLER_PARAMS* pMsg);
    virtual int OnKeyRight(SMSGHANDLER_PARAMS* pMsg);
    virtual int OnKeyLeft(SMSGHANDLER_PARAMS* pMsg);
    virtual int GetValue();
    virtual void AddItem(const Unicode* wszText, const Unicode* wszHover, int nArg8, int nArgC, int nArg10,
        int nArg14, int nData, int nArg1C, int nArg20, int nArg24);
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();

    ListBoxImplementation* pImpl;
};

extern "C" __declspec(dllimport) int __cdecl wsprintfA(char* szDest, const char* szFormat, ...);          // 0x006CC468

D2UnitStrc* __fastcall sub_00463DD0();                                                             // 0x00463DD0
D2ClientDialogStrc* __fastcall DIALOG_CreateDialog(int nArg1, int nArg2, int (__cdecl* pfnDefault)(), int (__cdecl* pfnOutside)(), int nArg10, int nArg14,
    int nArg18, int nArg1C, int nArg20, int nArg24, int nArg28);                                            // 0x004B7EB0
void __fastcall DIALOG_AddTextLine(D2ClientDialogStrc* pDialog, const Unicode* wszText, int nArg8, int nArgC,
    int nArg10, int nArg14, int (__cdecl* pfnCallback)(), int nArg1C);                                      // 0x004B85F0
Unicode* __fastcall sub_005267E0(Unicode* pDst, const Unicode* pSrc);                                     // 0x005267E0
void __fastcall sub_00526F20_ToUnicode(Unicode* pDst, const char* szSrc, int nMaxLength);                   // 0x00526F20

#include "D2ClientNpcMenu.h"

// 0x004B5C60
int __cdecl NPCMENU_ShowMainMenu()
{
    if (gtNpcMenu.pMainMenuDialog)
    {
        DIALOG_DestroyDialog(gtNpcMenu.pMainMenuDialog);
        gtNpcMenu.pMainMenuDialog = 0;
    }

    if (gtNpcMenu.pHireDialog)
    {
        DIALOG_DestroyDialog(gtNpcMenu.pHireDialog);
        delete gtNpcMenu.pListBox;
        gtNpcMenu.pListBox = 0;
        gtNpcMenu.pHireDialog = 0;
        NPCMENU_BuildNpcMenu();
        return 0;
    }

    gtNpcMenu.pHireDialog = DIALOG_CreateDialog((gnScreenWidth - 0x1EA) / 2, gnAutomapHeight / 2 - 0xC3,
        NPCMENU_CloseHireDialog, 0, 0, 0, 0, 0x1EA, 0x15E, 0, 1);
    ROSTER_SetCtrlState(gtNpcMenu.pHireDialog, 1);

    Unicode wszGold[300];
    UNICODE_Sprintf(300, wszGold, D2LANG_GetStringFromTblIndex(0xD24),
        STATLIST_UnitGetStatValue(sub_00463DD0(), STAT_GOLDBANK, 0) + STATLIST_UnitGetStatValue(sub_00463DD0(), STAT_GOLD, 0));
    DIALOG_AddTextLine(gtNpcMenu.pHireDialog, wszGold, 0x15, 0, 4, 1, 0, 0);
    DIALOG_AddTextLine(gtNpcMenu.pHireDialog, D2LANG_GetStringFromTblIndex(0xD48), 0x13B, 0, 0, 1, NPCMENU_CloseHireDialog, 1);

    gtNpcMenu.pListBox = new ListBoxWrapper((gnScreenWidth - 0x1EA) / 2, gnAutomapHeight / 2 - 0xA0, 0x1EA,
        0x118, 6, 0, 1, (int)NPCMENU_HireMercHandler, 0);
    if (!gtNpcMenu.pListBox)
    {
        NPCMENU_CloseHireDialog();
        return 0;
    }

    DIALOG_AddWidget(gtNpcMenu.pHireDialog, gtNpcMenu.pListBox, 0x23, 0x1E);

    D2ClientItemSlotStrc* pSlot = gtNpcMenu.aItemSlots;
    int nCount = 0;
    int i;
    for (i = 0; i < 10; ++i)
    {
        if (pSlot->nUnitId)
        {
            D2HirelingInitStrc hirelingInit;
            const int nAct = MONSTERS_GetActFromHirelingTxt(GAME_IsExpansion(), 0, pSlot->wId);
            const int nDifficulty = GAME_GetDifficulty();
            if (!MONSTERS_HirelingInit(GAME_IsExpansion(), sub_00463DD0(), pSlot->dwSeed, nAct, nDifficulty,
                &hirelingInit))
            {
                return 0;
            }

            const int nLevel = hirelingInit.nLevel;
            const int nHitpoints = hirelingInit.nHitpoints;
            const int nDefense = hirelingInit.nDefense;
            const int nGold = hirelingInit.nGold;
            const int nHireDesc = hirelingInit.nHireDesc;

            Unicode wszText[150];
            Unicode wszHover[150];

            unsigned short wNameId = pSlot->wId;
            if (wNameId == 0x421)
            {
                wNameId = 0x2B0D;
            }
            sub_005267E0(wszText, D2LANG_GetStringFromTblIndex(wNameId));
            Unicode::strcat(wszText, D2LANG_GetStringFromTblIndex(0xF9B));
            Unicode::strcat(wszText, D2LANG_GetStringFromTblIndex(0xF9C));
            Unicode::strcat(wszText, D2LANG_GetStringFromTblIndex(0xF9B));

            Unicode wszLabel[20];
            Unicode wszNumber[10];
            char szNumber[10];

            Unicode::strncpy(wszLabel, D2LANG_GetStringFromTblIndex(0xD28), 20);
            Unicode::strcat(wszText, wszLabel);
            Unicode::strcat(wszText, D2LANG_GetStringFromTblIndex(0xF9D));
            Unicode::strcat(wszText, D2LANG_GetStringFromTblIndex(0xF9B));
            wsprintfA(szNumber, "%2u", nLevel);
            sub_00526F20_ToUnicode(wszNumber, szNumber, 9);
            Unicode::strcat(wszText, wszNumber);
            Unicode::strcat(wszText, D2LANG_GetStringFromTblIndex(0xF9B));
            Unicode::strcat(wszText, D2LANG_GetStringFromTblIndex(0xF9B));

            Unicode::strncpy(wszLabel, D2LANG_GetStringFromTblIndex(0xD26), 20);
            Unicode::strcat(wszText, wszLabel);
            Unicode::strcat(wszText, D2LANG_GetStringFromTblIndex(0xF9D));
            Unicode::strcat(wszText, D2LANG_GetStringFromTblIndex(0xF9B));
            wsprintfA(szNumber, "%2u", nHitpoints);
            sub_00526F20_ToUnicode(wszNumber, szNumber, 9);
            Unicode::strcat(wszText, wszNumber);
            Unicode::strcat(wszText, D2LANG_GetStringFromTblIndex(0xF9B));
            Unicode::strcat(wszText, D2LANG_GetStringFromTblIndex(0xF9B));

            Unicode::strncpy(wszLabel, D2LANG_GetStringFromTblIndex(0xD27), 20);
            Unicode::strcat(wszText, wszLabel);
            Unicode::strcat(wszText, D2LANG_GetStringFromTblIndex(0xF9D));
            Unicode::strcat(wszText, D2LANG_GetStringFromTblIndex(0xF9B));
            wsprintfA(szNumber, "%2u", nDefense);
            sub_00526F20_ToUnicode(wszNumber, szNumber, 9);
            Unicode::strcat(wszText, wszNumber);
            Unicode::strcat(wszText, D2LANG_GetStringFromTblIndex(0xF9B));
            Unicode::strcat(wszText, D2LANG_GetStringFromTblIndex(0xF9B));

            Unicode::strncpy(wszLabel, D2LANG_GetStringFromTblIndex(0xD29), 20);
            Unicode::strcat(wszText, wszLabel);
            Unicode::strcat(wszText, D2LANG_GetStringFromTblIndex(0xF9D));
            Unicode::strcat(wszText, D2LANG_GetStringFromTblIndex(0xF9B));
            wsprintfA(szNumber, "%2u", nGold);
            sub_00526F20_ToUnicode(wszNumber, szNumber, 9);
            Unicode::strcat(wszText, wszNumber);
            Unicode::strcat(wszHover, D2LANG_GetStringFromTblIndex(0xF9B));
            Unicode::strcat(wszHover, D2LANG_GetStringFromTblIndex(0xF9B));

            if (MONSTERS_GetHirelingDescString(nHireDesc))
            {
                Unicode wszDesc[150];
                Unicode wszFormat[6] = { 'a', '0', ':', '%', '0', 0 };
                INV_FormatArgs(wszDesc, wszFormat, MONSTERS_GetHirelingDescString(nHireDesc), 0);
                Unicode::strcat(wszHover, wszDesc);
            }

            gtNpcMenu.pListBox->AddItem(wszText, wszHover, 0, 0, 0, 0, i, 0, 1, 0xE);
            ++nCount;
        }
        ++pSlot;
    }

    if (!nCount)
    {
        gtNpcMenu.pListBox->AddItem(D2LANG_GetStringFromTblIndex(0xD25), 0, 0, 0, 0, 0, 10, 0, 1, 0xE);
    }

    DIALOG_SelectLine(gtNpcMenu.pHireDialog, -1);
    return 1;
}
