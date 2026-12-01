#include "D2Common.h"
#include "D2CommonInternal.h"
#include "D2Structs.h"
#include "D2AnimData.h"
#include "FogApi.h"
#include "D2ClientApi.h"

struct D2InventoryStrc;



struct D2PlayerWeaponSequencesStrc
{
    D2AnimSeqRecordStrc weaponRecords[14];
};

int __fastcall SKILLS_GetSeqNumFromSkill(D2UnitStrc* pUnit, D2SkillStrc* pSkill);                                       // 0x00643D00
D2AnimSeqRecordStrc* __stdcall DATATBLS_GetMonSeqTableRecord(int nSequence);                                                // 0x00659E30
int __stdcall COMPOSIT_GetWeaponClassId(D2UnitStrc* pUnit, D2InventoryStrc* pInventory, int* pWeaponClass, int nAnimMode, int bUseConvertedMode); // 0x0064F380
extern "C" const char gszEmptyAssertText;                                                                         // 0x006CC837
extern "C" __declspec(noreturn) void __cdecl exit(int nCode);                                                // 0x00681E09

#define SEQ_ASSERT(expr, line) if (!(expr)) { FOG_DisplayHalt("", FOG_GetReturnAddress(), line); exit(-1); }

#include "D2PlayerModes.h"
#include "D2LanguageNames.h"

D2AnimSeqTxt gaPlayerSequenceSacrifice_1HT[7] = { // 0x007466DC
    { 0, PLRMODE_ATTACK2, 0, 0, 0 },
    { 0, PLRMODE_ATTACK2, 2, 0, 0 },
    { 0, PLRMODE_ATTACK2, 4, 0, 0 },
    { 0, PLRMODE_ATTACK2, 7, 0, 1 },
    { 0, PLRMODE_ATTACK2, 8, 0, 0 },
    { 0, PLRMODE_ATTACK2, 10, 0, 0 },
    { 0, PLRMODE_ATTACK2, 13, 0, 0 }
};

D2AnimSeqTxt gaPlayerSequenceHandToHand1[13] = { // 0x00746708
    { 0, PLRMODE_ATTACK1, 0, 0, 0 },
    { 0, PLRMODE_ATTACK1, 1, 0, 0 },
    { 0, PLRMODE_ATTACK1, 2, 0, 0 },
    { 0, PLRMODE_ATTACK1, 3, 0, 0 },
    { 0, PLRMODE_ATTACK1, 4, 0, 0 },
    { 0, PLRMODE_ATTACK1, 5, 0, 0 },
    { 0, PLRMODE_ATTACK1, 6, 0, 0 },
    { 0, PLRMODE_ATTACK1, 7, 0, 0 },
    { 0, PLRMODE_ATTACK1, 8, 0, 1 },
    { 0, PLRMODE_ATTACK1, 9, 0, 0 },
    { 0, PLRMODE_ATTACK1, 10, 0, 0 },
    { 0, PLRMODE_ATTACK1, 11, 0, 0 },
    { 0, PLRMODE_ATTACK1, 12, 0, 0 }
};

D2AnimSeqTxt gaPlayerSequenceHandToHand2[14] = { // 0x00746758
    { 0, PLRMODE_ATTACK1, 0, 0, 0 },
    { 0, PLRMODE_ATTACK1, 1, 0, 0 },
    { 0, PLRMODE_ATTACK1, 2, 0, 0 },
    { 0, PLRMODE_ATTACK1, 3, 0, 0 },
    { 0, PLRMODE_ATTACK1, 4, 0, 0 },
    { 0, PLRMODE_ATTACK1, 5, 0, 0 },
    { 0, PLRMODE_ATTACK1, 6, 0, 0 },
    { 0, PLRMODE_ATTACK1, 7, 0, 1 },
    { 0, PLRMODE_ATTACK1, 8, 0, 0 },
    { 0, PLRMODE_ATTACK1, 9, 0, 0 },
    { 0, PLRMODE_ATTACK1, 10, 0, 0 },
    { 0, PLRMODE_ATTACK1, 11, 0, 0 },
    { 0, PLRMODE_ATTACK1, 12, 0, 0 },
    { 0, PLRMODE_ATTACK1, 13, 0, 0 }
};

D2AnimSeqTxt gaPlayerSequenceJab_BOW[18] = { // 0x007467B0
    { 0, PLRMODE_ATTACK1, 5, 0, 0 },
    { 0, PLRMODE_ATTACK1, 6, 0, 3 },
    { 0, PLRMODE_ATTACK1, 8, 0, 0 },
    { 0, PLRMODE_ATTACK1, 9, 0, 1 },
    { 0, PLRMODE_ATTACK1, 10, 0, 0 },
    { 0, PLRMODE_ATTACK1, 11, 0, 0 },
    { 0, PLRMODE_ATTACK1, 13, 0, 0 },
    { 0, PLRMODE_ATTACK2, 6, 0, 3 },
    { 0, PLRMODE_ATTACK2, 8, 0, 0 },
    { 0, PLRMODE_ATTACK2, 9, 0, 1 },
    { 0, PLRMODE_ATTACK1, 10, 0, 0 },
    { 0, PLRMODE_ATTACK1, 11, 0, 0 },
    { 0, PLRMODE_ATTACK1, 13, 0, 0 },
    { 0, PLRMODE_ATTACK2, 6, 0, 3 },
    { 0, PLRMODE_ATTACK2, 8, 0, 0 },
    { 0, PLRMODE_ATTACK2, 9, 0, 1 },
    { 0, PLRMODE_ATTACK2, 10, 0, 0 },
    { 0, PLRMODE_ATTACK2, 13, 0, 0 }
};

D2AnimSeqTxt gaPlayerSequenceJab_1HS[21] = { // 0x00746820
    { 0, PLRMODE_ATTACK1, 2, 0, 0 },
    { 0, PLRMODE_ATTACK1, 7, 0, 3 },
    { 0, PLRMODE_ATTACK1, 9, 0, 0 },
    { 0, PLRMODE_ATTACK1, 10, 0, 1 },
    { 0, PLRMODE_ATTACK1, 12, 0, 0 },
    { 0, PLRMODE_ATTACK1, 13, 0, 0 },
    { 0, PLRMODE_ATTACK1, 15, 0, 0 },
    { 0, PLRMODE_ATTACK2, 4, 0, 0 },
    { 0, PLRMODE_ATTACK2, 6, 0, 3 },
    { 0, PLRMODE_ATTACK2, 9, 0, 0 },
    { 0, PLRMODE_ATTACK2, 10, 0, 1 },
    { 0, PLRMODE_ATTACK1, 12, 0, 0 },
    { 0, PLRMODE_ATTACK1, 13, 0, 0 },
    { 0, PLRMODE_ATTACK1, 15, 0, 0 },
    { 0, PLRMODE_ATTACK2, 4, 0, 0 },
    { 0, PLRMODE_ATTACK2, 6, 0, 3 },
    { 0, PLRMODE_ATTACK2, 9, 0, 0 },
    { 0, PLRMODE_ATTACK2, 10, 0, 1 },
    { 0, PLRMODE_ATTACK2, 11, 0, 0 },
    { 0, PLRMODE_ATTACK2, 13, 0, 0 },
    { 0, PLRMODE_ATTACK2, 15, 0, 0 }
};

D2PlayerWeaponSequencesStrc gtPlayerWeaponsSequenceJab = { // 0x007468A0
    {
        { gaPlayerSequenceHandToHand1, 13, 13 },
        { gaPlayerSequenceJab_BOW, 18, 18 },
        { gaPlayerSequenceJab_1HS, 21, 21 }
    }
};

D2AnimSeqTxt gaPlayerSequenceSacrifice_STF[8] = { // 0x00746948
    { 0, PLRMODE_ATTACK1, 0, 0, 0 },
    { 0, PLRMODE_ATTACK1, 2, 0, 0 },
    { 0, PLRMODE_ATTACK1, 4, 0, 0 },
    { 0, PLRMODE_ATTACK1, 6, 0, 0 },
    { 0, PLRMODE_ATTACK1, 8, 0, 1 },
    { 0, PLRMODE_ATTACK1, 10, 0, 0 },
    { 0, PLRMODE_ATTACK1, 13, 0, 0 },
    { 0, PLRMODE_ATTACK1, 15, 0, 0 }
};

