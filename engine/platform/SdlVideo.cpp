// Iblis Engine: the SDL 3 video presenter (docs/ENGINE_SDL.md).
//
// The game still draws with its GDI renderer's software routines into its 8-bit frame (gdiCore.cpp). With -sdl,
// the renderer hands each finished frame here instead of to GDI's StretchBlt: the frame goes through the palette
// into an SDL texture and onto the game's own window, drawn by the GPU. The window is the one D2Gfx creates;
// SDL wraps it, and the game's message loop and input are unchanged. When the window isn't the frame's size
// (fullscreen, where the window covers the desktop and the menus' frame is 800x600), the frame is scaled to fit with
// its shape kept, and the mouse positions the window receives are moved into the frame's coordinates before the
// game sees them.
//
// Modern code with its own compiler options; the game's 2005 options and the link lists don't apply to it.

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>

#include <SDL3/SDL.h>

#include <cstdint>
#include <cstring>
#include <cctype>

extern "C" const char* IBLIS_CommandLine();

namespace
{
SDL_Window* gpWindow;
SDL_Renderer* gpRenderer;
SDL_Texture* gpTexture;
int gnTextureWidth;
int gnTextureHeight;
HWND ghWindow;
WNDPROC gpfnNextProc;
SDL_FRect gtFrameRect;   // where the frame is in the window, in window pixels

// Whether the command line has the token -NAME or /NAME on its own (no value after it), case ignored.
bool HasArgument(const char* szName)
{
    const size_t nLength = std::strlen(szName);
    const char* p = IBLIS_CommandLine();   // the command line and the settings file's flags (Settings.cpp)
    if (!p)
        return false;
    while (*p)
    {
        while (*p == ' ' || *p == '\t')
            ++p;
        const char* pStart = p;
        while (*p && *p != ' ' && *p != '\t')
            ++p;
        if ((*pStart == '-' || *pStart == '/') && static_cast<size_t>(p - pStart - 1) == nLength)
        {
            bool bSame = true;
            for (size_t i = 0; i < nLength; ++i)
            {
                if (std::tolower(static_cast<unsigned char>(pStart[1 + i])) != szName[i])
                {
                    bSame = false;
                    break;
                }
            }
            if (bSame)
                return true;
        }
    }
    return false;
}

// Window pixels to frame pixels, clamped to the frame.
void WindowToFrame(int* pX, int* pY)
{
    if (gtFrameRect.w <= 0 || gtFrameRect.h <= 0)
        return;
    int nX = static_cast<int>((*pX - gtFrameRect.x) * gnTextureWidth / gtFrameRect.w);
    int nY = static_cast<int>((*pY - gtFrameRect.y) * gnTextureHeight / gtFrameRect.h);
    *pX = nX < 0 ? 0 : nX >= gnTextureWidth ? gnTextureWidth - 1 : nX;
    *pY = nY < 0 ? 0 : nY >= gnTextureHeight ? gnTextureHeight - 1 : nY;
}

// In front of SDL's window procedure (which passes every message on to the game's): mouse positions in the frame's
// coordinates, and the window's size left to the game.
LRESULT CALLBACK FrameMouseProc(HWND hWnd, UINT nMessage, WPARAM wParam, LPARAM lParam)
{
    // SDL fixes a window it doesn't see as resizable at its current size, through the window's minimum and maximum
    // track sizes, so D2Gfx couldn't size it for a new resolution. The game sizes its window itself.
    if (nMessage == WM_GETMINMAXINFO)
        return DefWindowProcA(hWnd, nMessage, wParam, lParam);
    if ((nMessage >= WM_MOUSEMOVE && nMessage <= WM_MBUTTONDBLCLK) || (nMessage >= WM_XBUTTONDOWN && nMessage <= WM_XBUTTONDBLCLK))
    {
        int nX = static_cast<short>(LOWORD(lParam));
        int nY = static_cast<short>(HIWORD(lParam));
        WindowToFrame(&nX, &nY);
        lParam = MAKELPARAM(nX, nY);
    }
    return CallWindowProcA(gpfnNextProc, hWnd, nMessage, wParam, lParam);
}

void PlaceFrame(int nWidth, int nHeight)
{
    int nWindowWidth = nWidth, nWindowHeight = nHeight;
    SDL_GetRenderOutputSize(gpRenderer, &nWindowWidth, &nWindowHeight);
    if (nWindowWidth == nWidth && nWindowHeight == nHeight)
    {
        gtFrameRect = { 0, 0, static_cast<float>(nWidth), static_cast<float>(nHeight) };
        SDL_SetTextureScaleMode(gpTexture, SDL_SCALEMODE_NEAREST);
        return;
    }
    // Whole frame, its shape kept, centred; scaled sharply (nearest pixel, edges smoothed).
    SDL_FRect tDst;
    if (static_cast<long long>(nWindowWidth) * nHeight >= static_cast<long long>(nWindowHeight) * nWidth)
    {
        tDst.h = static_cast<float>(nWindowHeight);
        tDst.w = static_cast<float>(nWindowHeight) * nWidth / nHeight;
    }
    else
    {
        tDst.w = static_cast<float>(nWindowWidth);
        tDst.h = static_cast<float>(nWindowWidth) * nHeight / nWidth;
    }
    tDst.x = (nWindowWidth - tDst.w) / 2;
    tDst.y = (nWindowHeight - tDst.h) / 2;
    gtFrameRect = tDst;
    SDL_SetTextureScaleMode(gpTexture, SDL_SCALEMODE_PIXELART);
}

bool MakeTexture(int nWidth, int nHeight)
{
    if (gpTexture)
        SDL_DestroyTexture(gpTexture);
    gpTexture = SDL_CreateTexture(gpRenderer, SDL_PIXELFORMAT_XRGB8888, SDL_TEXTUREACCESS_STREAMING, nWidth, nHeight);
    if (!gpTexture)
        return false;
    gnTextureWidth = nWidth;
    gnTextureHeight = nHeight;
    return true;
}
}

