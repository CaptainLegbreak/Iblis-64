# Glide: 1.14d's perspective renderer, at the engine's size

`-3dfx` runs 1.14d's Glide renderer, with the Perspective option in Video Options. On x64 it needs a 64-bit
glide3x.dll in `Iblis64\` next to the exe (Iblis-64's x64/patches/0052): dgVoodoo2's `3Dfx\x64\Glide3x.dll`.
Windows has no 64-bit DirectX 6/7 Direct3D, so `-d3d` can't take this role there.

The engine gives Glide the classic zoom, as under `-sdl`. In game the screen is 600 rows at the desktop's shape (for
example 1066x600 at 16:9), or at the shape of the size chosen in Video Options, with `-hud`'s centred HUD, its panels
and its fixes. The menus stay 1.14d's 800x600.

- **D2Gfx (Window.cpp):** with `-3dfx`, the high-resolution size is worked out as under `-sdl`'s classic zoom. The
  desktop's size comes from `GetSystemMetrics`, and the Video Options resolution list is on.
- **D2Glide (`GLCORE_OpenDevice`):** for mode 3, Glide is opened at the desktop's own size, recorded at start before Glide
  changes the display mode for the 800x600 menus. Glide's own resolution constants stop at fixed sizes, so it uses
  dgVoodoo2's extended form: `grSstWinOpen` gets the size as `width | height << 16` and the refresh rate as `60 << 16`.
  The game still draws its frame (1066x600). Every draw goes through wrappers: `grDrawPoint`, `grDrawLine`,
  `grDrawTriangle`, `grDrawVertexArray`, `grDrawVertexArrayContiguous` and `grClipWindow`. These scale scaled copies
  of the vertices (the game's 0x18-byte layout) into the screen, the frame's shape kept and centred. Floor tiles are
  drawn as in mode 2.
- **The mouse is mapped by the engine, not dgVoodoo2.** dgVoodoo2 sees a screen-sized Glide, so it has nothing to scale
  and does no mouse emulation. A first version let dgVoodoo2 scale a 1066x600 Glide; there its mouse emulation and the
  game's own `SetCursorPos` disagreed, and the cursor jumped when clicking the HUD. In game, the window's mouse
  positions become frame positions (`IBLIS_GlideMouseProc`), and positions the game sets with `SetCursorPos` become
  screen positions (`IBLIS_FrameToScreen`, also used by `-sdl`).
- **Alt+Tab:** when Glide reopens in game, the window is put back to the screen's size if it was left smaller.
- **Screenshots** sample the frame back out of the screen-sized buffer.
- **dgVoodoo.conf** (next to the exe and in `Iblis64\`): `[Glide] VideoCard = other_greater` (the extended sizes) and
  `3DfxWatermark = false` (no dgVoodoo2 logo). Leave `[General] ScalingMode = unspecified`, so the 800x600 menus are a
  real display mode.

A movie shown in game (between acts) is drawn by 1.14d's Glide movie code into the screen-sized buffer at the frame's
position, unscaled.

`-hudlayer` has no effect under `-3dfx`. Checked under Wine with the counting Glide of Iblis-64's
x64/glide/test, which here also maps the mouse as dgVoodoo2 does when it scales. On a 1920x1080 desktop the game opens
Glide at 1920x1080 (`grSstWinOpen` resolution `0x04380780`) with its vertices scaled 1.8x, and clicks on the HUD leave
the pointer where it was. dgVoodoo2 itself faults inside Wine's d3d11, so how it looks is checked on Windows.
