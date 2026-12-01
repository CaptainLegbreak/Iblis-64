#include "D2BnCryptTypes.h"

void __fastcall IDEA_ExpandKey(const D2IdeaUserKeyStrc* pUserKey, D2IdeaKeyScheduleStrc* pSchedule); // 0x00524360
void __fastcall IDEA_InvertKey(const unsigned short* pEK, unsigned short* pDK);                    // 0x005243E0

D2IdeaKeyScheduleStrc gaIdeaKeySchedules[3];                                                      // 0x00882878

// 0x00524780
void __fastcall IDEA_SetKey(int nIndex, int bEncrypt, const D2IdeaUserKeyStrc* pUserKey)
{
    D2IdeaUserKeyStrc tUserKey = *pUserKey;
    if (bEncrypt)
    {
        IDEA_ExpandKey(&tUserKey, &gaIdeaKeySchedules[nIndex]);
    }
    else
    {
        D2IdeaKeyScheduleStrc tTemp;
        IDEA_ExpandKey(&tUserKey, &tTemp);
        IDEA_InvertKey(tTemp.aKey, gaIdeaKeySchedules[nIndex].aKey);
    }
}
