#include "D2Direct3D.h"
#include "D2DDrawTypes.h"
#include "FogApi.h"
#include "D2GlideApi.h"

#define ASSERT(expr,line) if (!(expr)) { FOG_DisplayHalt("",FOG_GetReturnAddress(),line); exit(-1); }
#define MIN(a,b) ((a)<(b)?(a):(b))
#define MAX(a,b) ((a)>(b)?(a):(b))

struct D2Unknown006B7250Strc;
struct D2Direct3DDevice006B7F70Strc;
struct D2Unknown006B7250VtblStrc;
struct D2RectStrc;
struct D2D3DRect006B7F70Strc;
struct D2Direct3DDeviceVtbl006B7F70Strc;

struct D2Unknown006B7250VtblStrc
{
    long (__stdcall* pfnQueryInterface)(D2Unknown006B7250Strc* pThis, const void* riid, void** ppv);
    unsigned long (__stdcall* pfnAddRef)(D2Unknown006B7250Strc* pThis);
    unsigned long (__stdcall* pfnRelease)(D2Unknown006B7250Strc* pThis);
};

struct D2Unknown006B7250Strc
{
    D2Unknown006B7250VtblStrc* pVtbl;
};

extern D2Unknown006B7250Strc* gapGlyphSurfaces[0x60]; // 0x00971150

extern "C" __declspec(dllimport) void* __stdcall CreateCompatibleDC(void* hDC);
extern "C" __declspec(dllimport) void* __stdcall CreateFontA(int cHeight, int cWidth, int cEscapement, int cOrientation, int cWeight, unsigned long bItalic, unsigned long bUnderline, unsigned long bStrikeOut, unsigned long iCharSet, unsigned long iOutPrecision, unsigned long iClipPrecision, unsigned long iQuality, unsigned long iPitchAndFamily, const char* pszFaceName);
extern "C" __declspec(dllimport) void* __stdcall CreateCompatibleBitmap(void* hDC, int cx, int cy);
extern "C" __declspec(dllimport) void* __stdcall SelectObject(void* hDC, void* hObject);
extern "C" __declspec(dllimport) unsigned long __stdcall SetTextColor(void* hDC, unsigned long dwColor);
extern "C" __declspec(dllimport) unsigned long __stdcall SetBkColor(void* hDC, unsigned long dwColor);
extern "C" __declspec(dllimport) int __stdcall SetBkMode(void* hDC, int nMode);
extern "C" __declspec(dllimport) int __stdcall SetRect(D2RectStrc* pRect, int nLeft, int nTop, int nRight, int nBottom);
extern "C" __declspec(dllimport) int __stdcall DrawTextA(void* hDC, const char* szText, int nCount, D2RectStrc* pRect, unsigned int nFormat);
extern "C" __declspec(dllimport) unsigned long __stdcall GetPixel(void* hDC, int nX, int nY);
extern "C" __declspec(dllimport) int __stdcall GetCharWidthA(void* hDC, unsigned int nFirst, unsigned int nLast, int* pWidths);
extern "C" __declspec(dllimport) int __stdcall DeleteObject(void* hObject);
extern "C" __declspec(dllimport) int __stdcall DeleteDC(void* hDC);
extern "C" __declspec(noreturn) void __cdecl exit(int nCode); // 0x00681E09
extern const unsigned int gdwBitMasks[]; // 0x006CE268
extern unsigned long gdwFontTextColor; // 0x0074C0CC
extern unsigned long gdwRenderFlags; // 0x0096F3A8
extern void* gapFontGlyphA_00971150[]; // 0x00971150
extern D2D3DTextureStrc* gapFontGlyphB_009712D0[]; // 0x009712D0
void __fastcall D3DCORE_LogDDrawError(const char* szWhere, int hResult); // 0x006B20E0
int __fastcall D3DCORE_CreateMemoryTexture(D2DDSurfaceStrc** ppSurface, D2D3DTextureStrc** ppTexture, unsigned int nWidth, unsigned int nHeight); // 0x006B3730
int __fastcall D3DCORE_CreateDeviceTexture(void** ppGlyphA, D2D3DTextureStrc** ppGlyphB, int nWidth, int nHeight); // 0x006B58A0
void __fastcall D3DCORE_CopySurface(void* pGlyphA, D2DDSurfaceStrc* pSurface, int nHeight); // 0x006B38A0

