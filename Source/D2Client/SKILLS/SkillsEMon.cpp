#include "D2SkillIds.h"
#include "D2Client.h"
#include "D2ClientFuncs.h"
#include "D2Structs.h"
#include "D2Path.h"
#include "D2Structs.h"
#include "D2DataTbls.h"
#include "D2Txt.h"
#include "D2GameTypes.h"
#include "D2Records.h"
#include "D2CommonApi.h"
#include "D2CommonApi2.h"
#include "D2CommonApi3.h"
#include "D2ClientDecls.h"
#include "D2ClientApi.h"

struct D2SkillsTxt;
struct D2SkillDescTxt;
union D2SeedStrc;
struct D2StaticPathStrc;
struct D2MissileStrc;










typedef int (__fastcall* D2UnitFindCallback)(D2UnitStrc* pUnit, void* pArg);

#ifndef D2_SIZE_T
#define D2_SIZE_T unsigned int
#endif
extern "C" void* __cdecl memset(void* pDst, int nValue, D2_SIZE_T nSize); // 0x00681EF0
D2UnitStrc* __stdcall DRLG_FindUnitAtPoint(D2ActiveRoomStrc* pRoom, int nX, int nY, D2UnitFindCallback pCallback, void* pArg, int nSize); // 0x00641CB0
extern "C" void __cdecl SKILLDESC_SkillDescAttackRatingMain(); // 0x004E9000
extern "C" void __cdecl PLRSKILLS_DescAttackRating(); // 0x004E9040
extern "C" void __cdecl SKILLDESC_DescAttackRating(); // 0x004E9510
extern "C" void __cdecl SKILLDESC_DescAttackRate(); // 0x004E9590
extern "C" void __cdecl SKILLDESC_DescAttackRatingOffhand(); // 0x004E95C0

extern const int gaFanOffsetX[8] = { 0, 0, 1, -1, 1, -1, -1, 1 }; // 0x006DBF50

extern const int gaFanOffsetY[8] = { 1, -1, 0, 0, 1, -1, 1, -1 }; // 0x006DBF70

extern "C" const char gszSkillsEMonCpp[24] = ".\\SKILLS\\SkillsEMon.cpp"; // 0x006DBF90
struct D2UnitStrc;

static inline D2SkillsTxt* SKILLS_GetSkillsTxtRecord(int nSkillId)
{
    if (nSkillId >= 0 && nSkillId < sgptDataTables->nSkillsTxtRecordCount)
    {
        return &sgptDataTables->pSkillsTxt[nSkillId];
    }

    return 0;
}

// 0x004F03C0
int __fastcall SKILLSEMON_CltMissileRequest(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    const int nMissile = pSkillsTxtRecord->wCltMissileB;
    if (nMissile < 0 || nMissile >= sgptDataTables->nMissilesTxtRecordCount)
    {
        return 1;
    }

    return MISSILE_SubmitMissileRequest(pUnit, nMissile, CLIENTS_GetUnitX(pUnit), CLIENTS_GetUnitY(pUnit), nSkillId, 1) != 0;
}

static inline D2SkillsTxt* GetSkill(int nSkill)
{
    if (nSkill < 0 || nSkill >= sgptDataTables->nSkillsTxtRecordCount)
        return 0;
    return &sgptDataTables->pSkillsTxt[nSkill];
}

// 0x004F0430
int __fastcall SKILLSEMON_CreateTargetMissile(D2UnitStrc* pUnit, int nSkill, int nUnused)
{
    D2SkillsTxt* pSkill = GetSkill(nSkill);
    if (!pSkill)
        return 0;
    int nMissile = pSkill->wCltMissileB;
    if (nMissile < 0 || nMissile >= sgptDataTables->nMissilesTxtRecordCount)
        return 1;
    {
        D2UnitStrc* pMissile = sub_004C5470_CreateMissileToTarget(pUnit, nMissile, nSkill, 1);
        if (!pMissile)
            return 0;
        D2UnitStrc* pTarget = CUNIT_GetPathTargetUnit(pUnit);
        if (pTarget)
        {
            PARTICLE_ResetGfxMotion(pMissile);
            int nX, nY;
            GFX_GetUnitCelOffsets(pTarget, 14, &nX, &nY);
            GFXUTIL_SetMotionVectorA(pMissile, nX, 0, -nY);
        }
    }
    return 1;
}

