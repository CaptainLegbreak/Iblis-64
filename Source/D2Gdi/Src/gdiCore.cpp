#include "D2Gdi.h"

#include "D2SysTypes.h"

#include "D2Win32Base.h"

#include "D2GfxTypes.h"
#include "D2GfxInterface.h"
#include "D2CelContext.h"
#include "D2CelClip.h"
#include "D2Win32RgbQuad.h"
#include "FogApi.h"
#include "D2GlideApi.h"
#include "D2DDrawApi.h"

extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(D2CriticalSectionStrc* pCriticalSection);

extern D2GfxSettingsStrc* gpGfxSettings; // 0x007C9148

extern D2TileDrawFunctionsStrc* gpTileDrawFunctions; // 0x007C914C

extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(D2CriticalSectionStrc* pCriticalSection);


struct D2CriticalSectionStrc;


struct D2RgbQuad006C7FA0Strc;


extern void* ghBufferBitmap; // 0x0098A164

extern D2TileDrawFunctionsStrc* gpTileDrawFunctions; // 0x007C914C



extern "C" __declspec(dllimport) void* __stdcall CreateCompatibleDC(void* hDC);

extern "C" __declspec(dllimport) void* __stdcall SelectObject(void* hDC, void* hObject);

extern "C" __declspec(dllimport) unsigned int __stdcall SetDIBColorTable(void* hDC, unsigned int nStart, unsigned int nCount, const D2RgbQuad006C7FA0Strc* pColors);

extern "C" __declspec(dllimport) void* __stdcall SelectPalette(void* hDC, void* hPalette, int bForceBackground);

extern "C" __declspec(dllimport) unsigned int __stdcall RealizePalette(void* hDC);

extern "C" __declspec(dllimport) int __stdcall GetClientRect(void* hWnd, tagRECT* pRect);

extern "C" __declspec(dllimport) int __stdcall StretchBlt(void* hDest, int nX, int nY, int nWidth, int nHeight, void* hSrc, int nSrcX, int nSrcY, int nSrcWidth, int nSrcHeight, unsigned long nRop);

extern "C" __declspec(dllimport) int __stdcall GdiFlush();

extern "C" __declspec(dllimport) int __stdcall DeleteDC(void* hDC);

void* __cdecl WINDOW_GetWindow(); // 0x004F59A0

extern int gnRenderHeight; // 0x007C913C


extern "C" __declspec(noreturn) void __cdecl exit(int nCode); // 0x00681E09

extern const char gszEmptyAssertText; // 0x006CC837

extern "C" void* __cdecl memset(void* pDst, int nValue, size_t nSize); // 0x00681EF0

extern "C" __declspec(dllimport) void* __stdcall GetDC(void* hWnd); // 0x006CC44C

extern "C" __declspec(dllimport) int __stdcall ReleaseDC(void* hWnd, void* hDC); // 0x006CC448

static void GDICORE_CreateBackBuffer(int nResolution); // 0x006C7B00

extern "C" __declspec(dllimport) void* __stdcall CreatePalette(const D2LogPalette006C7C10Strc* pLogPalette);

extern "C" __declspec(dllimport) int __stdcall DeleteObject(void* ho);

extern tagPALETTEENTRY gatGamePalette[256]; // 0x007C8CC8

void* gpSurfaceBits; // 0x007C9154

void* ghBufferBitmap; // 0x0098A164

void* ghPalette; // 0x0098A160

void __cdecl GDICORE_DeleteGraphicObject();                                                                    // 0x006C8960

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(D2CriticalSectionStrc* pCriticalSection);

extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(D2CriticalSectionStrc* pCriticalSection);

extern int gbRenderPaused;                                                                                        // 0x007C9144

extern "C" __declspec(dllimport) unsigned int __stdcall SetPaletteEntries(void* hPalette, unsigned int nStart, unsigned int nEntries, const tagPALETTEENTRY* pEntries);

extern "C" void* __cdecl memcpy(void* pDst, const void* pSrc, unsigned int nSize);

extern D2RgbQuad006C7FA0Strc gatGdiColors[256];                                                                // 0x00989C40

extern void* ghRenderWindow; // 0x007C9140

extern D2PaletteTableStrc gtPaletteView; // 0x0098A040

void __fastcall GDICORE_SetPaletteView(const D2PaletteTableStrc* source); // 0x006C8000

void __cdecl GDICORE_SetGlobalScale(); // 0x006C8030

void __cdecl GDICORE_SetGamma(); // 0x006C8040

void __cdecl GDICORE_UpdatePerspective(); // 0x006C8070

void __stdcall GDICORE_PerspectiveTransform(int unused1, int unused2, int unused3); // 0x006C8080

void __stdcall GDICORE_PerspectiveTransformScale(int unused1, int unused2, int unused3, int unused4); // 0x006C8090

void __cdecl GDICORE_PerspectiveClearScale(); // 0x006C80A0

#define D2_ASSERT(expr, line) if (!(expr)) { FOG_DisplayHalt("", FOG_GetReturnAddress(), line); exit(-1); }


extern int gnRenderHeight; // 0x007C913C

extern int gnRenderWidth; // 0x007C9138

struct D2CelStrc;

int __stdcall CelGetWidth(D2CelStrc* pCel); // 0x006018C0

unsigned int __stdcall CelGetHeight(D2CelStrc* pCel); // 0x006018F0

int __stdcall CelGetOffsetX(D2CelStrc* pCel);                                                               // 0x00601920

int __stdcall CelGetOffsetY(D2CelStrc* pCel);                                                               // 0x00601950


void __stdcall CelDrawEx(D2GfxDataStrc* pContext, int nX, int nY, int nOriginX, int nModeWidth, unsigned char* pBuffer, int nHeight, int nWidth, int nArg9, unsigned char* pCaps, int nSkipTop, int nDrawHeight, int nArg13); // 0x00601650