void __cdecl D3D_CreateFontTextures(); // 0x006B72A0

void __fastcall D3D_DrawLine(int x1,int y1,int x2,int y2,unsigned char index,unsigned char alpha); // 0x006B7B30

struct D2D3DRect006B7F70Strc
{
    long x1;
    long y1;
    long x2;
    long y2;
};

struct D2Direct3DDeviceVtbl006B7F70Strc
{
    void* unk_00[20];
    long (__stdcall* Clear)(D2Direct3DDevice006B7F70Strc* pDevice, unsigned long nCount, const D2D3DRect006B7F70Strc* pRects, unsigned long nFlags, unsigned long nColor, float fZ, unsigned long nStencil);
};

struct D2Direct3DDevice006B7F70Strc
{
    D2Direct3DDeviceVtbl006B7F70Strc* lpVtbl;
};
extern D2Direct3DDevice006B7F70Strc* gpViewport; // 0x00970E7C

D2Unknown006B7250Strc* gapGlyphTextures[0x60]; // 0x009712D0

extern D2TLVertexStrc gaVertices[4]; // 0x00970F48
static int __stdcall D3D_DrawGlyph(int nX, int nY, char nChar); // 0x006B7530

// 0x006B7250
void __cdecl D3D_ReleaseFontTextures()
{
    for (int i = 0; i < 0x60; ++i)
    {
        if (gapGlyphTextures[i])
        {
            gapGlyphTextures[i]->pVtbl->pfnRelease(gapGlyphTextures[i]);
            gapGlyphTextures[i] = 0;
        }
        if (gapGlyphSurfaces[i])
        {
            gapGlyphSurfaces[i]->pVtbl->pfnRelease(gapGlyphSurfaces[i]);
            gapGlyphSurfaces[i] = 0;
        }
    }
}

unsigned long gdwFontBkColor; // 0x00971148

int ganGlyphWidths[96]; // 0x00970FC8

// 0x006B72A0
void __cdecl D3D_CreateFontTextures()
{
    void* hDC = CreateCompatibleDC(0);
    void* hFont = CreateFontA(10, 0, 0, 0, 400, 0, 0, 0, 0, 0, 0, 0, 1, "Courier");
    void* hBitmap = CreateCompatibleBitmap(hDC, 8, 16);
    SelectObject(hDC, hFont);
    SelectObject(hDC, hBitmap);
    SetTextColor(hDC, gdwFontTextColor);
    SetBkColor(hDC, gdwFontBkColor);
    SetBkMode(hDC, 2);

    D2RectStrc tRect;
    SetRect(&tRect, 0, 0, 8, 16);

    D2DDSurfaceStrc* pSurface = 0;
    D2D3DTextureStrc* pTexture = 0;
    D3DCORE_CreateMemoryTexture(&pSurface, &pTexture, 8, 16);

    for (int nChar = ' '; nChar <= 0x7F; ++nChar)
    {
        char szChar = (char)nChar;
        DrawTextA(hDC, &szChar, 1, &tRect, 0);

        D2DDSurfaceDesc2Strc tDesc = { sizeof(D2DDSurfaceDesc2Strc) };
        long hResult = pSurface->lpVtbl->Lock(pSurface, 0, &tDesc, 0x21, 0);
        if (hResult)
        {
            D3DCORE_LogDDrawError("Failed to lock memory surface", hResult);
        }

        unsigned short* pPixel = (unsigned short*)tDesc.lpSurface;
        for (int nY = 0; nY < 16; ++nY)
        {
            for (int nX = 0; nX < 8; ++nX)
            {
                if (GetPixel(hDC, nX, nY) == gdwFontTextColor)
                {
                    *pPixel++ = 0xFFFF;
                }
                else
                {
                    *pPixel++ = 0;
                }
            }
        }

        hResult = pSurface->lpVtbl->Unlock(pSurface, 0);
        if (hResult)
        {
            D3DCORE_LogDDrawError("Failed to unlock memory surface", hResult);
        }

        D2_ASSERT(D3DCORE_CreateDeviceTexture(&gapFontGlyphA_00971150[nChar - ' '], &gapFontGlyphB_009712D0[nChar - ' '], 8, 16), 0xBF);
        if (gdwRenderFlags & gdwBitMasks[10])
        {
            D3DCORE_CopySurface(gapFontGlyphA_00971150[nChar - ' '], pSurface, 16);
        }
        else
        {
            gapFontGlyphB_009712D0[nChar - ' ']->lpVtbl->Load(gapFontGlyphB_009712D0[nChar - ' '], pTexture);
        }
    }

    pTexture->lpVtbl->Release(pTexture);
    pSurface->lpVtbl->Release(pSurface);
    GetCharWidthA(hDC, 0x20, 0x7F, ganGlyphWidths);
    DeleteObject(hBitmap);
    DeleteObject(hFont);
    DeleteDC(hDC);
}

