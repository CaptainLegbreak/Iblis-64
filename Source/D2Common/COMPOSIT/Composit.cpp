#include "D2Common.h"
#include "D2Structs.h"
#include "D2DataTbls.h"
#include "D2Txt.h"
#include "FogApi.h"
#include "D2LanguageNames.h"
#include "D2CommonApi.h"

#define CP_ASSERT(expr, line) if (!(expr)) { FOG_DisplayHalt("", FOG_GetReturnAddress(), line); exit(-1); }
#define COF_PAD 0x20
#define TOKEN_CHAR(c) ((char)(c) == COF_PAD ? 0 : (char)(c))

struct D2InventoryStrc;
struct D2CompositStrc;
struct D2UnitStrc;
struct D2ModeTypeTxt;
struct D2MonStatsTxt;
struct D2DataTablesStrc;


struct D2CompositStrc
{
    union
    {
        int nWeaponClassCode;
        unsigned int code;
    };
    int nWeaponClassId;
};

int __stdcall COMPOSIT_GetWeaponClassCode(D2UnitStrc* pUnit, int nUnitType, int nClass, int nMode, D2InventoryStrc* pInventory, int* pWeaponClassId); // 0x0064F060
extern const D2CompositStrc gaWeaponClassCodeTable[13]; // 0x006EB748
extern "C" const char gszCompositSourceFile[]; // 0x006EB7B0
extern "C" const char gszEmptyAssertText; // 0x006CC837
extern "C" __declspec(noreturn) void __cdecl exit(int nCode); // 0x00681E09

struct D2ModeTypeTxt {char pad[0x20]; unsigned int token;};



extern D2DataTablesStrc* sgptDataTables; // 0x00744304
extern const unsigned int gdwBitMasks[]; // 0x006CE268
D2MonStats2Txt* __fastcall UNITS_GetMonStats2TxtRecordFromMonsterId(int nMonsterId); // 0x00451FE0
extern D2CompositStrc gaCompositPlayerModes[]; // 0x00745900
extern unsigned int gnCompositPlayerModeCount; // 0x00745910
extern D2CompositStrc gaCompositMonsterModes[]; // 0x00745914
extern unsigned int gnCompositMonsterModeCount; // 0x0074591C
extern const char gszCharsDir[]; // 0x006DCC34
extern const char gszMonstersDir[]; // 0x006D6CAC
extern const char gszObjectsDir[]; // 0x006E3628
extern const char gszCofPathFormat[]; // 0x006D6C94
extern const char gszCofTokenFormat[]; // 0x006D5514
extern "C" __declspec(dllimport) int __cdecl wsprintfA(char*,const char*,...); // 0x006CC468
D2ModeTypeTxt* __stdcall DATATBLS_GetPlrModeTypeTxtRecord(int,int); // 0x0065B480
D2ModeTypeTxt* __stdcall DATATBLS_GetMonModeTxtRecord(int,int); // 0x0065B500
D2ModeTypeTxt* __stdcall DATATBLS_GetObjModeTypeTxtRecord(int,int); // 0x0065B570

// 0x0064F020
int __stdcall COMPOSIT_GetWeaponClassIdFromCode(int nWeaponClassCode)
{
    for (int i = 0; i < 13; ++i)
    {
        if (gaWeaponClassCodeTable[i].nWeaponClassCode == nWeaponClassCode)
        {
            return gaWeaponClassCodeTable[i].nWeaponClassId;
        }
    }

    return 0;
}

inline int STATES_IsUnitShapeShiftedInline(D2UnitStrc* pUnit)
{
    if (!pUnit)
    {
        return 0;
    }

    return (pUnit->dwFlagEx >> 3) & 1;
}

unsigned int __stdcall ITEMS_GetWeaponClassCode(D2UnitStrc* pItem); // 0x00628500
unsigned int __stdcall ITEMS_Get2HandWeaponClassCode(D2UnitStrc* hItem); // 0x00628530
unsigned char __stdcall ITEMS_GetComponent(D2UnitStrc* pUnit);                                              // 0x00628660
unsigned short __stdcall ITEMS_GetWeaponClassId(D2UnitStrc* pUnit);                                         // 0x00629FE0
int __stdcall ITEMS_CanBeEquipped(D2UnitStrc* pItem);                                                       // 0x0062A4E0
D2UnitStrc* __stdcall INVENTORY_GetLeftHandWeapon(D2InventoryStrc* pInventory);                             // 0x0063BEF0
int __stdcall INVENTORY_GetWieldType(D2UnitStrc* pUnit, D2InventoryStrc* pInventory);                       // 0x0063D340

