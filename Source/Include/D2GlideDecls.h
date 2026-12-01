#pragma once
// D2Glide's exports that the other modules call; included only by the units that use it.

struct D2BoundsStrc;
struct D2GfxDataStrc;
struct D2GfxLightStrc;
struct D2GlideFloorCacheStrc;
struct D2SmackRecordStrc;
struct D2TileLibraryEntryStrc;
struct D2TileVertexStrc;
struct tagPOINT;
struct tagRECT;

int __fastcall GLSPRITE_CelFlatSpriteDraw(D2GfxDataStrc* pData, int nX, int nY, unsigned int dwGamma, int eDrawMode, int nScreenMode, unsigned char* pPalette); // 0x0050ACC0
int __fastcall GLSPRITE_CelDraw(D2GfxDataStrc* pContext, int nX, int nY, unsigned int dwColor, int nMode, int nPalette); // 0x0050B0D0
int __fastcall GLSPRITE_CelDrawColor(D2GfxDataStrc* pContext, int nX, int nY, unsigned int dwColor, int nMode, int nPaletteIndex); // 0x0050B190
void __fastcall GLSPRITE_CelDrawEx(D2GfxDataStrc* pContext, int nX, int nY, unsigned int nSkip, unsigned int nRows, int nMode); // 0x0050B230
void __fastcall GLSPRITE_CelDrawClipped(D2GfxDataStrc* pContext, int nX, int nY, const D2BoundsStrc* pBounds, int nMode); // 0x0050B500
void __fastcall GLSPRITE_CelDrawHilight(D2GfxDataStrc* pContext, int nX, int nY, int nColor); // 0x0050B720
void __fastcall GLIDE_DebugDraw(const unsigned int* pLight, const unsigned int* pPlayerLight, int nPosX, int nPosY); // 0x0050BEF0
void __fastcall GLIDE_UtilDiamond(tagRECT* pRect, int nPaletteIndex); // 0x0050C3A0
void __fastcall GLIDE_UtilRect(tagRECT* pRect, int nPaletteIndex); // 0x0050C490
void __fastcall GLIDE_UtilFilledRect(tagRECT* pRect, int nPaletteIndex); // 0x0050C5E0
void __fastcall GLIDE_UtilPoint(tagPOINT* pPoint, unsigned char nSize, int nPaletteIndex); // 0x0050C630
int __fastcall GLIDE_TileDrawTrans(D2TileLibraryEntryStrc* pTile, int nPosX, int nPosY, D2GfxLightStrc* pLight, int nScreenPanels, unsigned char nAlpha); // 0x0050D490
void __fastcall GLIDE_FloorTileDraw(void* pTile, const D2TileVertexStrc* pVertices, int nPosX, int nPosY, int nWorldXpos, int nWorldYpos, unsigned char nAlpha, int nScreenPanels, int bDepth); // 0x0050D6A0
void __fastcall GLPERSPECTIVE_PerspectiveTransform(int nX, int nY, int nZ, int* pScreenX, int* pScreenY); // 0x0050DD60
int __fastcall GLSMACK_SetSmackTexAddresses(int nBase, int nAlign); // 0x0050DFE0
void __fastcall GLSMACK_CloseSmacker(D2SmackRecordStrc* pRecord); // 0x0050E040
void __fastcall GLSMACK_DecodeSmacker(const char* szFile, D2SmackRecordStrc* pSmack, unsigned char nType); // 0x0050E5D0
void __fastcall GLSMACK_PlaySmacker(D2SmackRecordStrc* pRecord); // 0x0050E7F0
void __fastcall GLFLOORCACHE_FloorCacheRemove(D2GlideFloorCacheStrc* pCache, int nIndex); // 0x0050F750
extern unsigned int gnTileCacheSize; // 0x007C90D4
extern unsigned int gnTexCacheSize1; // 0x007C90E0
extern unsigned int gnTexCacheSize2; // 0x007C90E4
extern unsigned int gnTexCacheSize3; // 0x007C90E8
extern int gaGlideDebugFontTexAddr[96]; // 0x008800D8
extern int gaGlideDebugFontCharWidths[96]; // 0x008802C8
extern unsigned char* gpBlendTable; // 0x00880B5C
extern int* gpnPerspectiveTable; // 0x00880B6C
extern unsigned char* sgbSmack8BitBuffer; // 0x00880BF0
