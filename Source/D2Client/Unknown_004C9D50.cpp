#include "D2LanguageNames.h"

#include "D2MissileIds.h"
#include "D2ItemTypes.h"
#include "D2StateIds.h"
#include "D2SkillIds.h"
#include "D2StatIds.h"
#include "D2Client.h"
#include "D2ClientFuncs.h"
#include "D2Constants.h"
#include "D2Structs.h"
#include "D2Path.h"
#include "D2DataTbls.h"
#include "D2Drlg.h"
#include "D2LevelTxt.h"
#include "D2Txt.h"
#include "D2GameTypes.h"
#include "D2Records.h"
#include "D2AnimData.h"
#include "D2CommonApi.h"
#include "D2CommonApi2.h"

#define D2_ASSERT(expr, line) if (!(expr)) { FOG_DisplayHalt("", FOG_GetReturnAddress(), line); exit(-1); }

#define D2_MAX(a, b) (((a) > (b)) ? (a) : (b))

#define D2_MIN(a, b) (((a) < (b)) ? (a) : (b))

#define BITARRAY_CHECK(pBytes, nBit) ((pBytes)[(nBit) >> 3] & gdwBitMasks[(nBit) & 7])

#ifndef D2_SIZE_T
#define D2_SIZE_T unsigned int
#endif
extern "C" void* __cdecl memset(void* pDst, int nValue, D2_SIZE_T nSize); // 0x00681EF0

#pragma pack(push, 1)

#pragma pack(pop)


int __fastcall MISSILE_DoSkillWithTempTarget(void* pArg1, int nArg2, int nArg3, int nArg4, int nArg5, int nArg6, int nArg7); // 0x004CA060
















int __fastcall SOUNDINST_PlaySound(int nSoundId, D2UnitStrc* pUnit, int nDelay, int nArg3, int nArg4); // 0x004B9A00


D2UnitStrc* __fastcall SKILLS_ScanFindUnit(D2UnitStrc* pUnit, int nX, int nY, int nRange, int nArg5, int nUnitId, int nArg7); // 0x004C5EB0

#define SKILLSFLAGINDEX_LOB 1

#define SKILLSFLAGINDEX_PRGSTACK 7



unsigned int __cdecl GAME_GetTickCounter(); // 0x0044DA90





D2UnitStrc* __fastcall SKILLS_ScanFindUnit(D2UnitStrc* pUnit, int nX, int nY, int nRange, int nArg5, int nUnitId, int nArg7); // 0x004C5EB0



unsigned int gdwNextTick; // 0x007C78B0

inline D2SkillsTxt* DATATBLS_GetSkillsTxtRecordStd(int nSkillId)
{
    if (nSkillId >= 0 && nSkillId < sgptDataTables->nSkillsTxtRecordCount)
    {
        return &sgptDataTables->pSkillsTxt[nSkillId];
    }

    return 0;
}


// 0x004C9D50
static inline D2UnitStrc* SKILLS_FindDestinationById(D2UnitStrc* pUnit, int nUnitId)
{
    return SKILLS_ScanFindUnit(pUnit, 0, 0, 3, 3, nUnitId, 0);
}

// 0x004C9D70
int __fastcall SKILLS_FindEventFrame(D2UnitStrc* pUnit)
{
    D2AnimSeqTxt* pAnimSeqTxt = DATATBLS_GetMonSeqTxtRecordFromUnit(pUnit);
    if (pAnimSeqTxt)
    {
        int nFrames = DATATBLS_GetSeqFrameCount(pUnit);
        for (int i = 0; i < nFrames; i += 1)
        {
            if (!pAnimSeqTxt->nEvent)
                return i - 1;
        }
    }
    return 7;
}

static inline int sub_GetUnitTypeChecked(D2UnitStrc* pUnit)
{
    if (pUnit)
    {
        return pUnit->dwUnitType;
    }
    return 6;
}

static inline int sub_GetUnitGUIDChecked(D2UnitStrc* pUnit)
{
    if (pUnit)
    {
        return pUnit->dwUnitId;
    }
    return -1;
}

