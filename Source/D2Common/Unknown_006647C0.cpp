#include "D2MonsterIds.h"
#include "D2Common.h"
#include "D2Structs.h"
#include "D2DataTbls.h"
#include "D2Txt.h"
#include "D2CommonApi.h"
#include "D2ClientApi.h"
#include "D2LanguageNames.h"


enum
{
    ANIMSEQ_EVENT_MELEE_ATTACK = 1,
    ANIMSEQ_EVENT_MISSILE_ATTACK = 2,
};

enum
{
    ACT_II = 1,
};


extern const int gnMonStatsMissileOffsets[];                                                             // 0x006EA938
extern const unsigned int* gpSkeletonComponentCodes[16];                                           // 0x007489A8
extern const unsigned int* gpArcherComponentCodes[16];                                             // 0x00748A18

static inline D2MonStats2Txt* MONSTERS_GetMonStats2TxtRecordInline(int nMonsterId)
{
    if (nMonsterId >= 0 && nMonsterId < sgptDataTables->nMonStatsTxtRecordCount)
    {
        int nMonStatsEx = sgptDataTables->pMonStatsTxt[nMonsterId].wMonStatsEx;
        if (nMonStatsEx >= 0 && nMonStatsEx < sgptDataTables->nMonStats2TxtRecordCount)
        {
            return &sgptDataTables->pMonStats2Txt[nMonStatsEx];
        }
    }

    return 0;
}

// 0x006647C0
int __stdcall D2COMMON_11068_GetCompInfo(D2UnitStrc* pMonster, int nComponent)
{
    if (!pMonster || pMonster->dwUnitType != UNIT_MONSTER)
    {
        return 0;
    }

    if (nComponent >= sizeof(((D2MonStats2Txt*)0)->nComponentChoiceCounts))
    {
        return 0;
    }

    D2MonStats2Txt* pMonStats2TxtRecord = UNITS_GetMonStats2TxtRecordFromMonsterId(pMonster->dwClassId);
    if (!pMonStats2TxtRecord)
    {
        return 0;
    }

    return pMonStats2TxtRecord->nComponentChoiceCounts[nComponent];
}

// 0x00664800
int __fastcall MONSTERS_GetComponentChoiceCount(int nMonsterId, unsigned int nComponent)
{
    if (nComponent >= sizeof(((D2MonStats2Txt*)0)->nComponentChoiceCounts))
    {
        return 0;
    }

    D2MonStats2Txt* pMonStats2TxtRecord = MONSTERS_GetMonStats2TxtRecordInline(nMonsterId);
    if (!pMonStats2TxtRecord)
    {
        return 0;
    }

    return pMonStats2TxtRecord->nComponentChoiceCounts[nComponent];
}

// 0x00664860
unsigned int __stdcall MONSTERS_GetComponentCode(D2UnitStrc* pMonster, unsigned int nIndex, unsigned int nComponent)
{
    const int nType = pMonster ? pMonster->dwUnitType : UNIT_INVALID;
    if (nType == UNIT_MONSTER)
    {
        if (nIndex >= 16)
        {
            return 0;
        }

        D2MonStats2Txt* pMonStats2TxtRecord = UNITS_GetMonStats2TxtRecordFromMonsterId(pMonster->dwClassId);
        if (!pMonStats2TxtRecord)
        {
            return 0;
        }

        if (pMonStats2TxtRecord->nComponentChoiceCounts[nIndex] <= nComponent)
        {
            return 0;
        }

        unsigned int dwCode = DATATBLS_GetCodeFromCompCodeTxt(pMonStats2TxtRecord->pComponents[nIndex].nComposit[nComponent]);

        D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pMonster);
        if (pRoom && DRLG_GetActNoFromLevelId(DUNGEON_GetLevelIdFromRoom(pRoom)) == ACT_II)
        {
            switch (CUNIT_ValidateMonsterId(CUNIT_GetMonsterBaseId(pMonster)))
            {
            case MONSTER_SK_ARCHER1:
            {
                const unsigned int* pCode = gpArcherComponentCodes[nIndex];
                if (pCode)
                {
                    dwCode = pCode[nComponent];
                }
                break;
            }

            case MONSTER_SKELETON1:
            {
                const unsigned int* pCode = gpSkeletonComponentCodes[nIndex];
                if (pCode)
                {
                    dwCode = pCode[nComponent];
                }
                break;
            }
            }
        }

        return dwCode;
    }

    return 0;
}

