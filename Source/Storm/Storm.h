#include "D2Structs.h"
#pragma once

struct D2BitmapInfoStrc;
struct D2GfxBufferFuncsStrc;
struct D2ModuleEntry32Strc;
namespace Storm { namespace SFile { struct ARCHIVEREC; } }
using Storm::SFile::ARCHIVEREC;
struct D2SystemTimeStrc;
struct D2ThreadContextStrc;
struct D2SystemInfoStrc;
struct _iobuf;
struct z_stream;

__declspec(noreturn) void __cdecl D3DCORE_ThrowAtlException(long error); // 0x006B1A30
bool __fastcall ERRORMANAGER_EnumLoadedModules(void* pContext); // 0x00404E60
extern "C" __declspec(dllimport) int __stdcall FindClose(void* hFindFile); // 0x006CC1C4
extern "C" __declspec(dllimport) int __stdcall FlushFileBuffers(void* hFile); // 0x006CC328
extern "C" __declspec(dllimport) int __stdcall FreeLibrary(void* hModule); // 0x006CC14C
extern "C" __declspec(dllimport) int __stdcall FreeResource(void* hResData); // 0x006CC2FC
extern "C" __declspec(dllimport) int __stdcall GetComputerNameA(char* szBuffer, unsigned long* pnSize); // 0x006CC1D8
extern "C" __declspec(dllimport) int __stdcall GetThreadContext(void* hThread, D2ThreadContextStrc* pContext); // 0x006CC234
extern "C" __declspec(dllimport) int __stdcall IsBadReadPtr(const void* lp, unsigned int ucb); // 0x006CC238
extern "C" __declspec(dllimport) int __stdcall IsBadStringPtrA(const char* lpsz, unsigned int ucchMax); // 0x006CC2D0
extern "C" __declspec(dllimport) int __stdcall MultiByteToWideChar(unsigned int nCodePage, unsigned long dwFlags, const char* szSource, int nSource, wchar_t* wszDest, int nDest); // 0x006CC29C
extern "C" __declspec(dllimport) int __stdcall UnmapViewOfFile(const void* pView); // 0x006CC2F8
extern "C" __declspec(dllimport) int __stdcall WideCharToMultiByte(unsigned int nCodePage, unsigned long dwFlags, const wchar_t* wszSource, int nSource, char* szDest, int nDest, const char* szDefaultChar, int* pbUsedDefaultChar); // 0x006CC194
extern "C" __declspec(dllimport) int __stdcall lstrlenA(const char* sz); // 0x006CC154
extern "C" __declspec(dllimport) long __stdcall InterlockedDecrement(long* pValue); // 0x006CC204
extern "C" __declspec(dllimport) long __stdcall InterlockedIncrement(long* pValue); // 0x006CC208
extern "C" __declspec(dllimport) long __stdcall RegSetValueExA(void* hKey, const char* szValueName, unsigned long nReserved, unsigned long dwType, const unsigned char* pData, unsigned long cbData); // 0x006CC034
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(); // 0x006CC20C
extern "C" __declspec(dllimport) unsigned long __stdcall GetFileAttributesA(const char* szFileName); // 0x006CC1B0
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError(); // 0x006CC1B4
extern "C" __declspec(dllimport) unsigned long __stdcall ResumeThread(void* hThread); // 0x006CC28C
extern "C" __declspec(dllimport) unsigned long __stdcall SizeofResource(void* hModule, void* hResInfo); // 0x006CC300
extern "C" __declspec(dllimport) unsigned long __stdcall SuspendThread(void* hThread); // 0x006CC288
extern "C" __declspec(dllimport) void __stdcall GetLocalTime(D2SystemTimeStrc* pSystemTime); // 0x006CC1D4
extern "C" __declspec(dllimport) void __stdcall RtlCaptureContext(D2ThreadContextStrc* pContext); // 0x006CC290
extern "C" __declspec(dllimport) void* __stdcall CreateFileMappingA(void* hFile, void* pAttributes, unsigned long nProtect, unsigned long nSizeHigh, unsigned long nSizeLow, const char* szName); // 0x006CC314
extern "C" __declspec(dllimport) void* __stdcall FindResourceA(void* hModule, const char* szName, const char* szType); // 0x006CC30C
extern "C" __declspec(dllimport) void* __stdcall GetCurrentProcess(); // 0x006CC13C
extern "C" __declspec(dllimport) void* __stdcall GetModuleHandleA(const char* szModuleName); // 0x006CC198
extern "C" __declspec(dllimport) void* __stdcall GetProcAddress(void* hModule, const char* szProcName); // 0x006CC148
extern "C" __declspec(dllimport) void* __stdcall GetProcessHeap(); // 0x006CC31C
extern "C" __declspec(dllimport) void* __stdcall LoadLibraryA(const char* szLibFileName); // 0x006CC144
extern "C" __declspec(dllimport) void* __stdcall LoadLibraryW(const wchar_t* szFileName); // 0x006CC294
extern "C" __declspec(dllimport) void* __stdcall LoadResource(void* hModule, void* hResInfo); // 0x006CC308
extern "C" __declspec(dllimport) void* __stdcall LockResource(void* hResData); // 0x006CC304
extern "C" __declspec(dllimport) void* __stdcall MapViewOfFile(void* hMapping, unsigned long nAccess, unsigned long nOffsetHigh, unsigned long nOffsetLow, unsigned long nBytes); // 0x006CC310
extern "C" __declspec(dllimport) void* __stdcall OpenThread(unsigned long dwDesiredAccess, int bInheritHandle, unsigned long dwThreadId); // 0x006CC27C
extern "C" char* __cdecl _fullpath(char* szAbsPath, const char* szRelPath, unsigned int nMaxLength); // 0x006867F7
extern "C" char* __cdecl strpbrk(const char* szString, const char* szCharSet); // 0x00686990
extern "C" char* __cdecl strrchr(const char* szString, int nChar); // 0x00682990
extern "C" const char gszAdvapi32[]; // 0x006CCA1C
extern "C" const char gszBackslash_006FF9B8[]; // 0x006FF9B8
extern "C" const char gszBlockTableKey[]; // 0x006CF1C8
extern "C" const char gszCryptAcquireContextA[]; // 0x006CF174
extern "C" const char gszCryptContainer[]; // 0x006CF0A8
extern "C" const char gszCryptCreateHash[]; // 0x006CF164
extern "C" const char gszCryptDestroyHash[]; // 0x006CF150
extern "C" const char gszCryptDestroyKey[]; // 0x006CF140
extern "C" const char gszCryptHashData[]; // 0x006CF130
extern "C" const char gszCryptImportKey[]; // 0x006CF120
extern "C" const char gszCryptProvider[]; // 0x006CF0B8
extern "C" const char gszCryptReleaseContext[]; // 0x006CF10C
extern "C" const char gszCryptSignHashA[]; // 0x006CF0FC
extern "C" const char gszCryptVerifySignatureA[]; // 0x006CF0E4
extern "C" const char gszDelete_006CC824[]; // 0x006CC824
extern "C" const char gszDot[]; // 0x006CCAD8
extern "C" const char gszDriveRoot[]; // 0x006CF09C
extern "C" const char gszHashTableKey[]; // 0x006CF1D8
extern "C" const char gszKeyResourceType[]; // 0x006CF0A0
extern "C" const char gszNew[]; // 0x006CC82C
extern "C" const char gszPathJoinFormat[]; // 0x006CE200
extern "C" const char gszSEvtCpp[]; // 0x006D0224
extern "C" const char gszSLogNewline[]; // 0x006CFF08
extern "C" const char gszSignatureName[]; // 0x006CF18C
extern "C" const char gszSpace[]; // 0x006FFC44
extern "C" const char gszUncPrefix[]; // 0x006CF098
extern "C" int __cdecl _snprintf_s(char* szBuffer, unsigned int nSizeOfBuffer, unsigned int nCount, const char* szFormat, ...); // 0x006824CB
#ifndef D2_SIZE_T
#define D2_SIZE_T unsigned int
#endif
extern "C" int __cdecl _strnicmp(const char* szString1, const char* szString2, D2_SIZE_T nCount); // 0x00686040
extern "C" int __cdecl atexit(void (__cdecl* callback)()); // 0x00683824
extern "C" int __cdecl fclose(_iobuf* pFile); // 0x00681FDC
extern "C" int __cdecl sprintf(char* szDest, const char* szFormat, ...); // 0x006823FD
extern "C" int __cdecl toupper(int nChar); // 0x00685385
extern "C" int __stdcall Module32FirstW(void* hSnapshot, D2ModuleEntry32Strc* pEntry); // 0x006B15AE
extern "C" int __stdcall Module32NextW(void* hSnapshot, D2ModuleEntry32Strc* pEntry); // 0x006B15B4
extern "C" int gfSStrInitialized; // 0x007788DC
extern "C" void* __cdecl memmove(void* pDst, const void* pSrc, D2_SIZE_T nSize); // 0x00683840
extern "C" void* __stdcall CreateToolhelp32Snapshot(unsigned long dwFlags, unsigned long dwProcessId); // 0x006B1446
extern bool gbSymInitialized; // 0x0098A6B0
extern char gszTypeNameChar[]; // 0x0070888C
extern char gszTypeNameUChar[]; // 0x00708880
extern char gszTypeNameUInt[]; // 0x00708874
extern const char gszEmptyString[]; // 0x006CC837
extern const char gszSBmpSource[]; // 0x006FCC58
extern const char gszBREAKCMDTypeName[]; // 0x007088D8
extern const int gaADPCMIndexTable_006CFCB8[]; // 0x006CFCB8
extern const int gaADPCMStepTable_006CFD38[]; // 0x006CFD38
extern const unsigned char gCharacterClass[]; // 0x0074C5C8
extern const unsigned short gawTranslateTable[]; // 0x006FCFC0
extern const unsigned short gawDosTranslateTable[]; // 0x006FD1C0
extern const unsigned short gawTranslateTable_006FCFC0[]; // 0x006FCFC0
extern int gbAlignReads_007790A4; // 0x007790A4
extern int gbRenderPaused; // 0x007C9144
extern void* ghRenderWindow; // 0x007C9140
extern int gnAutomapHeight; // 0x007A521C
extern int gnScreenWidth; // 0x0071146C
extern int gnRenderWidth; // 0x007C9138
extern int gnValueA_0070834C; // 0x0070834C
extern int gnValue_00708350; // 0x00708350
extern long gnErrorLockUsers_0070841C; // 0x0070841C
extern unsigned char gLevelFilesCriticalSection[]; // 0x0096D610
extern unsigned char gnPlatform_0077905E; // 0x0077905E
extern const unsigned int gdwBitMasks[]; // 0x006CE268
extern unsigned int gdwSStrScanWord; // 0x007788D8
extern unsigned int gnReadRate_0077904C; // 0x0077904C
extern unsigned int gnReadUnit_00708348; // 0x00708348
extern unsigned long gdwRenderFlags; // 0x0096F3A8
extern unsigned short gwLocale_0077905C; // 0x0077905C
extern void* ghDbgHelp; // 0x0098A680
extern void* ghProcess; // 0x0074C6F0
extern "C" int __fastcall deflate(z_stream* strm, int flush); // 0x00428C60
int __stdcall GetCmdIndex(const char* s); // 0x00405570
unsigned long __stdcall SFileSetFilePointer(void* hFile, long lDistanceToMove, long* plDistanceToMoveHigh, unsigned long dwMoveMethod); // 0x004165A0
void __stdcall SErrSetLastError(unsigned int); // 0x0041C340
extern "C" void __stdcall SMemZero(void* pLocation, unsigned int nLength); // 0x0041D300

