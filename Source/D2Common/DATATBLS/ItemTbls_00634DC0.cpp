// A piece of ItemTbls.cpp (0x00631430-0x00639CC0), kept as its own file because the join doesn't build equal.
// DATATBLS_LoadSets_SetItemsTxt keeps the repeated table constants (field types 19 and 25,
// &sgtDataTables.pPropertiesLinker, DATATBLS_ItemParamLinker) in registers, and which register each gets follows
// the order in which the function's string literals were first seen (docs/declaration-order.md). In ItemTbls.cpp the
// literals it shares with the earlier loaders ("index", "version", the file name) already exist, and no count ahead
// of the function makes it equal there; here it is equal at one count in 64, so nothing may be declared or removed
// ahead of the function without building this unit.
#include "D2Common.h"
#include "D2CommonInternal.h"
#include "D2DataTbls.h"
#include "D2Records.h"
#include "D2SetsTxt.h"
#include "FogApi2.h"

struct Unicode;
typedef void* HD2ARCHIVE;

extern D2DataTablesStrc sgtDataTables; // 0x0096BC30
// Unused since the assert macros pass "": one of the names the count ahead of the function needs (see above).
extern "C" const char gszEmptyAssertText; // 0x006CC837

short __stdcall STRTABLE_FindString(const char* szReference, const Unicode** ppUnicode); // 0x00524D30
extern "C" const char* __cdecl FOG_GetReturnAddress(); // 0x00408090
extern "C" void __cdecl FOG_DisplayHalt(const char* szText, const char* szFile, int nLine); // 0x00408A60
extern "C" __declspec(noreturn) void __cdecl exit(int nCode); // 0x00681E09

