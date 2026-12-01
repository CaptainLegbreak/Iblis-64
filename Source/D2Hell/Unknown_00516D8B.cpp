#include "D2Hell.h"
#include "D2Win32System.h"
#include "D2Win32StartupInfo.h"
#include "D2StormLink.h"
#include "D2SysTypes.h"
#include "D2Win32Base.h"
#include "D2Win32Guid.h"
#include "StormApi2.h"
#include "D2ClientApi.h"

extern "C" void* __cdecl memset(void* pDst, int nValue, unsigned int nSize);                                // 0x00681EF0
extern "C" __declspec(dllimport) int __stdcall CreateProcessA(const char* szApplicationName, char* szCommandLine, void* pProcessAttributes, void* pThreadAttributes, int bInheritHandles, unsigned long dwCreationFlags, void* pEnvironment, const char* szCurrentDirectory, D2StartupInfoAStrc* pStartupInfo, D2ProcessInformationStrc* pProcessInformation); // 0x006CC33C
// 0x00516D8B
bool __fastcall FAULT_RunSurvey(const char* szExePath) {
 D2ProcessInformationStrc process;
 D2StartupInfoAStrc startup;
 startup.cb=sizeof(startup);
 memset((char*)&startup+4,0,sizeof(startup)-4);
 if(!CreateProcessA(szExePath,0,0,0,0,0,0,0,&startup,&process)) return false;
 CloseHandle(process.hProcess);
 CloseHandle(process.hThread);
 return true;
}

int __fastcall FAULT_VerifyFileTrust(const char* szPath); // 0x00517AD6
bool __fastcall FAULT_GetSignerOrganization(const char* szFilePath, char* szName, int nNameSize); // 0x00517C30
int __cdecl sub_00686040_Compare(const void* pA, const void* pB, unsigned int nSize); // 0x00686040
extern const char* gpReference; // 0x0072F9F0

// 0x00516DE1
bool __fastcall FAULT_CanRunSurvey(const char* szExePath)
{
    char szBuffer[0x200];
    if (FAULT_VerifyFileTrust(szExePath))
    {
        return false;
    }
    bool bResult = FAULT_GetSignerOrganization(szExePath, szBuffer, sizeof(szBuffer));
    if (bResult)
    {
        bResult = sub_00686040_Compare(szBuffer, gpReference, sizeof(szBuffer)) == 0;
    }
    return bResult;
}