#define D2_ASSERT(expr, line) if (!(expr)) { FOG_DisplayHalt("", FOG_GetReturnAddress(), line); exit(-1); }

#define D2_MIN(a, b) ((a) < (b) ? (a) : (b))

// Storm's assertion in a release build: the condition is not checked, the compiler is told it holds
#define SASSERT(expr) __assume(expr)
#define INVALID_FILE_HANDLE ((void*)-1)
#define OFFSET(T,F) ((unsigned int)&(((T*)0)->F))
#include "SValidate.h"
#define _INTSIZEOF(n) ((sizeof(n) + sizeof(int) - 1) & ~(sizeof(int) - 1))
#define va_start(ap, v) (ap = (va_list)&v + _INTSIZEOF(v))

typedef char* va_list;

typedef unsigned char BOOLEAN;

struct D2AdpcmHeaderStrc
{
    unsigned char nZero;
    unsigned char nShift;
};

struct D2BitmapInfoStrc
{
    unsigned int biSize;
    int biWidth;
    int biHeight;
    unsigned short biPlanes;
    unsigned short biBitCount;
    unsigned int biCompression;
    unsigned int biSizeImage;
    int biXPelsPerMeter;
    int biYPelsPerMeter;
    unsigned int biClrUsed;
    unsigned int biClrImportant;
    unsigned int bmiColors[256];
};