// 0x004C9DB0
int __fastcall SKILLS_CltDoCharge(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    D2SkillStrc* pSkill = UNITS_GetUsedSkill(pUnit);
    if (!pSkill)
    {
        return 0;
    }

    const int nFlags = SKILLS_GetFlags(pSkill);
    int nFrameCount = 15;
    if (DATATBLS_GetMonSeqTxtRecordFromUnit(pUnit))
    {
        nFrameCount = DATATBLS_GetSeqFrameCount(pUnit);
    }

    const int nEventFrame = SKILLS_FindEventFrame(pUnit);
    if (pUnit && (pUnit->dwUnitType == UNIT_PLAYER || pUnit->dwUnitType == UNIT_MONSTER) && pUnit->nActionFrame == 3)
    {
        UNITSND_PlayAttackSound(pUnit, pUnit->dwAnimMode, 0);
        return 0;
    }

    D2UnitStrc* pTarget = 0;
    const int nTargetType = SKILLS_GetParam1(pSkill);
    const int nTargetId = SKILLS_GetParam2(pSkill);
    if (nTargetType != 6)
    {
        pTarget = CUNIT_FindClientUnit(nTargetId, nTargetType);
    }

    if (nFlags & 1)
    {
        if (pTarget && UNITS_IsInMeleeRange(pUnit, pTarget, 0))
        {
            SKILLS_SetFlags(pSkill, 0);
            UNITS_SetAnimationFrame(pUnit, nEventFrame + 1);
            pUnit->dwFrameCountPrecise = nFrameCount << 8;
            return 1;
        }

        if (nFlags & 2)
        {
            D2UnitStrc* pFound = SKILLS_ScanFindUnit(pUnit, 0, 0, 3, 3, nTargetId, 0);
            if (pFound && UNITS_IsInMeleeRange(pUnit, pFound, 0))
            {
                SKILLS_SetFlags(pSkill, 0);
                SKILLS_SetParam1(pSkill, sub_GetUnitTypeChecked(pFound));
                SKILLS_SetParam2(pSkill, sub_GetUnitGUIDChecked(pFound));
                return 1;
            }

            SKILLS_SetFlags(pSkill, 0);
            if (pUnit && pUnit->dwUnitType == UNIT_MONSTER)
            {
                switch (CUNIT_ValidateMonsterId(CUNIT_GetMonsterBaseId(pUnit)))
                {
                case 0x1B4:
                case 0x1B9:
                    return 1;
                }
            }

            pUnit->dwFrameCountPrecise = 0x100;
            return 1;
        }

        if ((pUnit->dwSeqFrame >> 8) >= nEventFrame)
        {
            UNITS_SetAnimationFrame(pUnit, 0);
            pUnit->dwFrameCountPrecise = nFrameCount << 8;
            SKILLS_SetFlags(pSkill, 1);
        }

        pUnit->dwFlags &= ~0x40;
        int nState = SKILLS_GetParam3(pSkill);
        if (nState < 2)
        {
            ++nState;
        }
        SKILLS_SetParam3(pSkill, nState);
        return 1;
    }

    SKILLS_SetFlags(pSkill, 0);
    SKILLS_SetParam1(pSkill, 0);
    SKILLS_SetParam2(pSkill, 0);
    pUnit->dwFrameCountPrecise = (nFrameCount - (pUnit->dwSeqFrame >> 8)) << 8;
    if (!pTarget)
    {
        pTarget = SKILLS_ScanFindUnit(pUnit, 0, 0, 3, 3, -1, 0);
        if (!pTarget)
        {
            return 0;
        }
    }

    PATH_SetDirectionToPoint(pUnit->pDynamicPath, CLIENTS_GetUnitX(pTarget), CLIENTS_GetUnitY(pTarget), 0);
    return 1;
}

// 0x004CA000
void __fastcall SKILLS_EndCharge(D2UnitStrc* pUnit, int nSkillId)
{
    D2SkillStrc* pSkill = SKILLS_GetHighestLevelSkillFromUnitAndId(pUnit, nSkillId);
    int nFlags = SKILLS_GetFlags(pSkill);
    if (nFlags & 1)
        SKILLS_SetFlags(pSkill, nFlags | 2);
    STATES_ToggleState(pUnit, 0x36, 0);
}

// 0x004CA030
int __fastcall SKILLS_TickEvent(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const unsigned int nTick = GAME_GetTickCounter();
    if (nTick > gdwNextTick)
    {
        gdwNextTick = nTick + 5;
        MONSTER_SpawnBloodMissiles(pUnit, 1, 0);
    }
    return 1;
}