unsigned long gdwFontTextColor = 0xFFFFFF; // 0x0074C0CC

D2DDSurfaceStrc* gaSurfaces_00971150[96]; // 0x00971150

// 0x006B74F0
void __fastcall D3D_SetPalette(void* pPalette)
{
 if (!pPalette) return;
 D2DDSurfaceStrc** p = gaSurfaces_00971150;
 do {
  D2DDSurfaceStrc* s = *p;
  if (s) {
   int result = s->lpVtbl->SetPalette(s, pPalette);
   if (result) { D3DCORE_LogDDrawError("SetPalette (debug font surface)", result); return; }
  }
  ++p;
 } while ((int)p < (int)(gaSurfaces_00971150 + 96));
}
// 0x006B7530
static int __stdcall D3D_DrawGlyph(int nX, int nY, char nChar)
{
    if (nX > 640)
    {
        return 0;
    }

    if (nX < 0)
    {
        return ganGlyphWidths[nChar];
    }

    if ((unsigned char)(nChar - 0x20) <= 0x5F)
    {
        const int nRight = nX + 8;
        const int nBottom = nY + 16;
        gaVertices[0].fX = (float)nX;
        gaVertices[0].fY = (float)nY;
        gaVertices[1].fX = (float)nX;
        gaVertices[1].fY = (float)nBottom;
        gaVertices[2].fX = (float)nRight;
        gaVertices[2].fY = (float)nBottom;
        gaVertices[3].fX = (float)nRight;
        gaVertices[3].fY = (float)nY;

        nChar -= 0x20;
        gpD3DDevice_00970E78->lpVtbl->SetTexture(gpD3DDevice_00970E78, 0, gapGlyphTextures[nChar]);
        gpD3DDevice_00970E78->lpVtbl->DrawPrimitive(gpD3DDevice_00970E78, 6, 0x1C4, gaVertices, 4, 0x1C);
        return ganGlyphWidths[nChar];
    }

    return ganGlyphWidths[0];
}

typedef char* va_list;
extern "C" __declspec(dllimport) int __stdcall wvsprintfA(char* szOut, const char* szFormat, va_list args);

// 0x006B7630
void __fastcall D3D_OutputString(int nX, int nY, const char* szFormat, va_list args)
{
    char szBuffer[0x200];
    const int nLength = wvsprintfA(szBuffer, szFormat, args);
    const int nStartX = nX;
    D3DCORE_SetColorCombineMode(1);
    D3DCORE_SetAlphaBlendMode(1);
    D3DCORE_SetTextureFilterMode(1);
    for (int i = 0; i < nLength; ++i)
    {
        nX += D3D_DrawGlyph(nX, nY, szBuffer[i]);
        if (szBuffer[i] == '\n')
        {
            nX = nStartX;
            nY += 12;
        }
    }
}

D2TLVertexStrc gaVertices[4]; // 0x00970F48