struct D2ChatStormBaseArrayAStrc
{
    unsigned int m_alloc;
    unsigned int m_count;
    void* m_data;

    D2ChatStormBaseArrayAStrc();
    unsigned int IGNORELIST_GetStringSlotArrayCount();
};

struct D2ChatStormBaseArrayBStrc
{
    unsigned int m_alloc;
    unsigned int m_count;
    void* m_data;

    D2ChatStormBaseArrayBStrc();
    unsigned int IGNORELIST_GetMappingSlotArrayCount();
};

struct D2ChatStormCtorLinkStrc
{
    D2ChatStormCtorLinkStrc* m_prevlink;
    char* m_next;

    D2ChatStormCtorLinkStrc()
    {
        m_prevlink = 0;
        m_next = 0;
    }
};

struct D2ChatStormLinkStrc
{
    D2ChatStormLinkStrc* m_prevlink;
    char* m_next;

    D2ChatStormLinkStrc* NextLink(int nLinkOffset)
    {
        if ((int)m_next < 0)
            return (D2ChatStormLinkStrc*)~(unsigned int)m_next;
        if (nLinkOffset < 0)
            nLinkOffset = (char*)this - m_prevlink->m_next;
        return (D2ChatStormLinkStrc*)(m_next + nLinkOffset);
    }
    char* MaskNext()
    {
        return (char*)((((int)m_next <= 0) - 1) & (int)m_next);
    }
    void Unlink()
    {
        if (m_prevlink)
        {
            NextLink(-1)->m_prevlink = m_prevlink;
            m_prevlink->m_next = m_next;
            m_prevlink = 0;
            m_next = 0;
        }
    }
    bool IGNORELIST_IsLinkLinked();
    char* sub_0060E1A0_Next();
    char* sub_0060E240_Next();
    void sub_0060E3B0_Unlink();
    void sub_0060E400_Unlink();
    void sub_0060E690_Unlink();
    void sub_0060E760_Unlink();
};