void __stdcall CelDrawShadow(D2GfxDataStrc* pContext, int nX, int nY, int nArg4, int nArg5, unsigned char* pBuffer, int nHeight, int nPitch, unsigned char* pShadowTable, int nArg10); // 0x00601730


extern const char gszAssertExpr_006CC837[]; // 0x006CC837

#define D2_MAX(a, b) ((a) > (b) ? (a) : (b))

struct D2CelStrc;
extern int gnWideWidth_0098A16C; // 0x0098A16C
int __stdcall CelGetWidth(D2CelStrc* pCel); // 0x006018C0
unsigned int __stdcall CelGetHeight(D2CelStrc* pCel); // 0x006018F0
int __stdcall CelGetOffsetX(D2CelStrc* pCel); // 0x00601920
int __stdcall CelGetOffsetY(D2CelStrc* pCel); // 0x00601950
extern int gnRenderHeight; // 0x007C913C


extern const char gszEmptyAssertText; // 0x006CC837
__declspec(noreturn) void __cdecl exit(int code); // 0x00681E09

int __stdcall CmpDoLensEffect(unsigned char* pPixel, int nStride); // 0x00608C00
int __fastcall GDICORE_DrawImage(void* context, int second, int third, int fourth, int fifth, int last); // 0x006C84B0
extern "C" __declspec(dllimport) void* __stdcall CreateFontA(int height, int width, int escapement, int orientation, int weight, unsigned long italic, unsigned long underline, unsigned long strikeout, unsigned long charset, unsigned long outPrecision, unsigned long clipPrecision, unsigned long quality, unsigned long pitchAndFamily, const char* face); // 0x006CC0E0
extern const char gszCourier[]; // 0x006DD52C
extern "C" __declspec(dllimport) int __stdcall DeleteObject(void* object); // 0x006CC0D4
extern void* ghGdiDebugFont; // 0x0098A170

extern "C" __declspec(dllimport) int __stdcall wvsprintfA(char* szDest, const char* szFormat, char* args); // 0x006CC4AC
extern "C" __declspec(dllimport) void* __stdcall GetDC(void* hWnd); // 0x006CC44C
extern "C" __declspec(dllimport) int __stdcall ReleaseDC(void* hWnd, void* hDC); // 0x006CC448
extern "C" __declspec(dllimport) void* __stdcall CreateCompatibleDC(void* hdc); // 0x006CC0A0
extern "C" __declspec(dllimport) void* __stdcall SelectObject(void* hdc, void* h); // 0x006CC09C
extern "C" __declspec(dllimport) unsigned long __stdcall SetTextColor(void* hdc, unsigned long color); // 0x006CC0AC
extern "C" __declspec(dllimport) unsigned long __stdcall SetBkColor(void* hdc, unsigned long color); // 0x006CC0B0
extern "C" __declspec(dllimport) int __stdcall SetBkMode(void* hdc, int mode); // 0x006CC0B4
extern "C" __declspec(dllimport) int __stdcall DrawTextA(void* hdc, const char* lpchText, int cchText, tagRECT* lprc, unsigned int format); // 0x006CC534
extern "C" __declspec(dllimport) int __stdcall DeleteDC(void* hdc); // 0x006CC0D8
void* __cdecl GDICORE_GetBufferBitmap(); // 0x006C8020
extern unsigned long gdwGdiDebugTextColor; // 0x0074C5C0
extern void* ghGdiDebugFont; // 0x0098A170

int __fastcall GDICORE_Init(D2GfxSettingsStrc* pSettings, D2TileDrawFunctionsStrc* pHelpers); // 0x006C7A70
int __cdecl GDICORE_Close(); // 0x006C7AB0
int __fastcall GDICORE_CreateSurface(int nValue, int nArg); // 0x006C7C10
int __cdecl GDICORE_CloseSurface(); // 0x006C7CF0
void __stdcall GDICORE_PauseSurface(int nValue); // 0x006C7D30
int __fastcall GDICORE_LockAndSend(void* pObject, char nKey, int a, int b); // 0x006C7D80
int __cdecl GDICORE_EndDraw(); // 0x006C7DF0
int __cdecl GDICORE_BlitWindow(); // 0x006C7E30
int __fastcall GDICORE_ChangeRes(int nUnused, int nMode); // 0x006C80B0
void __fastcall GDICORE_GetScreenSize(int* width, int* height); // 0x006C7F90
void __fastcall GDICORE_SetPalette(tagPALETTEENTRY* pEntries); // 0x006C7FA0
int __fastcall GDICORE_ForwardDraw(void* context, int second, int third, int fourth, int fifth, int unused, int last); // 0x006C8910
int __fastcall GDICORE_CelDrawColor(void* pData, int nX, int nY, unsigned int dwGamma, int nDrawMode, int nPalette); // 0x006C85A0
void __fastcall GDICORE_DrawImageRows(D2GfxDataStrc* pContext, int nX, int nY, int nSkipTop, int nDrawHeight, int nDrawMode); // 0x006C86A0
void __fastcall GDICORE_DrawShadow(void* pData, int nX, int nY); // 0x006C87E0
void __fastcall GDICORE_DrawCelClipped(D2GfxDataStrc* pContext, int nX, int nY, const D2BoundsStrc* pClip, int nDrawMode); // 0x006C8750
void __fastcall GDICORE_DrawAlpha(int nArg1, int nArg2, int a, int b, int c, unsigned char nAlpha); // 0x006C8C00
void __fastcall GDICORE_GdiDebugPrintf(int nX, int nY, const char* szFormat, char* args); // 0x006C8970
int __fastcall GDICORE_DrawAt(int nX, int nY); // 0x006C88B0
void __cdecl GDICORE_ClearCaches(); // 0x006C7AF0