// 0x00634DC0
void __fastcall DATATBLS_LoadSets_SetItemsTxt(HD2ARCHIVE hArchive)
{
    D2BinFieldStrc pSetsTbl[] =
    {
        { "index", 17, 0, 0, &sgtDataTables.pSetsLinker },
        { "name", 22, 0, 2, (void*)DATATBLS_GetStringIdFromReferenceString },
        { "version", 3, 0, 4, 0 },
        { "pcode2a", 19, 0, 16, &sgtDataTables.pPropertiesLinker },
        { "pparam2a", 25, 0, 20, (void*)DATATBLS_ItemParamLinker },
        { "pmin2a", 2, 0, 24, 0 },
        { "pmax2a", 2, 0, 28, 0 },
        { "pcode2b", 19, 0, 32, &sgtDataTables.pPropertiesLinker },
        { "pparam2b", 25, 0, 36, (void*)DATATBLS_ItemParamLinker },
        { "pmin2b", 2, 0, 40, 0 },
        { "pmax2b", 2, 0, 44, 0 },
        { "pcode3a", 19, 0, 48, &sgtDataTables.pPropertiesLinker },
        { "pparam3a", 25, 0, 52, (void*)DATATBLS_ItemParamLinker },
        { "pmin3a", 2, 0, 56, 0 },
        { "pmax3a", 2, 0, 60, 0 },
        { "pcode3b", 19, 0, 64, &sgtDataTables.pPropertiesLinker },
        { "pparam3b", 25, 0, 68, (void*)DATATBLS_ItemParamLinker },
        { "pmin3b", 2, 0, 72, 0 },
        { "pmax3b", 2, 0, 76, 0 },
        { "pcode4a", 19, 0, 80, &sgtDataTables.pPropertiesLinker },
        { "pparam4a", 25, 0, 84, (void*)DATATBLS_ItemParamLinker },
        { "pmin4a", 2, 0, 88, 0 },
        { "pmax4a", 2, 0, 92, 0 },
        { "pcode4b", 19, 0, 96, &sgtDataTables.pPropertiesLinker },
        { "pparam4b", 25, 0, 100, (void*)DATATBLS_ItemParamLinker },
        { "pmin4b", 2, 0, 104, 0 },
        { "pmax4b", 2, 0, 108, 0 },
        { "pcode5a", 19, 0, 112, &sgtDataTables.pPropertiesLinker },
        { "pparam5a", 25, 0, 116, (void*)DATATBLS_ItemParamLinker },
        { "pmin5a", 2, 0, 120, 0 },
        { "pmax5a", 2, 0, 124, 0 },
        { "pcode5b", 19, 0, 128, &sgtDataTables.pPropertiesLinker },
        { "pparam5b", 25, 0, 132, (void*)DATATBLS_ItemParamLinker },
        { "pmin5b", 2, 0, 136, 0 },
        { "pmax5b", 2, 0, 140, 0 },
        { "fcode1", 19, 0, 144, &sgtDataTables.pPropertiesLinker },
        { "fparam1", 25, 0, 148, (void*)DATATBLS_ItemParamLinker },
        { "fmin1", 2, 0, 152, 0 },
        { "fmax1", 2, 0, 156, 0 },
        { "fcode2", 19, 0, 160, &sgtDataTables.pPropertiesLinker },
        { "fparam2", 25, 0, 164, (void*)DATATBLS_ItemParamLinker },
        { "fmin2", 2, 0, 168, 0 },
        { "fmax2", 2, 0, 172, 0 },
        { "fcode3", 19, 0, 176, &sgtDataTables.pPropertiesLinker },
        { "fparam3", 25, 0, 180, (void*)DATATBLS_ItemParamLinker },
        { "fmin3", 2, 0, 184, 0 },
        { "fmax3", 2, 0, 188, 0 },
        { "fcode4", 19, 0, 192, &sgtDataTables.pPropertiesLinker },
        { "fparam4", 25, 0, 196, (void*)DATATBLS_ItemParamLinker },
        { "fmin4", 2, 0, 200, 0 },
        { "fmax4", 2, 0, 204, 0 },
        { "fcode5", 19, 0, 208, &sgtDataTables.pPropertiesLinker },
        { "fparam5", 25, 0, 212, (void*)DATATBLS_ItemParamLinker },
        { "fmin5", 2, 0, 216, 0 },
        { "fmax5", 2, 0, 220, 0 },
        { "fcode6", 19, 0, 224, &sgtDataTables.pPropertiesLinker },
        { "fparam6", 25, 0, 228, (void*)DATATBLS_ItemParamLinker },
        { "fmin6", 2, 0, 232, 0 },
        { "fmax6", 2, 0, 236, 0 },
        { "fcode7", 19, 0, 240, &sgtDataTables.pPropertiesLinker },
        { "fparam7", 25, 0, 244, (void*)DATATBLS_ItemParamLinker },
        { "fmin7", 2, 0, 248, 0 },
        { "fmax7", 2, 0, 252, 0 },
        { "fcode8", 19, 0, 256, &sgtDataTables.pPropertiesLinker },
        { "fparam8", 25, 0, 260, (void*)DATATBLS_ItemParamLinker },
        { "fmin8", 2, 0, 264, 0 },
        { "fmax8", 2, 0, 268, 0 },
        { "end", 0, 0, 0, 0 },
    };

    sgtDataTables.pSetsLinker = FOG_AllocLinker(".\\DATATBLS\\ItemTbls.cpp", 1010);
    sgtDataTables.pSetsTxt = (D2SetsTxt*)DATATBLS_CompileTxt(hArchive, "sets", pSetsTbl, &sgtDataTables.nSetsTxtRecordCount, sizeof(D2SetsTxt));
    ITEM_ASSERT(sgtDataTables.nSetsTxtRecordCount < 32767, 1012);

    D2BinFieldStrc pSetItemsTbl[] =
    {
        { "index", 1, 31, 2, 0 },
        { "item", 9, 0, 40, 0 },
        { "set", 20, 0, 44, &sgtDataTables.pSetsLinker },
        { "lvl", 3, 0, 48, 0 },
        { "lvl req", 3, 0, 50, 0 },
        { "rarity", 2, 0, 52, 0 },
        { "cost mult", 2, 0, 56, 0 },
        { "cost add", 2, 0, 60, 0 },
        { "chrtransform", 13, 0, 64, &sgtDataTables.pColorsLinker },
        { "invtransform", 13, 0, 65, &sgtDataTables.pColorsLinker },
        { "flippyfile", 1, 31, 66, 0 },
        { "invfile", 1, 31, 98, 0 },
        { "dropsound", 20, 0, 130, &sgtDataTables.pSoundsLinker },
        { "dropsfxframe", 4, 0, 134, 0 },
        { "usesound", 20, 0, 132, &sgtDataTables.pSoundsLinker },
        { "add func", 4, 0, 135, 0 },
        { "prop1", 19, 0, 136, &sgtDataTables.pPropertiesLinker },
        { "par1", 25, 0, 140, (void*)DATATBLS_ItemParamLinker },
        { "min1", 2, 0, 144, 0 },
        { "max1", 2, 0, 148, 0 },
        { "prop2", 19, 0, 152, &sgtDataTables.pPropertiesLinker },
        { "par2", 25, 0, 156, (void*)DATATBLS_ItemParamLinker },
        { "min2", 2, 0, 160, 0 },
        { "max2", 2, 0, 164, 0 },
        { "prop3", 19, 0, 168, &sgtDataTables.pPropertiesLinker },
        { "par3", 25, 0, 172, (void*)DATATBLS_ItemParamLinker },
        { "min3", 2, 0, 176, 0 },
        { "max3", 2, 0, 180, 0 },
        { "prop4", 19, 0, 184, &sgtDataTables.pPropertiesLinker },
        { "par4", 25, 0, 188, (void*)DATATBLS_ItemParamLinker },
        { "min4", 2, 0, 192, 0 },
        { "max4", 2, 0, 196, 0 },
        { "prop5", 19, 0, 200, &sgtDataTables.pPropertiesLinker },
        { "par5", 25, 0, 204, (void*)DATATBLS_ItemParamLinker },
        { "min5", 2, 0, 208, 0 },
        { "max5", 2, 0, 212, 0 },
        { "prop6", 19, 0, 216, &sgtDataTables.pPropertiesLinker },
        { "par6", 25, 0, 220, (void*)DATATBLS_ItemParamLinker },
        { "min6", 2, 0, 224, 0 },
        { "max6", 2, 0, 228, 0 },
        { "prop7", 19, 0, 232, &sgtDataTables.pPropertiesLinker },
        { "par7", 25, 0, 236, (void*)DATATBLS_ItemParamLinker },
        { "min7", 2, 0, 240, 0 },
        { "max7", 2, 0, 244, 0 },
        { "prop8", 19, 0, 248, &sgtDataTables.pPropertiesLinker },
        { "par8", 25, 0, 252, (void*)DATATBLS_ItemParamLinker },
        { "min8", 2, 0, 256, 0 },
        { "max8", 2, 0, 260, 0 },
        { "prop9", 19, 0, 264, &sgtDataTables.pPropertiesLinker },
        { "par9", 25, 0, 268, (void*)DATATBLS_ItemParamLinker },
        { "min9", 2, 0, 272, 0 },
        { "max9", 2, 0, 276, 0 },
        { "aprop1a", 19, 0, 280, &sgtDataTables.pPropertiesLinker },
        { "apar1a", 25, 0, 284, (void*)DATATBLS_ItemParamLinker },
        { "amin1a", 2, 0, 288, 0 },
        { "amax1a", 2, 0, 292, 0 },
        { "aprop1b", 19, 0, 296, &sgtDataTables.pPropertiesLinker },
        { "apar1b", 25, 0, 300, (void*)DATATBLS_ItemParamLinker },
        { "amin1b", 2, 0, 304, 0 },
        { "amax1b", 2, 0, 308, 0 },
        { "aprop2a", 19, 0, 312, &sgtDataTables.pPropertiesLinker },
        { "apar2a", 25, 0, 316, (void*)DATATBLS_ItemParamLinker },
        { "amin2a", 2, 0, 320, 0 },
        { "amax2a", 2, 0, 324, 0 },
        { "aprop2b", 19, 0, 328, &sgtDataTables.pPropertiesLinker },
        { "apar2b", 25, 0, 332, (void*)DATATBLS_ItemParamLinker },
        { "amin2b", 2, 0, 336, 0 },
        { "amax2b", 2, 0, 340, 0 },
        { "aprop3a", 19, 0, 344, &sgtDataTables.pPropertiesLinker },
        { "apar3a", 25, 0, 348, (void*)DATATBLS_ItemParamLinker },
        { "amin3a", 2, 0, 352, 0 },
        { "amax3a", 2, 0, 356, 0 },
        { "aprop3b", 19, 0, 360, &sgtDataTables.pPropertiesLinker },
        { "apar3b", 25, 0, 364, (void*)DATATBLS_ItemParamLinker },
        { "amin3b", 2, 0, 368, 0 },
        { "amax3b", 2, 0, 372, 0 },
        { "aprop4a", 19, 0, 376, &sgtDataTables.pPropertiesLinker },
        { "apar4a", 25, 0, 380, (void*)DATATBLS_ItemParamLinker },
        { "amin4a", 2, 0, 384, 0 },
        { "amax4a", 2, 0, 388, 0 },
        { "aprop4b", 19, 0, 392, &sgtDataTables.pPropertiesLinker },
        { "apar4b", 25, 0, 396, (void*)DATATBLS_ItemParamLinker },
        { "amin4b", 2, 0, 400, 0 },
        { "amax4b", 2, 0, 404, 0 },
        { "aprop5a", 19, 0, 408, &sgtDataTables.pPropertiesLinker },
        { "apar5a", 25, 0, 412, (void*)DATATBLS_ItemParamLinker },
        { "amin5a", 2, 0, 416, 0 },
        { "amax5a", 2, 0, 420, 0 },
        { "aprop5b", 19, 0, 424, &sgtDataTables.pPropertiesLinker },
        { "apar5b", 25, 0, 428, (void*)DATATBLS_ItemParamLinker },
        { "amin5b", 2, 0, 432, 0 },
        { "amax5b", 2, 0, 436, 0 },
        { "end", 0, 0, 0, 0 },
    };

    sgtDataTables.pSetItemsLinker = FOG_AllocLinker(".\\DATATBLS\\ItemTbls.cpp", 1117);
    sgtDataTables.pSetItemsTxt = (D2SetItemsTxt*)DATATBLS_CompileTxt(hArchive, "setitems", pSetItemsTbl, &sgtDataTables.nSetItemsTxtRecordCount, sizeof(D2SetItemsTxt));
    ITEM_ASSERT(sgtDataTables.nSetItemsTxtRecordCount < 32767, 1119);

    for (int i = 0; i < sgtDataTables.nSetItemsTxtRecordCount; ++i)
    {
        D2SetItemsTxt* pSetItemsTxtRecord = &sgtDataTables.pSetItemsTxt[i];
        pSetItemsTxtRecord->wSetItemId = i;
        FOG_10216_AddRecordToLinkingTable(sgtDataTables.pSetItemsLinker, pSetItemsTxtRecord->szName);
        const Unicode* pUnicode = 0;
        pSetItemsTxtRecord->wTblIndex = STRTABLE_FindString(pSetItemsTxtRecord->szName, &pUnicode);
        if (!pSetItemsTxtRecord->wTblIndex)
        {
            pSetItemsTxtRecord->wTblIndex = 5383;
        }

        if (pSetItemsTxtRecord->nSetId >= 0 && pSetItemsTxtRecord->nSetId < sgtDataTables.nSetsTxtRecordCount)
        {
            D2SetsTxt* pSetsTxtRecord = &sgtDataTables.pSetsTxt[pSetItemsTxtRecord->nSetId];
            if (pSetsTxtRecord->nSetItems < 6)
            {
                pSetItemsTxtRecord->wVersion = pSetsTxtRecord->wVersion;
                pSetItemsTxtRecord->nSetItems = pSetsTxtRecord->nSetItems;
                pSetsTxtRecord->pSetItem[pSetItemsTxtRecord->nSetItems] = pSetItemsTxtRecord;
                ++pSetsTxtRecord->nSetItems;
            }
        }
    }
}

