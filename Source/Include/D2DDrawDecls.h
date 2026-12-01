#pragma once
// D2DDraw's exports that the other modules call; included only by the units that use it.

struct D2BoundsStrc;
struct D2CoordPairStrc;
struct D2DDrawSurfaceClass;
struct D2GfxDataStrc;
struct D2SmackRecordStrc;
struct D2TileLibraryEntryStrc;
struct tagRECT;

int __fastcall DDRAW_CelDrawColor(void* pData, int nX, int nY, unsigned int dwGamma, int nDrawMode, int nPalette); // 0x005120A0
void __fastcall DDRAW_CelDrawEx(D2GfxDataStrc* context, int x, int y, int top, int rows, int index); // 0x005121A0
void __fastcall DDRAW_CelDrawClipped(D2GfxDataStrc* pContext, int nX, int nY, const D2BoundsStrc* pClip, int nDrawMode); // 0x00512250
void __fastcall DDRAW_CelDrawShadow(D2GfxDataStrc* pContext, int nX, int nY); // 0x005122E0
void __stdcall DDRAW_CelDrawHilight(int nUnused1, int nUnused2); // 0x005123A0
void __fastcall DDRAW_DebugFillBackBuffer(int nX, int nY); // 0x005123B0
void __cdecl DDDEBUGFONT_FreeDebugFont(); // 0x005125B0
void __fastcall DDDEBUGFONT_DebugPrintf(int nX, int nY, const char* szFormat, char* args); // 0x00512680
void __fastcall DDRAW_DrawLine(int nX1, int nY1, int nX2, int nY2, unsigned char nColor, int nUnused); // 0x00512930
void __fastcall D2DDRAW_DrawClippedLine(D2CoordPairStrc* pFrom, D2CoordPairStrc* pTo, unsigned char nColor); // 0x00512A50
void __fastcall DDRAW_UtilDiamond(tagRECT* pRect, int nValue); // 0x00512C20
void __fastcall DDRAW_UtilRect(tagRECT* pRect, int nColor); // 0x00512CE0
int __fastcall DDRAW_ShadowTileDraw(D2TileLibraryEntryStrc* pTile, int nPosX, int nPosY, void* pLight, int nScreenPanels); // 0x00512F90
int __fastcall DDRAW_TileDrawTrans(D2TileLibraryEntryStrc* pTile, int nX, int nY, unsigned char* pLight, int nHalf, int nArg); // 0x005130A0
int __fastcall DDRAW_TileDrawLit(D2TileLibraryEntryStrc* pTile, int nX, int nY, unsigned char* pLight, int nHalf); // 0x005131B0
void __fastcall DDSMACK_DecodeSmacker(const char* szFile, D2SmackRecordStrc* pRecord, unsigned char nType); // 0x00513400
void __fastcall DDSMACK_PlaySmacker(D2SmackRecordStrc* pRecord); // 0x005135F0
extern D2DDrawSurfaceClass* gpDDrawPrimarySurface; // 0x00881278
extern D2DDrawSurfaceClass* gpDDrawOffscreenSurface; // 0x00881280