// SDL 3 presents the game: the engine's default renderer (since 2026-12-05; -sdl still names it). -3dfx (Glide), -d3d
// or -opengl picks that 1.14d renderer instead, and -nosdl 1.14d's own choice, even with -sdl in IblisEngine.ini.
extern "C" int IBLIS_SDL_Requested()
{
    static int nRequested = -1;
    if (nRequested < 0)
        nRequested = !HasArgument("nosdl") && !HasArgument("d3d") && !HasArgument("3dfx") && !HasArgument("opengl") ? 1 : 0;
    return nRequested;
}

// -w, -window or -windowed: the game's own windowed switches.
extern "C" int IBLIS_SDL_WindowedRequested()
{
    return HasArgument("w") || HasArgument("window") || HasArgument("windowed");
}

// The desktop's size, for a fullscreen frame drawn at the display's own resolution.
extern "C" int IBLIS_SDL_GetDesktopSize(int* pWidth, int* pHeight)   // the game's 32-bit long (D2_LONG)
{
    if (!SDL_WasInit(SDL_INIT_VIDEO) && !SDL_InitSubSystem(SDL_INIT_VIDEO))
        return 0;
    const SDL_DisplayMode* pMode = SDL_GetDesktopDisplayMode(SDL_GetPrimaryDisplay());
    if (!pMode)
        return 0;
    *pWidth = pMode->w;
    *pHeight = pMode->h;
    return 1;
}

extern "C" int IBLIS_SDL_Open(void* hWnd, int nWidth, int nHeight)
{
    if (!SDL_WasInit(SDL_INIT_VIDEO) && !SDL_InitSubSystem(SDL_INIT_VIDEO))
        return 0;
#ifdef __linux__
    gpWindow = IblisWin_SdlWindow(static_cast<HWND>(hWnd));   // the Linux build's windows are SDL's (win32/window.cpp)
#else
    SDL_PropertiesID nProps = SDL_CreateProperties();
    SDL_SetPointerProperty(nProps, SDL_PROP_WINDOW_CREATE_WIN32_HWND_POINTER, hWnd);
    gpWindow = SDL_CreateWindowWithProperties(nProps);
    SDL_DestroyProperties(nProps);
#endif
    if (!gpWindow)
        return 0;
    gpRenderer = SDL_CreateRenderer(gpWindow, nullptr);
    if (!gpRenderer || !MakeTexture(nWidth, nHeight))
        return 0;
    SDL_SetRenderDrawColor(gpRenderer, 0, 0, 0, 255);
    PlaceFrame(nWidth, nHeight);
    ghWindow = static_cast<HWND>(hWnd);
    gpfnNextProc = reinterpret_cast<WNDPROC>(SetWindowLongPtrA(ghWindow, GWLP_WNDPROC, reinterpret_cast<LONG_PTR>(FrameMouseProc)));
    return 1;
}

