#pragma once
// D2Gdi's exports that the other modules call; included only by the units that use it.

struct D2CoordPairStrc;
struct D2GfxLightExStrc;
struct D2SmackRecordStrc;
struct D2TileLibraryEntryStrc;
struct tagPOINT;
struct tagRECT;

void* __cdecl GDICORE_GetBufferBitmap(); // 0x006C8020
void __cdecl GDICORE_DeleteGraphicObject(); // 0x006C8960
void __fastcall GDICORE_GdiDebugPrintf(int nX, int nY, const char* szFormat, char* args); // 0x006C8970
void __stdcall GDICORE_DebugDraw(int nUnused1, int nUnused2); // 0x006C8A40
void __fastcall GDICORE_DrawAlpha(int nArg1, int nArg2, int a, int b, int c, unsigned char nAlpha); // 0x006C8C00
void __fastcall GDI_DrawLine(int nX1, int nY1, int nX2, int nY2, unsigned char nColor, int nUnused); // 0x006C8C80
void __fastcall D2GDI_DrawClippedLine(D2CoordPairStrc* pFrom, D2CoordPairStrc* pTo, unsigned char nColor); // 0x006C8DA0
void __fastcall GDI_UtilDiamond(tagRECT* pRect, int nValue); // 0x006C8F70
void __fastcall GDI_UtilRect(tagRECT* pRect, int nColor); // 0x006C9030
void __fastcall GDI_UtilFilledRect(tagRECT* pRect, int nColor); // 0x006C90E0
void __fastcall GDI_UtilPoint(tagPOINT* pPoint, unsigned char nSize, unsigned char nPaletteIndex); // 0x006C91D0
void __fastcall GDI_ClearScreen(int enabled); // 0x006C9270
int __fastcall GDI_ShadowTileDraw(D2TileLibraryEntryStrc* pTile, int nPosX, int nPosY, void* pLight, int nScreenPanels); // 0x006C9290
int __fastcall GDI_TileDrawTrans(D2TileLibraryEntryStrc* pTile, int nX, int nY, unsigned char* pLight, int nHalf, int nArg); // 0x006C93A0
int __fastcall GDI_TileDrawLit(D2TileLibraryEntryStrc* pTile, int nX, int nY, unsigned char* pLight, int nHalf); // 0x006C94B0
void __fastcall GDI_FloorTileDraw(D2TileLibraryEntryStrc* pTile, D2GfxLightExStrc* pLight, int nX, int nY, int nUnused1, int nUnused2, int nUnused3, int nMode, int nUnused4); // 0x006C95D0
void __fastcall GDISMACK_GdiCloseSmacker(D2SmackRecordStrc* pRecord); // 0x006C9640
void __fastcall GDISMACK_GdiDecodeSmacker(const char* szFile, D2SmackRecordStrc* pSmack, unsigned char nType); // 0x006C9710
void __fastcall GDISMACK_PlaySmacker(D2SmackRecordStrc* pRecord); // 0x006C9900
extern unsigned long gdwGdiDebugTextColor; // 0x0074C5C0
extern int gnRenderHeight; // 0x007C913C
extern unsigned char* gpSurfaceBits; // 0x007C9154
extern void* ghGdiDebugFont; // 0x0098A170
