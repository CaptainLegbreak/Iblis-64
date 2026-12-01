#pragma once

#include "D2GfxTypes.h"
#include "D2SysTypes.h"

struct D2GfxDataStrc;
struct D2GfxSettingsStrc;
struct D2TileDrawFunctionsStrc;

extern "C" __declspec(dllimport) void __stdcall SmackClose(void* hSmack); // 0x006CC608
extern "C" __declspec(noreturn) void __cdecl exit(int nCode); // 0x00681E09
extern "C" const char gszEmptyAssertText; // 0x006CC837
extern "C" const char gszDDSmackFile[]; // 0x006DE20C
extern D2GfxSettingsStrc* gpGfxSettings; // 0x007C9148
extern D2TileDrawFunctionsStrc* gpTileDrawFunctions; // 0x007C914C
extern int gbRenderPaused; // 0x007C9144
extern void* ghRenderWindow; // 0x007C9140
extern int gnRenderHeight; // 0x007C913C
extern int gnRenderWidth; // 0x007C9138
extern unsigned char* gpSurfaceBits; // 0x007C9154
extern const unsigned int gdwBitMasks[]; // 0x006CE268
extern unsigned long gdwVideoFlags; // 0x00881140
extern void* ghRenderWindow; // 0x007C9140
int __fastcall FOG_Free(void* pFree, const char* szFile, int nLine, int n0); // 0x0040B3C0
unsigned char __stdcall GetClosestColor(const unsigned char* pPalette, unsigned int nCount, int nC0, int nC1, int nC2); // 0x00605210
void __fastcall DDCORE_DDrawLogError(const char* szWhere, int hResult); // 0x005103B0
void __stdcall CelDraw(D2GfxDataStrc* pContext, int nX, int nY, int nArg4, int nArg5, unsigned char* pBuffer, int nHeight, int nPitch, int nArg9, int nArg10, int nArg11); // 0x006014C0
void* __fastcall FOG_Alloc(int nSize, const char* szFile, int nLine, int n0); // 0x0040B380

#define D2_ASSERT(expr, line) if (!(expr)) { FOG_DisplayHalt("", FOG_GetReturnAddress(), line); exit(-1); }
#define D2_MAX(a, b) ((a) > (b) ? (a) : (b))
#define D2_MIN(a, b) ((a) < (b) ? (a) : (b))

#include "D2Win32Types.h"

// Moved from D2Win.h (used by D2DDraw units).
extern int gnDDrawGammaScale; // 0x0072F7C8
extern int gnDDrawGamma; // 0x0072F7CC

struct D2SmackRecordStrc;

int __cdecl DDCORE_GetBlendedShadows(); // 0x00512700
void __fastcall DDSMACK_CloseSmacker(D2SmackRecordStrc* pRecord); // 0x00513330
int __fastcall DDCORE_GetDrawModePalette(int nIndex, int* pType); // 0x00511D70
void __fastcall DDRAW_SetResolutionMode(int nResolutionMode); // 0x00511DF0
void __cdecl DDDEBUGFONT_CreateDebugFont(); // 0x00512430
void __cdecl DDDEBUGFONT_FreeDebugFont(); // 0x005125B0
void __fastcall DDRAW_DrawBox(int nXStart, int nYStart, int nXEnd, int nYEnd, unsigned int dwColor, int nDrawMode); // 0x00512710
void __fastcall DDRAW_UtilFilledRect(tagRECT* pRect, unsigned char nColor); // 0x00512D90
void __fastcall DDRAW_ClearScreen(int bPartial); // 0x00512ED0

// DirectDraw as ddCore.cpp calls it: the surface, the device, the palette and the base object.
class D2DDrawSurfaceClass;
class D2DirectDrawClass;
class D2DDrawPaletteClass;
class D2DDrawObjectClass;
struct D2DDSurfaceDescStrc;
struct tagPALETTEENTRY;

