// These two functions belong to PartyScreen.cpp (their assert strings name it) but stay in a file of
// their own. PARTYSCREEN_ToggleHostile keeps the party id in its nParam argument and passes that
// argument's address to PARTYSCREEN_PlayerLeftParty (0x005A5D20) as pFailure. In one file with that
// function's definition the compiler sees that it never reads pFailure, keeps the id in ebx and drops
// the store to the argument's slot, which the original has (3 bytes); that holds wherever in the file
// the two go, and with the unused arguments named in a statement of the callee.
#include "D2StatIds.h"
#include "D2Game.h"
#include "D2Structs.h"
#include "D2CommonApi.h"
struct D2GameStrc;
struct D2UnitStrc;


struct D2ClientStrc
{
    void PARTYSCREEN_SendEventUpdateToClient(int nUnitGUID, unsigned char nType);                           // 0x005A5690
};

typedef void(__fastcall* PARTYCALLBACK)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);

#include "D2GameFuncs.h"
#include "D2GameDecls.h"
void __fastcall PARTY_IteratePartyMembers(D2GameStrc* pGame, short nPartyId, PARTYCALLBACK pfCallback, void* pArg); // 0x00540510
extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount();                                    // 0x006CC260

// 0x005A5DC0
static void __stdcall PARTYSCREEN_OpenHostilityWithPlayerOrParty(D2GameStrc* pGame, D2UnitStrc* pPlayer1, D2UnitStrc* pPlayer2)
{
    const unsigned short nPartyId = SUNIT_GetPartyId(pPlayer2);
    if (nPartyId == 0xFFFF)
    {
        FRIENDLY_OpenHostility(pGame, pPlayer1, pPlayer2);
        FRIENDLY_OpenHostility(pGame, pPlayer2, pPlayer1);
        UnitGetClient(pPlayer2, ".\\PLAYER\\PartyScreen.cpp", 412)->PARTYSCREEN_SendEventUpdateToClient(!pPlayer1 ? -1 : pPlayer1->dwUnitId, 3);
    }
    else if (STATLIST_GetUnitBaseStat(pPlayer1, STAT_LEVEL, 0) >= 9)
    {
        PARTY_IteratePartyMembers(pGame, nPartyId, PARTYSCREEN_PartyIterate_OpenHostility, pPlayer1);
    }
}

// 0x005A5E50
void __fastcall PARTYSCREEN_ToggleHostile(D2GameStrc* pGame, D2UnitStrc* pPlayer1, D2UnitStrc* pPlayer2, int nParam, int* pFailure)
{
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pPlayer1);
    if (!pRoom || !DUNGEON_IsRoomInTown(pRoom) || STATLIST_GetUnitBaseStat(pPlayer1, STAT_LEVEL, 0) < 9 || STATLIST_GetUnitBaseStat(pPlayer2, STAT_LEVEL, 0) < 9)
    {
        *pFailure = 1;
        return;
    }

    PLAYERLIST_AllocPlayerList(pGame, pPlayer1, pPlayer2);
    PLAYERLIST_AllocPlayerList(pGame, pPlayer2, pPlayer1);

    if (PLAYERLIST_CheckFlag(pPlayer1, pPlayer2, 8) == nParam)
    {
        PLAYERLIST_BroadcastFlags(pGame, pPlayer1, pPlayer2);
        PLAYERLIST_BroadcastFlags(pGame, pPlayer2, pPlayer1);
        return;
    }

    if (!PLAYERLIST_CheckFlag(pPlayer1, pPlayer2, 8) && STATLIST_UnitGetStatValue(pPlayer2, STAT_LEVEL, 0) < 9)
    {
        return;
    }

    if (nParam)
    {
        if (PLAYERLIST_GetHostileDelay(pPlayer1, pPlayer2) > GetTickCount())
        {
            SUNIT_AttachSound(pPlayer1, 19, pPlayer1);
            PLRTRADE_SendEventPacketToPlayer(pPlayer1, 16, 0);
            PLAYERLIST_BroadcastFlags(pGame, pPlayer1, pPlayer2);
            PLAYERLIST_BroadcastFlags(pGame, pPlayer2, pPlayer1);
            return;
        }

        PLAYERLIST_SetHostileDelay(pPlayer1, pPlayer2, GetTickCount() + 60000);
        PARTYSCREEN_OpenHostilityWithPlayerOrParty(pGame, pPlayer1, pPlayer2);
        PLAYER_RemoveTownPortal(pGame, pPlayer1);

        nParam = (unsigned short)SUNIT_GetPartyId(pPlayer1);
        if ((unsigned short)nParam != 0xFFFF && (short)nParam == SUNIT_GetPartyId(pPlayer2))
        {
            PARTYSCREEN_PlayerLeftParty(pGame, pPlayer1, 0, 0, &nParam);
        }
        return;
    }

    FRIENDLY_RemoveHostility(pGame, pPlayer1, pPlayer2);
    UnitGetClient(pPlayer2, ".\\PLAYER\\PartyScreen.cpp", 534)->PARTYSCREEN_SendEventUpdateToClient(!pPlayer1 ? -1 : pPlayer1->dwUnitId, 4);
}
