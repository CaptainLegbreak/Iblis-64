#include "D2Client.h"
#include "D2ClientFuncs.h"
#include "D2ClientUi.h"
#include "D2ClientSound.h"
#include "D2SoundEnvironTxt.h"
#include "D2MultiTypes.h"
#include "D2SoundApi.h"

#include "D2ClientTimedHint.h"

unsigned int gdwLevelEnterTick;                                                                             // 0x007C89D0
unsigned int gdwSongStartTick;                                                                             // 0x007C89D4
int gnCurrentSongId;                                                                                      // 0x007C89D8
int gnSongLevelId;                                                                                      // 0x007C89DC
unsigned int gdwSongPositionTick;                                                                             // 0x007C89E0
D2TimedHintStrc gtTimedHint;                                                                        // 0x007C89E4
int gnSpeechLevelId;                                                                                      // 0x007C8A04

int __fastcall SOUNDINST_IsTypeOneSound(void* pEntry);                                                                  // 0x004B9590
void* __fastcall SOUNDINST_FindSoundHandle(int nId);                                                                     // 0x004B9610
int __fastcall SOUNDINST_PlaySound(int nSoundId, D2UnitStrc* pUnit, int nArg2, int nArg3, int nArg4);           // 0x004B9A00
int __fastcall SOUNDINST_GetPosition(void* pEntry);                                                      // 0x004B9D50

unsigned int __cdecl DLIGHTMAP_GetSoundTick(); // 0x00481820

extern "C" void* __cdecl sub_00481810_GetTokenData(); // 0x00481810

#ifndef D2_SIZE_T
#define D2_SIZE_T unsigned int
#endif
extern "C" void* __cdecl memset(void* pDst, int nValue, D2_SIZE_T nSize); // 0x00681EF0

extern "C" int gnGlobal_007C89E4; // 0x007C89E4

// 0x004DCAA0
void __fastcall SOUNDHDR_UpdateLevelSong(unsigned int dwTick)
{
    int nLevelId = UNITMODE_GetPlayerLevelId();
    if (!nLevelId)
    {
        return;
    }

    if (nLevelId != gnSongLevelId)
    {
        gnSongLevelId = nLevelId;
        gdwLevelEnterTick = dwTick;
    }

    int nSong = 0;
    D2SoundEnvironTxtStrc* pSoundEnvironTxtRecord = SOUNDHDR_GetSoundEnvironTxtRecord(UNITMODE_GetPlayerSoundEnviron());
    if (pSoundEnvironTxtRecord)
    {
        nSong = pSoundEnvironTxtRecord->nSong;
        if (nSong && (nSong < SOUNDHDR_GetSongMin() || nSong > SOUNDHDR_GetSongMax()))
        {
            nSong = 0;
        }
    }

    int bEnabled = D2SOUND_GetMasterVolumeOption() && D2SOUND_GetMusicVolumeOption() ? 1 : 0;
    int bChange = 0;
    if (!gnCurrentSongId)
    {
        bChange = 1;
    }

    if (!bEnabled)
    {
        bChange = 1;
    }

    if (dwTick - gdwLevelEnterTick >= 0x4B)
    {
        bChange = 1;
    }

    if (gnCurrentSongId != nSong && bChange)
    {
        gnCurrentSongId = nSong;
        gdwSongPositionTick = dwTick;
    }

    if (!bEnabled)
    {
        SOUNDINST_StopSongs();
    }

    if (!gnCurrentSongId)
    {
        SOUNDINST_StopSongs();
    }

    if (gtTimedHint.bActive)
    {
        if (gtTimedHint.bActive2 && GAME_GetTickCounter2() >= gtTimedHint.nEndTickA)
        {
            SOUNDINST_PlaySound(gtTimedHint.nSoundId, 0, 0, 0, 0);
            gtTimedHint.bActive2 = 0;
        }

        if (gtTimedHint.nArgG && GAME_GetTickCounter2() >= gtTimedHint.nEndTickF)
        {
            D2UnitStrc* pPlayer = CUNIT_GetPlayerUnit();
            if (!CUNIT_IsDeadOrDying(pPlayer))
            {
                SOUNDINST_PlaySound(gtTimedHint.nArgE, pPlayer, 0, 0, 0);
            }

            gtTimedHint.nArgG = 0;
        }

        if (GAME_GetTickCounter2() < gtTimedHint.nEndTickC)
        {
            return;
        }

        gtTimedHint.bActive = 0;
        if (bEnabled)
        {
            SOUNDINST_LockSoundsById(gtTimedHint.nSoundId);
        }
    }

    if (gnCurrentSongId && bEnabled && !SOUNDINST_FindSoundHandle(gnCurrentSongId))
    {
        const int nOffset = 4 * (gnCurrentSongId - SOUNDHDR_GetSongMin());
        int nValue = *(int*)(sub_00481810() + nOffset);
        int nMode = !SOUNDINST_IsSongPlaying() && !nValue ? 2 : 0;
        SOUNDINST_StopSongs();
        SOUNDINST_PlaySound(gnCurrentSongId, 0, 0, nMode, nValue);
        gdwSongStartTick = dwTick;
    }

    if (gnSongLevelId != gnSpeechLevelId && dwTick - gdwLevelEnterTick >= 0x3E)
    {
        UNITSND_CheckLevelSpeech();
        gnSpeechLevelId = gnSongLevelId;
    }

    if (!gnCurrentSongId || dwTick <= gdwSongPositionTick + 0x7D)
    {
        return;
    }

    D2SoundsTxt* pSoundTxt = SOUNDHDR_GetSoundRecord(gnCurrentSongId);
    void* pEntry = SOUNDINST_FindSoundHandle(gnCurrentSongId);
    if (!pEntry || !SOUNDINST_IsTypeOneSound(pEntry))
    {
        return;
    }

    int nPosition = SOUNDINST_GetPosition(pEntry);
    int nValue = 0;
    if (nPosition >= 0 && nPosition < pSoundTxt->nBlock[0])
    {
        nValue = pSoundTxt->nBlock[0];
    }

    if (nPosition >= pSoundTxt->nBlock[0] && nPosition < pSoundTxt->nBlock[1])
    {
        nValue = pSoundTxt->nBlock[1];
    }

    if (nPosition >= pSoundTxt->nBlock[1] && nPosition < pSoundTxt->nBlock[2])
    {
        nValue = pSoundTxt->nBlock[2];
    }

    const int nOffset = 4 * (gnCurrentSongId - SOUNDHDR_GetSongMin());
    *(int*)(sub_00481810() + nOffset) = nValue;
    gdwSongPositionTick = dwTick;
}