static inline D2CharStatsTxt* DATATBLS_GetCharStatsTxtRecord(int nClass)
{
    if (nClass >= 0 && nClass < sgptDataTables->nCharStatsTxtRecordCount)
    {
        return &sgptDataTables->pCharStatsTxt[nClass];
    }
    return 0;
}

#define WEAPONCLASS_HTH 0x20687468
#define WEAPONCLASS_HT2 0x20327468
#define WEAPONCLASS_1SS 0x20737331
#define WEAPONCLASS_1JS 0x20736A31
#define WEAPONCLASS_1JT 0x20746A31
#define WEAPONCLASS_1ST 0x20747331

// 0x0064F060
int __stdcall COMPOSIT_GetWeaponClassCode(D2UnitStrc* pUnit, int nUnitType, int nClass, int nMode, D2InventoryStrc* pInventory, int* pWeaponClassId)
{
    unsigned char nComponent = 0;

    switch (nUnitType)
    {
    case 0:
    {
        D2UnitStrc* pItem = 0;
        if (pInventory)
        {
            pItem = INVENTORY_GetItemFromBodyLoc(pInventory, 4);
            if (pItem && ITEMS_CanBeEquipped(pItem))
            {
                if (pItem->dwUnitType != UNIT_ITEM)
                {
                    return 0;
                }

                nComponent = ITEMS_GetComponent(pItem);
                if (nComponent == 5 || nComponent == 6)
                {
                    goto CheckClass;
                }
            }

            pItem = INVENTORY_GetItemFromBodyLoc(pInventory, 5);
            if (pItem)
            {
                if (!ITEMS_CanBeEquipped(pItem))
                {
                    pItem = 0;
                }
                else
                {
                    nComponent = ITEMS_GetComponent(pItem);
                }
            }
        }

CheckClass:
        D2CharStatsTxt* pCharStatsTxtRecord = DATATBLS_GetCharStatsTxtRecord(nClass);
        if (nMode == 0 || nMode == 0x11 || !pItem || (nComponent != 5 && nComponent != 6))
        {
            *pWeaponClassId = COMPOSIT_GetWeaponClassIdFromCode(pCharStatsTxtRecord->dwBaseWClass);
            return pCharStatsTxtRecord->dwBaseWClass;
        }

        D2UnitStrc* pRightHandItem = INVENTORY_GetItemFromBodyLoc(pInventory, 4);
        if (!ITEMS_CanBeEquipped(pRightHandItem))
        {
            pRightHandItem = 0;
        }

        D2UnitStrc* pLeftHandItem = INVENTORY_GetItemFromBodyLoc(pInventory, 5);
        if (!ITEMS_CanBeEquipped(pLeftHandItem))
        {
            pLeftHandItem = 0;
        }

        if (nClass == 4)
        {
            if (ITEMSIsA(pRightHandItem, 0x2D) && ITEMSIsA(pLeftHandItem, 0x2D))
            {
                D2UnitStrc* pPrimaryWeapon = INVENTORY_GetLeftHandWeapon(pInventory);
                if (!pPrimaryWeapon)
                {
                    INVENTORY_UpdateWeaponGUIDOnInsert(pInventory, pRightHandItem);
                    pPrimaryWeapon = pRightHandItem;
                }

                const int nWeaponClass1 = ITEMS_GetWeaponClassId(pPrimaryWeapon);
                int nWeaponClass2;
                if (pRightHandItem == pPrimaryWeapon)
                {
                    nWeaponClass2 = ITEMS_GetWeaponClassId(pLeftHandItem);
                }
                else
                {
                    nWeaponClass2 = ITEMS_GetWeaponClassId(pRightHandItem);
                }
                if (nWeaponClass1 == 2)
                {
                    if (nWeaponClass2 == 2)
                    {
                        *pWeaponClassId = COMPOSIT_GetWeaponClassIdFromCode(WEAPONCLASS_1SS);
                        return WEAPONCLASS_1SS;
                    }

                    if (nWeaponClass2 == 3)
                    {
                        *pWeaponClassId = COMPOSIT_GetWeaponClassIdFromCode(WEAPONCLASS_1JS);
                        return WEAPONCLASS_1JS;
                    }
                }
                else if (nWeaponClass1 == 3)
                {
                    if (nWeaponClass2 == 3)
                    {
                        *pWeaponClassId = COMPOSIT_GetWeaponClassIdFromCode(WEAPONCLASS_1JT);
                        return WEAPONCLASS_1JT;
                    }

                    if (nWeaponClass2 == 2)
                    {
                        *pWeaponClassId = COMPOSIT_GetWeaponClassIdFromCode(WEAPONCLASS_1ST);
                        return WEAPONCLASS_1ST;
                    }
                }

                *pWeaponClassId = COMPOSIT_GetWeaponClassIdFromCode(WEAPONCLASS_1SS);
                return WEAPONCLASS_1SS;
            }
        }
        else if (nClass == 6)
        {
            if (ITEMSIsA(pRightHandItem, 0x2D) && ITEMSIsA(pLeftHandItem, 0x2D))
            {
                *pWeaponClassId = COMPOSIT_GetWeaponClassIdFromCode(WEAPONCLASS_HT2);
                return WEAPONCLASS_HT2;
            }
        }

        int nWeaponClassCode;
        if (INVENTORY_GetWieldType(pUnit, pInventory) == 2)
        {
            nWeaponClassCode = ITEMS_Get2HandWeaponClassCode(pItem);
        }
        else
        {
            nWeaponClassCode = ITEMS_GetWeaponClassCode(pItem);
        }
        *pWeaponClassId = COMPOSIT_GetWeaponClassIdFromCode(nWeaponClassCode);
        return nWeaponClassCode;
    }
    case 1:
    {
        D2MonStats2Txt* pMonStats2TxtRecord = UNITS_GetMonStats2TxtRecordFromMonsterId(nClass);
        if (!pMonStats2TxtRecord)
        {
            *pWeaponClassId = COMPOSIT_GetWeaponClassIdFromCode(WEAPONCLASS_HTH);
            return WEAPONCLASS_HTH;
        }

        if ((nMode == 0 || nMode == 0xC) && !(pMonStats2TxtRecord->nFlags[16 >> 3] & gdwBitMasks[16 & 7]))
        {
            *pWeaponClassId = COMPOSIT_GetWeaponClassIdFromCode(WEAPONCLASS_HTH);
            return WEAPONCLASS_HTH;
        }

        *pWeaponClassId = COMPOSIT_GetWeaponClassIdFromCode(pMonStats2TxtRecord->dwBaseW);
        return pMonStats2TxtRecord->dwBaseW;
    }
    case 2:
        *pWeaponClassId = COMPOSIT_GetWeaponClassIdFromCode(WEAPONCLASS_HTH);
        return WEAPONCLASS_HTH;
    }

    *pWeaponClassId = 0;
    return 0;
}

