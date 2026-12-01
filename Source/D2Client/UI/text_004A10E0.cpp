// A piece of text.cpp, kept as its own file: joined into text.cpp, TEXT_ShowNpcMessage differs in where one add is
// placed at its start (after the load of the screen width instead of two instructions later), at every declaration
// count tried; in this file it does not depend on the count at all.
#include "D2Client.h"
#include "D2ClientFuncs.h"
#include "D2ClientTextState.h"
#include "D2Unicode.h"
#include "D2Structs.h"
#include "FogApi.h"
#include "D2LangApi.h"
#include "D2ClientTextBox.h"
#include "D2WinSplitText.h"
#include "D2GfxApi.h"


void __fastcall GAME_ResetMouseState(); // 0x0044DA40
D2SoundStrc* __fastcall SOUNDINST_FindSoundHandle(int nSound); // 0x004B9610
void __fastcall SOUNDINST_ArmHint(D2SoundStrc* pSound, int nZero, int nZero2, int nMode); // 0x004B9EF0
void __fastcall SELECT_SetSelectionRect(D2RectStrc* pRect); // 0x00467430
D2TextBoxStrc* __fastcall TEXT_CreateTextBox(const Unicode* pText, int nMode); // 0x004A05E0
extern "C" __declspec(noreturn) void __cdecl exit(int nCode); // 0x00681E09
int __fastcall SOUNDINST_PlaySound(int nSoundId, D2UnitStrc* pUnit, int nDelay, int nArg3, int nArg4); // 0x004B9A00
extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount(); // 0x006CC260
void __fastcall SCMD_RegisterMsgHandlers(void* hWnd, void* pHandlers, int nCount); // 0x00451DB0

extern const char gszTextSourceFile[]; // 0x006DA13C
extern unsigned char gaTextMsgHandlers[]; // 0x00722600
extern D2TextBoxStrc* gpTextBox; // 0x007BF0A4
extern int gnPreviousTextActive_007BF1C4; // 0x007BF1C4
static int gnHandlersSet_007BF27C; // 0x007BF27C

// 0x0049D370
static void TEXT_FreeTextLines(D2SplittedTextStrc* pLine)
{
    while (pLine)
    {
        D2SplittedTextStrc* pNext = pLine->pNextLine;
        FOG_Free(pLine->wszLine, ".\\UI\\text.cpp", 0x60F, 0);
        FOG_Free(pLine, ".\\UI\\text.cpp", 0x610, 0);
        pLine = pNext;
    }
}

// 0x0049D410
inline void __stdcall TEXT_FreeTextBox(D2TextBoxStrc* pBox)
{
    if (pBox)
    {
        TEXT_FreeTextLines(pBox->pFirst);
        FOG_Free(pBox, ".\\UI\\text.cpp", 0x68E, 0);
    }
}

// Frees a text box and clears the pointer to it. With the test and the reset here, the compiler expands
// TEXT_FreeTextBox in TEXT_ShowNpcMessage as the image has it; written out in the caller, the call sits one
// condition deeper and is not expanded.
static inline void TEXT_ReleaseTextBox(D2TextBoxStrc*& pBox)
{
    if (pBox)
    {
        TEXT_FreeTextBox(pBox);
        pBox = 0;
    }
}

// 0x004A10E0
void __fastcall TEXT_ShowNpcMessage(D2UnitStrc* pUnit, unsigned short nMessage, int nUnused)
{
    gtTextState.bTextSide = 0;
    gnTextTop = 12;
    gnTextLeft = (gnScreenWidth - 325) / 2;
    gtTextState.bTextSound = 0;
    GAME_ResetMouseState();
    if (gnHintId)
    {
        D2SoundStrc* pSound = SOUNDINST_FindSoundHandle(gnHintId);
        if (pSound)
            SOUNDINST_ArmHint(pSound, 0, 0, 4);
        gnHintId = 0;
    }
    gtTextState.hHintSound = 0;
    if (!pUnit)
    {
        if (gnPreviousTextActive_007BF1C4)
        {
            TEXT_ReleaseTextBox(gpMainTextBox);
            gnPreviousTextActive_007BF1C4 = 0;
        }
        gtTextState.bTextFromObject = 0;
        gtTextState.nTextNpcId = 0;
    }
    else
    {
        if (gtTextState.bTextFromObject)
        {
            D2UnitStrc* pPreviousNpc = CUNIT_FindClientUnit(gtTextState.nTextNpcId, 1);
            if (pPreviousNpc && pPreviousNpc != pUnit)
            {
                MSG_SendTwoDwords(0x30, 1, gtTextState.nTextNpcId);
                NPCMENU_ClearNpcInventoryAndSound(gtTextState.nTextNpcId);
            }
        }
        gtTextState.bTextFromObject = 1;
        gtTextState.nTextNpcId = pUnit->dwUnitId;
    }
    D2RectStrc tRect;
    tRect.nTop = gnTextTop;
    tRect.nBottom = (gnTextTop + 182 < gnScreenHeight - 53)
        ? gnTextTop + 182 : gnScreenHeight - 53;
    tRect.nLeft = gnTextLeft - 10;
    tRect.nRight = gnTextLeft + 335;
    SELECT_SetSelectionRect(&tRect);
    SELECT_ClearSelection();
    gtTextState.wTextStringId = nMessage;
    if (!gpTextBox)
    {
        gbTextBoxDone = 0;
        int nPreviousFont = D2Win_10127_SetFont(8);
        gpTextBox = TEXT_CreateTextBox(D2LANG_GetStringFromTblIndex(nMessage), 2);
        if (!gpTextBox)
        {
            FOG_DisplayHalt("", FOG_GetReturnAddress(), 0x1024);
            exit(-1);
        }
        D2Win_10127_SetFont(nPreviousFont);
        SOUNDINST_LockSpeechSounds();
        gtTextState.hHintSound = 0;
        int nSound = SOUNDINST_GetStringSound(nMessage);
        if (nSound)
        {
            UNITSND_ReleaseSkillSfx(pUnit);
            gtTextState.hHintSound = SOUNDINST_PlaySound(nSound, CUNIT_GetPlayerUnit(), 5, 0, 0);
            gnHintId = nSound;
        }
        gpTextBox->nState = 0;
        gnTextActive = 1;
        if (!gnHandlersSet_007BF27C)
        {
            gnHandlersSet_007BF27C = 1;
            gtTextState.nStartTick = GetTickCount();
            SCMD_RegisterMsgHandlers(WINDOW_GetWindow(), gaTextMsgHandlers, 7);
        }
    }
}
