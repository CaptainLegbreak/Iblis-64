#include "D2Game.h"
#include "D2GameStrc.h"
#include "D2LanguageNames.h"
#include "FogApi.h"


struct D2Game5347F0Strc
{
    char unk0x00[0x0C];
    int nValue;
};

extern "C" const char gszEmptyAssertText;                                                                   // 0x006CC837
extern "C" __declspec(noreturn) void __cdecl exit(int nCode);                                               // 0x00681E09
#define D2_ASSERT(expr, line) if (!(expr)) { FOG_DisplayHalt("", FOG_GetReturnAddress(), line); exit(-1); }
#include "D2GameFuncs.h"
#include "D2CommonApi2.h"
#include "D2GameDecls.h"

// 0x00534650
D2UnitStrc* __stdcall DEBUG_GetUnitFromTypeAndGUID(int nUnitType, int nUnitGUID)
{
    D2GameStrc* pGame = GAME_LockDebugGame();
    if (!pGame)
    {
        return 0;
    }

    D2UnitStrc* pUnit = SUNIT_GetServerUnit(pGame, nUnitType, nUnitGUID);
    GAME_UnlockDebugGame();
    return pUnit;
}

// 0x00534680
D2DrlgActStrc* __stdcall DEBUG_GetAct(int nAct)
{
    D2GameStrc* ptGame = GAME_LockDebugGame();
    D2_ASSERT(ptGame, 105);

    D2DrlgActStrc* pAct = ptGame->pAct[nAct];
    GAME_UnlockDebugGame();
    return pAct;
}

// 0x005346C0
int __stdcall DEBUG_GetMonsterCount()
{
    D2GameStrc* ptGame = GAME_LockDebugGame();

    D2_ASSERT(ptGame, 0x7B);

    int nIndex = 0;
    for (int i = 0; i < 128; ++i)
    {
        for (D2UnitStrc* pUnit = ptGame->pUnitList[1][i]; pUnit; pUnit = SUNIT_GetNextUnitFromList(pUnit))
        {
            ++nIndex;
        }
    }

    GAME_UnlockDebugGame();
    return nIndex;
}

struct D2DrlgActStrc;

// 0x00534730
void* __stdcall DEBUG_GetRoomBySubtileCoordinates(unsigned char bAct, int nX, int nY)
{
    D2GameStrc* pGame = GAME_LockDebugGame();
    D2_ASSERT(bAct < 5, 141);

    void* pResult = DUNGEON_FindRoomBySubtileCoordinates(pGame->pAct[bAct], nX, nY);
    GAME_UnlockDebugGame();
    return pResult;
}

// 0x00534790
void __cdecl DEBUG_DisableQuestSequences()
{
    QUESTS_DisableSequences();
}

// 0x005347A0
char* __fastcall DEBUG_ClearText(int nUnused, char* szText)
{
    *szText = 0;
    return szText;
}

// 0x005347B0
void __fastcall DEBUG_ReportHitChance(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, int nChance, int nRand)
{
}

// 0x005347C0
void __fastcall DEBUG_Stub6(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, int nChance, int nRand, const char* szText)
{
}

// 0x005347D0
void __fastcall DEBUG_Stub9(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, int nDamage, int nResistance, int nReduction, int nAmount, const char* szName, unsigned char nFlags)
{
}

// 0x005347E0
void __fastcall DEBUG_ReportAbsorb(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, int nAbsorbed, const char* szName)
{
}

// 0x005347F0
void __fastcall DEBUG_SetRecordValue(D2Game5347F0Strc* pRecord, int nValue)
{
    if (pRecord)
    {
        pRecord->nValue = nValue;
    }
}