D2PlayerWeaponSequencesStrc gtPlayerWeaponsSequenceSacrifice = { // 0x00746978
    {
        { gaPlayerSequenceHandToHand2, 14, 14 },
        { 0 },
        { 0 },
        { gaPlayerSequenceSacrifice_1HT, 7, 7 },
        { gaPlayerSequenceSacrifice_STF, 8, 8 }
    }
};

D2AnimSeqTxt gaPlayerSequenceChastise_1HT[16] = { // 0x00746A20
    { 0, PLRMODE_SPECIAL1, 3, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 4, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 5, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 6, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 7, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 8, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 10, 0, 0 },
    { 0, PLRMODE_ATTACK2, 1, 0, 0 },
    { 0, PLRMODE_ATTACK2, 2, 0, 0 },
    { 0, PLRMODE_ATTACK2, 4, 0, 0 },
    { 0, PLRMODE_ATTACK2, 6, 0, 0 },
    { 0, PLRMODE_ATTACK2, 7, 0, 1 },
    { 0, PLRMODE_ATTACK2, 8, 0, 0 },
    { 0, PLRMODE_ATTACK2, 10, 0, 0 },
    { 0, PLRMODE_ATTACK2, 11, 0, 0 },
    { 0, PLRMODE_ATTACK2, 13, 0, 0 }
};

D2PlayerWeaponSequencesStrc gtPlayerWeaponsSequenceChastise = { // 0x00746A80
    {
        { gaPlayerSequenceHandToHand2, 14, 14 },
        { 0 },
        { 0 },
        { gaPlayerSequenceChastise_1HT, 16, 16 }
    }
};

D2AnimSeqTxt gaPlayerSequenceCharge[15] = { // 0x00746B28
    { 0, PLRMODE_RUN, 0, 0, 1 },
    { 0, PLRMODE_RUN, 1, 0, 1 },
    { 0, PLRMODE_RUN, 2, 0, 1 },
    { 0, PLRMODE_RUN, 3, 0, 1 },
    { 0, PLRMODE_RUN, 4, 0, 1 },
    { 0, PLRMODE_RUN, 5, 0, 1 },
    { 0, PLRMODE_RUN, 6, 0, 1 },
    { 0, PLRMODE_RUN, 7, 0, 1 },
    { 0, PLRMODE_ATTACK1, 1, 0, 0 },
    { 0, PLRMODE_ATTACK1, 4, 0, 0 },
    { 0, PLRMODE_ATTACK1, 5, 0, 3 },
    { 0, PLRMODE_ATTACK1, 6, 0, 1 },
    { 0, PLRMODE_ATTACK1, 8, 0, 0 },
    { 0, PLRMODE_ATTACK1, 10, 0, 0 },
    { 0, PLRMODE_ATTACK1, 12, 0, 0 }
};

D2PlayerWeaponSequencesStrc gtPlayerWeaponsSequenceCharge = { // 0x00746B88
    {
        { gaPlayerSequenceCharge, 15, 15 },
        { gaPlayerSequenceCharge, 15, 15 },
        { gaPlayerSequenceCharge, 15, 15 },
        { gaPlayerSequenceCharge, 15, 15 },
        { gaPlayerSequenceCharge, 15, 15 },
        { 0 },
        { 0 },
        { gaPlayerSequenceCharge, 15, 15 }
    }
};

D2AnimSeqTxt gaPlayerSequenceDefiance_1HT[6] = { // 0x00746C30
    { 0, PLRMODE_ATTACK2, 5, 0, 0 },
    { 0, PLRMODE_ATTACK2, 6, 0, 0 },
    { 0, PLRMODE_ATTACK2, 7, 0, 1 },
    { 0, PLRMODE_ATTACK2, 8, 0, 0 },
    { 0, PLRMODE_ATTACK2, 10, 0, 0 },
    { 0, PLRMODE_ATTACK2, 12, 0, 0 }
};

D2PlayerWeaponSequencesStrc gtPlayerWeaponsSequenceDefiance = { // 0x00746C58
    {
        { gaPlayerSequenceHandToHand2, 14, 14 },
        { 0 },
        { 0 },
        { gaPlayerSequenceDefiance_1HT, 6, 6 }
    }
};

D2AnimSeqTxt gaPlayerSequenceInferno[15] = { // 0x00746D00
    { 0, PLRMODE_CAST, 0, 0, 0 },
    { 0, PLRMODE_CAST, 1, 0, 0 },
    { 0, PLRMODE_CAST, 2, 0, 0 },
    { 0, PLRMODE_CAST, 3, 0, 0 },
    { 0, PLRMODE_CAST, 4, 0, 0 },
    { 0, PLRMODE_CAST, 5, 0, 0 },
    { 0, PLRMODE_CAST, 6, 0, 0 },
    { 0, PLRMODE_CAST, 7, 0, 0 },
    { 0, PLRMODE_CAST, 8, 0, 0 },
    { 0, PLRMODE_CAST, 9, 0, 0 },
    { 0, PLRMODE_CAST, 9, 0, 1 },
    { 0, PLRMODE_CAST, 10, 0, 0 },
    { 0, PLRMODE_CAST, 11, 0, 0 },
    { 0, PLRMODE_CAST, 12, 0, 0 },
    { 0, PLRMODE_CAST, 13, 0, 0 }
};

D2PlayerWeaponSequencesStrc gtPlayerWeaponsSequenceInferno = { // 0x00746D60
    {
        { gaPlayerSequenceInferno, 15, 15 },
        { gaPlayerSequenceInferno, 15, 15 },
        { gaPlayerSequenceInferno, 15, 15 },
        { gaPlayerSequenceInferno, 15, 15 },
        { gaPlayerSequenceInferno, 15, 15 },
        { gaPlayerSequenceInferno, 15, 15 },
        { gaPlayerSequenceInferno, 15, 15 },
        { gaPlayerSequenceInferno, 15, 15 },
        { gaPlayerSequenceInferno, 15, 15 },
        { gaPlayerSequenceInferno, 15, 15 },
        { gaPlayerSequenceInferno, 15, 15 },
        { gaPlayerSequenceInferno, 15, 15 },
        { gaPlayerSequenceInferno, 15, 15 },
        { gaPlayerSequenceInferno, 15, 15 }
    }
};

D2AnimSeqTxt gaPlayerSequenceStrafe_2HS[13] = { // 0x00746E08
    { 0, PLRMODE_ATTACK1, 0, 0, 0 },
    { 0, PLRMODE_ATTACK1, 1, 0, 0 },
    { 0, PLRMODE_ATTACK1, 2, 0, 0 },
    { 0, PLRMODE_ATTACK1, 3, 0, 0 },
    { 0, PLRMODE_ATTACK1, 4, 0, 0 },
    { 0, PLRMODE_ATTACK1, 6, 0, 1 },
    { 0, PLRMODE_ATTACK1, 7, 0, 0 },
    { 0, PLRMODE_ATTACK1, 8, 0, 0 },
    { 0, PLRMODE_ATTACK1, 9, 0, 0 },
    { 0, PLRMODE_ATTACK1, 10, 0, 0 },
    { 0, PLRMODE_ATTACK1, 11, 0, 0 },
    { 0, PLRMODE_ATTACK1, 12, 0, 0 },
    { 0, PLRMODE_ATTACK1, 13, 0, 0 }
};