extern "C" void IBLIS_SDL_Resize(int nWidth, int nHeight)
{
    if (gpRenderer)
        MakeTexture(nWidth, nHeight);
}

// The frame: nWidth x nHeight palette indexes, rows packed; pColors: 256 entries of blue, green, red, unused
// (Windows' RGBQUAD, which is SDL's XRGB8888 in memory).
extern "C" void IBLIS_SDL_Present(const unsigned char* pPixels, int nWidth, int nHeight, const unsigned char* pColors)
{
    if (!gpRenderer || !pPixels)
        return;
    if ((nWidth != gnTextureWidth || nHeight != gnTextureHeight) && !MakeTexture(nWidth, nHeight))
        return;

    std::uint32_t aColors[256];
    std::memcpy(aColors, pColors, sizeof(aColors));
    void* pBits;
    int nPitch;
    if (!SDL_LockTexture(gpTexture, nullptr, &pBits, &nPitch))
        return;
    for (int y = 0; y < nHeight; ++y)
    {
        const unsigned char* pSrc = pPixels + static_cast<size_t>(y) * nWidth;
        std::uint32_t* pDst = reinterpret_cast<std::uint32_t*>(static_cast<unsigned char*>(pBits) + static_cast<size_t>(y) * nPitch);
        for (int x = 0; x < nWidth; ++x)
            pDst[x] = aColors[pSrc[x]];
    }
    SDL_UnlockTexture(gpTexture);

    PlaceFrame(nWidth, nHeight);
    SDL_RenderClear(gpRenderer);
    SDL_RenderTexture(gpRenderer, gpTexture, nullptr, &gtFrameRect);
    SDL_RenderPresent(gpRenderer);

    // The game's message loop dispatches the window's messages; SDL sees them on their way and queues events,
    // which nothing reads yet (input stays the game's). Drop them so the queue doesn't grow.
    SDL_FlushEvents(SDL_EVENT_FIRST, SDL_EVENT_LAST);
}