// 0x004DCD40
void __fastcall ITEM_ShowTimedHint(int nSoundId, int nDelayA, int nDelayC, unsigned int nIndex, int nArgE, int nDelayF, int nArgG)
{
    if (gnCurrentSongId)
    {
        D2SoundsTxt* pSoundTxt = SOUNDHDR_GetSoundRecord(gnCurrentSongId);
        void* pEntry = SOUNDINST_FindSoundHandle(gnCurrentSongId);
        if (pEntry && SOUNDINST_IsTypeOneSound(pEntry))
        {
            const int nValue = nIndex > 0 ? pSoundTxt->nBlock[nIndex - 1] : 0;
            const int nOffset = 4 * (gnCurrentSongId - SOUNDHDR_GetSongMin());
            *(int*)(sub_00481810() + nOffset) = nValue;
            gdwSongPositionTick = DLIGHTMAP_GetSoundTick();
        }
    }

    SOUNDINST_StopSongs();
    gtTimedHint.bActive = 1;
    gtTimedHint.nSoundId = nSoundId;
    gtTimedHint.nEndTickA = GAME_GetTickCounter2() + nDelayA;
    gtTimedHint.bActive2 = 1;
    gtTimedHint.nArgE = nArgE;
    gtTimedHint.nEndTickF = GAME_GetTickCounter2() + nDelayF;
    gtTimedHint.nArgG = nArgG;
    gtTimedHint.nEndTickC = GAME_GetTickCounter2() + nDelayC;
}

// 0x004DCE10
void __fastcall SOUNDHDR_UpdateTimedHint(int nDelay, int nArg)
{
    if (gtTimedHint.bActive)
    {
        if (nArg)
        {
            gtTimedHint.nEndTickF = GAME_GetTickCounter2() + nDelay;
        }

        gtTimedHint.nArgG = nArg;
        gtTimedHint.nEndTickC = gtTimedHint.nEndTickF + 0x32;
    }
}

// 0x004DCA30
void __cdecl sub_004DCA30_ResetTokenCache()
{
    if (gpClientConfig->bNoSound)
        return;

    gdwLevelEnterTick = 0;
    gdwSongStartTick = 0;
    gnCurrentSongId = 0;
    gnSongLevelId = 0;
    gdwSongPositionTick = 0;
    gnGlobal_007C89E4 = 0;
    gnSpeechLevelId = 0;

    void* pTokenData = sub_00481810_GetTokenData();
    if (pTokenData)
    {
        memset(pTokenData, 0, (1 - SOUNDHDR_GetSongMin() + SOUNDHDR_GetSongMax()) * 4);
    }
}