D2AnimSeqTxt gaPlayerSequenceStrafe_2HT[20] = { // 0x00746E58
    { 0, PLRMODE_ATTACK1, 0, 0, 0 },
    { 0, PLRMODE_ATTACK1, 1, 0, 0 },
    { 0, PLRMODE_ATTACK1, 2, 0, 0 },
    { 0, PLRMODE_ATTACK1, 3, 0, 0 },
    { 0, PLRMODE_ATTACK1, 4, 0, 0 },
    { 0, PLRMODE_ATTACK1, 5, 0, 0 },
    { 0, PLRMODE_ATTACK1, 6, 0, 0 },
    { 0, PLRMODE_ATTACK1, 7, 0, 0 },
    { 0, PLRMODE_ATTACK1, 8, 0, 0 },
    { 0, PLRMODE_ATTACK1, 9, 0, 0 },
    { 0, PLRMODE_ATTACK1, 10, 0, 0 },
    { 0, PLRMODE_ATTACK1, 11, 0, 1 },
    { 0, PLRMODE_ATTACK1, 12, 0, 0 },
    { 0, PLRMODE_ATTACK1, 13, 0, 0 },
    { 0, PLRMODE_ATTACK1, 14, 0, 0 },
    { 0, PLRMODE_ATTACK1, 15, 0, 0 },
    { 0, PLRMODE_ATTACK1, 16, 0, 0 },
    { 0, PLRMODE_ATTACK1, 17, 0, 0 },
    { 0, PLRMODE_ATTACK1, 18, 0, 0 },
    { 0, PLRMODE_ATTACK1, 19, 0, 0 }
};

D2PlayerWeaponSequencesStrc gtPlayerWeaponsSequenceStrafe = { // 0x00746ED0
    {
        { gaPlayerSequenceHandToHand1, 13, 13 },
        { 0 },
        { 0 },
        { 0 },
        { 0 },
        { gaPlayerSequenceStrafe_2HS, 13, 13 },
        { gaPlayerSequenceStrafe_2HT, 20, 20 }
    }
};

D2AnimSeqTxt gaPlayerSequenceImpale_BOW[21] = { // 0x00746F78
    { 0, PLRMODE_ATTACK1, 0, 0, 0 },
    { 0, PLRMODE_ATTACK1, 1, 0, 0 },
    { 0, PLRMODE_ATTACK1, 1, 0, 0 },
    { 0, PLRMODE_ATTACK1, 1, 0, 0 },
    { 0, PLRMODE_ATTACK1, 2, 0, 0 },
    { 0, PLRMODE_ATTACK1, 2, 0, 0 },
    { 0, PLRMODE_ATTACK1, 2, 0, 0 },
    { 0, PLRMODE_ATTACK1, 3, 0, 0 },
    { 0, PLRMODE_ATTACK1, 3, 0, 0 },
    { 0, PLRMODE_ATTACK1, 4, 0, 0 },
    { 0, PLRMODE_ATTACK1, 4, 0, 0 },
    { 0, PLRMODE_ATTACK1, 5, 0, 0 },
    { 0, PLRMODE_ATTACK1, 6, 0, 0 },
    { 0, PLRMODE_ATTACK1, 7, 0, 1 },
    { 0, PLRMODE_ATTACK1, 8, 0, 0 },
    { 0, PLRMODE_ATTACK1, 9, 0, 0 },
    { 0, PLRMODE_ATTACK1, 10, 0, 0 },
    { 0, PLRMODE_ATTACK1, 11, 0, 0 },
    { 0, PLRMODE_ATTACK1, 12, 0, 0 },
    { 0, PLRMODE_ATTACK1, 13, 0, 0 },
    { 0, PLRMODE_ATTACK1, 14, 0, 0 }
};

D2AnimSeqTxt gaPlayerSequenceImpale_1HS[24] = { // 0x00746FF8
    { 0, PLRMODE_ATTACK1, 0, 0, 0 },
    { 0, PLRMODE_ATTACK1, 1, 0, 0 },
    { 0, PLRMODE_ATTACK1, 1, 0, 0 },
    { 0, PLRMODE_ATTACK1, 1, 0, 0 },
    { 0, PLRMODE_ATTACK1, 2, 0, 0 },
    { 0, PLRMODE_ATTACK1, 2, 0, 0 },
    { 0, PLRMODE_ATTACK1, 2, 0, 0 },
    { 0, PLRMODE_ATTACK1, 3, 0, 0 },
    { 0, PLRMODE_ATTACK1, 3, 0, 0 },
    { 0, PLRMODE_ATTACK1, 4, 0, 0 },
    { 0, PLRMODE_ATTACK1, 4, 0, 0 },
    { 0, PLRMODE_ATTACK1, 5, 0, 0 },
    { 0, PLRMODE_ATTACK1, 6, 0, 0 },
    { 0, PLRMODE_ATTACK1, 7, 0, 0 },
    { 0, PLRMODE_ATTACK1, 8, 0, 0 },
    { 0, PLRMODE_ATTACK1, 9, 0, 1 },
    { 0, PLRMODE_ATTACK1, 10, 0, 0 },
    { 0, PLRMODE_ATTACK1, 11, 0, 0 },
    { 0, PLRMODE_ATTACK1, 12, 0, 0 },
    { 0, PLRMODE_ATTACK1, 13, 0, 0 },
    { 0, PLRMODE_ATTACK1, 14, 0, 0 },
    { 0, PLRMODE_ATTACK1, 15, 0, 0 },
    { 0, PLRMODE_ATTACK1, 16, 0, 0 },
    { 0, PLRMODE_ATTACK1, 17, 0, 0 }
};

D2PlayerWeaponSequencesStrc gtPlayerWeaponsSequenceImpale = { // 0x00747088
    {
        { gaPlayerSequenceHandToHand1, 13, 13 },
        { gaPlayerSequenceImpale_BOW, 21, 21 },
        { gaPlayerSequenceImpale_1HS, 24, 24 }
    }
};

D2AnimSeqTxt gaPlayerSequenceFend_BOW[16] = { // 0x00747130
    { 0, PLRMODE_ATTACK1, 0, 0, 0 },
    { 0, PLRMODE_ATTACK1, 1, 0, 0 },
    { 0, PLRMODE_ATTACK1, 2, 0, 0 },
    { 0, PLRMODE_ATTACK1, 3, 0, 0 },
    { 0, PLRMODE_ATTACK1, 4, 0, 0 },
    { 0, PLRMODE_ATTACK1, 5, 0, 0 },
    { 0, PLRMODE_ATTACK1, 6, 0, 0 },
    { 0, PLRMODE_ATTACK2, 6, 0, 0 },
    { 0, PLRMODE_ATTACK1, 8, 0, 0 },
    { 0, PLRMODE_ATTACK2, 8, 0, 0 },
    { 0, PLRMODE_ATTACK1, 9, 0, 0 },
    { 0, PLRMODE_ATTACK2, 9, 0, 0 },
    { 0, PLRMODE_ATTACK1, 12, 0, 0 },
    { 0, PLRMODE_ATTACK2, 12, 0, 1 },
    { 0, PLRMODE_ATTACK1, 13, 0, 0 },
    { 0, PLRMODE_ATTACK1, 14, 0, 0 }
};

D2AnimSeqTxt gaPlayerSequenceFend_1HS[16] = { // 0x00747190
    { 0, PLRMODE_ATTACK1, 0, 0, 0 },
    { 0, PLRMODE_ATTACK1, 1, 0, 0 },
    { 0, PLRMODE_ATTACK1, 2, 0, 0 },
    { 0, PLRMODE_ATTACK2, 2, 0, 0 },
    { 0, PLRMODE_ATTACK1, 6, 0, 0 },
    { 0, PLRMODE_ATTACK2, 6, 0, 0 },
    { 0, PLRMODE_ATTACK1, 9, 0, 0 },
    { 0, PLRMODE_ATTACK2, 9, 0, 0 },
    { 0, PLRMODE_ATTACK1, 12, 0, 0 },
    { 0, PLRMODE_ATTACK2, 10, 0, 0 },
    { 0, PLRMODE_ATTACK1, 14, 0, 0 },
    { 0, PLRMODE_ATTACK2, 14, 0, 0 },
    { 0, PLRMODE_ATTACK1, 15, 0, 0 },
    { 0, PLRMODE_ATTACK1, 16, 0, 0 },
    { 0, PLRMODE_ATTACK1, 17, 0, 0 },
    { 0 }
};