// 0x006B76D0
char* __fastcall D3D_InitVertices(char* pObject)
{
    D3D_CreateFontTextures();
    gaVertices[0].fX = 0.0f;
    gaVertices[0].fY = 0.0f;
    gaVertices[0].fZ = 0.5f;
    gaVertices[0].fRhw = 1.0f;
    gaVertices[0].dwColor = 0xFFFFFFFF;
    gaVertices[1].dwColor = 0xFFFFFFFF;
    gaVertices[2].dwColor = 0xFFFFFFFF;
    gaVertices[3].dwColor = 0xFFFFFFFF;
    gaVertices[1].fRhw = 1.0f;
    gaVertices[1].fV = 1.0f;
    gaVertices[2].fRhw = 1.0f;
    gaVertices[2].fU = 1.0f;
    gaVertices[2].fV = 1.0f;
    gaVertices[3].fRhw = 1.0f;
    gaVertices[3].fU = 1.0f;
    gaVertices[0].fU = 0.0f;
    gaVertices[0].fV = 0.0f;
    gaVertices[1].fX = 0.0f;
    gaVertices[1].fY = 0.0f;
    gaVertices[1].fU = 0.0f;
    gaVertices[2].fX = 0.0f;
    gaVertices[2].fY = 0.0f;
    gaVertices[3].fX = 0.0f;
    gaVertices[3].fY = 0.0f;
    gaVertices[3].fV = 0.0f;
    gaVertices[1].fZ = 0.5f;
    gaVertices[2].fZ = 0.5f;
    gaVertices[3].fZ = 0.5f;
    return pObject + 0x6000;
}

// 0x006B77A0
int __cdecl D3D_GetBlendedShadows()
{
    return gpGfxSettings->bBlendedShadows;
}

static inline int D3D_ClipToSize(int nValue, int nSize)
{
    int nClipped = nValue > 0 ? nValue : 0;
    return nClipped < nSize - 1 ? nClipped : nSize - 1;
}

// 0x006B77B0
void __fastcall D3D_DrawBox(int nX1, int nY1, int nX2, int nY2, unsigned char nColor, int nMode)
{
    nX1 = D3D_ClipToSize(nX1, gnRenderWidth);
    nX2 = D3D_ClipToSize(nX2, gnRenderWidth);
    if (nX1 == nX2)
        return;

    nY1 = D3D_ClipToSize(nY1, gnRenderHeight);
    nY2 = D3D_ClipToSize(nY2, gnRenderHeight);
    if (nY2 == nY1)
        return;

    D2_ASSERT(nY2 > nY1, 0x2B);

    D3DCORE_SetColorCombineMode(2);
    D3DCORE_SetAlphaBlendMode(4);
    D3DCORE_SetTextureFilterMode(1);

    D2TLVertexStrc tVertices[4];
    tVertices[0].fX = (float)nX1;
    tVertices[0].fY = (float)nY1;
    tVertices[0].fZ = 0.5f;
    tVertices[0].fRhw = 1.0f;
    tVertices[0].fU = 0.0f;
    tVertices[0].fV = 0.0f;
    tVertices[1].fX = (float)nX1;
    tVertices[1].fY = (float)nY2;
    tVertices[1].fZ = 0.5f;
    tVertices[1].fRhw = 1.0f;
    tVertices[1].fU = 0.0f;
    tVertices[1].fV = 0.0f;
    tVertices[2].fX = (float)nX2;
    tVertices[2].fY = (float)nY2;
    tVertices[2].fZ = 0.5f;
    tVertices[2].fRhw = 1.0f;
    tVertices[2].fU = 0.0f;
    tVertices[2].fV = 0.0f;
    tVertices[3].fX = (float)nX2;
    tVertices[3].fY = (float)nY1;
    tVertices[3].fZ = 0.5f;
    tVertices[3].fRhw = 1.0f;
    tVertices[3].fU = 0.0f;
    tVertices[3].fV = 0.0f;

    unsigned int dwColor = D3DCORE_GetColor(nColor) & 0xFFFFFF;
    switch (nMode)
    {
    case 0:
        dwColor |= 0x40000000;
        break;
    case 1:
        dwColor |= 0x80000000;
        break;
    case 2:
        dwColor |= 0xC0000000;
        break;
    default:
        dwColor |= 0xFF000000;
        break;
    }

    tVertices[0].dwColor = dwColor;
    tVertices[1].dwColor = dwColor;
    tVertices[2].dwColor = dwColor;
    tVertices[3].dwColor = dwColor;
    gpD3DDevice_00970E78->lpVtbl->DrawPrimitive(gpD3DDevice_00970E78, 6, 0x1C4, tVertices, 4, 0x1C);
}

struct D2Point006B7F20Strc;
extern "C" __declspec(noreturn) void __cdecl exit(int); // 0x00681E09