static inline D2SkillsTxt* SKILLS_GetSkillsTxtRecordInline(int nSkillId)
{
    if (nSkillId >= 0 && nSkillId < sgptDataTables->nSkillsTxtRecordCount)
    {
        return &sgptDataTables->pSkillsTxt[nSkillId];
    }
    return 0;
}

static inline int UNITS_GetXPositionInline(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType == UNIT_OBJECT || (pUnit->dwUnitType > 3 && pUnit->dwUnitType <= 5))
    {
        return pUnit->pStaticPath->nXPos;
    }
    return pUnit->pDynamicPath ? PATH_GetXPosition(pUnit->pDynamicPath) : 0;
}

static inline int UNITS_GetYPositionInline(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType == UNIT_OBJECT || (pUnit->dwUnitType > 3 && pUnit->dwUnitType <= 5))
    {
        return pUnit->pStaticPath->nYPos;
    }
    return pUnit->pDynamicPath ? PATH_GetYPosition(pUnit->pDynamicPath) : 0;
}

static inline void MISSILE_SetPathDirectionInline(D2UnitStrc* pMissile, unsigned char nDirection)
{
    D2DynamicPathStrc* pPath = pMissile->pDynamicPath;
    PATH_SetDirection(pPath, nDirection);
    D2COMMON_10203_PATH_SetRotateFlag(pPath, 0);
}

// 0x004F04F0
static int __stdcall SKILLSEMON_CreateMissileFan(D2UnitStrc* pUnit, int nMissile, int nSkillId, int nSkillLevel, int nCount)
{
    D2MissileStrc tMissileParams;
    memset(&tMissileParams, 0, sizeof(tMissileParams));
    tMissileParams.nSkill = nSkillId;
    tMissileParams.nSkillLevel = nSkillLevel;
    tMissileParams.dwFlags = 3;
    tMissileParams.pOwner = pUnit;
    tMissileParams.nMissile = nMissile;
    tMissileParams.pInitFunc = SKILLDESC_InitCappedChargedPath;
    if (!ITEM_GetTargetPosition(pUnit, &tMissileParams.nX, &tMissileParams.nY))
    {
        return 0;
    }

    for (int i = 0; i < nCount; ++i)
    {
        tMissileParams.nTargetX = gaFanOffsetX[i & 7];
        tMissileParams.nTargetY = gaFanOffsetY[i & 7];
        tMissileParams.nInitArg = i;
        MISSILE_CreateClientMissile(&tMissileParams);
    }
    return 1;
}

// 0x004F0590
static int __stdcall SKILLSEMON_CreateMissileRequest(D2UnitStrc* pUnit, int nMissile, int nSkillId, int nSkillLevel, int bNotify)
{
    D2UnitStrc* pMissile = MISSILE_SubmitMissileRequest(pUnit, nMissile, UNITS_GetXPositionInline(pUnit), UNITS_GetYPositionInline(pUnit), nSkillId, nSkillLevel);
    if (!pMissile)
    {
        return 0;
    }

    MISSILE_SetPathDirectionInline(pMissile, UNITS_GetDirection(pUnit));
    if (bNotify)
    {
        CUNIT_MarkUnitDead(pMissile);
    }
    return 1;
}