class D2DDrawSurfaceClass
{
public:
    virtual long __stdcall QueryInterface(const void* pIid, void** ppObject);
    virtual unsigned long __stdcall AddRef();
    virtual unsigned long __stdcall Release();
    virtual long __stdcall AddAttachedSurface(D2DDrawSurfaceClass* pSurface);
    virtual long __stdcall AddOverlayDirtyRect(void* pRect);
    virtual long __stdcall Blt(void* pDestRect, D2DDrawSurfaceClass* pSrc, void* pSrcRect, unsigned long dwFlags, void* pFx);
    virtual long __stdcall BltBatch(void* pBatch, unsigned long dwCount, unsigned long dwFlags);
    virtual long __stdcall BltFast(unsigned long dwX, unsigned long dwY, D2DDrawSurfaceClass* pSrc, void* pSrcRect, unsigned long dwTrans);
    virtual long __stdcall DeleteAttachedSurface(unsigned long dwFlags, D2DDrawSurfaceClass* pSurface);
    virtual long __stdcall EnumAttachedSurfaces(void* pContext, void* pfCallback);
    virtual long __stdcall EnumOverlayZOrders(unsigned long dwFlags, void* pContext, void* pfCallback);
    virtual long __stdcall Flip(D2DDrawSurfaceClass* pTarget, unsigned long dwFlags);
    virtual long __stdcall GetAttachedSurface(unsigned int* pCaps, D2DDrawSurfaceClass** ppSurface);
    virtual long __stdcall GetBltStatus(unsigned long dwFlags);
    virtual long __stdcall GetCaps(unsigned int* pCaps);
    virtual long __stdcall GetClipper(void** ppClipper);
    virtual long __stdcall GetColorKey(unsigned long dwFlags, void* pColorKey);
    virtual long __stdcall GetDC(void** phDC);
    virtual long __stdcall GetFlipStatus(unsigned long dwFlags);
    virtual long __stdcall GetOverlayPosition(long* pX, long* pY);
    virtual long __stdcall GetPalette(D2DDrawPaletteClass** ppPalette);
    virtual long __stdcall GetPixelFormat(void* pPixelFormat);
    virtual long __stdcall GetSurfaceDesc(D2DDSurfaceDescStrc* pDesc);
    virtual long __stdcall Initialize(void* pDirectDraw, D2DDSurfaceDescStrc* pDesc);
    virtual long __stdcall IsLost();
    virtual long __stdcall Lock(void* pRect, D2DDSurfaceDescStrc* pDesc, unsigned long dwFlags, void* hEvent);
    virtual long __stdcall ReleaseDC(void* hDC);
    virtual long __stdcall Restore();
    virtual long __stdcall SetClipper(void* pClipper);
    virtual long __stdcall SetColorKey(unsigned long dwFlags, void* pColorKey);
    virtual long __stdcall SetOverlayPosition(long nX, long nY);
    virtual long __stdcall SetPalette(D2DDrawPaletteClass* pPalette);
    virtual long __stdcall Unlock(void* pRect);
};

class D2DirectDrawClass
{
public:
    virtual long __stdcall QueryInterface(const void* pIid, void** ppObject);
    virtual unsigned long __stdcall AddRef();
    virtual unsigned long __stdcall Release();
    virtual long __stdcall Compact();
    virtual long __stdcall CreateClipper(unsigned long dwFlags, void** ppClipper, void* pUnkOuter);
    virtual long __stdcall CreatePalette(unsigned int dwFlags, tagPALETTEENTRY* pEntries, D2DDrawPaletteClass** ppPalette, void* pUnkOuter);
    virtual long __stdcall CreateSurface(D2DDSurfaceDescStrc* pDesc, D2DDrawSurfaceClass** ppSurface, void* pUnkOuter);
    virtual long __stdcall DuplicateSurface(D2DDrawSurfaceClass* pSurface, D2DDrawSurfaceClass** ppDuplicate);
    virtual long __stdcall EnumDisplayModes(unsigned long dwFlags, D2DDSurfaceDescStrc* pDesc, void* pContext, void* pfCallback);
    virtual long __stdcall EnumSurfaces(unsigned long dwFlags, D2DDSurfaceDescStrc* pDesc, void* pContext, void* pfCallback);
    virtual long __stdcall FlipToGDISurface();
    virtual long __stdcall GetCaps(void* pDriverCaps, void* pHelCaps);
    virtual long __stdcall GetDisplayMode(D2DDSurfaceDescStrc* pDesc);
    virtual long __stdcall GetFourCCCodes(unsigned long* pCount, unsigned long* pCodes);
    virtual long __stdcall GetGDISurface(D2DDrawSurfaceClass** ppSurface);
    virtual long __stdcall GetMonitorFrequency(unsigned long* pFrequency);
    virtual long __stdcall GetScanLine(unsigned long* pScanLine);
    virtual long __stdcall GetVerticalBlankStatus(int* pIsInVB);
    virtual long __stdcall Initialize(void* pGuid);
    virtual long __stdcall RestoreDisplayMode();
    virtual long __stdcall SetCooperativeLevel(void* hWnd, unsigned int dwFlags);
    virtual long __stdcall SetDisplayMode(unsigned int dwWidth, unsigned int dwHeight, unsigned int dwBpp);
};

class D2DDrawObjectClass
{
public:
    virtual long __stdcall QueryInterface(const void* pIid, void** ppObject);
    virtual unsigned long __stdcall AddRef();
    virtual unsigned long __stdcall Release();
};

class D2DDrawPaletteClass
{
public:
    virtual long __stdcall QueryInterface(const void* pIid, void** ppObject);
    virtual unsigned long __stdcall AddRef();
    virtual unsigned long __stdcall Release();
    virtual long __stdcall GetCaps(unsigned long* pCaps);
    virtual long __stdcall GetEntries(unsigned long dwFlags, unsigned long dwBase, unsigned long dwCount, void* pEntries);
    virtual long __stdcall Initialize(void* pDirectDraw, unsigned long dwFlags, void* pEntries);
    virtual long __stdcall SetEntries(unsigned long dwFlags, unsigned long dwStartingEntry, unsigned long dwCount, void* pEntries);
};