struct D2ChatStormListAStrc
{
    int m_linkoffset;
    D2ChatStormLinkStrc m_terminator;

    void InitializeTerminator()
    {
        m_terminator.m_prevlink = &m_terminator;
        m_terminator.m_next = (char*)~(unsigned int)&m_terminator;
    }
    void IGNORELIST_InitStringListTerminator();
    char* IGNORELIST_GetStringListHead();
    void IGNORELIST_ResetStringList();
};

struct D2ChatStormHashTableStrc
{
    void* m_pVTable;
    D2ChatStormListAStrc m_fulllist;

    char* IGNORELIST_GetStringTableHead();
};

struct D2ChatStormLinkAStrc
{
    D2ChatStormLinkAStrc* m_prevlink;
    char* m_next;

    D2ChatStormLinkAStrc();
};

struct D2ChatStormLinkBStrc
{
    D2ChatStormLinkBStrc* m_prevlink;
    char* m_next;

    D2ChatStormLinkBStrc();
};

struct D2ChatStormListBStrc
{
    int m_linkoffset;
    D2ChatStormLinkStrc m_terminator;

    void InitializeTerminator()
    {
        m_terminator.m_prevlink = &m_terminator;
        m_terminator.m_next = (char*)~(unsigned int)&m_terminator;
    }
    void IGNORELIST_InitMappingListTerminator();
    char* IGNORELIST_GetMappingListHead();
    void IGNORELIST_ResetMappingList();
};