// 0x00664930
int __stdcall MONSTERS_GetComponentChoiceCode(int nMonsterId, unsigned int nComponent, unsigned int nIndex)
{
    if (nComponent >= sizeof(((D2MonStats2Txt*)0)->nComponentChoiceCounts))
    {
        return 0;
    }

    D2MonStats2Txt* pMonStats2TxtRecord = MONSTERS_GetMonStats2TxtRecordInline(nMonsterId);
    if (!pMonStats2TxtRecord)
    {
        return 0;
    }

    if (pMonStats2TxtRecord->nComponentChoiceCounts[nComponent] <= nIndex)
    {
        return 0;
    }

    return DATATBLS_GetCodeFromCompCodeTxt(pMonStats2TxtRecord->pComponents[nComponent].nComposit[nIndex]);
}

extern const int gnMonStatsMissileOffsets[16] = { 0, 0, 0, 0, 58, 60, 0, 70, 62, 64, 66, 68, 0, 0, 72, 0 }; // 0x006EA938

unsigned int gdwSkeletonHeadCodes[7] = { // 0x007488FC
    ' til', ' til', ' sed', ' sed', ' yvh', ' yvh', ' yvh'
};

unsigned int gdwSkeletonLimbCodes[3] = { ' til', ' sed', ' yvh' }; // 0x00748918

unsigned int gdwSkeletonWeaponCodes[10] = { // 0x00748924
    ' exa', ' exa', ' alf', ' alf', ' xah', ' xah', ' cam', ' cam',
    ' mcs', ' mcs'
};

unsigned int gdwSkeletonShieldCodes[5] = { 0, ' cub', ' grl', ' tik', ' lms' }; // 0x0074894C

unsigned int gdwSkeletonSpecialCodes[12] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, ' til', ' sed', ' yvh' }; // 0x00748960

unsigned int gdwSkeletonTorsoCodes[3] = { ' til', ' dem', ' yvh' }; // 0x00748990

unsigned int gdwArcherArmorCodes[3] = { ' til', ' sed', ' yvh' }; // 0x0074899C

extern const unsigned int* gpSkeletonComponentCodes[16] = { // 0x007489A8
    gdwSkeletonHeadCodes, gdwSkeletonTorsoCodes, gdwSkeletonLimbCodes, gdwSkeletonLimbCodes,
    gdwSkeletonLimbCodes, gdwSkeletonWeaponCodes, 0, gdwSkeletonShieldCodes,
    gdwSkeletonSpecialCodes, gdwSkeletonSpecialCodes, 0, 0,
    0, 0, 0, 0
};

unsigned int gdwArcherSpecialCodes[11] = { 0, 0, 0, 0, 0, 0, 0, 0, ' til', ' sed', ' yvh' }; // 0x007489E8

unsigned int gdwArcherBowCodes[1] = { ' wbs' }; // 0x00748A14

extern const unsigned int* gpArcherComponentCodes[16] = { // 0x00748A18
    gdwArcherArmorCodes, gdwSkeletonTorsoCodes, gdwArcherArmorCodes, gdwArcherArmorCodes,
    gdwArcherArmorCodes, 0, gdwArcherBowCodes, 0,
    gdwArcherSpecialCodes, gdwArcherSpecialCodes, 0, 0,
    0, 0, 0, 0
};
