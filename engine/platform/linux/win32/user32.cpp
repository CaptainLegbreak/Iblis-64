// The Linux build's Win32 library (docs/LINUX.md, L3): the window, drawing, input, registry, shell and media calls.
// The Linux build draws, plays sound and reads input through SDL (engine/platform, L6); a headless server and the
// replay cases make none of these calls. Until L6 each does what a machine without the feature would: windows,
// devices and media fail to open, queries answer nothing, the registry is empty.
#include "win32_internal.h"

#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <sys/stat.h>
#include <unistd.h>

using namespace iblis_win32;

namespace
{
std::string gsCommandLine;
const long E_FAIL = (long)0x80004005;
}

extern "C" {

// ---- The entry point and the command line ----------------------------------------------------------------------------

int WinMain(void* hInstance, void* hPrevInstance, char* szCmdLine, int nShow);
HMODULE GetModuleHandleA(LPCSTR);

int main(int argc, char** argv)
{
    // GetCommandLineA: the program's Windows path, quoted, then its arguments as given
    char a[MAX_PATH];
    GetModuleFileNameA(nullptr, a, sizeof(a));
    gsCommandLine = std::string("\"") + a + "\"";
    std::string sArgs;
    for (int i = 1; i < argc; ++i)
    {
        sArgs += (i > 1 ? " " : "");
        sArgs += argv[i];
    }
    if (!sArgs.empty())
        gsCommandLine += " " + sArgs;
    static std::string gsArgs;
    gsArgs = sArgs;
    return WinMain(GetModuleHandleA(nullptr), nullptr, &gsArgs[0], 1);
}

LPSTR GetCommandLineA(void) { return &gsCommandLine[0]; }

// ---- Rectangles and strings ------------------------------------------------------------------------------------------

BOOL SetRect(RECT* p, int l, int t, int r, int b) { p->left = l; p->top = t; p->right = r; p->bottom = b; return TRUE; }
BOOL CopyRect(RECT* d, const RECT* s) { *d = *s; return TRUE; }
BOOL PtInRect(const RECT* p, POINT pt) { return pt.x >= p->left && pt.x < p->right && pt.y >= p->top && pt.y < p->bottom; }

BOOL IntersectRect(RECT* d, const RECT* a, const RECT* b)
{
    d->left = a->left > b->left ? a->left : b->left;
    d->top = a->top > b->top ? a->top : b->top;
    d->right = a->right < b->right ? a->right : b->right;
    d->bottom = a->bottom < b->bottom ? a->bottom : b->bottom;
    if (d->left >= d->right || d->top >= d->bottom)
    {
        d->left = d->top = d->right = d->bottom = 0;
        return FALSE;
    }
    return TRUE;
}

DWORD CharLowerBuffA(LPSTR s, DWORD n) { for (DWORD i = 0; i < n; ++i) s[i] = (char)tolower((unsigned char)s[i]); return n; }
LPSTR CharNextA(LPCSTR p) { return (LPSTR)(*p ? p + 1 : p); }

int MessageBoxA(HWND, LPCSTR szText, LPCSTR szCaption, UINT)
{
    fprintf(stderr, "%s: %s\n", szCaption ? szCaption : "Message", szText ? szText : "");
    return 1;   // IDOK
}

// ---- Windows, messages, input (L6) -----------------------------------------------------------------------------------

HWND CreateWindowExA(DWORD, LPCSTR, LPCSTR, DWORD, int, int, int, int, HWND, HMENU, HINSTANCE, void*) { return nullptr; }
WORD RegisterClassA(const void*) { return 1; }
BOOL UnregisterClassA(LPCSTR, HINSTANCE) { return TRUE; }
BOOL DestroyWindow(HWND) { return TRUE; }
LRESULT DefWindowProcA(HWND, UINT, WPARAM, LPARAM) { return 0; }
LRESULT CallWindowProcA(void*, HWND, UINT, WPARAM, LPARAM) { return 0; }
LRESULT SendMessageA(HWND, UINT, WPARAM, LPARAM) { return 0; }
BOOL PeekMessageA(void*, HWND, UINT, UINT, UINT) { return FALSE; }
BOOL GetMessageA(void*, HWND, UINT, UINT) { return FALSE; }
BOOL TranslateMessage(const void*) { return FALSE; }
LRESULT DispatchMessageA(const void*) { return 0; }
void PostQuitMessage(int) {}
HACCEL LoadAcceleratorsA(HINSTANCE, LPCSTR) { return nullptr; }
int TranslateAcceleratorA(HWND, HACCEL, void*) { return 0; }
BOOL ShowWindow(HWND, int) { return FALSE; }
BOOL UpdateWindow(HWND) { return TRUE; }
BOOL MoveWindow(HWND, int, int, int, int, BOOL) { return TRUE; }
BOOL SetWindowPos(HWND, HWND, int, int, int, int, UINT) { return TRUE; }
LONG_PTR SetWindowLongPtrA(HWND, int, LONG_PTR) { return 0; }
BOOL GetWindowRect(HWND, RECT* p) { SetRect(p, 0, 0, 800, 600); return TRUE; }
BOOL GetClientRect(HWND, RECT* p) { SetRect(p, 0, 0, 800, 600); return TRUE; }
BOOL GetWindowPlacement(HWND, void*) { return FALSE; }
BOOL AdjustWindowRectEx(RECT*, DWORD, BOOL, DWORD) { return TRUE; }
HWND FindWindowA(LPCSTR, LPCSTR) { return nullptr; }
HWND GetDesktopWindow(void) { return nullptr; }
HWND SetFocus(HWND) { return nullptr; }
BOOL SetForegroundWindow(HWND) { return TRUE; }
BOOL IsWindow(HWND h) { return h != nullptr; }
BOOL IsWindowVisible(HWND) { return FALSE; }
BOOL IsIconic(HWND) { return FALSE; }
int GetSystemMetrics(int n) { return n == 0 ? 1920 : n == 1 ? 1080 : 0; }   // SM_CXSCREEN, SM_CYSCREEN
BOOL SystemParametersInfoA(UINT, UINT, void*, UINT) { return FALSE; }
LONG ChangeDisplaySettingsA(void*, DWORD) { return 0; }
HMONITOR MonitorFromWindow(HWND, DWORD) { return nullptr; }
BOOL GetMonitorInfoA(HMONITOR, void*) { return FALSE; }
HCURSOR LoadCursorA(HINSTANCE, LPCSTR) { return nullptr; }
HANDLE LoadImageA(HINSTANCE, LPCSTR, UINT, int, int, UINT) { return nullptr; }
int ShowCursor(BOOL b) { return b ? 0 : -1; }
BOOL GetCursorPos(POINT* p) { p->x = p->y = 0; return TRUE; }
BOOL SetCursorPos(int, int) { return TRUE; }
short GetAsyncKeyState(int) { return 0; }
short GetKeyState(int) { return 0; }
void* GetKeyboardLayout(DWORD) { return (void*)(LONG_PTR)0x04090409; }
BOOL TrackMouseEvent(void*) { return TRUE; }
BOOL OpenClipboard(HWND) { return FALSE; }
BOOL CloseClipboard(void) { return TRUE; }
BOOL EmptyClipboard(void) { return FALSE; }
HANDLE GetClipboardData(UINT) { return nullptr; }
HANDLE SetClipboardData(UINT, HANDLE) { return nullptr; }
BOOL IsClipboardFormatAvailable(UINT) { return FALSE; }

// ---- GDI (L6) ---------------------------------------------------------------------------------------------------------

HDC GetDC(HWND) { return nullptr; }
int ReleaseDC(HWND, HDC) { return 1; }
HDC CreateDCA(LPCSTR, LPCSTR, LPCSTR, const void*) { return nullptr; }
HDC CreateCompatibleDC(HDC) { return nullptr; }
BOOL DeleteDC(HDC) { return TRUE; }
HBITMAP CreateBitmap(int, int, UINT, UINT, const void*) { return nullptr; }
HBITMAP CreateCompatibleBitmap(HDC, int, int) { return nullptr; }
HBITMAP CreateDIBSection(HDC, const void*, UINT, void** ppBits, HANDLE, DWORD) { if (ppBits) *ppBits = nullptr; return nullptr; }
HFONT CreateFontA(int, int, int, int, int, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, LPCSTR) { return nullptr; }
HPALETTE CreatePalette(const void*) { return nullptr; }
HGDIOBJ SelectObject(HDC, HGDIOBJ) { return nullptr; }
HPALETTE SelectPalette(HDC, HPALETTE, BOOL) { return nullptr; }
UINT RealizePalette(HDC) { return 0; }
UINT SetPaletteEntries(HPALETTE, UINT, UINT, const void*) { return 0; }
UINT SetDIBColorTable(HDC, UINT, UINT, const void*) { return 0; }
BOOL DeleteObject(HGDIOBJ) { return TRUE; }
HGDIOBJ GetStockObject(int) { return nullptr; }
DWORD SetBkColor(HDC, DWORD) { return 0; }
int SetBkMode(HDC, int) { return 0; }
DWORD SetTextColor(HDC, DWORD) { return 0; }
int DrawTextA(HDC, LPCSTR, int, RECT*, UINT) { return 0; }
BOOL GetCharWidthA(HDC, UINT, UINT, int* p) { if (p) *p = 0; return FALSE; }
DWORD GetPixel(HDC, int, int) { return 0xFFFFFFFFu; }
BOOL StretchBlt(HDC, int, int, int, int, HDC, int, int, int, int, DWORD) { return FALSE; }
BOOL GdiFlush(void) { return TRUE; }
DWORD GdiSetBatchLimit(DWORD) { return 1; }

// ---- DirectDraw, DirectSound, the movie libraries (L6) -----------------------------------------------------------------

long DirectDrawCreate(void*, void** pp, void*) { if (pp) *pp = nullptr; return E_FAIL; }
long DirectDrawEnumerateA(void*, void*) { return E_FAIL; }
long DirectSoundCreate(const void*, void** pp, void*) { if (pp) *pp = nullptr; return E_FAIL; }
long DirectSoundEnumerateA(void*, void*) { return E_FAIL; }
void* BinkOpen(const char*, unsigned) { return nullptr; }
void BinkClose(void*) {}
int BinkDoFrame(void*) { return 0; }
void BinkNextFrame(void*) {}
int BinkWait(void*) { return 0; }
int BinkCopyToBuffer(void*, void*, int, unsigned, unsigned, unsigned, unsigned) { return 0; }
int BinkDDSurfaceType(void*) { return 0; }
void* BinkOpenDirectSound(unsigned long long) { return nullptr; }
int BinkSetSoundSystem(void*, unsigned long long) { return 0; }
void* SmackOpen(const char*, unsigned, unsigned) { return nullptr; }
void SmackClose(void*) {}
unsigned SmackDoFrame(void*) { return 0; }
void SmackNextFrame(void*) {}
unsigned SmackWait(void*) { return 0; }
void SmackToBuffer(void*, unsigned, unsigned, unsigned, unsigned, void*, unsigned) {}
int ijlInit(void*) { return -1; }
int ijlFree(void*) { return -1; }
int ijlWrite(void*, int) { return -1; }

// ---- The engine's SDL presentation (engine/platform/SdlVideo.cpp; L6): not requested ----------------------------------

int IBLIS_SDL_Requested(void) { return 0; }
int IBLIS_SDL_WindowedRequested(void) { return 0; }
int IBLIS_SDL_Open(void*, int, int) { return 0; }
void IBLIS_SDL_Close(void) {}
int IBLIS_SDL_Present(const void*, int, int, int, const void*) { return 0; }
int IBLIS_SDL_PresentLayers(const void*, int, int, int, const void*, const void*, int, int, int) { return 0; }
int IBLIS_SDL_PresentMovie(const void*, int, int, int, const void*) { return 0; }
void IBLIS_SDL_Resize(int, int) {}
void IBLIS_SDL_GetDesktopSize(int* pW, int* pH) { if (pW) *pW = 1920; if (pH) *pH = 1080; }
int IBLIS_SDL_FrameToWindow(int* , int*) { return 0; }
int IBLIS_SDL_FrameToScreen(int*, int*) { return 0; }

// ---- IME (L6) ---------------------------------------------------------------------------------------------------------

HIMC ImmGetContext(HWND) { return nullptr; }
BOOL ImmReleaseContext(HWND, HIMC) { return TRUE; }
BOOL ImmIsIME(void*) { return FALSE; }
BOOL ImmGetOpenStatus(HIMC) { return FALSE; }
BOOL ImmSetOpenStatus(HIMC, BOOL) { return FALSE; }
BOOL ImmGetConversionStatus(HIMC, LPDWORD a, LPDWORD b) { if (a) *a = 0; if (b) *b = 0; return FALSE; }
BOOL ImmSetConversionStatus(HIMC, DWORD, DWORD) { return FALSE; }
LONG ImmGetCompositionStringA(HIMC, DWORD, void*, DWORD) { return 0; }
DWORD ImmGetCandidateListA(HIMC, DWORD, void*, DWORD) { return 0; }
DWORD ImmGetCandidateListCountA(HIMC, LPDWORD p) { if (p) *p = 0; return 0; }
BOOL ImmSimulateHotKey(HWND, DWORD) { return FALSE; }

// ---- The registry: empty (the engine's settings are IblisEngine.ini's) -------------------------------------------------

LONG RegOpenKeyA(HKEY, LPCSTR, HKEY* p) { if (p) *p = nullptr; return ERROR_FILE_NOT_FOUND; }
LONG RegOpenKeyExA(HKEY, LPCSTR, DWORD, DWORD, HKEY* p) { if (p) *p = nullptr; return ERROR_FILE_NOT_FOUND; }
LONG RegCreateKeyA(HKEY, LPCSTR, HKEY* p) { if (p) *p = nullptr; return ERROR_ACCESS_DENIED; }
LONG RegCreateKeyExA(HKEY, LPCSTR, DWORD, LPSTR, DWORD, DWORD, void*, HKEY* p, LPDWORD) { if (p) *p = nullptr; return ERROR_ACCESS_DENIED; }
LONG RegCloseKey(HKEY) { return ERROR_SUCCESS; }
LONG RegQueryValueExA(HKEY, LPCSTR, LPDWORD, LPDWORD, BYTE*, LPDWORD) { return ERROR_FILE_NOT_FOUND; }
LONG RegSetValueExA(HKEY, LPCSTR, DWORD, DWORD, const BYTE*, DWORD) { return ERROR_ACCESS_DENIED; }
LONG RegDeleteKeyA(HKEY, LPCSTR) { return ERROR_FILE_NOT_FOUND; }
LONG RegDeleteValueA(HKEY, LPCSTR) { return ERROR_FILE_NOT_FOUND; }
LONG RegEnumValueA(HKEY, DWORD, LPSTR, LPDWORD, LPDWORD, LPDWORD, BYTE*, LPDWORD) { return ERROR_NO_MORE_ITEMS; }
LONG RegFlushKey(HKEY) { return ERROR_SUCCESS; }

// ---- Security, services, certificates: absent --------------------------------------------------------------------------

BOOL GetUserNameA(LPSTR sz, LPDWORD pSize)
{
    const char* p = getenv("USER");
    const std::string s = p && *p ? p : "player";
    if (s.size() + 1 > *pSize)
    {
        *pSize = (DWORD)s.size() + 1;
        return FALSE;
    }
    memcpy(sz, s.c_str(), s.size() + 1);
    *pSize = (DWORD)s.size() + 1;
    return TRUE;
}

BOOL AllocateAndInitializeSid(const void*, BYTE, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, void** p) { if (p) *p = nullptr; return FALSE; }
void* FreeSid(void*) { return nullptr; }
BOOL CheckTokenMembership(HANDLE, void*, BOOL* p) { if (p) *p = FALSE; return FALSE; }
void* OpenSCManagerA(LPCSTR, LPCSTR, DWORD) { return nullptr; }
void* OpenServiceA(void*, LPCSTR, DWORD) { return nullptr; }
BOOL CloseServiceHandle(void*) { return TRUE; }
BOOL StartServiceCtrlDispatcherA(const void*) { return FALSE; }
void* RegisterServiceCtrlHandlerA(LPCSTR, void*) { return nullptr; }
BOOL SetServiceStatus(void*, void*) { return FALSE; }
LONG BNCLIENT_WinVerifyTrust(HWND, void*, void*) { return (LONG)0x800B0100; }   // TRUST_E_NOSIGNATURE
BOOL CryptQueryObject(DWORD, const void*, DWORD, DWORD, DWORD, LPDWORD, LPDWORD, LPDWORD, void**, void**, const void**) { return FALSE; }
BOOL CryptMsgGetParam(void*, DWORD, DWORD, void*, LPDWORD) { return FALSE; }
BOOL CryptMsgClose(void*) { return TRUE; }
void* CertFindCertificateInStore(void*, DWORD, DWORD, DWORD, const void*, const void*) { return nullptr; }
BOOL CertFreeCertificateContext(const void*) { return TRUE; }
BOOL CertCloseStore(void*, DWORD) { return TRUE; }
DWORD CertGetNameStringW(const void*, DWORD, DWORD, void*, char16_t* p, DWORD n) { if (p && n) p[0] = 0; return 1; }
BOOL VerQueryValueA(const void*, LPCSTR, void** pp, UINT* pn) { if (pp) *pp = nullptr; if (pn) *pn = 0; return FALSE; }
void CoTaskMemFree(void* p) { free(p); }

// ---- The shell ------------------------------------------------------------------------------------------------------------

HINSTANCE ShellExecuteA(HWND, LPCSTR, LPCSTR, LPCSTR, LPCSTR, int) { return (HINSTANCE)(LONG_PTR)2; }   // "not found"
UINT_PTR SHAppBarMessage(DWORD, void*) { return 0; }

// The folders: My Documents and the application data folders in the user's home (XDG's data folder for the latter).
HRESULT SHGetFolderPathA(HWND, int nFolder, HANDLE, DWORD, LPSTR szPath)
{
    const char* pHome = getenv("HOME");
    std::string s = pHome && *pHome ? pHome : "/tmp";
    switch (nFolder & 0xFF)
    {
    case 0x05:   // CSIDL_PERSONAL (My Documents)
        break;
    case 0x1A:   // CSIDL_APPDATA
    case 0x1C:   // CSIDL_LOCAL_APPDATA
    case 0x23:   // CSIDL_COMMON_APPDATA
    {
        const char* pData = getenv("XDG_DATA_HOME");
        s = pData && *pData ? std::string(pData) : s + "/.local/share";
        break;
    }
    default:
        break;
    }
    mkdir(s.c_str(), 0755);
    snprintf(szPath, MAX_PATH, "%s", ToWindows(s).c_str());
    return 0;
}

} // extern "C"
