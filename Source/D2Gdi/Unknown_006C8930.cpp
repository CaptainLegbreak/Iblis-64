#include "D2Gdi.h"

#include "D2Win32Base.h"

extern "C" __declspec(dllimport) void* __stdcall CreateFontA(int height, int width, int escapement, int orientation, int weight, unsigned long italic, unsigned long underline, unsigned long strikeout, unsigned long charset, unsigned long outPrecision, unsigned long clipPrecision, unsigned long quality, unsigned long pitchAndFamily, const char* face); // 0x006CC0E0
extern "C" __declspec(dllimport) int __stdcall DeleteObject(void* object); // 0x006CC0D4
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

void* ghGdiDebugFont; // 0x0098A170

// 0x006C8930
void __cdecl GDICORE_CreateGraphicFont()
{
    ghGdiDebugFont = CreateFontA(10, 0, 0, 0, 400, 0, 0, 0, 0, 0, 0, 0, 1, "Courier");
}

// 0x006C8960
void __cdecl GDICORE_DeleteGraphicObject()
{
    DeleteObject(ghGdiDebugFont);
}

unsigned long gdwGdiDebugBkColor; // 0x0098A174

// 0x006C8970
void __fastcall GDICORE_GdiDebugPrintf(int nX, int nY, const char* szFormat, char* args)
{
    int anText[0x200 / sizeof(int)];
    wvsprintfA((char*)anText, szFormat, args);
    void* hScreenDC = GetDC(0);
    void* hDC = CreateCompatibleDC(hScreenDC);
    SelectObject(hDC, GDICORE_GetBufferBitmap());
    SelectObject(hDC, ghGdiDebugFont);
    SetTextColor(hDC, gdwGdiDebugTextColor);
    SetBkColor(hDC, gdwGdiDebugBkColor);
    SetBkMode(hDC, 1);
    tagRECT tRect;
    SetRect(&tRect, nX, nY, gnRenderWidth - nX, gnRenderHeight - nY);
    DrawTextA(hDC, (char*)anText, -1, &tRect, 0);
    DeleteDC(hDC);
    ReleaseDC(0, hScreenDC);
}

// 0x006C8A40
void __stdcall GDICORE_DebugDraw(int nUnused1, int nUnused2)
{
}

