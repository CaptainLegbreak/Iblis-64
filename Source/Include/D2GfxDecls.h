#pragma once
// D2Gfx's exports that the other modules call; included only by the units that use it.

struct D2GfxDataStrc;
struct D2GfxLightExStrc;
struct D2TileLibraryEntryStrc;
struct tagPALETTEENTRY;

void __stdcall WINDOW_OpenSmackCutscene(const char* szFile, int nResolution, void* pfFrame); // 0x004F5D90
void __stdcall D2GFX_SetPalette(tagPALETTEENTRY* pPalette); // 0x004F63D0
void __stdcall TEXTURE_CelDrawEx(D2GfxDataStrc* pData, int nXPos, int nYPos, int nSkipLines, int nDrawLines, int eDrawMode); // 0x004F64E0
void __stdcall SCALE_SetPerspectiveScale(int nXScale, int nYScale); // 0x004F6670
int __stdcall SCALE_CheckPerspectivePosition(int nXPos, int nYPos); // 0x004F66E0
void __stdcall SCALE_AdjustPerspectivePosition(int nXPos, int nYPos, int nBias, int* pXAdjust, int* pYAdjust); // 0x004F6760
void __stdcall SCALE_SetDefaultFactorPerspectiveFactor(); // 0x004F6830
int __stdcall D2GFX_FloorTileDraw(D2TileLibraryEntryStrc* pTile, D2GfxLightExStrc* pLight, int nXPos, int nYPos, int nWorldXpos, int nWorldYpos, unsigned char nAlpha, int nScreenPanels, void* pTileData); // 0x004F68E0
int __stdcall TILE_ShadowTileDraw(D2TileLibraryEntryStrc* pTile, int nXPos, int nYPos, int eDrawMode, int nScreenPanels); // 0x004F6980
extern int gfFixedAspectRatio; // 0x0072DA7C
extern int ganSubtileRowXOffset[15]; // 0x0072DB48
extern int ganSubtileRowWidth[15]; // 0x0072DB84
extern int ganSubtileRowSrcOffset[15]; // 0x0072DBC0
extern int gnDisplayType; // 0x007C8CB0
