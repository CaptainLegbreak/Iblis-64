#pragma once
// D2Direct3D's exports that the other modules call; included only by the units that use it.

struct D2BoundsStrc;
struct D2CacheBindingStrc;
struct D2ComObjectStrc;
struct D2D3DDeviceStrc;
struct D2D3DTextureStrc;
struct D2DDSurfaceStrc;
struct D2FloorPoolStrc;
struct D2GfxDataStrc;
struct D2GridPointStrc;
struct D2Object006B9730Strc;
struct D2Point006B7F20Strc;
struct D2RectStrc;
struct D2SmackRecordStrc;
struct D2SubtilePoolStrc;
struct D2TexPoolStrc;
struct D2TileLibraryEntryStrc;
struct D2TileStrc;

void __fastcall D3DCORE_LogDDrawError(const char* szWhere, int hResult); // 0x006B20E0
int __fastcall D3DCORE_CreateMemoryTexture(D2DDSurfaceStrc** ppSurface, D2D3DTextureStrc** ppTexture, unsigned int nWidth, unsigned int nHeight); // 0x006B3730
void __fastcall D3DCORE_CopySurface(D2DDSurfaceStrc* pDst, D2DDSurfaceStrc* pSrc, unsigned int nRows); // 0x006B38A0
int __fastcall D3DCORE_CreateDeviceTexture(D2DDSurfaceStrc** ppSurface, D2D3DTextureStrc** ppTexture, unsigned int nWidth, unsigned int nHeight); // 0x006B58A0
int __fastcall D3DSPRITE_DrawFlatSprite(D2GfxDataStrc* pData, int nX, int nY, unsigned int dwGamma, int eDrawMode, int nScreenMode, unsigned char* pPalette); // 0x006B6730
int __fastcall D3DSPRITE_CelDraw(D2GfxDataStrc* pContext, int nX, int nY, unsigned int nColor, int nBlendMode, int nArg); // 0x006B6B40
int __fastcall D3DSPRITE_CelDrawColor(D2GfxDataStrc* pContext, int nX, int nY, unsigned int nColor, int nBlendMode, int nPaletteIndex); // 0x006B6BF0
void __fastcall D3DSPRITE_DrawSpriteRows(D2GfxDataStrc* pContext, int nX, int nY, unsigned int nSkip, unsigned int nRows, int nBlendMode); // 0x006B6C90
void __fastcall D3DSPRITE_DrawSpriteClipped(D2GfxDataStrc* pContext, int nX, int nY, const D2BoundsStrc* pBounds, int nBlendMode); // 0x006B6EE0
void __fastcall D3DSPRITE_DrawSpriteShadow(D2GfxDataStrc* pContext, int nX, int nY); // 0x006B7000
int __fastcall D3DSPRITE_CelDrawHilight(D2GfxDataStrc* pContext, int nX, int nY, int nArg); // 0x006B7090
void __cdecl D3DSPRITE_DebugFillBackBuffer(); // 0x006B7100
void __stdcall D3D_DebugDraw(int nUnused1, int nUnused2); // 0x006B76C0
char* __fastcall D3D_InitVertices(char* pObject); // 0x006B76D0
void __fastcall D3D_DrawBox(int nX1, int nY1, int nX2, int nY2, unsigned char nColor, int nMode); // 0x006B77B0
void __fastcall D3D_DrawBoxAlpha(int left, int top, int right, int bottom, unsigned char color, unsigned char alpha); // 0x006B7980
void __fastcall D3D_DrawLine(int x1,int y1,int x2,int y2,unsigned char index,unsigned char alpha); // 0x006B7B30
void __fastcall D3D_UtilDiamond(D2RectStrc* pRect, int nColor); // 0x006B7C90
void __fastcall D3D_UtilRect(D2RectStrc* rect,int color); // 0x006B7D80
int __fastcall D3D_UtilFilledRect(D2RectStrc* pRect, int nValue); // 0x006B7ED0
void __fastcall D3D_UtilPoint(D2Point006B7F20Strc* pPoint, unsigned char nSize, int nValue); // 0x006B7F20
void __fastcall D3D_ClearScreen(int); // 0x006B7F70
void __cdecl D3D_InitDrawingGeometry(); // 0x006B80A0
int __fastcall D3D_ShadowTileDraw(void* sprite, int x, int y, int mode, int extra); // 0x006B86F0
int __fastcall D3D_TileDrawTrans(D2TileStrc* pTile, int nPosX, int nPosY, unsigned int* pLight, int nScreenPanels, unsigned char nAlpha); // 0x006B8E60
int __fastcall D3D_TileDrawLit(D2TileStrc* pTile, int nPosX, int nPosY, unsigned int* pLight, int nScreenPanels); // 0x006B8E90
void __cdecl D3D_CreateGridVertexBuffer(); // 0x006B8F10
void __cdecl D3D_ReleaseGridBuffer(); // 0x006B9150
void __fastcall D3D_FloorTileDraw(D2TileLibraryEntryStrc* pTexture,D2GridPointStrc* pPoints,int nArg1,int nArg2,int nArg3,int nArg4,unsigned char nAlphaInput,int nArg6,int nFilter); // 0x006B9170
void __cdecl D3D_BuildScaleTable(); // 0x006B96C0
void __fastcall D3D_SetAmbientColor(unsigned char first, unsigned char second, unsigned char third); // 0x006B9710
void __fastcall D3D_SetColorPacked(D2Object006B9730Strc* pObject, unsigned int nPacked, unsigned char nAlpha); // 0x006B9780
void __cdecl D3D_BuildWideScaleTable(); // 0x006B97D0
void __fastcall D3D_UpdatePerspective(int x, int y); // 0x006B9850
void __fastcall D3D_PerspectiveTransform(int x, int y, int z, int* outX, int* outY); // 0x006B9860
void __fastcall D3D_PerspectiveTransformScale(int nX, int nY, int nUnused, int* pScreenX, int* pScreenY, int bAlternate); // 0x006B9910
void __cdecl D3D_PerspectiveClearScale(); // 0x006B9A00
void __fastcall D3DSMACK_CloseSmacker(D2SmackRecordStrc* pRecord); // 0x006B9BB0
void __fastcall D3DSMACK_DecodeSmacker(const char* szFile, D2SmackRecordStrc* pSmack, unsigned char nType); // 0x006BA010
void __fastcall D3DSMACK_PlaySmacker(D2SmackRecordStrc* video); // 0x006BA390
int __fastcall D3DTEXTURECACHE_InitPool(D2TexPoolStrc* pPool, int nBase, int nLimit, int nWidth, int nHeight); // 0x006BA420
void __fastcall D3DTEXTURECACHE_MoveToTail(D2TexPoolStrc* pList, int nIndex); // 0x006BA760
int __fastcall D3DTEXTURECACHE_AllocOrEvict(D2TexPoolStrc* pPool); // 0x006BA920
int __fastcall D3DSUBTILECACHE_SubtileCacheInit(D2SubtilePoolStrc* pPool, unsigned int nBase, unsigned int nLimit, unsigned int nUnit); // 0x006BA9A0
void __fastcall D3DSUBTILECACHE_SubtileCacheTouch(D2SubtilePoolStrc* pList, int nIndex); // 0x006BACB0
void __fastcall D3DSUBTILECACHE_SubtileCacheRelease(D2SubtilePoolStrc* pList, int nIndex); // 0x006BAD70
void __fastcall D3DSUBTILECACHE_SubtileCacheDestroy(D2SubtilePoolStrc* pPool, int bReleaseAll); // 0x006BADC0
int __fastcall D3DSUBTILECACHE_SubtileCacheAdd(D2SubtilePoolStrc* pPool); // 0x006BAF00
int __fastcall D3DFLOORCACHE_FloorCacheInit(D2FloorPoolStrc* pPool, unsigned int nBase, unsigned int nLimit, unsigned int nUnit); // 0x006BAFC0
void __fastcall D3DFLOORCACHE_FloorCacheDestroy(D2FloorPoolStrc* pPool, int bReleaseAll); // 0x006BB3E0
void __fastcall D3DFLOORCACHE_BindTileTexture(D2CacheBindingStrc* pTile); // 0x006BBA00
void __fastcall sub_006BBCE0_Run(const char* szFile, int nMode, void (__cdecl* pfCallback)()); // 0x006BBCE0
extern unsigned long gdwRenderFlags; // 0x0096F3A8
extern int gnFloorTextureWidth; // 0x0096F4DC
extern unsigned short gawColors16[256]; // 0x0096FA80
extern int gnFloorTextureHeight; // 0x009702B8
extern D2DDSurfaceStrc* gpPrimarySurface; // 0x00970E68
extern D2D3DDeviceStrc* gpD3DDevice; // 0x00970E78
extern D2ComObjectStrc* gpViewport; // 0x00970E7C
extern unsigned char gabMultiplyTable[256][256]; // 0x00971740
extern int gnPerspectiveScale; // 0x00989748