struct D2ChatStormListCStrc
{
    int m_linkoffset;
    D2ChatStormCtorLinkStrc m_terminator;

    D2ChatStormListCStrc();
};

struct D2ChatStormListDStrc
{
    int m_linkoffset;
    D2ChatStormCtorLinkStrc m_terminator;

    D2ChatStormListDStrc();
};

struct D2ChatStormListEStrc
{
    int m_linkoffset;
    D2ChatStormCtorLinkStrc m_terminator;

    D2ChatStormListEStrc();
};

struct D2ChatStormNodeStrc
{
    unsigned int m_hashval;
    D2ChatStormLinkStrc m_linktoslot;
    D2ChatStormLinkStrc m_linktofull;
    char* m_key;

    char* IGNORELIST_GetStringEntryKey();
};

struct D2CommonMappingEntryNodeBaseStrc
{
    unsigned int m_hashval;
    D2ChatStormLinkStrc m_linktoslot;
    D2ChatStormLinkStrc m_linktofull;
    char* m_key;

    ~D2CommonMappingEntryNodeBaseStrc();
};

struct D2CommonMappingEntryNodeStrc : D2CommonMappingEntryNodeBaseStrc
{
    void* pMapped;

    ~D2CommonMappingEntryNodeStrc();
};

struct D2CommonStormHashTableAStrc
{
    void IGNORELIST_InternalClearStringTable(int bWarn);
    void IGNORELIST_ClearStringTable();
};

struct D2CommonStormSlotLinkStrc
{
    D2CommonStormSlotLinkStrc* m_prevlink;
    char* m_next;

    ~D2CommonStormSlotLinkStrc()
    {
        Unlink();
    }
    D2CommonStormSlotLinkStrc* NextLink(int nLinkOffset)
    {
        if ((int)m_next < 0)
            return (D2CommonStormSlotLinkStrc*)~(unsigned int)m_next;
        if (nLinkOffset < 0)
            nLinkOffset = (char*)this - m_prevlink->m_next;
        return (D2CommonStormSlotLinkStrc*)(m_next + nLinkOffset);
    }
    void Unlink()
    {
        if (m_prevlink)
        {
            NextLink(-1)->m_prevlink = m_prevlink;
            m_prevlink->m_next = m_next;
            m_prevlink = 0;
            m_next = 0;
        }
    }
};

struct D2CommonStormSlotListAStrc
{
    int m_linkoffset;
    D2CommonStormSlotLinkStrc m_terminator;

    ~D2CommonStormSlotListAStrc();
    void UnlinkAll();
};

struct D2CommonStormSlotListBStrc
{
    int m_linkoffset;
    D2CommonStormSlotLinkStrc m_terminator;

    ~D2CommonStormSlotListBStrc();
    void UnlinkAll();
};

struct D2CommonStringEntryNodeStrc
{
    unsigned int m_hashval;
    D2ChatStormLinkStrc m_linktoslot;
    D2ChatStormLinkStrc m_linktofull;
    char* m_key;

    ~D2CommonStringEntryNodeStrc();
    void IGNORELIST_DestroyStringEntryNode();
};

typedef void (__fastcall* D2CrashPrintFn)(void* pContext, const char* szText);

