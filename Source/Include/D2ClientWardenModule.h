#pragma once
// Client: a loaded Warden module (its image, size and import count, the object its entry point 1 creates) and that
// object's interface; the module image's header, section and import records. WardenModule's allocator carries WardenClient.cpp's file name and lines.

#include "D2Check.h"
#include "StormApi2.h"

struct WardenSectionStrc
{
    unsigned int dwRva;
    unsigned int dwSize;
    unsigned int dwProtect;
};

struct WardenHeaderStrc
{
    unsigned int dwImageSize;
    unsigned int unk0x04;
    unsigned int dwRelocOffset;
    unsigned int nRelocCount;
    unsigned int dwExportOffset;
    unsigned int nExportCount;
    unsigned int nExportBase;
    unsigned int dwImportOffset;
    unsigned int nImportCount;
    unsigned int nSections;
};

struct WardenRawModuleStrc
{
    WardenHeaderStrc tHeader;
    WardenSectionStrc aSections[1];
};

struct WardenImportStrc
{
    unsigned int dwNameOffset;
    unsigned int dwThunkOffset;
};

struct D2ClientSlotObjStrc
{
    virtual void Slot0(int* pValue, int nSize);
    virtual void Slot1();
    virtual void Slot2(int nArg1, int nArg2, int* pOut);
    virtual void Slot3(int nArg);
};

namespace NWardenClient
{
struct Library;
}

typedef D2ClientSlotObjStrc* (__fastcall* WARDENCREATEFN)(NWardenClient::Library* pIface);

class WardenModule
{
public:
    WardenModule();
    ~WardenModule(); // 0x004E06A0
#ifndef D2_SIZE_T
#define D2_SIZE_T unsigned int
#endif
    void* operator new(D2_SIZE_T nSize)
    {
        return SMemAlloc(nSize, ".\\WARDEN\\WardenClient.cpp", 0x10D, 0);
    }
    void operator delete(void* pMemory)
    {
        SMemFree(pMemory, ".\\WARDEN\\WardenClient.cpp", 0x117, 0);
    }
    bool sub_004E0730_Load(void* pData, int nSize); // 0x004E0730
    void* GetEntry(int nOrdinal); // 0x004E0700

    void* pImage; // 0x00
    unsigned int dwImageSize; // 0x04
    int nImports; // 0x08
    D2ClientSlotObjStrc* pObj; // 0x0C
    WARDENCREATEFN pfnCreate; // 0x10
};
D2_CHECK_SIZE(WardenModule, 0x14);