int __fastcall D3D_DrawBox(int nLeft, int nTop, int nRight, int nBottom, int nValue, int nMode); // 0x006B77B0

struct D2Point006B7F20Strc
{
    int nX;
    int nY;
};

static inline int ClampCoordinate(int value, int extent)
{
    value = value > 0 ? value : 0;
    return value < extent - 1 ? value : extent - 1;
}

// 0x006B7980
void __fastcall D3D_DrawBoxAlpha(int left, int top, int right, int bottom, unsigned char color, unsigned char alpha)
{
    left = ClampCoordinate(left, gnRenderWidth);
    right = ClampCoordinate(right, gnRenderWidth);
    if (left == right)
        return;
    top = ClampCoordinate(top, gnRenderHeight);
    bottom = ClampCoordinate(bottom, gnRenderHeight);
    if (bottom == top)
        return;
    if (bottom <= top)
    {
        FOG_DisplayHalt("", FOG_GetReturnAddress(), 0x68);
        exit(-1);
    }
    D3DCORE_SetColorCombineMode(2);
    D3DCORE_SetAlphaBlendMode(4);
    D3DCORE_SetTextureFilterMode(1);

    D2TLVertexStrc vertices[4];
    vertices[0].fX = (float)left;
    vertices[0].fY = (float)top;
    vertices[0].fZ = 0.5f;
    vertices[0].fRhw = 1.0f;
    vertices[0].fU = 0.0f;
    vertices[0].fV = 0.0f;
    vertices[1].fX = (float)left;
    vertices[1].fY = (float)bottom;
    vertices[1].fZ = 0.5f;
    vertices[1].fRhw = 1.0f;
    vertices[1].fU = 0.0f;
    vertices[1].fV = 0.0f;
    vertices[2].fX = (float)right;
    vertices[2].fY = (float)bottom;
    vertices[2].fZ = 0.5f;
    vertices[2].fRhw = 1.0f;
    vertices[2].fU = 0.0f;
    vertices[2].fV = 0.0f;
    vertices[3].fX = (float)right;
    vertices[3].fY = (float)top;
    vertices[3].fZ = 0.5f;
    vertices[3].fRhw = 1.0f;
    vertices[3].fU = 0.0f;
    vertices[3].fV = 0.0f;
    unsigned int diffuse = (D3DCORE_GetColor(color) & 0x00FFFFFF) | ((unsigned int)alpha << 24);
    vertices[0].dwColor = diffuse;
    vertices[1].dwColor = diffuse;
    vertices[2].dwColor = diffuse;
    vertices[3].dwColor = diffuse;
    gpD3DDevice_00970E78->lpVtbl->DrawPrimitive(gpD3DDevice_00970E78, 6, 0x1C4, vertices, 4, 0x1C);
}

// 0x006B7B30
void __fastcall D3D_DrawLine(int x1,int y1,int x2,int y2,unsigned char index,unsigned char alpha)
{
 if(x2<0 && x1<0) return;
 if(x2>=gnRenderWidth && x1>=gnRenderWidth) return;
 if(y2<0 && y1<0) return;
 if(y2>=gnRenderHeight && y1>=gnRenderHeight) return;
 unsigned int color=D3DCORE_GetColor(index);
 D3DCORE_SetColorCombineMode(2);
 if(alpha==255) D3DCORE_SetAlphaBlendMode(1);
 else {
  D3DCORE_SetAlphaBlendMode(4);
  color=(color&0xFFFFFF)|((unsigned int)alpha<<24);
 }
 D3DCORE_SetTextureFilterMode(1);
 if(x1==x2 && y1==y2) {
  D2TLVertexStrc point;
  point.fX=(float)x1;point.fY=(float)y1;point.fZ=0.5f;point.fRhw=1.0f;
  point.dwColor=color;point.fU=0.0f;point.fV=0.0f;
  gpD3DDevice_00970E78->lpVtbl->DrawPrimitive(gpD3DDevice_00970E78,1,0x1C4,&point,1,0x1C);
  return;
 } else {
 D2TLVertexStrc line[2];
 line[0].fX=(float)x1;line[0].fY=(float)y1;line[0].fZ=0.5f;line[0].fRhw=1.0f;
 line[0].dwColor=color;line[0].fU=0.0f;line[0].fV=0.0f;
 line[1].fX=(float)x2;line[1].fY=(float)y2;line[1].fZ=0.5f;line[1].fRhw=1.0f;
 line[1].dwColor=color;line[1].fU=0.0f;line[1].fV=0.0f;
 gpD3DDevice_00970E78->lpVtbl->DrawPrimitive(gpD3DDevice_00970E78,2,0x1C4,line,2,0x1C);
 }
}

