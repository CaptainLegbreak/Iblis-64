#pragma once

struct D2ArchiveHandleStrc;
struct D2CelFileStrc;
struct D2CelStrc;
struct D2GfxDataStrc;
struct D2GrTexInfoStrc;
struct D2GraphicsInterfaceStrc;
struct D2PaletteTableStrc;
struct D2TxtLinkStrc;
struct D2WinScrollBarStrc;
struct SMSGHANDLER_PARAMS;
struct tagMSG;

D2TxtLinkStrc* __stdcall FOG_AllocLinker(const char* szFile, int nLine); // 0x006BD040
extern "C" __declspec(dllimport) int __cdecl wsprintfA(char* szOut, const char* szFormat, ...); // 0x006CC468
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject); // 0x006CC134
extern "C" __declspec(dllimport) int __stdcall PeekMessageA(tagMSG* pMsg, void* hWnd, unsigned int uMsgFilterMin, unsigned int uMsgFilterMax, unsigned int wRemoveMsg); // 0x006CC480
extern "C" __declspec(dllimport) int __stdcall TranslateMessage(const tagMSG* pMsg); // 0x006CC47C
extern "C" __declspec(dllimport) long __stdcall DispatchMessageA(const tagMSG* pMsg); // 0x006CC478
extern "C" __declspec(dllimport) short __stdcall GetKeyState(int nVirtKey); // 0x006CC45C
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds); // 0x006CC258
extern "C" char* __cdecl strncpy(char* szDest, const char* szSource, unsigned int nCount); // 0x00687330
extern "C" const char gszCharsDir[]; // 0x006DCC34
extern "C" const char gszCofPathFormat[]; // 0x006D6C94
extern "C" const char gszD2CompSourceFile[]; // 0x006DCC20
extern "C" const char gszEmptyAssertText; // 0x006CC837
extern "C" const char gszMonstersDir[]; // 0x006D6CAC
extern "C" const char gszDataGlobal[]; // 0x006D4118
extern "C" int __cdecl sprintf(char* szDest, const char* szFormat, ...); // 0x006823FD
int __cdecl HELL_FindLowestSetBit(unsigned int dwMask); // 0x00517ABB
extern "C" unsigned int __security_cookie; // 0x00749DE0
extern "C" void __fastcall __security_check_cookie(unsigned int nCookie); // 0x00681A48
extern D2ArchiveHandleStrc* gpD2XVideoMPQ; // 0x007D562C
extern D2GraphicsInterfaceStrc* gpGraphicsInterface; // 0x007C8CC0
extern int gbDrawCursor; // 0x0072DC3C
extern int gbRunMessageLoop; // 0x0072DDD4
extern int gbRenderPaused; // 0x007C9144
extern int gnCurrentFont; // 0x0072DFFC
extern int gnDDrawGammaScale; // 0x0072F7C8
extern int gnDDrawGamma; // 0x0072F7CC
extern int gnViewMatrixAdjust; // 0x007C8CC4
extern int ganRowOffsets[732]; // 0x007C97A8
extern int gnRenderWidth; // 0x007C9138
extern int ganSubtileRowSrcOffset[15]; // 0x0072DBC0
extern int ganSubtileRowWidth[15]; // 0x0072DB84
extern int ganSubtileRowXOffset[15]; // 0x0072DB48
extern int gnTextBoxLineGap; // 0x0072DE90
extern int gnWinCallbackDepth; // 0x007D55C4
extern const unsigned char gaDirectionIndex[][64]; // 0x006DCA60
extern const unsigned int gdwBitMasks[]; // 0x006CE268
extern unsigned int gadwComponentTokens[]; // 0x0072E108
extern const unsigned int gdwInvBitMasks[]; // 0x006CE2E8
extern unsigned int gadwModeTokens[]; // 0x0072E0B8
extern unsigned int gadwUnitTokens[]; // 0x0072E050
extern unsigned int gadwWClassTokens[]; // 0x0072E15C
extern unsigned int gnModeTokens; // 0x0072E0B4
extern unsigned int gnUnitTokens; // 0x0072E04C
extern unsigned int gnWClassTokens; // 0x0072E198
extern void (__stdcall* gpfnGrTexDownloadMipMap)(int nTmu, int nStartAddress, int nEvenOdd, D2GrTexInfoStrc* pInfo); // 0x0087EAB8
extern void (__stdcall* gpfnGrTexSource)(int nTmu, int nStartAddress, int nEvenOdd, D2GrTexInfoStrc* pInfo); // 0x0087EB98
int __cdecl FOG_IsExpansion(); // 0x00408F20
int __cdecl CONTROL_GetFocusedEditBox(); // 0x004F9200
int __cdecl D2Win_IsMouseButtonPressed(); // 0x004FA460
int __cdecl CONTROL_GetActiveControlList(); // 0x004FA4B0
int __cdecl STRTABLE_GetLanguage(); // 0x00525150
int __fastcall SCROLLBAR_GetCurrentStep(D2WinScrollBarStrc* pScrollBar); // 0x00507FA0
int __fastcall SCROLLBAR_GetMaxSteps(D2WinScrollBarStrc* pScrollBar); // 0x00507EF0
extern "C" int __stdcall SMemFree(void* pMemory, const char* szFile, int nLine, unsigned int dwFlags); // 0x00412650
int __stdcall SRegLoadValue(const char* szKeyName, const char* szValueName, unsigned int nFlags, unsigned long* pValue); // 0x00414F10
int __stdcall WINDOW_GetState(); // 0x004F6070
int __stdcall EDITBOX_HandleMultiLineMouseDown(SMSGHANDLER_PARAMS* pMsg); // 0x004FE710
int __stdcall D2COMP_IsItemTypeDescendant(int nItemType, int nCheckType); // 0x00504A20
int __stdcall D2CMPSpriteValidate(D2GfxDataStrc* context, int async, int flags); // 0x006001F0
int __stdcall CelGetWidth(D2CelStrc* pCel); // 0x006018C0
int __stdcall CelGetOffsetX(D2CelStrc* pCel); // 0x00601920
int __stdcall CelGetOffsetY(D2CelStrc* pCel); // 0x00601950
unsigned char __stdcall PALETTE_FindPaletteIndex(unsigned char nRed, unsigned char nGreen, unsigned char nBlue); // 0x004FB180
unsigned char* __fastcall D2COMP_GetComponentPalette(int nColor); // 0x005038D0
int __fastcall FOG_FCloseFile(void* pArg); // 0x004068F0
void __fastcall ARCHIVE_FreeCellFile(D2CelFileStrc* pCellFile); // 0x004FAAE0
void __fastcall D2Win_10176_StartPaletteFlash(int bActive); // 0x004FB130
void __stdcall D2GFX_SetPaletteTables(D2PaletteTableStrc* pPaletteTables); // 0x004F6410
void __stdcall TEXTURE_CelDrawShadow(D2GfxDataStrc* pData, int nXPos, int nYPos); // 0x004F6540
void* __fastcall ARCHIVE_AllocateBufferAndReadFile(void* hArchive, const char* szFilePath, unsigned int* pdwBytesWritten, const char* szSrcPath, int nLine); // 0x00517079
extern "C" void* __stdcall SMemAlloc(unsigned int nSize, const char* szFile, int nLine, unsigned int dwFlags); // 0x00413020
void* __stdcall D2Win_GetArchive(); // 0x004FAC80