// 0x0064F380
int __stdcall COMPOSIT_GetWeaponClassId(D2UnitStrc* pUnit, D2InventoryStrc* pInventory, int* pWeaponClassId, int nAnimMode, int bUseConvertedMode)
{
    if (!pUnit)
    {
        return ' hth';
    }

    int nType = pUnit->dwUnitType;
    int nClass = pUnit->dwClassId;

    if (nAnimMode == -1)
    {
        nAnimMode = UNITS_GetAnimOrSeqMode(pUnit);
    }

    if (STATES_IsUnitShapeShiftedInline(pUnit))
    {
        const int nMode = nAnimMode;
        D2COMMON_11013_ConvertMode(pUnit, &nType, &nClass, &nAnimMode, ".\\COMPOSIT\\Composit.cpp", 566);

        if (!bUseConvertedMode)
        {
            nAnimMode = nMode;
        }
    }

    return COMPOSIT_GetWeaponClassCode(pUnit, nType, nClass, nAnimMode, pInventory, pWeaponClassId);
}

// 0x0064F420
int __stdcall COMPOSIT_IsArmorComponent(int nComponent)
{
    return nComponent == 1 || nComponent == 2 || nComponent == 3 || nComponent == 4 || nComponent == 8 || nComponent == 9;
}

// 0x0064F460
int __stdcall COMPOSIT_IsWeaponBowOrXBow(D2UnitStrc* pUnit)
{
    int nWeaponClassId = 0;
    int nMode = -1;

    D2InventoryStrc* pInventory = pUnit->pInventory;
    int nType = pUnit->dwUnitType;
    int nClass = pUnit->dwClassId;
    nMode = UNITS_GetAnimOrSeqMode(pUnit);

    if (STATES_IsUnitShapeShiftedInline(pUnit))
    {
        D2COMMON_11013_ConvertMode(pUnit, &nType, &nClass, &nMode, ".\\COMPOSIT\\Composit.cpp", 566);
    }

    COMPOSIT_GetWeaponClassCode(pUnit, nType, nClass, nMode, pInventory, &nWeaponClassId);

    return nWeaponClassId == 1 || nWeaponClassId == 7;
}