// 0x006B7C90
void __fastcall D3D_UtilDiamond(D2RectStrc* pRect, int nColor)
{
    D2_ASSERT(pRect->nLeft <= pRect->nRight, 0xC5);
    D2_ASSERT(pRect->nTop <= pRect->nBottom, 0xC6);

    int nLeft = pRect->nLeft;
    int nTop = pRect->nTop;
    unsigned int nWidth = pRect->nRight - nLeft;
    unsigned int nHeight = pRect->nBottom - nTop;
    if (!nWidth)
    {
        return;
    }
    if (!nHeight)
    {
        return;
    }

    int nMidX = nLeft + (nWidth >> 1);
    int nMidY = nTop + (nHeight >> 1);
    int nRight = nLeft + nWidth;
    int nBottom = nTop + nHeight;
    if (nRight < 0 || nLeft > gnRenderWidth || nBottom < 0 || nTop > gnRenderHeight)
    {
        return;
    }

    D3D_DrawLine(nMidX, nTop, nRight, nMidY, nColor, 0xFF);
    D3D_DrawLine(nRight, nMidY, nMidX, nBottom, nColor, 0xFF);
    D3D_DrawLine(nMidX, nBottom, nLeft, nMidY, nColor, 0xFF);
    D3D_DrawLine(nLeft, nMidY, nMidX, nTop, nColor, 0xFF);
}

// 0x006B7D80
void __fastcall D3D_UtilRect(D2RectStrc* rect,int color) {
    ASSERT(rect->nLeft<=rect->nRight,235);
    ASSERT(rect->nTop<=rect->nBottom,236);
    int left=MIN(MAX(rect->nLeft,0),gnRenderWidth-1);
    int right=MIN(MAX(rect->nRight,0),gnRenderWidth-1);
    if (left==right) return;
    int top=MIN(MAX(rect->nTop,0),gnRenderHeight-1);
    int bottom=MIN(MAX(rect->nBottom,0),gnRenderHeight-1);
    if (top==bottom) return;
    ASSERT(bottom>top,252);
    D3D_DrawLine(left,top,right,top,color,255);
    D3D_DrawLine(right,top,right,bottom,color,255);
    D3D_DrawLine(right,bottom,left,bottom,color,255);
    D3D_DrawLine(left,bottom,left,top,color,255);
}

// 0x006B7ED0
int __fastcall D3D_UtilFilledRect(D2RectStrc* pRect, int nValue)
{
    D2_ASSERT(pRect->nLeft <= pRect->nRight, 0x10C);
    D2_ASSERT(pRect->nTop <= pRect->nBottom, 0x10D);
    return D3D_DrawBox(pRect->nLeft, pRect->nTop, pRect->nRight, pRect->nBottom, nValue, 5);
}

// 0x006B7F20
void __fastcall D3D_UtilPoint(D2Point006B7F20Strc* pPoint, unsigned char nSize, int nValue)
{
    if (nSize)
    {
        --nSize;
        D2RectStrc tRect;
        SetRect(&tRect, pPoint->nX - nSize, pPoint->nY - nSize, pPoint->nX + nSize + 1, pPoint->nY + nSize + 1);
        D3D_DrawBox(tRect.nLeft, tRect.nTop, tRect.nRight, tRect.nBottom, nValue, 5);
    }
}

// 0x006B7F70
void __fastcall D3D_ClearScreen(int){
    if (gdwRenderFlags & gdwBitMasks[10])
    {
        D3DCORE_Flush();
        return;
    }
    D2D3DRect006B7F70Strc tRect;
    tRect.x1 = 0;
    tRect.y1 = 0;
    tRect.x2 = gnRenderWidth;
    tRect.y2 = gnRenderHeight;
    gpViewport->lpVtbl->Clear(gpViewport, 1, &tRect, 1, 0xFF000000, 0.0f, 0);
}