extern D2TileDrawFunctionsStrc* gpTileDrawFunctions; // 0x007C914C
int __cdecl GDICORE_Detect(); // 0x006C7A60
int __cdecl GDICORE_PlayCutscene(); // 0x006C7CC0
void __stdcall GDICORE_OpenSmackCutscene(int nUnused1); // 0x006C7CD0
int __cdecl GDICORE_CheckCutScene(); // 0x006C7CE0
int __cdecl GDICORE_GammaCanBeControlled(); // 0x006C8050
void __stdcall GDICORE_SetAmbientColor(int nUnused1); // 0x006C8060
int __cdecl GDICORE_ActivateWindow(); // 0x006C80F0
int __cdecl GDICORE_SetOption(); // 0x006C8100
int __cdecl GDICORE_GetCacheResults(); // 0x006C8190
D2TileDrawFunctionsStrc* __cdecl GDICORE_GetTileDrawFunctions(); // 0x006C8240
void __stdcall GDICORE_CelDrawHilight(int nUnused1, int nUnused2); // 0x006C88A0
void __stdcall GDICORE_DebugDraw(int nUnused1, int nUnused2); // 0x006C8A40


extern int gnRenderWidth; // 0x007C9138
extern unsigned char* gpPixels_007C9154; // 0x007C9154


// 0x006C7EF0
int __fastcall GDICORE_ConvertPalette(unsigned char* buffer)
{
    unsigned char* row = gpPixels_007C9154;
    for (int y = 0; y < gnRenderHeight; ++y) {
        unsigned char* source = row;
        unsigned char* destination = buffer;
        for (int x = 0; x < gnRenderWidth; ++x) {
            D2RgbQuad006C7FA0Strc* color = &gatGdiColors[*source];
            *destination++ = color->rgbRed;
            *destination++ = color->rgbGreen;
            *destination = color->rgbBlue;
            ++source;
            ++destination;
        }
        row += gnRenderWidth;
        buffer += 3 * gnRenderWidth;
    }
    return 1;
}

D2RgbQuad006C7FA0Strc gatGdiColors[256]; // 0x00989C40

// 0x006C8110
unsigned char __fastcall GDICORE_FindNearestColor(int nRed, int nBlue, int nGreen)
{
    unsigned char nIndex = 0;
    int nBest = 10000;
    for (int i = 1; i < 256; ++i)
    {
        int nDiff = gatGdiColors[i].rgbRed - nRed;
        if (nDiff < 0)
            nDiff = -nDiff;
        const int nRedDiff = nDiff;
        nDiff = gatGdiColors[i].rgbGreen - nGreen;
        if (nDiff < 0)
            nDiff = -nDiff;
        const int nGreenDiff = nDiff;
        nDiff = gatGdiColors[i].rgbBlue - nBlue;
        if (nDiff < 0)
            nDiff = -nDiff;
        nDiff += nGreenDiff;
        if (nDiff + nRedDiff < nBest)
        {
            nBest = nDiff + nRedDiff;
            nIndex = (unsigned char)i;
        }
    }
    return nIndex;
}

struct D2CriticalSectionStrc;
struct D2RgbQuad006C7FA0Strc;

extern "C" __declspec(dllimport) int __stdcall DeleteObject(void* hObject);


void __cdecl GDICORE_DeleteGraphicObject(); // 0x006C8960
extern void* ghBufferBitmap; // 0x0098A164
extern D2TileDrawFunctionsStrc* gpTileDrawFunctions; // 0x007C914C


extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(D2CriticalSectionStrc* pCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(D2CriticalSectionStrc* pCriticalSection);
extern "C" const char gszEmptyAssertText; // 0x006CC837
extern "C" __declspec(noreturn) void __cdecl exit(int nCode); // 0x00681E09
extern int gbRenderPaused; // 0x007C9144


extern "C" __declspec(dllimport) void* __stdcall GetDC(void* hWnd);
extern "C" __declspec(dllimport) int __stdcall ReleaseDC(void* hWnd, void* hDC);
extern "C" __declspec(dllimport) void* __stdcall CreateCompatibleDC(void* hDC);
extern "C" __declspec(dllimport) void* __stdcall SelectObject(void* hDC, void* hObject);
extern "C" __declspec(dllimport) void* __stdcall SelectPalette(void* hDC, void* hPalette, int bForceBackground);
extern "C" __declspec(dllimport) unsigned int __stdcall RealizePalette(void* hDC);
extern "C" __declspec(dllimport) int __stdcall GetClientRect(void* hWnd, tagRECT* pRect);
extern "C" __declspec(dllimport) int __stdcall StretchBlt(void* hDest, int nX, int nY, int nWidth, int nHeight, void* hSrc, int nSrcX, int nSrcY, int nSrcWidth, int nSrcHeight, unsigned long nRop);
extern "C" __declspec(dllimport) int __stdcall GdiFlush();
extern "C" __declspec(dllimport) int __stdcall DeleteDC(void* hDC);
void* __cdecl WINDOW_GetWindow(); // 0x004F59A0
extern int gnRenderHeight; // 0x007C913C
extern void* ghPalette; // 0x0098A160


extern "C" __declspec(dllimport) unsigned int __stdcall SetPaletteEntries(void* hPalette, unsigned int nStart, unsigned int nEntries, const tagPALETTEENTRY* pEntries);
extern "C" void* __cdecl memcpy(void* pDst, const void* pSrc, unsigned int nSize);
extern D2RgbQuad006C7FA0Strc gatGdiColors[256]; // 0x00989C40
extern tagPALETTEENTRY gatGamePalette[256]; // 0x007C8CC8

void* ghRenderWindow; // 0x007C9140

D2PaletteTableStrc gtPaletteView; // 0x0098A040

// 0x006C8000
void __fastcall GDICORE_SetPaletteView(const D2PaletteTableStrc* source)
{
    gtPaletteView = *source;
    gpGfxPaletteView = &gtPaletteView;
}

// 0x006C8030
void __cdecl GDICORE_SetGlobalScale()
{
}

// 0x006C8040
void __cdecl GDICORE_SetGamma()
{
}

// 0x006C8070
void __cdecl GDICORE_UpdatePerspective()
{
}

// 0x006C8080
void __stdcall GDICORE_PerspectiveTransform(int unused1, int unused2, int unused3)
{
}

// 0x006C8090
void __stdcall GDICORE_PerspectiveTransformScale(int unused1, int unused2, int unused3, int unused4)
{
}

// 0x006C80A0
void __cdecl GDICORE_PerspectiveClearScale()
{
}

// The entry points of the GDI renderer, which D2Gfx selects by video mode (gapGraphicsInterfaces).
extern D2GraphicsInterfaceStrc gtGdiGraphicsInterface; // 0x0074C4A8

// Screen width and height for each resolution mode.
extern int gaGdiResolutionSizes[2][4]; // 0x0074C580

void __fastcall GDISMACK_PlaySmacker(D2SmackRecordStrc* pRecord); // 0x006C9900
void __fastcall GDI_DrawLine(int, int, int, int, unsigned char, int); // 0x006C8C80
void __fastcall GDI_UtilDiamond(tagRECT*, int); // 0x006C8F70
void __fastcall GDI_UtilRect(tagRECT*, int); // 0x006C9030
void __fastcall GDI_UtilFilledRect(tagRECT*, int); // 0x006C90E0
void __fastcall GDI_UtilPoint(tagPOINT* pPoint, unsigned char nSize, unsigned char nPaletteIndex); // 0x006C91D0
void __fastcall GDI_ClearScreen(int enabled); // 0x006C9270
int __fastcall GDI_ShadowTileDraw(D2TileLibraryEntryStrc*, int, int, void*, int); // 0x006C9290
int __fastcall GDI_TileDrawTrans(D2TileLibraryEntryStrc*, int, int, unsigned char*, int, int); // 0x006C93A0
int __fastcall GDI_TileDrawLit(D2TileLibraryEntryStrc*, int, int, unsigned char*, int); // 0x006C94B0
void __fastcall GDI_FloorTileDraw(D2TileLibraryEntryStrc*, D2GfxLightExStrc*, int, int, int, int, int, int, int); // 0x006C95D0
void __fastcall GDISMACK_GdiCloseSmacker(D2SmackRecordStrc* pRecord); // 0x006C9640
void __fastcall GDISMACK_GdiDecodeSmacker(const char*, D2SmackRecordStrc*, unsigned char); // 0x006C9710

int gaGdiResolutionSizes[2][4] = { { 640, 800, 0, 0 }, { 480, 600, 0, 0 } }; // 0x0074C580

int gaSelectorValues[8] = { 2, 2, 2, 1, 1, 0, 1, 0 }; // 0x0074C5A0

unsigned long gdwGdiDebugTextColor = 0xFFFFFF; // 0x0074C5C0

void __fastcall GDISMACK_PlaySmacker(D2SmackRecordStrc* pRecord); // 0x006C9900
void __fastcall GDI_DrawLine(int, int, int, int, unsigned char, int); // 0x006C8C80
void __fastcall GDI_UtilDiamond(tagRECT*, int); // 0x006C8F70
void __fastcall GDI_UtilRect(tagRECT*, int); // 0x006C9030
void __fastcall GDI_UtilFilledRect(tagRECT*, int); // 0x006C90E0
extern "C" void __cdecl GDI_UtilPoint(); // 0x006C91D0
extern "C" void __cdecl GDI_ClearScreen(); // 0x006C9270
int __fastcall GDI_ShadowTileDraw(D2TileLibraryEntryStrc*, int, int, void*, int); // 0x006C9290
int __fastcall GDI_TileDrawTrans(D2TileLibraryEntryStrc*, int, int, unsigned char*, int, int); // 0x006C93A0
int __fastcall GDI_TileDrawLit(D2TileLibraryEntryStrc*, int, int, unsigned char*, int); // 0x006C94B0
void __fastcall GDI_FloorTileDraw(D2TileLibraryEntryStrc*, D2GfxLightExStrc*, int, int, int, int, int, int, int); // 0x006C95D0
void __fastcall GDISMACK_GdiCloseSmacker(D2SmackRecordStrc* pRecord); // 0x006C9640
void __fastcall GDISMACK_GdiDecodeSmacker(const char*, D2SmackRecordStrc*, unsigned char); // 0x006C9710

extern D2GraphicsInterfaceStrc gtGdiGraphicsInterface = { (int (__fastcall*)(void* hInstance))&GDICORE_Detect, (int (__fastcall*)(D2GfxSettingsStrc* pSettings, const void* pHelpers))&GDICORE_Init, (int (__fastcall*)())&GDICORE_Close, (int (__fastcall*)(void* hWnd, int nResolutionMode))&GDICORE_CreateSurface, (int (__fastcall*)())&GDICORE_CloseSurface, (void (__fastcall*)(void* hWnd, int nResolutionMode, int nWindowState))&GDICORE_PauseSurface, (int (__fastcall*)(int bClear, unsigned char nRed, unsigned char nGreen, unsigned char nBlue))&GDICORE_LockAndSend, (int (__fastcall*)())&GDICORE_EndDraw, (int (__fastcall*)())&GDICORE_BlitWindow, (int (__fastcall*)(void* hWnd, int nResolutionMode))&GDICORE_ChangeRes, (int (__fastcall*)(unsigned char* pBuffer))&GDICORE_ConvertPalette, (int (__fastcall*)(int bActive, int bWindowed))&GDICORE_ActivateWindow, (int (__fastcall*)(int nOption, int nValue))&GDICORE_SetOption, (int (__fastcall*)())&GDICORE_PlayCutscene, (void (__fastcall*)(const char* szFile, int nResolutionMode, void* pfFrame))&GDICORE_OpenSmackCutscene, (int (__fastcall*)())&GDICORE_CheckCutScene, (void (__fastcall*)(const char* szSmacker, unsigned char* pBuffer, int nVersion))&GDISMACK_GdiDecodeSmacker, (void (__fastcall*)(void* pContext))&GDISMACK_PlaySmacker, (void (__fastcall*)(void* pContext))&GDISMACK_GdiCloseSmacker, (D2CacheStatsStrc* (__fastcall*)())&GDICORE_GetCacheResults, (int (__fastcall*)(int* pWidth, int* pHeight))&GDICORE_GetScreenSize, (void (__fastcall*)(int nScaleFactor))&GDICORE_SetGlobalScale, (int (__fastcall*)(int nGamma))&GDICORE_SetGamma, (int (__fastcall*)())&GDICORE_GammaCanBeControlled, (void (__fastcall*)(int nScaleX, int nScaleY))&GDICORE_UpdatePerspective, (void (__fastcall*)(int nPosX, int nPosY, int nBias, int* pXAdjust, int* pYAdjust))&GDICORE_PerspectiveTransform, (void (__fastcall*)(int nPosX, int nPosY, int nAngle, int* pXAdjust, int* pYAdjust, int bOrder))&GDICORE_PerspectiveTransformScale, (void (__fastcall*)())&GDICORE_PerspectiveClearScale, (void (__fastcall*)(tagPALETTEENTRY* pPalette))&GDICORE_SetPalette, (void (__fastcall*)(D2PaletteTableStrc* pPaletteTables))&GDICORE_SetPaletteView, (void (__fastcall*)(int nRed, int nGreen, int nBlue))&GDICORE_SetAmbientColor, (int (__fastcall*)(D2TileLibraryEntryStrc* pTile, D2GfxLightExStrc* pLight, int nPosX, int nPosY, int nWorldXpos, int nWorldYpos, unsigned char nAlpha, int nScreenPanels, void* pTileData))&GDI_FloorTileDraw, (void (__fastcall*)(D2GfxDataStrc* pData, int nPosX, int nPosY, unsigned int dwGamma, int eDrawMode, int nScreenMode, unsigned char* pPalette))&GDICORE_ForwardDraw, (void (__fastcall*)(D2GfxDataStrc* pData, int nPosX, int nPosY, unsigned int dwGamma, int eDrawMode, unsigned char* pPalette))&GDICORE_DrawImage, (void (__fastcall*)(D2GfxDataStrc* pData, int nPosX, int nPosY, unsigned int dwGamma, int eDrawMode, int nGlobalPaletteShift))&GDICORE_CelDrawColor, (void (__fastcall*)(D2GfxDataStrc* pData, int nPosX, int nPosY, int nSkipLines, int nDrawLines, int eDrawMode))&GDICORE_DrawImageRows, (void (__fastcall*)(D2GfxDataStrc* pData, int nPosX, int nPosY))&GDICORE_DrawShadow, (void (__fastcall*)(D2GfxDataStrc* pData, int nPosX, int nPosY, unsigned char nPaletteIndex))&GDICORE_CelDrawHilight, (void (__fastcall*)(D2GfxDataStrc* pData, int nPosX, int nPosY, const D2BoundsStrc* pCropRect, int eDrawMode))&GDICORE_DrawCelClipped, (int (__fastcall*)(D2TileLibraryEntryStrc* pTile, int nPosX, int nPosY, D2GfxLightStrc* pLight, int nScreenPanels))&GDI_TileDrawLit, (int (__fastcall*)(D2TileLibraryEntryStrc* pTile, int nPosX, int nPosY, D2GfxLightStrc* pLight, int nScreenPanels, unsigned char nAlpha))&GDI_TileDrawTrans, (int (__fastcall*)(D2TileLibraryEntryStrc* pTile, int nPosX, int nPosY, int eDrawMode, int nScreenPanels))&GDI_ShadowTileDraw, (void (__fastcall*)(tagRECT* pRect, unsigned char nPaletteIndex))&GDI_UtilDiamond, (void (__fastcall*)(tagRECT* pRect, unsigned char nPaletteIndex))&GDI_UtilRect, (void (__fastcall*)(tagRECT* pRect, unsigned char nPaletteIndex))&GDI_UtilFilledRect, (void (__fastcall*)(tagPOINT* pPoint, unsigned char nSize, unsigned char nPaletteIndex))&GDI_UtilPoint, (void (__fastcall*)(int nXStart, int nYStart, int nXEnd, int nYEnd, unsigned int dwColor, int eDrawMode))&GDI_DrawBox, (void (__fastcall*)(int nXStart, int nYStart, int nXEnd, int nYEnd, unsigned int dwColor, unsigned char nAlpha))&GDICORE_DrawAlpha, (void (__fastcall*)(int nXStart, int nYStart, int nXEnd, int nYEnd, unsigned int dwColor, unsigned char nAlpha))&GDI_DrawLine, (void (__fastcall*)(int bPartial))&GDI_ClearScreen, (void (__fastcall*)(int nPosX, int nPosY, const char* szFormat, char* va))&GDICORE_GdiDebugPrintf, (void (__fastcall*)(unsigned int* pLight, unsigned int* pPlayerLight, int nPosX, int nPosY))&GDICORE_DebugDraw, (void (__fastcall*)(int nPosX, int nPosY))&GDICORE_DrawAt, (void (__fastcall*)())&GDICORE_ClearCaches }; // 0x0074C4A8

// 0x006C7A60
int __cdecl GDICORE_Detect()
{
    return 1;
}

// 0x006C7A70
int __fastcall GDICORE_Init(D2GfxSettingsStrc* pSettings, D2TileDrawFunctionsStrc* pHelpers)
{
    gpGfxSettings = pSettings;
    gpTileDrawFunctions = pHelpers;
    gpRenderCriticalSection = (D2CriticalSectionStrc*)FOG_Alloc(sizeof(D2CriticalSectionStrc), ".\\Src\\gdiCore.cpp", 0x4B, 0);
    InitializeCriticalSection(gpRenderCriticalSection);
    return 1;
}

// 0x006C7AB0
int __cdecl GDICORE_Close()
{
    if (gpRenderCriticalSection)
    {
        DeleteCriticalSection(gpRenderCriticalSection);
        FOG_Free(gpRenderCriticalSection, ".\\Src\\gdiCore.cpp", 0x59, 0);
        gpRenderCriticalSection = 0;
    }
    return 1;
}

struct D2LogPalette006C7C10Strc;

// 0x006C7AF0
void __cdecl GDICORE_ClearCaches()
{
}

// 0x006C7B00
static void GDICORE_CreateBackBuffer(int nResolution)
{
    D2_ASSERT(!gpSurfaceBits, 111);

    int nWidth;
    int nHeight;
    switch (nResolution)
    {
    case 0:
        nWidth = 640;
        nHeight = 480;
        break;

    case 3:
        nWidth = 1344;
        nHeight = 700;
        break;

    default:
        nWidth = 800;
        nHeight = 600;
        break;
    }

    gnRenderWidth = nWidth;
    gnRenderHeight = nHeight;

    D2BitmapInfoStrc tBitmapInfo;
    memset(&tBitmapInfo, 0, sizeof(tBitmapInfo));
    tBitmapInfo.biSize = 40;
    tBitmapInfo.biWidth = nWidth;
    tBitmapInfo.biHeight = -nHeight;
    tBitmapInfo.biPlanes = 1;
    tBitmapInfo.biBitCount = 8;
    tBitmapInfo.biCompression = 0;

    void* hDC = GetDC(0);
    ghBufferBitmap = CreateDIBSection(hDC, &tBitmapInfo, 0, &gpSurfaceBits, 0, 0);
    ReleaseDC(0, hDC);

    gpBufferFuncs_007C914C->pfnSetBuffer(gpSurfaceBits, gnRenderWidth, gnRenderHeight, 0);
}

// 0x006C7C10
int __fastcall GDICORE_CreateSurface(int nValue, int nArg)
{
    gnValue_007C9140 = nValue;
    GDICORE_CreateBackBuffer(nArg);
    memset(gatGamePalette, 0, sizeof(gatGamePalette));
    D2LogPalette006C7C10Strc tLogPalette;
    tLogPalette.palVersion = 0x300;
    tLogPalette.palNumEntries = 0x100;
    memset(tLogPalette.palPalEntry, 0, sizeof(tLogPalette.palPalEntry));
    ghPalette = CreatePalette(&tLogPalette);
    GDICORE_CreateGraphicFont();
    GDICORE_SetResolution(nArg);
    return 1;
}

// 0x006C7C90
void __cdecl GDICORE_Release()
{
    DeleteObject(ghBufferBitmap);
    gnValue_007C9154 = 0;
    gpTileDrawFunctions->pfFillYBufferTable(0, 0, 0, 0);
}

// 0x006C7CC0
int __cdecl GDICORE_PlayCutscene()
{
    return 0;
}

// 0x006C7CD0
void __stdcall GDICORE_OpenSmackCutscene(int nUnused1)
{
}

// 0x006C7CE0
int __cdecl GDICORE_CheckCutScene()
{
    return 0;
}

// 0x006C7CF0
int __cdecl GDICORE_CloseSurface()
{
    GDICORE_DeleteGraphicObject();
    DeleteObject(ghBufferBitmap);
    gpSurfaceBits = 0;
    gpBufferFuncs_007C914C->pfnSetBuffer(0, 0, 0, 0);
    return 1;
}

// 0x006C7D30
void __stdcall GDICORE_PauseSurface(int nValue)
{
    D2_ASSERT(gpRenderCriticalSection, 0xF9);
    EnterCriticalSection(gpRenderCriticalSection);
    gbRenderPaused = nValue;
    LeaveCriticalSection(gpRenderCriticalSection);
}

// 0x006C7D80
int __fastcall GDICORE_LockAndSend(void* pObject, char nKey, int a, int b)
{
    if (gbRenderPaused)
    {
        return 0;
    }
    D2_ASSERT(gpRenderCriticalSection, 0x10D);
    EnterCriticalSection(gpRenderCriticalSection);
    if (pObject)
    {
        GDI_ApplyClearBuffer(1, nKey, a, b);
    }
    return 1;
}

// 0x006C7DF0
int __cdecl GDICORE_EndDraw()
{
    D2_ASSERT(gpRenderCriticalSection, 0x11D);
    LeaveCriticalSection(gpRenderCriticalSection);
    return 1;
}

// 0x006C7E30
int __cdecl GDICORE_BlitWindow()
{
    void* hDC = GetDC(ghRenderWindow);
    void* hMemoryDC = CreateCompatibleDC(hDC);
    SelectObject(hMemoryDC, ghBufferBitmap);
    SetDIBColorTable(hMemoryDC, 0, 256, gatGdiColors);
    SelectPalette(hDC, ghPalette, 0);
    RealizePalette(hDC);
    tagRECT tRect;
    GetClientRect(WINDOW_GetWindow(), &tRect);
    StretchBlt(hDC, 0, 0, tRect.right - tRect.left, tRect.bottom - tRect.top,
        hMemoryDC, 0, 0, gnRenderWidth, gnRenderHeight, 0xCC0020);
    GdiFlush();
    DeleteDC(hMemoryDC);
    ReleaseDC(ghRenderWindow, hDC);
    return 1;
}

// 0x006C7F90
void __fastcall GDICORE_GetScreenSize(int* width, int* height)
{
    *width = gnRenderWidth;
    *height = gnRenderHeight;
}

// 0x006C7FA0
void __fastcall GDICORE_SetPalette(tagPALETTEENTRY* pEntries)
{
    for (int i = 0; i < 256; ++i)
    {
        gatGdiColors[i].rgbRed = pEntries[i].peRed;
        gatGdiColors[i].rgbGreen = pEntries[i].peGreen;
        gatGdiColors[i].rgbBlue = pEntries[i].peBlue;
    }
    SetPaletteEntries(ghPalette, 0, 256, pEntries);
    memcpy(gatGamePalette, pEntries, sizeof(gatGamePalette));
}

// 0x006C8020
void* __cdecl GDICORE_GetBufferBitmap()
{
    return ghBufferBitmap;
}

// 0x006C8050
int __cdecl GDICORE_GammaCanBeControlled()
{
    return 0;
}

// 0x006C8060
void __stdcall GDICORE_SetAmbientColor(int nUnused1)
{
}

// 0x006C80B0
int __fastcall GDICORE_ChangeRes(int nUnused, int nMode)
{
    DeleteObject(ghBufferBitmap);
    gpSurfaceBits = 0;
    gpBufferFuncs_007C914C->pfnSetBuffer(0, 0, 0, 0);
    GDICORE_CreateBackBuffer(nMode);
    GDICORE_SetResolution(nMode);
    return 1;
}

// 0x006C80F0
int __cdecl GDICORE_ActivateWindow()
{
    return 0;
}

// 0x006C8100
int __cdecl GDICORE_SetOption()
{
    return 0;
}

// 0x006C8190
int __cdecl GDICORE_GetCacheResults()
{
    return 0;
}

// 0x006C81A0
void __fastcall GDICORE_GetPalette(void** phPalette, D2RgbQuad006C7FA0Strc** ppEntries)
{
    D2_ASSERT(phPalette, 546);
    D2_ASSERT(ppEntries, 547);
    *phPalette = ghPalette;
    *ppEntries = gatGdiColors;
}

// 0x006C81E0
void __fastcall GDICORE_GetValues(int* pA, int* pB, int* pC)
{
    D2_ASSERT(pA, 0x230);
    D2_ASSERT(pB, 0x231);
    D2_ASSERT(pC, 0x232);
    *pA = gnValue_007C9154;
    *pB = gnRenderHeight;
    *pC = gnRenderWidth;
}

// 0x006C8240
D2TileDrawFunctionsStrc* __cdecl GDICORE_GetTileDrawFunctions()
{
    return gpTileDrawFunctions;
}

// 0x006C8250
int __fastcall GDICORE_GetSetting(unsigned int nSelector, int* pValue)
{
    *pValue = gaSelectorValues[nSelector];
    switch (nSelector)
    {
    case 0:
        return (int)gpGfxPaletteView->pTransPalettes[2];
    case 1:
        return (int)gpGfxPaletteView->pTransPalettes[1];
    case 2:
        return (int)gpGfxPaletteView->pTransPalettes[0];
    case 3:
        return (int)gpGfxPaletteView->pScreenPalette;
    case 4:
        return (int)gpGfxPaletteView->pLuminancePalette;
    case 6:
        return (int)gpGfxPaletteView->pDarkBlendPalette;
    }
    return 0;
}

int gnGdiOriginX; // 0x0098A168

int gnModeWidth; // 0x0098A16C

// 0x006C82D0
void __fastcall GDICORE_SetResolution(int nMode)
{
    if (nMode != 0)
    {
        gnGdiOriginX = 0;
        if (nMode != 3)
            gnModeWidth = 800;
        else
            gnWideWidth_0098A16C = 1344;
    }
    else
    {
        gnGdiOriginX = 0;
        gnModeWidth = 640;
    }
}

// 0x006C8310
static inline int __stdcall GDICORE_IsCelOffScreen(D2CelStrc* pCel, int nX, int nY, int bCenter)
{
    int nWidth = CelGetWidth(pCel);
    int nHeight = CelGetHeight(pCel);
    if (bCenter)
    {
        nX -= nHeight;
        nWidth += nHeight;
        nHeight >>= 1;
    }

    nX += CelGetOffsetX(pCel);
    if (nX < gnRenderWidth && nWidth + nX >= 0)
    {
        nY += CelGetOffsetY(pCel);
        if (nY >= 0 && nY - nHeight < gnRenderHeight)
            return 0;
    }

    return 1;
}

static
// 0x006C8380
int __stdcall GDICORE_ClipCel(D2CelStrc* cel, int x, int y, const D2BoundsStrc* clip, D2CelClipStrc* result)
{
    int width = CelGetWidth(cel);
    int height = CelGetHeight(cel);
    int left = clip->nLeft > 0 ? clip->nLeft : 0;
    int right = clip->nRight < gnRenderWidth ? clip->nRight : gnRenderWidth;
    if (left > right)
        return 1;
    x += CelGetOffsetX(cel);
    if (x >= right || x + width < left)
        return 1;
    int top = clip->nTop > 0 ? clip->nTop : 0;
    int bottom = clip->nBottom < gnRenderHeight ? clip->nBottom : gnRenderHeight;
    if (top > bottom)
        return 1;
    y += CelGetOffsetY(cel);
    if (y < top || y - height > bottom)
        return 1;
    result->nLeft = left;
    result->nRight = right;
    if (y <= bottom)
        result->nFirstRow = 0;
    else
        result->nFirstRow = y - bottom - 1;
    if (y - height >= top)
        result->nRows = height - result->nFirstRow;
    else
        result->nRows = y - result->nFirstRow - top + 1;
    if (result->nRows <= 0)
    {
        FOG_DisplayHalt("", FOG_GetReturnAddress(), 209);
        exit(-1);
    }
    return 0;
}

// 0x006C84B0
int __fastcall GDICORE_DrawImage(void* pData, int nX, int nY, unsigned int dwGamma, int nDrawMode, void* pPalette)
{
    D2GfxDataStrc* pContext = (D2GfxDataStrc*)pData;
    if (!D2CMPSpriteValidate(pContext, 0, 1))
        return 0;

    if (GDICORE_IsCelOffScreen(pContext->pCel, nX, nY, 0))
        return 0;

    const int nGamma = (unsigned char)dwGamma;
    unsigned char* pGammaTable = 0;
    const int nCaps = GDICORE_GetSetting(nDrawMode, (int*)&dwGamma);
    if (nGamma != 0xFF)
        pGammaTable = gpGfxPaletteView->pShadowLightGammaPalettes[nGamma >> 3];
    if (nDrawMode == 7)
        pGammaTable = gpGfxPaletteView->pRemap;

    CelDraw(pContext, nX, nY, gnGdiOriginX, gnModeWidth,
        gpScreenBuffer_007C9154, gnRenderHeight, gnRenderWidth, (int)pGammaTable, nCaps, (int)pPalette);
    return 1;
}

// 0x006C85A0
int __fastcall GDICORE_CelDrawColor(void* pData, int nX, int nY, unsigned int dwGamma, int nDrawMode, int nPalette)
{
    D2GfxDataStrc* pContext = (D2GfxDataStrc*)pData;
    if (!D2CMPSpriteValidate(pContext, 0, 1))
        return 0;

    if (GDICORE_IsCelOffScreen(pContext->pCel, nX, nY, 0))
        return 0;

    {
        unsigned char* pGammaTable = 0;
        unsigned char* pPaletteTable = 0;
        int nType;
        const int nCaps = GDICORE_GetSetting(nDrawMode, &nType);
        const int nGamma = (unsigned char)dwGamma;
        if (nGamma != 0xFF)
            pGammaTable = gpGfxPaletteView->pShadowLightGammaPalettes[nGamma >> 3];
        if (nDrawMode == 7)
            pGammaTable = gpGfxPaletteView->pRemap;
        if (nPalette)
            pPaletteTable = gpGfxPaletteView->pStandardShiftPalettes[nPalette];

        CelDraw(pContext, nX, nY, gnGdiOriginX, gnModeWidth,
            gpScreenBuffer_007C9154, gnRenderHeight, gnRenderWidth, (int)pGammaTable, nCaps, (int)pPaletteTable);
    }
    return 1;
}

// 0x006C86A0
void __fastcall GDICORE_DrawImageRows(D2GfxDataStrc* pContext, int nX, int nY, int nSkipTop, int nDrawHeight, int nDrawMode)
{
    if (!D2CMPSpriteValidate(pContext, 0, 1))
        return;

    if (GDICORE_IsCelOffScreen(pContext->pCel, nX, nY, 0))
        return;

    CelDrawEx(pContext, nX, nY, gnGdiOriginX, gnModeWidth, gpScreenBuffer_007C9154,
        gnRenderHeight, gnRenderWidth, 0, (unsigned char*)GDICORE_GetSetting(nDrawMode, &nDrawHeight),
        nSkipTop, nDrawHeight, 0);
}

// 0x006C87E0
void __fastcall GDICORE_DrawShadow(void* pData, int nX, int nY)
{
    D2GfxDataStrc* pContext = (D2GfxDataStrc*)pData;
    if (!D2CMPSpriteValidate(pContext, 0, 1))
        return;

    if (GDICORE_IsCelOffScreen(pContext->pCel, nX, nY, 1))
        return;

    unsigned char* pShadowTable = 0;
    if (GDI_GetBlendedShadows())
        pShadowTable = gpGfxPaletteView->pTransPalettes[0];

    CelDrawShadow(pContext, nX, nY, gnGdiOriginX, gnModeWidth,
        gpScreenBuffer_007C9154, gnRenderHeight, gnRenderWidth, pShadowTable, 0);
}

// 0x006C8750
void __fastcall GDICORE_DrawCelClipped(D2GfxDataStrc* pContext, int nX, int nY, const D2BoundsStrc* pClip, int nDrawMode)
{
    D2CelClipStrc tClip = {};
    if (!D2CMPSpriteValidate(pContext, 0, 1))
        return;

    if (GDICORE_ClipCel(pContext->pCel, nX, nY, pClip, &tClip))
        return;

    CelDrawEx(pContext, nX, nY, tClip.nLeft, tClip.nRight, gpScreenBuffer_007C9154, gnRenderHeight, gnRenderWidth, 0,
        (unsigned char*)GDICORE_GetSetting(nDrawMode, (int*)&pClip), tClip.nFirstRow, tClip.nRows, 0);
}
// 0x006C88A0
void __stdcall GDICORE_CelDrawHilight(int nUnused1, int nUnused2)
{
}

// 0x006C88B0
int __fastcall GDICORE_DrawAt(int nX, int nY)
{
    D2_ASSERT(nX > 0 && nX < gnRenderWidth - 80, 0x1AB);
    D2_ASSERT(nY > 0 && nY < gnRenderHeight - 80, 0x1AC);
    return CmpDoLensEffect(gpBuffer_007C9154 + nY * gnRenderWidth + nX, gnRenderWidth);
}

// 0x006C8910
int __fastcall GDICORE_ForwardDraw(void* context, int second, int third, int fourth, int fifth, int unused, int last)
{
    return GDICORE_DrawImage(context, second, third, fourth, fifth, last);
}