// 0x0064F500
unsigned int __stdcall COMPOSIT_GetArmorTypeFromComponent(int eComponent, unsigned char* pArmorComponents)
{
    CP_ASSERT(eComponent < 16, 613);

    switch (eComponent)
    {
    case 1:
        return pArmorComponents[2];

    case 2:
        return pArmorComponents[3];

    case 3:
        return pArmorComponents[0];

    case 4:
        return pArmorComponents[1];

    case 8:
        return pArmorComponents[4];

    case 9:
        return pArmorComponents[5];

    default:
        FOG_DisplayHalt("", FOG_GetReturnAddress(), 628);
        exit(-1);
    }
}

inline D2MonStatsTxt* DATATBLS_GetMonStatsTxtRecord(int id) {if(id>=0 && id<sgptDataTables->nMonStatsTxtRecordCount)return &sgptDataTables->pMonStatsTxt[id];return 0;}

static __forceinline void COMPOSIT_FormatPathInto(char* path,unsigned int classCode,unsigned int modeCode,int* weapon,const char* prefix,int full,char* w,char* c,char* m) {
 w[0]=TOKEN_CHAR(((char*)weapon)[0]);
 w[1]=TOKEN_CHAR(((char*)weapon)[1]);
 w[2]=TOKEN_CHAR(((char*)weapon)[2]);
 w[3]=0;
 c[0]=TOKEN_CHAR(((char*)&classCode)[0]);
 c[1]=TOKEN_CHAR(((char*)&classCode)[1]);
 c[2]=TOKEN_CHAR(((char*)&classCode)[2]);
 c[3]=0;
 m[0]=TOKEN_CHAR(((char*)&modeCode)[0]);
 m[1]=TOKEN_CHAR(((char*)&modeCode)[1]);
 m[2]=TOKEN_CHAR(((char*)&modeCode)[2]);
 m[3]=0;
 if(full)wsprintfA(path,"%s\\%s\\COF\\%s%s%s.COF",prefix,c,c,m,w);else wsprintfA(path,"%s%s%s",c,m,w);
}