D2PlayerWeaponSequencesStrc gtPlayerWeaponsSequenceFend = { // 0x007471F0
    {
        { gaPlayerSequenceHandToHand1, 13, 13 },
        { gaPlayerSequenceFend_BOW, 16, 16 },
        { gaPlayerSequenceFend_1HS, 16, 16 }
    }
};

D2AnimSeqTxt gaPlayerSequenceWhirlwind[8] = { // 0x00747298
    { 0, PLRMODE_ATTACK1, 0, 0, 0 },
    { 0, PLRMODE_ATTACK1, 1, 0, 0 },
    { 0, PLRMODE_ATTACK1, 2, 0, 0 },
    { 0, PLRMODE_ATTACK1, 3, 0, 1 },
    { 0, PLRMODE_ATTACK1, 3, 0, 0 },
    { 0, PLRMODE_ATTACK1, 4, 0, 0 },
    { 0, PLRMODE_ATTACK1, 5, 0, 0 },
    { 0, PLRMODE_ATTACK1, 6, 0, 1 }
};

D2PlayerWeaponSequencesStrc gtPlayerWeaponsSequenceWhirlwind = { // 0x007472C8
    {
        { gaPlayerSequenceWhirlwind, 8, 8 },
        { gaPlayerSequenceWhirlwind, 8, 8 },
        { gaPlayerSequenceWhirlwind, 8, 8 },
        { gaPlayerSequenceWhirlwind, 8, 8 },
        { gaPlayerSequenceWhirlwind, 8, 8 },
        { 0 },
        { 0 },
        { gaPlayerSequenceWhirlwind, 8, 8 },
        { gaPlayerSequenceWhirlwind, 8, 8 },
        { gaPlayerSequenceWhirlwind, 8, 8 },
        { gaPlayerSequenceWhirlwind, 8, 8 },
        { gaPlayerSequenceWhirlwind, 8, 8 },
        { gaPlayerSequenceWhirlwind, 8, 8 },
        { gaPlayerSequenceWhirlwind, 8, 8 }
    }
};

D2AnimSeqTxt gaPlayerSequenceDoubleSwing[17] = { // 0x00747370
    { 0, PLRMODE_ATTACK1, 1, 0, 0 },
    { 0, PLRMODE_ATTACK1, 2, 0, 0 },
    { 0, PLRMODE_ATTACK1, 4, 0, 0 },
    { 0, PLRMODE_ATTACK1, 6, 0, 0 },
    { 0, PLRMODE_ATTACK1, 7, 0, 1 },
    { 0, PLRMODE_ATTACK1, 9, 0, 0 },
    { 0, PLRMODE_ATTACK1, 11, 0, 0 },
    { 0, PLRMODE_ATTACK1, 13, 0, 0 },
    { 0, PLRMODE_ATTACK1, 14, 0, 0 },
    { 0, PLRMODE_SPECIAL3, 2, 0, 1 },
    { 0, PLRMODE_SPECIAL3, 4, 0, 0 },
    { 0, PLRMODE_SPECIAL3, 5, 0, 0 },
    { 0, PLRMODE_SPECIAL3, 6, 0, 0 },
    { 0, PLRMODE_SPECIAL3, 8, 0, 0 },
    { 0, PLRMODE_SPECIAL3, 9, 0, 0 },
    { 0, PLRMODE_SPECIAL3, 10, 0, 0 },
    { 0, PLRMODE_SPECIAL3, 11, 0, 0 }
};

D2PlayerWeaponSequencesStrc gtPlayerWeaponsSequenceDoubleSwing = { // 0x007473D8
    {
        { gaPlayerSequenceDoubleSwing, 17, 17 },
        { gaPlayerSequenceDoubleSwing, 17, 17 },
        { gaPlayerSequenceDoubleSwing, 17, 17 },
        { gaPlayerSequenceDoubleSwing, 17, 17 },
        { gaPlayerSequenceDoubleSwing, 17, 17 },
        { gaPlayerSequenceDoubleSwing, 17, 17 },
        { gaPlayerSequenceDoubleSwing, 17, 17 },
        { gaPlayerSequenceDoubleSwing, 17, 17 },
        { gaPlayerSequenceDoubleSwing, 17, 17 },
        { gaPlayerSequenceDoubleSwing, 17, 17 },
        { gaPlayerSequenceDoubleSwing, 17, 17 },
        { gaPlayerSequenceDoubleSwing, 17, 17 },
        { gaPlayerSequenceDoubleSwing, 17, 17 },
        { gaPlayerSequenceDoubleSwing, 17, 17 }
    }
};

D2AnimSeqTxt gaPlayerSequenceLightning[19] = { // 0x00747480
    { 0, PLRMODE_CAST, 0, 0, 0 },
    { 0, PLRMODE_CAST, 1, 0, 0 },
    { 0, PLRMODE_CAST, 3, 0, 0 },
    { 0, PLRMODE_CAST, 4, 0, 0 },
    { 0, PLRMODE_CAST, 5, 0, 0 },
    { 0, PLRMODE_CAST, 7, 0, 0 },
    { 0, PLRMODE_CAST, 8, 0, 0 },
    { 0, PLRMODE_CAST, 9, 0, 1 },
    { 0, PLRMODE_CAST, 9, 0, 0 },
    { 0, PLRMODE_CAST, 9, 0, 0 },
    { 0, PLRMODE_CAST, 9, 0, 0 },
    { 0, PLRMODE_CAST, 10, 0, 0 },
    { 0, PLRMODE_CAST, 9, 0, 0 },
    { 0, PLRMODE_CAST, 9, 0, 0 },
    { 0, PLRMODE_CAST, 9, 0, 0 },
    { 0, PLRMODE_CAST, 10, 0, 0 },
    { 0, PLRMODE_CAST, 11, 0, 0 },
    { 0, PLRMODE_CAST, 12, 0, 0 },
    { 0, PLRMODE_CAST, 13, 0, 0 }
};

D2PlayerWeaponSequencesStrc gtPlayerWeaponsSequenceLightning = { // 0x007474F8
    {
        { gaPlayerSequenceLightning, 19, 19 },
        { gaPlayerSequenceLightning, 19, 19 },
        { gaPlayerSequenceLightning, 19, 19 },
        { gaPlayerSequenceLightning, 19, 19 },
        { gaPlayerSequenceLightning, 19, 19 },
        { gaPlayerSequenceLightning, 19, 19 },
        { gaPlayerSequenceLightning, 19, 19 },
        { gaPlayerSequenceLightning, 19, 19 },
        { gaPlayerSequenceLightning, 19, 19 },
        { gaPlayerSequenceLightning, 19, 19 },
        { gaPlayerSequenceLightning, 19, 19 },
        { gaPlayerSequenceLightning, 19, 19 },
        { gaPlayerSequenceLightning, 19, 19 },
        { gaPlayerSequenceLightning, 19, 19 }
    }
};

D2AnimSeqTxt gaPlayerSequenceLeap[15] = { // 0x007475A0
    { 0, PLRMODE_SPECIAL1, 0, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 1, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 2, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 3, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 4, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 5, 0, 1 },
    { 0, PLRMODE_SPECIAL1, 6, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 7, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 8, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 9, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 10, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 11, 0, 1 },
    { 0, PLRMODE_SPECIAL1, 12, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 13, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 14, 0, 1 }
};

D2PlayerWeaponSequencesStrc gtPlayerWeaponsSequenceLeap = { // 0x00747600
    {
        { gaPlayerSequenceLeap, 15, 15 },
        { gaPlayerSequenceLeap, 15, 15 },
        { gaPlayerSequenceLeap, 15, 15 },
        { gaPlayerSequenceLeap, 15, 15 },
        { gaPlayerSequenceLeap, 15, 15 },
        { gaPlayerSequenceLeap, 15, 15 },
        { gaPlayerSequenceLeap, 15, 15 },
        { gaPlayerSequenceLeap, 15, 15 },
        { gaPlayerSequenceLeap, 15, 15 },
        { gaPlayerSequenceLeap, 15, 15 },
        { gaPlayerSequenceLeap, 15, 15 },
        { gaPlayerSequenceLeap, 15, 15 },
        { gaPlayerSequenceLeap, 15, 15 },
        { gaPlayerSequenceLeap, 15, 15 }
    }
};

