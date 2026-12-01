#pragma once
// D2CMP's exports that the other modules call; included only by the units that use it.

struct CELLIST;
struct D2CelFileStrc;
struct D2CelStrc;
struct D2CmpCellListStrc;
struct D2CmpDC6HeaderStrc;
struct D2CmpGfxHashEntryStrc;
struct D2CmpGfxHashStrc;
struct D2CmpSpriteEntryStrc;
struct D2CmpSpriteFileStrc;
struct D2CmpTileStrc;
struct D2GfxDataStrc;
struct D2GlideTileStrc;
struct D2PoolSystemStrc;
struct D2SpriteCacheNodeStrc;
struct D2SpriteCacheStrc;
struct D2TileLibraryEntryStrc;
struct D2TileLibraryHashStrc;
struct D2TileLibraryHeaderStrc;

int __fastcall D2CMPGetTileHeadersSize(const char* szFilePath); // 0x005FDF80
unsigned int __cdecl D2CMPSpriteNumAsyncLoads(); // 0x005FF2A0
D2SpriteCacheNodeStrc* __fastcall D2CMPSpriteCacheEvict(D2SpriteCacheStrc* pCache, D2SpriteCacheNodeStrc* pNode, int bLocked); // 0x005FF4A0
void __fastcall D2CMPSpriteCacheResize(D2SpriteCacheStrc* pCache, D2SpriteCacheNodeStrc* pNode, int nDelta, int nArg); // 0x005FF630
void __fastcall D2CMPSpriteCacheFreeAll(D2SpriteCacheStrc* pCache); // 0x005FFBE0
int __stdcall D2CMPSpriteValidate(D2GfxDataStrc* context, int async, int flags); // 0x006001F0
int __stdcall D2CMPSpriteRequest(D2GfxDataStrc* context); // 0x006004E0
void __cdecl D2CMPDestroyTileHeaders(); // 0x006006B0
D2TileLibraryHeaderStrc* __stdcall D2CMPLoadProjectRecord(D2TileLibraryHashStrc** ppHashBlock, const char* szName); // 0x00600790
void __stdcall D2CMPPalShiftSetAct(int nMode); // 0x00600C00
int __stdcall CelGameDirToFileDir(int nDirection, unsigned int nDirections); // 0x00600C90
int __stdcall D2CMPSpriteCanConvertDirections(int nDirections, int nNewDirections); // 0x00600D30
void __stdcall CelDraw(D2GfxDataStrc* pContext, int nX, int nY, int nArg4, int nArg5, unsigned char* pBuffer, int nHeight, int nPitch, int nArg9, int nArg10, int nArg11); // 0x006014C0
void __stdcall TileLibraryAddProject(D2TileLibraryHeaderStrc** ptTileLibrary, const char* szFilePath); // 0x00604A40
int __stdcall TileLibraryGetTiles(D2TileLibraryHashStrc** ppProjects, int nOrientation, int nMainIndex, int nSubIndex, D2TileLibraryEntryStrc** ppTiles, int nMaxTiles); // 0x00604AE0
int __fastcall FASTCMP_LoadPcxPalette(const char* szFileName); // 0x00605340
void __stdcall PaletteBuildTintTables(unsigned char* pData); // 0x00605D20
void __fastcall CelRemapRlePixels(D2CelStrc* pCell, const unsigned char* pRemap); // 0x00606B00
void __fastcall CelDrawRle(D2CelStrc* pCel, unsigned char* pDest, int nX, int nLeft, int nRight, int nPitch, int nSkipRows, int nRows, const unsigned char* pMapA, const unsigned char* pBlend, const unsigned char* pMapB); // 0x00608540
void __fastcall CelCompressEncodeRleCels(D2CmpCellListStrc* pList, D2CelFileStrc* pDstFile); // 0x00608EE0
D2CmpTileStrc* __cdecl TileAlloc(); // 0x00609550
void __stdcall TileProjectDestroy(D2TileLibraryHeaderStrc* pLibrary, int bKeep); // 0x00609E90
void __stdcall TileProjectNormalizeHeaders(D2TileLibraryHeaderStrc* pLibrary, D2TileLibraryHeaderStrc** ppLibrary, const char* szName); // 0x0060A390
D2TileLibraryHashStrc* __fastcall TileProjectBuildFindTable(D2TileLibraryHeaderStrc* pLibrary); // 0x0060A440
void __stdcall TileNormalizeSubTiles(D2TileLibraryEntryStrc* pBlock); // 0x0060A4C0
void __fastcall GfxHashInit(D2CmpGfxHashStrc* pHash); // 0x0060AAF0
void __fastcall GfxHashRemove(D2PoolSystemStrc* pMemPool, D2CmpGfxHashStrc* pHash, D2CmpGfxHashEntryStrc* pEntry); // 0x0060AB10
void __stdcall GfxHashDumpStats(); // 0x0060AB70
void __stdcall sub_0060AC50_Nop(); // 0x0060AC50
D2CmpGfxHashEntryStrc* __fastcall GfxHashFind(D2CmpGfxHashStrc* pHash, D2GfxDataStrc* pKey, int* pValue, unsigned int* pAux, D2CmpSpriteFileStrc* pFile); // 0x0060ACE0
D2CmpGfxHashEntryStrc* __fastcall GfxHashAdd(D2PoolSystemStrc* pMemPool, D2CmpGfxHashStrc* pHash, D2CmpSpriteEntryStrc* pInfo, D2GfxDataStrc* pKey, D2CmpSpriteFileStrc* pFile); // 0x0060ADC0
int __fastcall CodecLoadTileHeader(const char* szFile, D2CmpSpriteFileStrc* pTarget); // 0x0060BF20
int __fastcall CodecDecodeDccData(unsigned char* pData, D2PoolSystemStrc* pMemPool, int nSize, unsigned int dwFile, D2CmpDC6HeaderStrc* pTable, int nFirstDir, int nDirs, int* pnOutSize, const char* szFile); // 0x0060BFF0
void __cdecl CodecInitLock(); // 0x0060CD30
void __cdecl CodecReleaseLock(); // 0x0060CD50
void __fastcall FindTileDestroyTable(D2TileLibraryHashStrc* pHash); // 0x0060CE00
int __fastcall FindTileGetTiles(D2TileLibraryHashStrc* pHash, D2TileLibraryEntryStrc** ppResults, unsigned int nMax, int nKey1, int nKey2, int nKey3); // 0x0060D040
void __fastcall RawBuildCelFile(CELLIST* pList, D2CelFileStrc* pCelFile); // 0x0060D190
int __fastcall CmpScanRun(unsigned char nValue, const unsigned char* pData, const unsigned char* pEnd, int nMax, int* pbRunReachedEnd, int* pbRestReachedEnd); // 0x0060D310
void __fastcall SubTileEncodeFloor(D2GlideTileStrc* pRecord); // 0x0060DB20
void __stdcall sub_0066A250(int nUnused1); // 0x0066A250
extern unsigned char gaItemShiftMaps[9][105][256]; // 0x008ADBB8
extern unsigned int gnPaletteEnd; // 0x008E902C
extern int ganSquareTable[511]; // 0x008E9034
extern unsigned int gnPaletteStart; // 0x008E9930
extern int gbPaletteLoaded; // 0x008E9934
extern unsigned char gaPcxPalette[256*4]; // 0x008E9938
extern unsigned int gdwSwappedColor; // 0x008E9D38