typedef int (__stdcall* D2CryptAcquireContextFn)(unsigned int*, const char*, const char*, unsigned int, unsigned int);

typedef int (__stdcall* D2CryptCreateHashFn)(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int*);

typedef int (__stdcall* D2CryptDestroyFn)(unsigned int);

typedef int (__stdcall* D2CryptHashDataFn)(unsigned int, const unsigned char*, unsigned int, unsigned int);

typedef int (__stdcall* D2CryptImportKeyFn)(unsigned int, const void*, unsigned int, unsigned int, unsigned int, unsigned int*);

typedef int (__stdcall* D2CryptReleaseContextFn)(unsigned int, unsigned int);

typedef int (__stdcall* D2CryptSignHashFn)(unsigned int, unsigned int, const char*, unsigned int, unsigned char*, unsigned int*);

typedef int (__stdcall* D2CryptVerifySignatureFn)(unsigned int, const unsigned char*, unsigned int, unsigned int, const char*, unsigned int);

struct D2CvNb10Strc
{
    unsigned long dwCvSignature;
    unsigned long dwOffset;
    unsigned long dwSignature;
    unsigned long dwAge;
    char szPdbName[4];
};

struct D2Field14Strc
{
    char unk0x00[0x14];
    int nField14;
};

struct D2GfxBufferFuncsStrc
{
    void (__fastcall* pfnSetBuffer)(void* pBits, int nWidth, int nHeight, int);
};

struct D2ImageDataDirStrc
{
    unsigned long VirtualAddress;
    unsigned long Size;
};

struct D2ImageDebugDirStrc
{
    unsigned long Characteristics;
    unsigned long TimeDateStamp;
    unsigned short MajorVersion;
    unsigned short MinorVersion;
    unsigned long Type;
    unsigned long SizeOfData;
    unsigned long AddressOfRawData;
    unsigned long PointerToRawData;
};

struct D2ImageDosHeaderStrc
{
    unsigned short e_magic;
    unsigned short e_unk02[25];
    unsigned short e_res2[4];
    long e_lfanew;
};

struct D2ImageFileHeaderStrc
{
    unsigned short Machine;
    unsigned short NumberOfSections;
    unsigned long TimeDateStamp;
    unsigned long PointerToSymbolTable;
    unsigned long NumberOfSymbols;
    unsigned short SizeOfOptionalHeader;
    unsigned short Characteristics;
};

struct D2ImageOptionalHeaderStrc
{
    unsigned short Magic;
    unsigned char unk0x02[0x36];
    unsigned long SizeOfImage;
    unsigned char unk0x3C[0x20];
    unsigned long NumberOfRvaAndSizes;
    D2ImageDataDirStrc DataDirectory[16];
};

struct D2ImageNtHeadersStrc
{
    unsigned long Signature;
    D2ImageFileHeaderStrc FileHeader;
    D2ImageOptionalHeaderStrc OptionalHeader;
};

struct D2ImageOptionalHeader64Strc
{
    unsigned short Magic;
    unsigned char unk0x02[0x6A];
    unsigned long NumberOfRvaAndSizes;
    D2ImageDataDirStrc DataDirectory[16];
};



struct D2ModuleStrc
{
    bool ERRORMANAGER_VisitModule(void* pContext, const wchar_t* wszName, int nNameLength);                 // 0x00404AB0
};

struct D2ModuleEntry32Strc
{
    unsigned long dwSize;
    unsigned long th32ModuleID;
    unsigned long th32ProcessID;
    unsigned long GlblcntUsage;
    unsigned long ProccntUsage;
    D2ModuleStrc* modBaseAddr;
    unsigned long modBaseSize;
    void* hModule;
    wchar_t szModule[256];
    wchar_t szExePath[260];
};

struct D2PsapiModuleInfoStrc
{
    D2ModuleStrc* lpBaseOfDll;
    unsigned long SizeOfImage;
    void* EntryPoint;
};