D2AnimSeqTxt gaPlayerSequenceLeapAttack_HTH[22] = { // 0x007476A8
    { 0, PLRMODE_SPECIAL1, 0, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 1, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 2, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 3, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 4, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 5, 0, 1 },
    { 0, PLRMODE_SPECIAL1, 6, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 7, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 8, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 9, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 10, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 11, 0, 1 },
    { 0, PLRMODE_SPECIAL1, 12, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 13, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 14, 0, 0 },
    { 0, PLRMODE_ATTACK1, 5, 0, 0 },
    { 0, PLRMODE_ATTACK1, 6, 0, 1 },
    { 0, PLRMODE_ATTACK1, 7, 0, 0 },
    { 0, PLRMODE_ATTACK1, 8, 0, 0 },
    { 0, PLRMODE_ATTACK1, 9, 0, 0 },
    { 0, PLRMODE_ATTACK1, 10, 0, 0 },
    { 0, PLRMODE_ATTACK1, 11, 0, 0 }
};

D2AnimSeqTxt gaPlayerSequenceLeapAttack_BOW_1HT[25] = { // 0x00747730
    { 0, PLRMODE_SPECIAL1, 0, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 1, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 2, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 3, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 4, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 5, 0, 1 },
    { 0, PLRMODE_SPECIAL1, 6, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 7, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 8, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 9, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 10, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 11, 0, 1 },
    { 0, PLRMODE_SPECIAL1, 12, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 13, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 14, 0, 0 },
    { 0, PLRMODE_ATTACK1, 6, 0, 0 },
    { 0, PLRMODE_ATTACK1, 7, 0, 1 },
    { 0, PLRMODE_ATTACK1, 8, 0, 0 },
    { 0, PLRMODE_ATTACK1, 9, 0, 0 },
    { 0, PLRMODE_ATTACK1, 10, 0, 0 },
    { 0, PLRMODE_ATTACK1, 11, 0, 0 },
    { 0, PLRMODE_ATTACK1, 12, 0, 0 },
    { 0, PLRMODE_ATTACK1, 13, 0, 0 },
    { 0, PLRMODE_ATTACK1, 14, 0, 0 },
    { 0, PLRMODE_ATTACK1, 15, 0, 0 }
};

D2AnimSeqTxt gaPlayerSequenceLeapAttack_1HS_XBW[28] = { // 0x007477C8
    { 0, PLRMODE_SPECIAL1, 0, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 1, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 2, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 3, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 4, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 5, 0, 1 },
    { 0, PLRMODE_SPECIAL1, 6, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 7, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 8, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 9, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 10, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 11, 0, 1 },
    { 0, PLRMODE_SPECIAL1, 12, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 13, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 14, 0, 0 },
    { 0, PLRMODE_ATTACK1, 6, 0, 0 },
    { 0, PLRMODE_ATTACK1, 7, 0, 0 },
    { 0, PLRMODE_ATTACK1, 8, 0, 0 },
    { 0, PLRMODE_ATTACK1, 9, 0, 1 },
    { 0, PLRMODE_ATTACK1, 10, 0, 0 },
    { 0, PLRMODE_ATTACK1, 11, 0, 0 },
    { 0, PLRMODE_ATTACK1, 12, 0, 0 },
    { 0, PLRMODE_ATTACK1, 13, 0, 0 },
    { 0, PLRMODE_ATTACK1, 14, 0, 0 },
    { 0, PLRMODE_ATTACK1, 15, 0, 0 },
    { 0, PLRMODE_ATTACK1, 16, 0, 0 },
    { 0, PLRMODE_ATTACK1, 17, 0, 0 },
    { 0, PLRMODE_ATTACK1, 18, 0, 0 }
};

D2AnimSeqTxt gaPlayerSequenceLeapAttack_STF[27] = { // 0x00747870
    { 0, PLRMODE_SPECIAL1, 0, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 1, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 2, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 3, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 4, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 5, 0, 1 },
    { 0, PLRMODE_SPECIAL1, 6, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 7, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 8, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 9, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 10, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 11, 0, 1 },
    { 0, PLRMODE_SPECIAL1, 12, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 13, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 14, 0, 0 },
    { 0, PLRMODE_ATTACK1, 6, 0, 0 },
    { 0, PLRMODE_ATTACK1, 7, 0, 0 },
    { 0, PLRMODE_ATTACK1, 8, 0, 1 },
    { 0, PLRMODE_ATTACK1, 9, 0, 0 },
    { 0, PLRMODE_ATTACK1, 10, 0, 0 },
    { 0, PLRMODE_ATTACK1, 11, 0, 0 },
    { 0, PLRMODE_ATTACK1, 12, 0, 0 },
    { 0, PLRMODE_ATTACK1, 13, 0, 0 },
    { 0, PLRMODE_ATTACK1, 14, 0, 0 },
    { 0, PLRMODE_ATTACK1, 15, 0, 0 },
    { 0, PLRMODE_ATTACK1, 16, 0, 0 },
    { 0, PLRMODE_ATTACK1, 17, 0, 0 }
};

D2PlayerWeaponSequencesStrc gtPlayerWeaponsSequenceLeapAttack = { // 0x00747918
    {
        { gaPlayerSequenceLeapAttack_HTH, 22, 22 },
        { gaPlayerSequenceLeapAttack_BOW_1HT, 25, 25 },
        { gaPlayerSequenceLeapAttack_1HS_XBW, 28, 28 },
        { gaPlayerSequenceLeapAttack_BOW_1HT, 25, 25 },
        { gaPlayerSequenceLeapAttack_STF, 27, 27 },
        { 0 },
        { 0 },
        { gaPlayerSequenceLeapAttack_1HS_XBW, 28, 28 },
        { gaPlayerSequenceLeapAttack_HTH, 22, 22 },
        { gaPlayerSequenceLeapAttack_HTH, 22, 22 },
        { gaPlayerSequenceLeapAttack_HTH, 22, 22 },
        { gaPlayerSequenceLeapAttack_HTH, 22, 22 },
        { gaPlayerSequenceLeapAttack_HTH, 22, 22 },
        { gaPlayerSequenceLeapAttack_HTH, 22, 22 }
    }
};

D2AnimSeqTxt gaPlayerSequenceDoubleThrow[12] = { // 0x007479C0
    { 0, PLRMODE_THROW, 2, 0, 0 },
    { 0, PLRMODE_THROW, 3, 0, 0 },
    { 0, PLRMODE_THROW, 4, 0, 0 },
    { 0, PLRMODE_THROW, 6, 0, 0 },
    { 0, PLRMODE_THROW, 7, 0, 0 },
    { 0, PLRMODE_THROW, 8, 0, 1 },
    { 0, PLRMODE_SPECIAL3, 2, 0, 0 },
    { 0, PLRMODE_SPECIAL3, 4, 0, 0 },
    { 0, PLRMODE_SPECIAL3, 5, 0, 0 },
    { 0, PLRMODE_SPECIAL3, 7, 0, 1 },
    { 0, PLRMODE_SPECIAL3, 8, 0, 0 },
    { 0, PLRMODE_SPECIAL3, 10, 0, 0 }
};

D2PlayerWeaponSequencesStrc gtPlayerWeaponsSequenceDoubleThrow = { // 0x00747A08
    {
        { gaPlayerSequenceDoubleThrow, 12, 12 },
        { gaPlayerSequenceDoubleThrow, 12, 12 },
        { gaPlayerSequenceDoubleThrow, 12, 12 },
        { gaPlayerSequenceDoubleThrow, 12, 12 },
        { gaPlayerSequenceDoubleThrow, 12, 12 },
        { gaPlayerSequenceDoubleThrow, 12, 12 },
        { gaPlayerSequenceDoubleThrow, 12, 12 },
        { gaPlayerSequenceDoubleThrow, 12, 12 },
        { gaPlayerSequenceDoubleThrow, 12, 12 },
        { gaPlayerSequenceDoubleThrow, 12, 12 },
        { gaPlayerSequenceDoubleThrow, 12, 12 },
        { gaPlayerSequenceDoubleThrow, 12, 12 },
        { gaPlayerSequenceDoubleThrow, 12, 12 },
        { gaPlayerSequenceDoubleThrow, 12, 12 }
    }
};