// 0x004CA060
int __fastcall MISSILE_DoSkillWithTempTarget(D2UnitStrc* pUnit, int nSkillId, int nArg, D2UnitStrc* pTarget, int nX, int nY, unsigned short nMode)
{
    D2SkillsTxt* pSkillsTxtRecord = DATATBLS_GetSkillsTxtRecordStd(nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    D2UnitStrc* pOldTarget = CUNIT_GetPathTargetUnit(pUnit);
    int nOldX = D2COMMON_10175_PathGetFirstPointX(pUnit->pDynamicPath);
    int nOldY = D2COMMON_10176_PathGetFirstPointY(pUnit->pDynamicPath);
    int bFlag = (pUnit->dwFlags >> 6) & 1;
    if (pTarget)
    {
        UNITS_SetTargetUnitForDynamicUnit(pUnit, pTarget);
    }
    else
    {
        PATH_SetTargetPos(pUnit->pDynamicPath, nX, nY);
    }

    int nResult = 0;
    if (pSkillsTxtRecord->nFlags[4] & gnBitMasks_006CE268[2])
    {
        int bToggled = 0;
        if (pTarget && CUNIT_IsDeadOrDying(pTarget) && STATES_CheckState(pTarget, STATE_CORPSE_NOSELECT))
        {
            bToggled = 1;
            STATES_ToggleState(pTarget, 0x76, 0);
        }

        if (!SKILLS_CallStartSkill(pUnit, nSkillId, nArg, -1))
        {
            goto restore;
        }

        if (bToggled)
        {
            STATES_ToggleState(pTarget, 0x76, 1);
        }
    }

    if (pSkillsTxtRecord->wItemStartSound >= 0)
    {
        SOUNDINST_PlaySound(pSkillsTxtRecord->wItemStartSound, pUnit, 0, 0, 0);
    }

    if (pSkillsTxtRecord->wItemCastOverlay >= 0 && pSkillsTxtRecord->wItemCastOverlay < sgptDataTables->nOverlayTxtRecordCount)
    {
        GFX_AddUnitOverlay(pUnit, pSkillsTxtRecord->wItemCastOverlay, 2, 0, 0, 0, 0, 0);
    }

    nResult = SKILLS_DoClientSkill(pUnit, nSkillId, nArg, nMode);

restore:
    if (pOldTarget)
    {
        UNITS_SetTargetUnitForDynamicUnit(pUnit, pOldTarget);
    }
    else
    {
        PATH_SetTargetPos(pUnit->pDynamicPath, nOldX, nOldY);
    }

    if (bFlag)
    {
        pUnit->dwFlags |= 0x40;
    }
    else
    {
        pUnit->dwFlags &= ~0x40;
    }

    return nResult;
}

D2UnitStrc* __fastcall sub_M109_Emit_004C9D50(D2UnitStrc* pUnit, int nUnitId)
{
    return SKILLS_FindDestinationById(pUnit, nUnitId + 1);
}

// 0x004CA200
int __fastcall SKILLS_TriggerSkillOnUnit(void* pArg1, int nArg2, int nArg3, int nArg4, int nArg5)
{
    if (pArg1 && nArg4)
    {
        return MISSILE_DoSkillWithTempTarget(pArg1, nArg2, nArg3, nArg4, 0, 0, nArg5);
    }
    return 0;
}

// 0x004CA230
int __fastcall SKILLS_DoSkillAtPosition(void* pArg1, int nArg2, int nArg3, int nArg4, int nArg5, int nArg6)
{
    if (pArg1 && nArg4 && nArg5)
    {
        return MISSILE_DoSkillWithTempTarget(pArg1, nArg2, nArg3, 0, nArg4, nArg5, nArg6);
    }
    return 0;
}

// 0x004CA270
int __cdecl SKILLS_GetLevelsTxtRecordCount()
{
    return sgptDataTables->nLevelsTxtRecordCount;
}

// 0x004CA280
void __cdecl SKILLS_ResetLevelSpeech()
{
    gnNeutralTick = 0;
    gnSfxTick = 0;
    gnNeutralDelay = 0x5A;
    gnLastRequestTick = 0;
    gnLastRequestSound = 0;
    memset(gaLevelVisited, 0, 0x1000);
}


