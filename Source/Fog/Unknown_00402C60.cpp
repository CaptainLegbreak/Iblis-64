#include "Fog.h"
#include "D2CrashTypes.h"


extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject); // 0x006CC134

extern "C" size_t __cdecl strlen(const char* szString);
#ifndef D2_SIZE_T
#define D2_SIZE_T unsigned int
#endif
extern "C" void __cdecl qsort(void* pBase, D2_SIZE_T nCount, D2_SIZE_T nSize, int (__cdecl* pfCompare)(const void*, const void*)); // 0x00685B50
static void ERRORMANAGER_InitModuleList(D2CrashModuleListStrc* pList); // 0x00402FE0
static bool ERRORMANAGER_EnumModulesToolhelp(void* pContext); // 0x00404DC0
static bool ERRORMANAGER_EnumModules(D2CrashModuleListStrc* pList); // 0x00404F20

// 0x00402C60
static void ERRORMANAGER_FormatModule(char* szOut, const D2CrashModuleStrc* pModule)
{
    char szGuid[0x28];
    char szVersion[0x10];
    *szOut = 0;
    szVersion[0] = 0;
    if (pModule->nVersion > 0)
    {
        _snprintf_s(szVersion, 0x10, -1, " %8x", pModule->nVersion);
    }
    _snprintf_s(szGuid, 0x28, -1, "{%08x-%04x-%04x-%02x%02x%02x%02x%02x%02x%02x%02x}", pModule->tGuid.Data1, pModule->tGuid.Data2, pModule->tGuid.Data3,
        pModule->tGuid.Data4[0], pModule->tGuid.Data4[1], pModule->tGuid.Data4[2], pModule->tGuid.Data4[3],
        pModule->tGuid.Data4[4], pModule->tGuid.Data4[5], pModule->tGuid.Data4[6], pModule->tGuid.Data4[7]);
    _snprintf_s(szOut, 0x400, -1, "DBG-MODULE<%p %08x \"%s\" \"%s\" %u %s %u %u%s>", pModule->pBase, pModule->nSize, pModule->szName, pModule->szPath,
        pModule->nTimeStamp, szGuid, pModule->nAge, pModule->nTimeDateStamp, szVersion);
}

static bool ERRORMANAGER_EnumModulesToolhelp(void* pContext)
{
    void* hSnapshot = CreateToolhelp32Snapshot(8, 0);
    if (hSnapshot == (void*)-1)
    {
        return false;
    }
    D2ModuleEntry32Strc tEntry;
    tEntry.dwSize = 0x428;
    if (Module32FirstW(hSnapshot, &tEntry))
    {
        do
        {
            if (!tEntry.modBaseAddr->ERRORMANAGER_VisitModule(pContext, tEntry.szModule, -1))
            {
                break;
            }
            tEntry.dwSize = 0x428;
        } while (Module32NextW(hSnapshot, &tEntry));
    }
    CloseHandle(hSnapshot);
    return true;
}

// 0x00404F20
static inline bool ERRORMANAGER_EnumModules(D2CrashModuleListStrc* pList)
{
    bool bResult = ERRORMANAGER_EnumModulesPsapi(pList);
    if (!bResult)
    {
        bResult = ERRORMANAGER_EnumModulesToolhelp(pList);
        if (!bResult)
        {
            return ERRORMANAGER_EnumLoadedModules(pList);
        }
    }
    return bResult;
}

// 0x00402EE0
void __fastcall ERRORMANAGER_DumpModules(D2CrashPrintFn pfnPrint, void* pContext)
{
    D2CrashModuleListStrc tList;
    char szLine[0x400];
    ERRORMANAGER_InitModuleList(&tList);
    tList.nCount = 0;
    ERRORMANAGER_EnumModules(&tList);
    qsort(tList.aModules, tList.nCount, sizeof(D2CrashModuleStrc), ERRORMANAGER_CompareUInt);
    for (unsigned int i = 0; i < tList.nCount; i++)
    {
        ERRORMANAGER_FormatModule(szLine, &tList.aModules[i]);
        const size_t nLength = strlen(szLine);
        if (nLength >= 0x3FF)
        {
            szLine[0x3FE] = '\n';
            szLine[0x3FF] = 0;
        }
        else
        {
            szLine[nLength] = '\n';
            szLine[nLength + 1] = 0;
        }
        pfnPrint(pContext, szLine);
    }
}

static void ERRORMANAGER_InitModuleList(D2CrashModuleListStrc* pList)
{
    D2CrashModuleStrc* pModule = pList->aModules;
    for (int i = 0xFF; i >= 0; i--)
    {
        pModule->pBase = 0;
        pModule->nSize = 0;
        pModule->nTimeStamp = 0;
        pModule->tGuid.Data1 = 0;
        pModule->tGuid.Data2 = 0;
        pModule->tGuid.Data3 = 0;
        *(unsigned long*)&pModule->tGuid.Data4[0] = 0;
        *(unsigned long*)&pModule->tGuid.Data4[4] = 0;
        pModule->nAge = 0;
        pModule->nTimeDateStamp = 0;
        pModule->nVersion = 0;
        pModule->szName[0] = 0;
        pModule->szPath[0] = 0;
        pModule++;
    }
}
