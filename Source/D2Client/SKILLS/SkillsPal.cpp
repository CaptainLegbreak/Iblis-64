#include "D2LanguageNames.h"

#include "D2StateIds.h"
#include "D2GameTypes.h"
#include "D2StatIds.h"
#include "D2Client.h"
#include "D2ClientFuncs.h"
#include "D2Structs.h"
#include "D2DataTbls.h"
#include "D2Txt.h"
#include "D2CommonApi.h"
#include "D2CommonApi2.h"
#include "D2GfxApi.h"
#include "D2CommonApi3.h"
#include "D2GameApi.h"
#include "D2ClientApi.h"
#include "D2ClientDecls.h"
struct D2CharStatsTxt;

struct D2GameStrc;
void __stdcall PATH_SetVelocity(D2DynamicPathStrc* pDynamicPath, int nVelocity, const char* szFile, int nLine); // 0x00648690
static inline int UNITS_GetUnitTypeChecked(D2UnitStrc* pUnit)
{
    if (pUnit)
    {
        return pUnit->dwUnitType;
    }
    return 6;
}

static inline int UNITS_GetUnitIdChecked(D2UnitStrc* pUnit)
{
    if (pUnit)
    {
        return pUnit->dwUnitId;
    }
    return -1;
}

inline D2SkillsTxt* SKILLS_GetSkillsTxtRecord(int nSkillId) {
    if (nSkillId >= 0 && nSkillId < sgptDataTables->nSkillsTxtRecordCount)
        return &sgptDataTables->pSkillsTxt[nSkillId];
    return 0;
}

// 0x004C9990
void __fastcall SKILLSPAL_DrawMotionTrail(D2UnitStrc* pUnit, int nArg, int bReverse)
{
    D2SkillStrc* pSkill = UNITS_GetUsedSkill(pUnit);
    if (!pSkill)
    {
        return;
    }

    const int nClientX = UNITS_GetClientCoordX(pUnit);
    const int nClientY = UNITS_GetClientCoordY(pUnit);
    int nVelocityX = 0;
    int nVelocityY = 0;
    PATH_GetClientCoordsVelocity(pUnit, &nVelocityX, &nVelocityY);

    if (bReverse)
    {
        if (nVelocityY < 0)
        {
            return;
        }
    }
    else if (nVelocityY >= 0)
    {
        return;
    }

    const int nAbsX = nVelocityX < 0 ? -nVelocityX : nVelocityX;
    const int nAbsY = nVelocityY < 0 ? -nVelocityY : nVelocityY;
    int nLength;
    if (nAbsX > nAbsY)
    {
        nLength = (nAbsY + 2 * nAbsX) / 2;
    }
    else
    {
        nLength = (nAbsX + 2 * nAbsY) / 2;
    }
    if (!nLength)
    {
        nLength = 1;
    }

    const int nStepX = 15 * nVelocityX / nLength;
    const int nStepY = 15 * nVelocityY / nLength;
    const int bPerspective = D2GFX_CheckPerspective();
    const int nStartFrame = pUnit->nSeqCurrentFramePrecise >> 8;
    int nFrame = nStartFrame;
    const int nCount = SKILLS_GetParam3(pSkill);
    for (int i = 0; i < nCount; ++i)
    {
        int nX = 0;
        int nY = 0;
        --nFrame;
        if (nFrame < 0)
        {
            nFrame += 8;
        }
        pUnit->nSeqCurrentFramePrecise = nFrame << 8;

        if (bPerspective)
        {
            SCALE_ScalePerspectivePosition(UNITS_GetPrecisionX(pUnit), UNITS_GetPrecisionY(pUnit), 0x60, &nX, &nY, 0);
            nX += PLAYER_GetScreenOffsetX();
            nY += PLAYER_GetScreenOffsetY();
        }
        else
        {
            nX = nClientX;
            nY = nClientY;
        }

        if (bReverse)
        {
            nX -= (nCount - i) * nStepX;
            nY -= (nCount - i) * nStepY;
        }
        else
        {
            nX -= (i + 1) * nStepX;
            nY -= (i + 1) * nStepY;
        }

        GFX_DrawUnit(pUnit, nArg, nX, nY, 1, 0);
    }

    pUnit->nSeqCurrentFramePrecise = nStartFrame << 8;
}