D2AnimSeqTxt gaPlayerSequenceDragonClaw_HTH_HT1[12] = { // 0x00747AB0
    { 0, PLRMODE_ATTACK2, 0, 0, 0 },
    { 0, PLRMODE_ATTACK2, 1, 0, 0 },
    { 0, PLRMODE_ATTACK2, 2, 0, 0 },
    { 0, PLRMODE_ATTACK2, 3, 0, 0 },
    { 0, PLRMODE_ATTACK2, 4, 0, 0 },
    { 0, PLRMODE_ATTACK2, 5, 0, 0 },
    { 0, PLRMODE_ATTACK2, 6, 0, 1 },
    { 0, PLRMODE_ATTACK2, 7, 0, 0 },
    { 0, PLRMODE_ATTACK2, 8, 0, 0 },
    { 0, PLRMODE_ATTACK2, 9, 0, 0 },
    { 0, PLRMODE_ATTACK2, 10, 0, 0 },
    { 0, PLRMODE_ATTACK2, 11, 0, 0 }
};

D2AnimSeqTxt gaPlayerSequenceDragonClaw_HT2[16] = { // 0x00747AF8
    { 0, PLRMODE_ATTACK2, 0, 0, 0 },
    { 0, PLRMODE_ATTACK2, 1, 0, 0 },
    { 0, PLRMODE_ATTACK2, 2, 0, 0 },
    { 0, PLRMODE_ATTACK2, 3, 0, 0 },
    { 0, PLRMODE_ATTACK2, 4, 0, 0 },
    { 0, PLRMODE_ATTACK2, 5, 0, 0 },
    { 0, PLRMODE_ATTACK2, 6, 0, 1 },
    { 0, PLRMODE_SPECIAL4, 3, 0, 0 },
    { 0, PLRMODE_SPECIAL4, 4, 0, 0 },
    { 0, PLRMODE_SPECIAL4, 5, 0, 0 },
    { 0, PLRMODE_SPECIAL4, 6, 0, 1 },
    { 0, PLRMODE_SPECIAL4, 7, 0, 0 },
    { 0, PLRMODE_SPECIAL4, 8, 0, 0 },
    { 0, PLRMODE_SPECIAL4, 9, 0, 0 },
    { 0, PLRMODE_SPECIAL4, 10, 0, 0 },
    { 0, PLRMODE_SPECIAL4, 11, 0, 0 }
};

D2PlayerWeaponSequencesStrc gtPlayerWeaponsSequenceDragonClaw = { // 0x00747B58
    {
        { gaPlayerSequenceDragonClaw_HTH_HT1, 12, 12 },
        { 0 },
        { 0 },
        { 0 },
        { 0 },
        { 0 },
        { 0 },
        { 0 },
        { 0 },
        { 0 },
        { 0 },
        { 0 },
        { gaPlayerSequenceDragonClaw_HTH_HT1, 12, 12 },
        { gaPlayerSequenceDragonClaw_HT2, 16, 16 }
    }
};

D2AnimSeqTxt gaPlayerSequenceProjection[19] = { // 0x00747C00
    { 0, PLRMODE_CAST, 0, 0, 0 },
    { 0, PLRMODE_CAST, 1, 0, 0 },
    { 0, PLRMODE_CAST, 2, 0, 0 },
    { 0, PLRMODE_CAST, 3, 0, 0 },
    { 0, PLRMODE_CAST, 4, 0, 0 },
    { 0, PLRMODE_CAST, 5, 0, 0 },
    { 0, PLRMODE_CAST, 6, 0, 0 },
    { 0, PLRMODE_CAST, 7, 0, 1 },
    { 0, PLRMODE_CAST, 8, 0, 0 },
    { 0, PLRMODE_CAST, 9, 0, 0 },
    { 0, PLRMODE_CAST, 10, 0, 0 },
    { 0, PLRMODE_CAST, 11, 0, 1 },
    { 0, PLRMODE_CAST, 13, 0, 0 },
    { 0, PLRMODE_CAST, 14, 0, 0 },
    { 0, PLRMODE_CAST, 15, 0, 0 },
    { 0, PLRMODE_CAST, 16, 0, 0 },
    { 0, PLRMODE_CAST, 17, 0, 0 },
    { 0, PLRMODE_CAST, 18, 0, 1 },
    { 0 }
};

D2PlayerWeaponSequencesStrc gtPlayerWeaponsSequenceProjection = { // 0x00747C78
    {
        { gaPlayerSequenceProjection, 19, 19 },
        { gaPlayerSequenceProjection, 19, 19 },
        { gaPlayerSequenceProjection, 19, 19 },
        { gaPlayerSequenceProjection, 19, 19 },
        { gaPlayerSequenceProjection, 19, 19 },
        { gaPlayerSequenceProjection, 19, 19 },
        { gaPlayerSequenceProjection, 19, 19 },
        { gaPlayerSequenceProjection, 19, 19 },
        { 0 },
        { 0 },
        { 0 },
        { 0 },
        { gaPlayerSequenceProjection, 19, 19 },
        { gaPlayerSequenceProjection, 19, 19 }
    }
};

D2AnimSeqTxt gaPlayerSequenceDragonTalon[20] = { // 0x00747D20
    { 0, PLRMODE_KICK, 0, 0, 0 },
    { 0, PLRMODE_KICK, 1, 0, 0 },
    { 0, PLRMODE_KICK, 2, 0, 0 },
    { 0, PLRMODE_KICK, 3, 0, 0 },
    { 0, PLRMODE_KICK, 4, 0, 1 },
    { 0, PLRMODE_KICK, 5, 0, 0 },
    { 0, PLRMODE_KICK, 2, 0, 0 },
    { 0, PLRMODE_KICK, 3, 0, 0 },
    { 0, PLRMODE_KICK, 4, 0, 1 },
    { 0, PLRMODE_KICK, 5, 0, 0 },
    { 0, PLRMODE_KICK, 2, 0, 0 },
    { 0, PLRMODE_KICK, 3, 0, 0 },
    { 0, PLRMODE_KICK, 4, 0, 0 },
    { 0, PLRMODE_KICK, 5, 0, 1 },
    { 0, PLRMODE_KICK, 6, 0, 0 },
    { 0, PLRMODE_KICK, 7, 0, 0 },
    { 0, PLRMODE_KICK, 8, 0, 0 },
    { 0, PLRMODE_KICK, 9, 0, 0 },
    { 0, PLRMODE_KICK, 10, 0, 0 },
    { 0, PLRMODE_KICK, 11, 0, 0 }
};

D2PlayerWeaponSequencesStrc gtPlayerWeaponsSequenceDragonTalon = { // 0x00747D98
    {
        { gaPlayerSequenceDragonTalon, 20, 20 },
        { gaPlayerSequenceDragonTalon, 20, 20 },
        { gaPlayerSequenceDragonTalon, 20, 20 },
        { gaPlayerSequenceDragonTalon, 20, 20 },
        { gaPlayerSequenceDragonTalon, 20, 20 },
        { gaPlayerSequenceDragonTalon, 20, 20 },
        { gaPlayerSequenceDragonTalon, 20, 20 },
        { gaPlayerSequenceDragonTalon, 20, 20 },
        { 0 },
        { 0 },
        { 0 },
        { 0 },
        { gaPlayerSequenceDragonTalon, 20, 20 },
        { gaPlayerSequenceDragonTalon, 20, 20 }
    }
};