struct D2SCompLinkStrc
{
    D2SCompLinkStrc* m_prevlink;
    char* m_next;

    D2SCompLinkStrc* NextLink(int nLinkOffset)
    {
        if ((int)m_next < 0)
            return (D2SCompLinkStrc*)~(unsigned int)m_next;
        if (nLinkOffset < 0)
            nLinkOffset = (char*)this - m_prevlink->m_next;
        return (D2SCompLinkStrc*)(m_next + nLinkOffset);
    }
    void Unlink()
    {
        if (m_prevlink)
        {
            NextLink(-1)->m_prevlink = m_prevlink;
            m_prevlink->m_next = m_next;
            m_prevlink = 0;
            m_next = 0;
        }
    }
};

#include "SMemDetails.h"

struct D2Storm408ElemStrc
{
    char unk0x00[0x408];
};

struct D2Storm416A90Strc
{
    char pad00[0x14C];
    int n14C;
    int n150;
};

struct D2StormArray408Strc
{
    unsigned int m_alloc;
    unsigned int m_count;
    D2Storm408ElemStrc* m_data;
    unsigned int m_chunk;

    D2StormArray408Strc* sub_0051D2C0_InitBase();
    unsigned int CalcChunkSize(unsigned int nCount);
    void sub_0051D570_FreeData();
    void ReallocData(unsigned int nCount);
    void sub_0051D670_FreeData();
    D2StormArray408Strc* sub_0051D690_Init();
    void sub_0051D6A0_Clear();
    D2StormArray408Strc* sub_0051D720_Init();
    void sub_0051D730_FreeData();
    D2Storm408ElemStrc* sub_0051D7A0_New();
    void ReserveInline(unsigned int nCount, int bRound);
};

struct D2StormCryptFuncsStrc
{
    int (__stdcall* pfnAcquireContext)(unsigned int* phProv, const char* szContainer, const char* szProvider, unsigned int nProvType, unsigned int nFlags);
    int (__stdcall* pfnCreateHash)(unsigned int hProv, unsigned int nAlgId, unsigned int hKey, unsigned int nFlags, unsigned int* phHash);
    int (__stdcall* pfnDestroyHash)(unsigned int hHash);
    int (__stdcall* pfnDestroyKey)(unsigned int hKey);
    int (__stdcall* pfnHashData)(unsigned int hHash, const unsigned char* pData, unsigned int nSize, unsigned int nFlags);
    int (__stdcall* pfnImportKey)(unsigned int hProv, const void* pKey, unsigned int nSize, unsigned int hPubKey, unsigned int nFlags, unsigned int* phKey);
    int (__stdcall* pfnReleaseContext)(unsigned int hProv, unsigned int nFlags);
    int (__stdcall* pfnSignHash)(unsigned int hHash, unsigned int nKeySpec, const char* szDesc, unsigned int nFlags, unsigned char* pSig, unsigned int* pnSigLen);
    int (__stdcall* pfnVerifySignature)(unsigned int hHash, const unsigned char* pSig, unsigned int nSigLen, unsigned int hKey, const char* szDesc, unsigned int nFlags);

};

struct D2StormHuffLinkSlotStrc
{
    int nData[3];
};

struct D2StormMsgSourceStrc
{
    unsigned short wFacility;
    void* hModule;
    D2StormMsgSourceStrc* pNext;
};

struct D2StormRequestCallbackStrc
{
    void (__stdcall* pfnDone)(unsigned int nSize, unsigned char* pEnd, D2StormRequestCallbackStrc* pCallback);
};

struct D2StormRequestLinkStrc
{
    D2StormRequestLinkStrc* m_prevlink;
    char* m_next;

    D2StormRequestLinkStrc* NextLink(int nLinkOffset)
    {
        if ((int)m_next < 0)
            return (D2StormRequestLinkStrc*)~(unsigned int)m_next;
        if (nLinkOffset < 0)
            nLinkOffset = (char*)this - m_prevlink->m_next;
        return (D2StormRequestLinkStrc*)(m_next + nLinkOffset);
    }
    void Unlink()
    {
        if (m_prevlink)
        {
            NextLink(-1)->m_prevlink = m_prevlink;
            m_prevlink->m_next = m_next;
            m_prevlink = 0;
            m_next = 0;
        }
    }
};