// 0x004C9B40
int __fastcall SKILLSPAL_StartCharge(D2UnitStrc* pUnit,int nSkillId,int nSkillLevel)
{
 D2SkillStrc* pSkill=UNITS_GetUsedSkill(pUnit);
 if(!pSkill)return 0;
 D2SkillsTxt* pRecord=SKILLS_GetSkillsTxtRecord(nSkillId);
 if(!pRecord)return 0;
 if(SKILLS_GetSkillIdFromSkill(pSkill,".\\SKILLS\\SkillsPal.cpp",0x176)==nSkillId && pUnit==CUNIT_GetPlayerUnit() && (SKILLS_GetFlags(pSkill)&1))return 0;
 D2DynamicPathStrc* pPath=pUnit->pDynamicPath;
 if(!pPath)return 0;
 D2UnitStrc* pTarget=CUNIT_GetPathTargetUnit(pUnit);
 if(UNITS_GetUnitTypeChecked(pUnit)==0 && pTarget && UNITS_IsInMeleeRange(pUnit,pTarget,0))return SKILLS_RaiseTargetUnitEvent(pUnit,pTarget);
 if(UNITS_GetUnitTypeChecked(pUnit)==0){
  if(pRecord->wDoSoundA>0)SOUNDINST_PlaySound(pRecord->wDoSoundA,pUnit,0,0,0);
 }else if(UNITS_GetUnitTypeChecked(pUnit)==1){
  int sound=SKILLDESC_GetMonSkillSound(pUnit,nSkillId);
  if(sound>0)SOUNDINST_PlaySound(sound,pUnit,0,0,0);
 }
 if(pTarget){
  if(!STATES_CheckState(pTarget,STATE_UNINTERRUPTABLE)){
   SKILLS_SetParam1(pSkill,UNITS_GetUnitTypeChecked(pTarget));
   SKILLS_SetParam2(pSkill,UNITS_GetUnitIdChecked(pTarget));
  }else{SKILLS_SetParam1(pSkill,6);SKILLS_SetParam2(pSkill,0);}
 }else{SKILLS_SetParam1(pSkill,6);SKILLS_SetParam2(pSkill,0);}
 int nVelocity=256;
 SKILLS_SetParam4(pSkill,7);
 if(UNITS_GetUnitTypeChecked(pUnit)==0){
  D2CharStatsTxt* rec=INV_GetCharStatsTxtRecord(pUnit->dwClassId);
  if(rec)nVelocity=rec->nRunSpeed<<8;
 }else{
  int id=pUnit->dwClassId;
  D2MonStatsTxt* rec=DATATBLS_GetMonStatsTxtRecord(id);
  if(rec){
   nVelocity=rec->nRun<<8;
   if(id==211)SKILLS_SetParam4(pSkill,15);
   PATH_SetNewDistance(pPath,30);
  }
 }
 int bonus=STATLIST_UnitGetStatValue(pUnit,STAT_VELOCITYPERCENT,0);
 if(bonus<=50)bonus=50;
 PATH_SetVelocity(pPath,DATATBLS_ApplyRatio(nVelocity,SKILLS_GetFirstSkillParam(nSkillId)+bonus,100),".\\SKILLS\\SkillsPal.cpp",0x1ca);
 PATH_CalculatePath(pPath,pUnit,0);
 if(pTarget)CUNIT_SetPathTargetToTargetUnit(pUnit,1);
 SKILLS_SetFlags(pSkill,0x1001);
 SKILLS_SetParam3(pSkill,0);
 SKILLS_AttachMoveSkillEndList(pUnit);
 return 1;
}