D2AnimSeqTxt gaPlayerSequenceArcticBlast[15] = { // 0x00747E40
    { 0, PLRMODE_SPECIAL1, 0, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 1, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 2, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 3, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 4, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 5, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 6, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 7, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 8, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 9, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 9, 0, 1 },
    { 0, PLRMODE_SPECIAL1, 10, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 11, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 12, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 13, 0, 0 }
};

D2PlayerWeaponSequencesStrc gtPlayerWeaponsSequenceArcticBlast = { // 0x00747EA0
    {
        { gaPlayerSequenceArcticBlast, 15, 15 },
        { gaPlayerSequenceArcticBlast, 15, 15 },
        { gaPlayerSequenceArcticBlast, 15, 15 },
        { gaPlayerSequenceArcticBlast, 15, 15 },
        { gaPlayerSequenceArcticBlast, 15, 15 },
        { gaPlayerSequenceArcticBlast, 15, 15 },
        { gaPlayerSequenceArcticBlast, 15, 15 },
        { gaPlayerSequenceArcticBlast, 15, 15 },
        { gaPlayerSequenceArcticBlast, 15, 15 },
        { gaPlayerSequenceArcticBlast, 15, 15 },
        { gaPlayerSequenceArcticBlast, 15, 15 },
        { gaPlayerSequenceArcticBlast, 15, 15 },
        { gaPlayerSequenceArcticBlast, 15, 15 },
        { gaPlayerSequenceArcticBlast, 15, 15 }
    }
};

D2AnimSeqTxt gaPlayerSequenceDragonBreath[17] = { // 0x00747F48
    { 0, PLRMODE_SPECIAL1, 0, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 1, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 2, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 3, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 4, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 5, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 6, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 7, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 8, 0, 1 },
    { 0, PLRMODE_SPECIAL1, 9, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 10, 0, 1 },
    { 0, PLRMODE_SPECIAL1, 11, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 12, 0, 1 },
    { 0, PLRMODE_SPECIAL1, 12, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 13, 0, 1 },
    { 0, PLRMODE_SPECIAL1, 13, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 14, 0, 0 }
};

D2PlayerWeaponSequencesStrc gtPlayerWeaponsSequenceDragonBreath = { // 0x00747FB0
    {
        { gaPlayerSequenceDragonBreath, 17, 17 },
        { gaPlayerSequenceDragonBreath, 17, 17 },
        { gaPlayerSequenceDragonBreath, 17, 17 },
        { gaPlayerSequenceDragonBreath, 17, 17 },
        { gaPlayerSequenceDragonBreath, 17, 17 },
        { gaPlayerSequenceDragonBreath, 17, 17 },
        { gaPlayerSequenceDragonBreath, 17, 17 },
        { 0 },
        { 0 },
        { 0 },
        { 0 },
        { 0 },
        { gaPlayerSequenceDragonBreath, 17, 17 },
        { gaPlayerSequenceDragonBreath, 17, 17 }
    }
};

D2AnimSeqTxt gaPlayerSequenceDragonFlight[23] = { // 0x00748058
    { 0, PLRMODE_CAST, 0, 0, 0 },
    { 0, PLRMODE_CAST, 1, 0, 0 },
    { 0, PLRMODE_CAST, 2, 0, 0 },
    { 0, PLRMODE_CAST, 3, 0, 0 },
    { 0, PLRMODE_CAST, 4, 0, 0 },
    { 0, PLRMODE_CAST, 5, 0, 0 },
    { 0, PLRMODE_CAST, 6, 0, 0 },
    { 0, PLRMODE_CAST, 7, 0, 0 },
    { 0, PLRMODE_CAST, 8, 0, 0 },
    { 0, PLRMODE_CAST, 9, 0, 1 },
    { 0, PLRMODE_KICK, 0, 0, 0 },
    { 0, PLRMODE_KICK, 1, 0, 0 },
    { 0, PLRMODE_KICK, 2, 0, 0 },
    { 0, PLRMODE_KICK, 3, 0, 0 },
    { 0, PLRMODE_KICK, 4, 0, 1 },
    { 0, PLRMODE_KICK, 5, 0, 0 },
    { 0, PLRMODE_KICK, 6, 0, 0 },
    { 0, PLRMODE_KICK, 7, 0, 0 },
    { 0, PLRMODE_KICK, 8, 0, 0 },
    { 0, PLRMODE_KICK, 9, 0, 0 },
    { 0, PLRMODE_KICK, 10, 0, 0 },
    { 0, PLRMODE_KICK, 11, 0, 0 },
    { 0, PLRMODE_KICK, 12, 0, 0 }
};

D2PlayerWeaponSequencesStrc gtPlayerWeaponsSequenceDragonFlight = { // 0x007480E8
    {
        { gaPlayerSequenceDragonFlight, 23, 23 },
        { gaPlayerSequenceDragonFlight, 23, 23 },
        { gaPlayerSequenceDragonFlight, 23, 23 },
        { gaPlayerSequenceDragonFlight, 23, 23 },
        { gaPlayerSequenceDragonFlight, 23, 23 },
        { gaPlayerSequenceDragonFlight, 23, 23 },
        { gaPlayerSequenceDragonFlight, 23, 23 },
        { gaPlayerSequenceDragonFlight, 23, 23 },
        { gaPlayerSequenceDragonFlight, 23, 23 },
        { gaPlayerSequenceDragonFlight, 23, 23 },
        { gaPlayerSequenceDragonFlight, 23, 23 },
        { gaPlayerSequenceDragonFlight, 23, 23 },
        { gaPlayerSequenceDragonFlight, 23, 23 },
        { gaPlayerSequenceDragonFlight, 23, 23 }
    }
};

D2AnimSeqTxt gaPlayerSequenceUnmorph[16] = { // 0x00748190
    { 0, PLRMODE_SPECIAL1, 15, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 14, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 13, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 12, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 11, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 10, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 9, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 8, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 7, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 6, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 5, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 4, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 3, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 2, 0, 1 },
    { 0, PLRMODE_SPECIAL1, 1, 0, 0 },
    { 0, PLRMODE_SPECIAL1, 0, 0, 0 }
};

D2PlayerWeaponSequencesStrc gtPlayerWeaponsSequenceUnmorph = { // 0x007481F0
    {
        { gaPlayerSequenceUnmorph, 16, 16 },
        { gaPlayerSequenceUnmorph, 16, 16 },
        { gaPlayerSequenceUnmorph, 16, 16 },
        { gaPlayerSequenceUnmorph, 16, 16 },
        { gaPlayerSequenceUnmorph, 16, 16 },
        { gaPlayerSequenceUnmorph, 16, 16 },
        { gaPlayerSequenceUnmorph, 16, 16 },
        { gaPlayerSequenceUnmorph, 16, 16 },
        { gaPlayerSequenceUnmorph, 16, 16 },
        { gaPlayerSequenceUnmorph, 16, 16 },
        { gaPlayerSequenceUnmorph, 16, 16 },
        { gaPlayerSequenceUnmorph, 16, 16 },
        { gaPlayerSequenceUnmorph, 16, 16 },
        { gaPlayerSequenceUnmorph, 16, 16 }
    }
};

D2AnimSeqTxt gaPlayerSequenceBladeFury[19] = { // 0x00748298
    { 0, PLRMODE_CAST, 0, 0, 0 },
    { 0, PLRMODE_CAST, 1, 0, 0 },
    { 0, PLRMODE_CAST, 2, 0, 0 },
    { 0, PLRMODE_CAST, 3, 0, 0 },
    { 0, PLRMODE_CAST, 4, 0, 0 },
    { 0, PLRMODE_CAST, 5, 0, 0 },
    { 0, PLRMODE_CAST, 6, 0, 0 },
    { 0, PLRMODE_CAST, 7, 0, 0 },
    { 0, PLRMODE_CAST, 8, 0, 0 },
    { 0, PLRMODE_CAST, 9, 0, 0 },
    { 0, PLRMODE_CAST, 9, 0, 0 },
    { 0, PLRMODE_CAST, 9, 0, 0 },
    { 0, PLRMODE_CAST, 10, 0, 1 },
    { 0, PLRMODE_CAST, 11, 0, 0 },
    { 0, PLRMODE_CAST, 12, 0, 0 },
    { 0, PLRMODE_CAST, 13, 0, 0 },
    { 0, PLRMODE_CAST, 14, 0, 0 },
    { 0, PLRMODE_CAST, 15, 0, 0 },
    { 0, PLRMODE_CAST, 16, 0, 0 }
};