// 0x004F0650
int __fastcall SKILLSEMON_CltMissileFan(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecordInline(nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    if (pUnit)
    {
        pUnit->dwFlags |= 0x40;
    }

    const int nMissileA = pSkillsTxtRecord->wCltMissileA;
    if (nMissileA >= 0 && nMissileA < sgptDataTables->nMissilesTxtRecordCount)
    {
        SKILLSEMON_CreateMissileRequest(pUnit, nMissileA, nSkillId, nSkillLevel, 0);
    }

    const int nMissileB = pSkillsTxtRecord->wCltMissileB;
    if (nMissileB >= 0 && nMissileB < sgptDataTables->nMissilesTxtRecordCount)
    {
        const int nCount = SKILLS_EvaluateSkillFormula(pUnit, pSkillsTxtRecord->dwCltCalc[0], nSkillId, nSkillLevel);
        SKILLSEMON_CreateMissileFan(pUnit, nMissileB, nSkillId, nSkillLevel, nCount);
    }
    return 1;
}

// 0x004F0EF0
int __fastcall SKILLSEMON_UpdateRiderPath(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    D2UnitStrc* pOwner = CUNIT_GetOwnerUnit(pUnit);
    if (!pOwner)
    {
        return 0;
    }

    D2Common_10235_PATH_UpdateRiderPath(pUnit, pOwner);
    return 1;
}





// 0x004F0F30
int __fastcall SKILLSEMON_CltSkillMonMissile(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const int nType = pUnit ? pUnit->dwUnitType : UNIT_INVALID;
    if (nType != 1)
    {
        return 0;
    }

    D2SkillStrc* pSkill = SKILLS_GetHighestLevelSkillFromUnitAndId(pUnit, SKILL_VINEATTACK);
    if (!pSkill)
    {
        SKILLS_AssignSkill(pUnit, SKILL_VINEATTACK, 1, 0, gszSkillsEMonCpp, 0x35C);
        pSkill = SKILLS_GetHighestLevelSkillFromUnitAndId(pUnit, SKILL_VINEATTACK);
        if (!pSkill)
        {
            return 0;
        }
    }

    const int nSkill = SKILLS_GetSkillIdFromSkill(pSkill, gszSkillsEMonCpp, 0x364);
    nSkillLevel = SKILLS_GetSkillLevel(pUnit, pSkill, 1);
    struct { int nX; int nY; int nValue; } tLocals;
    tLocals.nValue = SKILLS_GetParam1(pSkill);
    SKILLS_SetParam1(pSkill, tLocals.nValue + 1);
    tLocals.nX = SKILLS_GetParam2(pSkill);
    tLocals.nY = SKILLS_GetParam3(pSkill);
    int bFire = 0;
    D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecordInline(nSkill);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    if (tLocals.nValue >= SKILLS_EvaluateSkillFormula(pUnit, pSkillsTxtRecord->dwCltCalc[1], nSkill, nSkillLevel))
    {
        bFire = 1;
    }

    tLocals.nValue = SKILLS_EvaluateSkillFormula(pUnit, pSkillsTxtRecord->dwCltCalc[1], nSkill, nSkillLevel);
    if (DRLG_GetDistanceToXY(pUnit, tLocals.nX, tLocals.nY) >= tLocals.nValue)
    {
        bFire = 1;
    }

    int nMissile;
    switch (pUnit->dwAnimMode)
    {
    case 1:
        if (bFire)
        {
            D2UnitStrc* pTarget = DRLG_FindUnitAtPoint(UNITS_GetRoom(pUnit), CLIENTS_GetUnitX(pUnit), CLIENTS_GetUnitY(pUnit), SKILLDESC_IsVineBeastMissile, 0, 1);
            if (pTarget)
            {
                MISSILE_CltMissileHit(pTarget, 0, 0);
            }
        }
        nMissile = pSkillsTxtRecord->wCltMissileD;
        break;

    case 2:
    {
        const int nRoll = SEED_RollLimitedRandomNumber(&pUnit->pSeed, 2);
        nMissile = pSkillsTxtRecord->wCltMissileC + nRoll;
        break;
    }

    default:
        return 1;
    }

    if (bFire && nMissile > 0)
    {
        SKILLS_SetParam1(pSkill, 0);
        SKILLS_SetParam2(pSkill, CLIENTS_GetUnitX(pUnit));
        SKILLS_SetParam3(pSkill, CLIENTS_GetUnitY(pUnit));
        SKILLSEMON_CreateMissileRequest(pUnit, nMissile, nSkill, nSkillLevel, 1);
    }
    return 1;
}

// 0x004F26D0
int __fastcall SKILLSEMON_ApplyCltCalc(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(nSkillId);
    SKILLS_ApplyClientSkillCalc(pUnit, !pSkillsTxtRecord ? 0 : pSkillsTxtRecord->dwParam[3]);
    return 1;
}