#define BUTTONFLAG_HAS_DISABLED_FRAMES 0x20
#define BUTTONFLAG_SUBTITLE 0x40
#define D2FONT_FONTEXOCET10 9
#define D2FONT_FONTRIDICULOUS 10
#define D2WIN_MAX(a, b) (((a) > (b)) ? (a) : (b))
#define D2WIN_MIN(a, b) (((a) < (b)) ? (a) : (b))
#define D2_MAX(a, b) (((a) > (b)) ? (a) : (b))
#define D2_MIN(a, b) (((a) < (b)) ? (a) : (b))
#define DRAWMODE_BURN 4
#define DRAWMODE_TRANS50 1

struct D2WinAccountListDataStrc
{
    char szText[50];
    short field_32;
    D2WinAccountListDataStrc* pNext;
};

#include "D2Win32Base.h"

struct D2WinControlStrc;
struct D2WinEditBoxStrc;
struct D2WinSmackStrc;
struct D2WinTextBoxStrc;

D2CelFileStrc* __fastcall ARCHIVE_LoadCellFile(const char* szFile, int nType); // 0x004FA9B0
int __cdecl ARCHIVE_ShowInsertExpansionDiscMessage(); // 0x004FAB00
int __cdecl ARCHIVE_ShowInsertPlayDiscMessage(); // 0x004FAB30
int __cdecl ARCHIVE_ShowInsertCinematicsDisc(); // 0x004FAB60
int __cdecl ARCHIVE_LoadArchives(); // 0x004FAB90
void* __stdcall D2Win_GetArchive(); // 0x004FAC80
void __cdecl ARCHIVE_UnloadExpansionArchives(); // 0x004FAD70
unsigned char* __fastcall D2Win_10175_GetPL2Shift(int nIndex); // 0x004FB0C0
void __stdcall D2Win_10179_UpdatePaletteFlash(); // 0x004FB0D0
int __fastcall TEXTBOX_SetCurrentLine(D2WinTextBoxStrc* pTextBox, int nLine); // 0x004FBA30
int __fastcall TEXTBOX_GetVisibleLineCount(D2WinTextBoxStrc* pTextBox); // 0x004FBAB0
void __fastcall EDITBOX_ClearSelection(D2WinEditBoxStrc* pEditBox); // 0x004FDCC0
int __stdcall EDITBOX_PlaceMultiLineCaret(SMSGHANDLER_PARAMS* pMsg, int nX, int nY); // 0x004FE3B0
int __stdcall FONT_GetFontHeight(); // 0x00501A40
int __stdcall SMACK_DeleteFile(D2WinSmackStrc* pSmack); // 0x00506990
int __fastcall POPUP_Draw(D2WinControlStrc* pControl); // 0x005087A0
extern unsigned char gabDarkenPalette[256]; // 0x0081E468
extern unsigned char gabRedPaletteMap[256]; // 0x0081E568
extern unsigned char gabLuminancePalette[65536]; // 0x00821B68
extern unsigned char gabDarkBlendPalette[65536]; // 0x00831B68
int __cdecl D2Win_10185_CheckCharMpq(); // 0x004FAC90
int __fastcall PALETTE_LoadActPalette(unsigned char nAct); // 0x004FB480
void __fastcall TEXTBOX_SetSmallGap(int nValue); // 0x004FB590
int __fastcall IMAGE_Destroy(D2WinControlStrc* pControl); // 0x004FD0F0
int __fastcall IMAGE2_Destroy(D2WinControlStrc* pControl); // 0x004FD100
int __fastcall TIMER_Destroy(D2WinControlStrc* pControl); // 0x004FD820
int __fastcall EDITBOX_HandleChar(D2WinEditBoxStrc* pEditBox, char nChar); // 0x004FEAE0
int __fastcall EDITBOX_HandleKeyDown(D2WinEditBoxStrc* ptEditData, char nKey); // 0x004FF050
int __fastcall EDITBOX_SetAnsiText(D2WinControlStrc* pControl, const char* szText); // 0x004FFE10
int __fastcall ANIMIMAGE_Destroy(D2WinControlStrc* pControl); // 0x00500300
void __fastcall BUTTON_SimulateClick(SMSGHANDLER_PARAMS* pMsg); // 0x00500AB0
void __stdcall FONT_UnloadFonts(); // 0x005015F0
void __fastcall D2Win_10115_FONT(); // 0x00502C60
int __fastcall D2Win_10127_SetFont(int nFontSize); // 0x00502EF0
void __cdecl D2COMP_LoadItemPalettes(); // 0x00505550
int __stdcall SMACK_Decode(D2WinSmackStrc* pSmack, const char* szFileName, int nVersion); // 0x00506910
void __stdcall LIST_LoadPentspinCellfile(); // 0x005070D0
void __stdcall LIST_UnloadPentspinCellfile(); // 0x00507140
int __fastcall PROGRESSBAR_Destroy(D2WinControlStrc* pControl); // 0x00507DB0
int __fastcall SCROLLBAR_HandleMouseWheel(SMSGHANDLER_PARAMS* pMsg, D2WinScrollBarStrc* ptScrollbarData, int nWheelDelta); // 0x00508030
int __stdcall POPUP_Destroy(); // 0x005085A0
int __stdcall POPUP_IsActive(); // 0x005085C0
int __stdcall POPUP_HandleMouseButtonInput(SMSGHANDLER_PARAMS* pMsg); // 0x005086A0
int __fastcall POPUP_UpdateHoveredLine(D2WinControlStrc* pControl); // 0x00508710
extern int gbPaletteFlash; // 0x0072DE50
extern D2ArchiveHandleStrc* gpD2XMusicMPQ; // 0x007D5604
extern D2ArchiveHandleStrc* gpD2SfxMPQ; // 0x007D5608
extern D2ArchiveHandleStrc* gpD2DeltaMPQ; // 0x007D560C
extern D2ArchiveHandleStrc* gpD2CharMPQ; // 0x007D5610
extern D2ArchiveHandleStrc* gpD2VideoMPQ; // 0x007D5614
extern D2ArchiveHandleStrc* gpD2XTalkMPQ; // 0x007D5618
extern D2ArchiveHandleStrc* gpD2DataMPQ; // 0x007D561C
extern D2ArchiveHandleStrc* gpD2kfixupMPQ; // 0x007D5620
extern D2ArchiveHandleStrc* gpD2SpeechMPQ; // 0x007D5624
extern D2ArchiveHandleStrc* gpD2MusicMPQ; // 0x007D5628
extern D2ArchiveHandleStrc* gpD2PatchMPQ; // 0x007D5630
extern D2ArchiveHandleStrc* gpD2ExpMPQ; // 0x007D5634
extern int gnPaletteFlashCount; // 0x007D5638
extern int gbPaletteFlashWaiting; // 0x00841B68
extern unsigned long gdwPaletteFlashTick; // 0x00841B6C
extern int gbTextBoxSmallGap; // 0x00841B70