// 0x0064F5B0
void __stdcall D2Common_10884_COMPOSIT_unk(D2UnitStrc* unit,int cls,int mode,int type,D2InventoryStrc* inv,char* path,int* weapon,int full,int determine) {
 unsigned int clsCode;
 unsigned int modeCode;
 char wo[4],co[4],mo[4];
 switch(type){
 case 0:{
  char w[4],c[4],m[4];
  clsCode=DATATBLS_GetPlrModeTypeTxtRecord(cls,0)->token;
  modeCode=DATATBLS_GetPlrModeTypeTxtRecord(mode,1)->token;
  if(determine){if(mode && mode!=17){int weaponId;*weapon=COMPOSIT_GetWeaponClassCode(unit,0,cls,mode,inv,&weaponId);}else *weapon=0x20687468;}
  for(unsigned int i=0;i<gnCompositPlayerModeCount;++i)if(mode==gaCompositPlayerModes[i].nWeaponClassId)modeCode=gaCompositPlayerModes[i].code;
  if(mode==11 && *weapon!=0x20736831 && *weapon!=0x20746831 && *weapon!=0x20736A31 && *weapon!=0x20746A31 && *weapon!=0x20737331 && *weapon!=0x20747331)*weapon=0x20687468;
  COMPOSIT_FormatPathInto(path,clsCode,modeCode,weapon,"DATA\\GLOBAL\\CHARS",full,w,c,m);return;
 }
 case 1:{
  char w[4],c[4],m[4];
  D2MonStatsTxt* record=DATATBLS_GetMonStatsTxtRecord(cls);if(!record)return;
  clsCode=record->dwCode;
  modeCode=DATATBLS_GetMonModeTxtRecord(mode,1)->token;
  if(mode && mode!=12){int weaponId;*weapon=COMPOSIT_GetWeaponClassCode(unit,1,cls,mode,inv,&weaponId);}
  else{if(MONSTERREGION_CheckMonStats2Flag(cls,16)){int weaponId;*weapon=COMPOSIT_GetWeaponClassCode(unit,1,cls,mode,inv,&weaponId);}else *weapon=0x20687468;}
  for(unsigned int i=0;i<gnCompositMonsterModeCount;++i)if(mode==gaCompositMonsterModes[i].nWeaponClassId)modeCode=gaCompositMonsterModes[i].code;
  COMPOSIT_FormatPathInto(path,clsCode,modeCode,weapon,gszMonstersDir,full,w,c,m);return;
 }
 case 2:
  clsCode=DATATBLS_GetObjModeTypeTxtRecord(cls,0)->token;
  modeCode=DATATBLS_GetObjModeTypeTxtRecord(mode,1)->token;
  {int weaponId;*weapon=COMPOSIT_GetWeaponClassCode(unit,2,cls,mode,inv,&weaponId);}
  break;
 default:
  return;
 }
 COMPOSIT_FormatPathInto(path,clsCode,modeCode,weapon,gszObjectsDir,full,wo,co,mo);
}

// 0x0064FA00
void __stdcall D2Common_10885_COMPOSIT_unk(D2UnitStrc* hUnit, char* szPath, int* pWeaponClassCode, int bAddPathPrefix, int determine, D2InventoryStrc* pInventory, int nAnimMode)
{
    int nClass;
    int nType;
    int nMode;

    D2_ASSERT(hUnit, 262);

    nType = hUnit->dwUnitType;
    nClass = hUnit->dwClassId;
    nMode = UNITS_GetAnimOrSeqMode(hUnit);

    D2COMMON_11013_ConvertMode(hUnit, &nType, &nClass, &nMode, ".\\COMPOSIT\\Composit.cpp", 268);

    if (nAnimMode == -1)
    {
        nAnimMode = nMode;
    }

    D2Common_10884_COMPOSIT_unk(hUnit, nClass, nAnimMode, nType, pInventory, szPath, pWeaponClassCode, bAddPathPrefix, determine);
}

extern const char gszObjectsDir[20] = "DATA\\GLOBAL\\OBJECTS"; // 0x006E3628

extern const D2CompositStrc gaWeaponClassCodeTable[13] = {
    { 544434225, 2 },
    { 544499761, 3 },
    { 544698210, 1 },
    { 544434226, 5 },
    { 544499762, 6 },
    { 544434737, 8 },
    { 544500273, 9 },
    { 544437041, 10 },
    { 544502577, 11 },
    { 543585395, 4 },
    { 544694904, 7 },
    { 540111976, 12 },
    { 540177512, 13 }
}; // 0x006EB748

extern D2CompositStrc gaCompositPlayerModes[2] = {
    { 0x20206867, 18 },
    { 0x20206867, 19 }
}; // 0x00745900

extern unsigned int gnCompositPlayerModeCount = 2; // 0x00745910

extern D2CompositStrc gaCompositMonsterModes[1] = { { 0x20206867, 13 } }; // 0x00745914

extern unsigned int gnCompositMonsterModeCount = 1; // 0x0074591C