struct D2StormSignatureKeyStrc
{
    const char* szResourceName;
    unsigned int nResult;
};

#include "D2Win32Types.h"

typedef int (__stdcall* EnumProcessModulesFn)(void* hProcess, void** phModules, unsigned long nSize, unsigned long* pnNeeded);

typedef unsigned long (__stdcall* GetModuleBaseNameWFn)(void* hProcess, void* hModule, wchar_t* wszName, unsigned long nSize);

typedef int (__stdcall* GetModuleInformationFn)(void* hProcess, void* hModule, D2PsapiModuleInfoStrc* pInfo, unsigned long nSize);

typedef void (__stdcall* SEVTHANDLER)(void* pData);

typedef int (__stdcall* SymCleanupFn)(void* hProcess);

struct D2SLogStrc
{
    void* hLog;
    D2SLogStrc* pNext;
    void* hFile;
    unsigned long nUsed;
    unsigned long nPended;
    int indent;
    int bTimestamp;
    char szBuffer[0x10000];
};

typedef void* (__fastcall* alloc_func)(void* opaque, unsigned int items, unsigned int size);

struct code
{
    unsigned char op;
    unsigned char bits;
    unsigned short val;
};

typedef void (__fastcall* free_func)(void* opaque, void* address);

#ifndef D2_SIZE_T
#define D2_SIZE_T unsigned int
#endif
typedef D2_SIZE_T size_t;

struct D2StormBigStrc;
void __cdecl SMemInitialize(); // 0x00411CD0
extern "C" int __stdcall SMemFree(void* pMemory, const char* szFile, int nLine, unsigned int dwFlags); // 0x00412650
char* __stdcall SStrChrR(const char* szString, char nChar); // 0x004134D0
unsigned int __stdcall SStrCopy(char* dest,const char* source,unsigned int limit); // 0x004135D0
unsigned int __stdcall SStrLen(const char* szString); // 0x00413750
unsigned int __stdcall SStrPack(char* dest, const char* source, unsigned int limit); // 0x00413800
extern "C" int __cdecl SStrPrintf(char* szDest, unsigned int nMaxCount, const char* szFormat, ...); // 0x00413A40
double __cdecl sub_00414260_PowInt(double x, int nExp); // 0x00414260
extern "C" void __cdecl SStrInitialize(); // 0x00414360
int __stdcall SRegLoadValue(const char* szKeyName, const char* szValueName, unsigned int nFlags, unsigned long* pValue); // 0x00414F10
int __stdcall SFileGetFileSize(void* hFile, unsigned int* pdwFileSizeHigh); // 0x00416370
int __stdcall SFileCloseFile(void* hFile); // 0x004198D0
int __stdcall SFileOpenFile(const char* szFileName, void** phFile); // 0x00419980
int __stdcall SFileReadFile(void* hFile, void* pBuffer, int nToRead, int* pnRead, void* pOverlapped); // 0x0041B050
void* __fastcall StormGetInstance(); // 0x0041BEF0
void __stdcall SErrReportResourceLeak(const char* szName); // 0x0041D1E0
int __stdcall SMemCmp(void* pLocation1, void* pLocation2, unsigned int nSize); // 0x0041D200
void __stdcall SMemFill(void* pLocation, unsigned int nLength, unsigned char nFillWith); // 0x0041D2C0
void __cdecl SLogInitialize(); // 0x00420040
void __stdcall SBigNew(D2StormBigStrc** ppBig); // 0x00423950
void __stdcall SBigDel(D2StormBigStrc* pBig); // 0x00424E40
void __stdcall SBigFromBinary(D2StormBigStrc* pBig, const void* pData, unsigned int nSize); // 0x00423850