D2PlayerWeaponSequencesStrc gtPlayerWeaponsSequenceBladeFury = { // 0x00748310
    {
        { gaPlayerSequenceBladeFury, 19, 19 },
        { gaPlayerSequenceBladeFury, 19, 19 },
        { gaPlayerSequenceBladeFury, 19, 19 },
        { gaPlayerSequenceBladeFury, 19, 19 },
        { gaPlayerSequenceBladeFury, 19, 19 },
        { gaPlayerSequenceBladeFury, 19, 19 },
        { gaPlayerSequenceBladeFury, 19, 19 },
        { gaPlayerSequenceBladeFury, 19, 19 },
        { gaPlayerSequenceBladeFury, 19, 19 },
        { gaPlayerSequenceBladeFury, 19, 19 },
        { gaPlayerSequenceBladeFury, 19, 19 },
        { gaPlayerSequenceBladeFury, 19, 19 },
        { gaPlayerSequenceBladeFury, 19, 19 },
        { gaPlayerSequenceBladeFury, 19, 19 }
    }
};

D2PlayerWeaponSequencesStrc* gPlayerWeaponsSequenceTable[24] = { // 0x007483B8
    0, &gtPlayerWeaponsSequenceJab, &gtPlayerWeaponsSequenceSacrifice, &gtPlayerWeaponsSequenceChastise,
    &gtPlayerWeaponsSequenceCharge, &gtPlayerWeaponsSequenceDefiance, &gtPlayerWeaponsSequenceInferno, &gtPlayerWeaponsSequenceStrafe,
    &gtPlayerWeaponsSequenceImpale, &gtPlayerWeaponsSequenceFend, &gtPlayerWeaponsSequenceWhirlwind, &gtPlayerWeaponsSequenceDoubleSwing,
    &gtPlayerWeaponsSequenceLightning, &gtPlayerWeaponsSequenceLeap, &gtPlayerWeaponsSequenceLeapAttack, &gtPlayerWeaponsSequenceDoubleThrow,
    &gtPlayerWeaponsSequenceDragonClaw, &gtPlayerWeaponsSequenceProjection, &gtPlayerWeaponsSequenceArcticBlast, &gtPlayerWeaponsSequenceDragonTalon,
    &gtPlayerWeaponsSequenceDragonBreath, &gtPlayerWeaponsSequenceDragonFlight, &gtPlayerWeaponsSequenceUnmorph, &gtPlayerWeaponsSequenceBladeFury
};

const int gWeaponIndexToClassMap[14][2] = { // 0x00748418
    { 0 },
    { 1, 3 },
    { 2, 6 },
    { 3, 2 },
    { 4, 5 },
    { 5, 1 },
    { 6, 7 },
    { 7, 4 },
    { 8, 8 },
    { 9, 9 },
    { 10, 10 },
    { 11, 11 },
    { 12, 12 },
    { 13, 13 }
};

// 0x006632C0
static int DATATBLS_GetWeaponClassIndexFromUnit(D2UnitStrc* pUnit)
{
    int nWeaponClass;
    COMPOSIT_GetWeaponClassId(pUnit, pUnit->pInventory, &nWeaponClass, -1, 1);

    for (int i = 0; i < 14; ++i)
    {
        if (nWeaponClass == gWeaponIndexToClassMap[i][1])
        {
            return gWeaponIndexToClassMap[i][0];
        }
    }

    return -1;
}

// 0x00663310
static D2AnimSeqRecordStrc* DATATBLS_GetSeqRecordFromUnit(D2UnitStrc* pUnit)
{
    D2SkillStrc* pSkill = UNITS_GetUsedSkill(pUnit);
    if (!pSkill)
    {
        return 0;
    }

    int nSequenceNum = SKILLS_GetSeqNumFromSkill(pUnit, pSkill);
    if (nSequenceNum <= 0)
    {
        return 0;
    }

    int nUnitType = 6;
    if (pUnit)
    {
        nUnitType = pUnit->dwUnitType;
    }
    D2AnimSeqRecordStrc* pSeqRecord = 0;
    if (nUnitType == 0)
    {
        D2PlayerWeaponSequencesStrc* pWeaponSequences = gPlayerWeaponsSequenceTable[nSequenceNum];
        int nWClassIndex = DATATBLS_GetWeaponClassIndexFromUnit(pUnit);
        SEQ_ASSERT(nWClassIndex != -1, 1331);
        pSeqRecord = &pWeaponSequences->weaponRecords[nWClassIndex];
    }
    else if (nUnitType == 1 && DATATBLS_GetMonStatsTxtRecord(pUnit == 0 ? -1 : pUnit->dwClassId))
    {
        pSeqRecord = DATATBLS_GetMonSeqTableRecord(nSequenceNum);
    }

    return pSeqRecord;
}

// 0x006633B0
D2AnimSeqTxt* __stdcall DATATBLS_GetMonSeqTxtRecordFromUnit(D2UnitStrc* pUnit)
{
    D2AnimSeqRecordStrc* pSeqRecord = DATATBLS_GetSeqRecordFromUnit(pUnit);
    if (!pSeqRecord)
    {
        return 0;
    }

    return pSeqRecord->pAnimSeqTxtRecord;
}

// 0x006633D0
int __stdcall DATATBLS_GetSeqFramePointsCount(D2UnitStrc* pUnit)
{
    D2AnimSeqRecordStrc* pSeqRecord = DATATBLS_GetSeqRecordFromUnit(pUnit);
    if (!pSeqRecord)
    {
        return 0;
    }

    return pSeqRecord->nSeqFramesCount << 8;
}

// 0x006633F0
int __stdcall DATATBLS_GetSeqFrameCount(D2UnitStrc* pUnit)
{
    D2AnimSeqRecordStrc* pSeqRecord = DATATBLS_GetSeqRecordFromUnit(pUnit);
    if (!pSeqRecord)
    {
        return 0;
    }

    return pSeqRecord->nFramesCount;
}

// 0x00663410
void __stdcall DATATBLS_ComputeSequenceAnimation(D2AnimSeqTxt* pMonSeqTxt, int nTargetFramePoint, int nCurrentFramePoint, unsigned int* pMode, unsigned int* pFrame, int* pDirection, int* pEvent)
{
    if (!pMonSeqTxt)
    {
        *pMode = 0;
        *pFrame = 0;
        *pDirection = 0;
        *pEvent = 0;
        return;
    }

    const D2AnimSeqTxt* pMonSeqTxtRecord = &pMonSeqTxt[nTargetFramePoint >> 8];
    *pMode = pMonSeqTxtRecord->nMode;
    *pFrame = pMonSeqTxtRecord->nFrame;
    *pDirection = pMonSeqTxtRecord->nDir;

    if (nTargetFramePoint == nCurrentFramePoint)
    {
        *pEvent = pMonSeqTxtRecord->nEvent;
        return;
    }

    *pEvent = 0;
    const int nTargetFrame = nTargetFramePoint >> 8;
    int nFrame = (nCurrentFramePoint >> 8) + 1;
    const D2AnimSeqTxt* pRecord = &pMonSeqTxt[nFrame];
    for (; nFrame <= nTargetFrame; ++nFrame, ++pRecord)
    {
        if (pRecord->nEvent)
        {
            *pEvent = pRecord->nEvent;
        }
    }
}

// 0x006634C0
void __stdcall DATATBLS_GetSequenceEvent(D2AnimSeqTxt* pMonSeqTxt, int nSeqFramePoint, int* pEvent)
{
    if (!pMonSeqTxt)
    {
        *pEvent = 0;
        return;
    }

    *pEvent = pMonSeqTxt[nSeqFramePoint >> 8].nEvent;
}