// -hudlayer (docs/ENGINE_HUD_LAYER.md): the world frame, drawn at its own size, under the HUD frame (the game's own,
// -hud's 600 rows) scaled to the same rectangle. The HUD frame's pixels that still hold the world's scaled-down copy
// (pBase) are see-through; the others are the HUD's. The mouse keeps mapping to the HUD frame.
extern "C" void IBLIS_SDL_PresentLayers(const unsigned char* pWorld, int nWorldWidth, int nWorldHeight,
                                        const unsigned char* pHud, const unsigned char* pBase, int nWidth, int nHeight,
                                        const unsigned char* pColors)
{
    static SDL_Texture* spWorld;
    static int snWorldWidth, snWorldHeight;
    if (!gpRenderer || !pWorld || !pHud || !pBase)
        return;
    if ((nWidth != gnTextureWidth || nHeight != gnTextureHeight) && !MakeTexture(nWidth, nHeight))
        return;
    if (!spWorld || nWorldWidth != snWorldWidth || nWorldHeight != snWorldHeight)
    {
        if (spWorld)
            SDL_DestroyTexture(spWorld);
        spWorld = SDL_CreateTexture(gpRenderer, SDL_PIXELFORMAT_XRGB8888, SDL_TEXTUREACCESS_STREAMING, nWorldWidth, nWorldHeight);
        if (!spWorld)
            return;
        snWorldWidth = nWorldWidth;
        snWorldHeight = nWorldHeight;
    }
    static SDL_Texture* spHud;   // the HUD frame with an alpha channel (gpTexture stays the plain frame's)
    static int snHudWidth, snHudHeight;
    if (!spHud || nWidth != snHudWidth || nHeight != snHudHeight)
    {
        if (spHud)
            SDL_DestroyTexture(spHud);
        spHud = SDL_CreateTexture(gpRenderer, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, nWidth, nHeight);
        if (!spHud)
            return;
        SDL_SetTextureBlendMode(spHud, SDL_BLENDMODE_BLEND);
        snHudWidth = nWidth;
        snHudHeight = nHeight;
    }

    std::uint32_t aColors[256];
    std::memcpy(aColors, pColors, sizeof(aColors));
    void* pBits;
    int nPitch;
    if (!SDL_LockTexture(spWorld, nullptr, &pBits, &nPitch))
        return;
    for (int y = 0; y < nWorldHeight; ++y)
    {
        const unsigned char* pSrc = pWorld + static_cast<size_t>(y) * nWorldWidth;
        std::uint32_t* pDst = reinterpret_cast<std::uint32_t*>(static_cast<unsigned char*>(pBits) + static_cast<size_t>(y) * nPitch);
        for (int x = 0; x < nWorldWidth; ++x)
            pDst[x] = aColors[pSrc[x]];
    }
    SDL_UnlockTexture(spWorld);
    if (!SDL_LockTexture(spHud, nullptr, &pBits, &nPitch))
        return;
    for (int y = 0; y < nHeight; ++y)
    {
        const size_t nRow = static_cast<size_t>(y) * nWidth;
        std::uint32_t* pDst = reinterpret_cast<std::uint32_t*>(static_cast<unsigned char*>(pBits) + static_cast<size_t>(y) * nPitch);
        for (int x = 0; x < nWidth; ++x)
        {
            const unsigned char c = pHud[nRow + x];
            pDst[x] = c == pBase[nRow + x] ? 0 : (aColors[c] | 0xFF000000u);
        }
    }
    SDL_UnlockTexture(spHud);

    PlaceFrame(nWidth, nHeight);
    SDL_SetTextureScaleMode(spHud, gtFrameRect.w == nWidth ? SDL_SCALEMODE_NEAREST : SDL_SCALEMODE_PIXELART);
    SDL_SetTextureScaleMode(spWorld, SDL_SCALEMODE_LINEAR);
    // The world centred on the HUD's rectangle, one HUD pixel covering nNum / nDen world pixels as in the game
    // (IblisResolution.h's IBLIS_HudLayerScale): it fills the screen, and the HUD fits in it (by its width on a 5:4
    // screen, the world showing above and below).
    float fNum = static_cast<float>(nWorldHeight), fDen = static_cast<float>(nHeight);
    if (static_cast<long long>(nWorldWidth) * nHeight < static_cast<long long>(nWorldHeight) * nWidth)
    {
        fNum = static_cast<float>(nWorldWidth);
        fDen = static_cast<float>(nWidth);
    }
    const float fScale = gtFrameRect.w / nWidth * fDen / fNum;   // screen pixels per world pixel
    SDL_FRect tWorld;
    tWorld.w = nWorldWidth * fScale;
    tWorld.h = nWorldHeight * fScale;
    tWorld.x = gtFrameRect.x + (gtFrameRect.w - tWorld.w) / 2;
    tWorld.y = gtFrameRect.y + (gtFrameRect.h - tWorld.h) / 2;
    SDL_RenderClear(gpRenderer);
    SDL_RenderTexture(gpRenderer, spWorld, nullptr, &tWorld);
    SDL_RenderTexture(gpRenderer, spHud, nullptr, &gtFrameRect);
    SDL_RenderPresent(gpRenderer);
    SDL_FlushEvents(SDL_EVENT_FIRST, SDL_EVENT_LAST);
}

