#include "D2LanguageNames.h"

#include "D2StatIds.h"
#include "D2Client.h"
#include "D2ClientFuncs.h"
#include "D2Structs.h"
#include "D2ClientGame.h"
#include "D2Unicode.h"
#include "D2ClientUi.h"
#include "D2StormTypes.h"
#include "D2ClientSound.h"
#include "FogApi.h"
#include "D2Packets.h"
#include "D2ClientDecls.h"

#ifndef D2_SIZE_T
#define D2_SIZE_T unsigned int
#endif
extern "C" void* __cdecl memcpy(void* pDst, const void* pSrc, D2_SIZE_T nSize);

#define D2_ASSERT(expr, line) if (!(expr)) { FOG_DisplayHalt("", FOG_GetReturnAddress(), line); exit(-1); }

int gbQuestIntroFlagsReady; // 0x007C0ECC

unsigned char gaQuestIntroFlags[37]; // 0x007C0EA4


extern "C" __declspec(noreturn) void __cdecl exit(int nCode); // 0x00681E09

extern "C" const char gszEmptyAssertText; // 0x006CC837


// 0x004B9200
void __cdecl QUEST_ClearIntroFlags()
{
    gbQuestIntroFlagsReady = 0;
}

// 0x004B9210
void __fastcall QUEST_HandleSpecialPacket(D2GSPacketSrv50* pPacket)
{
    switch (pPacket->nQuestId)
    {
    case 36:
        QUESTLOG_SetQuestPacketValue(pPacket->nParams[0]);
        return;

    case 2:
        NPCMENU_ReloadHirelingPopup(pPacket->nParams[0]);
        return;

    case 1:
        QUESTLOG_AcceptShortPacket(pPacket);
        return;

    case 3:
    case 6:
        NPCMENU_OnNpcPacketStoreSubId(pPacket);
        return;

    case 4:
    case 13:
        TEXT_AcceptWordPacket(pPacket);
        return;

    case 23:
        INV_SendLeaveGame();
        WINMAIN_SetExitApplication(0);
        GAME_SetCinematicExit(1);
        GAME_RequestExit();
        return;
    }
}

// 0x004B92B0
void __fastcall QUEST_StoreIntroFlags(const D2GSPacketSrv5E* pPacket)
{
    memcpy(gaQuestIntroFlags, pPacket->nQuestIntroFlags, sizeof(gaQuestIntroFlags));
    gbQuestIntroFlagsReady = 1;
}

// 0x004B92D0
int __stdcall QUEST_AreIntroFlagsReady(int nUnused)
{
    return gbQuestIntroFlagsReady;
}

// 0x004B9320
void __fastcall QUEST_PlayCinematicFromPacket(const D2GSPacketSrv61* pPacket)
{
    INV_PlayCinematic(pPacket->nCinematic);
}

// 0x004B9330
void __fastcall sub_004B9330_ForwardByte(const unsigned char* pPacket)
{
    VIEW_FireLevelEvent(pPacket[1]);
}

// 0x004B9340
inline float __fastcall sub_004B9340_MaxFloat(float fA, float fB)
{
    return fA > fB ? fA : fB;
}

// 0x004B9370
inline float __fastcall sub_004B9370_MinFloat(float fA, float fB)
{
    return fA < fB ? fA : fB;
}

// 0x004B93A0
float __fastcall sub_004B93A0_ClampFloat(float fValue, float fMin, float fMax)
{
    return sub_004B9370_MinFloat(sub_004B9340_MaxFloat(fValue, fMin), fMax);
}

// 0x004B92E0
int __stdcall INV_GetTableByte(int nUnused, int nIndex)
{
    D2_ASSERT(gbQuestIntroFlagsReady, 0x60);
    D2_ASSERT(nIndex < 0x25, 0x65);
    return gaQuestIntroFlags[nIndex];
}