// A cinematic's frame (GDICORE_OpenSmackCutscene, 32-bit BGRX as BinkCopyToBuffer's type 2 writes it): scaled to fit
// the window with its shape kept, centred on black, smoothly (the movies are video, not pixel art).
extern "C" void IBLIS_SDL_PresentMovie(const unsigned char* pPixels, int nWidth, int nHeight)
{
    static SDL_Texture* spMovie;
    static int snWidth, snHeight;
    if (!gpRenderer || !pPixels || nWidth <= 0 || nHeight <= 0)
        return;
    if (!spMovie || nWidth != snWidth || nHeight != snHeight)
    {
        if (spMovie)
            SDL_DestroyTexture(spMovie);
        spMovie = SDL_CreateTexture(gpRenderer, SDL_PIXELFORMAT_XRGB8888, SDL_TEXTUREACCESS_STREAMING, nWidth, nHeight);
        if (!spMovie)
            return;
        SDL_SetTextureScaleMode(spMovie, SDL_SCALEMODE_LINEAR);
        snWidth = nWidth;
        snHeight = nHeight;
    }
    SDL_UpdateTexture(spMovie, nullptr, pPixels, nWidth * 4);
    int nWindowWidth = nWidth, nWindowHeight = nHeight;
    SDL_GetRenderOutputSize(gpRenderer, &nWindowWidth, &nWindowHeight);
    SDL_FRect tDst;
    if (static_cast<long long>(nWindowWidth) * nHeight >= static_cast<long long>(nWindowHeight) * nWidth)
    {
        tDst.h = static_cast<float>(nWindowHeight);
        tDst.w = static_cast<float>(nWindowHeight) * nWidth / nHeight;
    }
    else
    {
        tDst.w = static_cast<float>(nWindowWidth);
        tDst.h = static_cast<float>(nWindowWidth) * nHeight / nWidth;
    }
    tDst.x = (nWindowWidth - tDst.w) / 2;
    tDst.y = (nWindowHeight - tDst.h) / 2;
    SDL_SetRenderDrawColor(gpRenderer, 0, 0, 0, 255);
    SDL_RenderClear(gpRenderer);
    SDL_RenderTexture(gpRenderer, spMovie, nullptr, &tDst);
    SDL_RenderPresent(gpRenderer);
}

// A frame position to the screen position SetCursorPos takes (the game warps the cursor in fullscreen).
extern "C" void IBLIS_SDL_FrameToScreen(int* pX, int* pY)
{
    if (!ghWindow || gnTextureWidth <= 0 || gnTextureHeight <= 0)
        return;
    POINT tPoint;
    tPoint.x = static_cast<LONG>(gtFrameRect.x + (*pX + 0.5f) * gtFrameRect.w / gnTextureWidth);
    tPoint.y = static_cast<LONG>(gtFrameRect.y + (*pY + 0.5f) * gtFrameRect.h / gnTextureHeight);
    ClientToScreen(ghWindow, &tPoint);
    *pX = tPoint.x;
    *pY = tPoint.y;
}

// A frame position to the window's client pixels, which the window procedure above turns back into the same frame
// position: for the mouse messages the game sends itself (UI_SendMouseMove), which would otherwise be scaled twice.
extern "C" void IBLIS_SDL_FrameToWindow(int* pX, int* pY)
{
    if (!ghWindow || gnTextureWidth <= 0 || gnTextureHeight <= 0)
        return;
    *pX = static_cast<int>(gtFrameRect.x + (*pX + 0.5f) * gtFrameRect.w / gnTextureWidth);
    *pY = static_cast<int>(gtFrameRect.y + (*pY + 0.5f) * gtFrameRect.h / gnTextureHeight);
}

extern "C" void IBLIS_SDL_Close()
{
    if (ghWindow && gpfnNextProc)
        SetWindowLongPtrA(ghWindow, GWLP_WNDPROC, reinterpret_cast<LONG_PTR>(gpfnNextProc));
    ghWindow = nullptr;
    gpfnNextProc = nullptr;
    if (gpTexture)
        SDL_DestroyTexture(gpTexture);
    if (gpRenderer)
        SDL_DestroyRenderer(gpRenderer);
#ifndef __linux__   // on Linux the window is the game's, and goes with DestroyWindow
    if (gpWindow)
        SDL_DestroyWindow(gpWindow);
#endif
    gpTexture = nullptr;
    gpRenderer = nullptr;
    gpWindow = nullptr;
    gnTextureWidth = gnTextureHeight = 0;
}
