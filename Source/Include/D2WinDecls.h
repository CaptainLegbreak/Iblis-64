#pragma once
// D2Win's exports that the other modules call; included only by the units that use it.

struct D2ArchiveHandleStrc;
struct D2CelFileStrc;
struct D2CompositeUnitStrc;
struct D2WinAccountListFontStrc;
struct D2WinAccountListStrc;
struct D2WinButtonStrc;
struct D2WinCommandRegisterStrc;
struct D2WinControlStrc;
struct D2WinEditBoxStrc;
struct D2WinImageStrc;
struct D2WinListInitStrc;
struct D2WinListStrc;
struct D2WinPopUpStrc;
struct D2WinProgressBarStrc;
struct D2WinScrollBarStrc;
struct D2WinSmackStrc;
struct D2WinTextBoxStrc;
struct SMSGHANDLER_PARAMS;
struct Unicode;

int __stdcall CONTROL_AppendToList(D2WinControlStrc* pControl); // 0x004F9210
int __fastcall CONTROL_IsEnabled(D2WinControlStrc* pControl); // 0x004F9710
extern "C" unsigned int __stdcall CONTROL_GetType(D2WinControlStrc* pControl); // 0x004FA490
int __stdcall D2Win_RunMessageLoop(int (__stdcall* pCallback)(int)); // 0x004FA590
void __stdcall D2Win_10179_UpdatePaletteFlash(); // 0x004FB0D0
void __fastcall D2Win_10176_StartPaletteFlash(int bTimed); // 0x004FB130
int __stdcall PALETTE_LoadPaletteFiles(const char* szDatFileName, const char* szPL2FileName); // 0x004FB1E0
int __fastcall D2Win_10058_0(D2WinTextBoxStrc* pTextBox, const Unicode* pText, int nLineNum, int nColumn); // 0x004FB790
int __fastcall TEXTBOX_SetCurrentLine(D2WinTextBoxStrc* ptTextData, int nLine); // 0x004FBA30
int __fastcall TEXTBOX_GetVisibleLineCount(D2WinTextBoxStrc* ptTextData); // 0x004FBAB0
Unicode* __fastcall TEXTBOX_GetLineText(D2WinTextBoxStrc* pTextBox, int nLineNum, int nColumnNum); // 0x004FBB90
int __fastcall TEXTBOX_SetLineColor(D2WinTextBoxStrc* pTextBox, int nLineNum, int nColor); // 0x004FBDE0
D2WinTextBoxStrc* __fastcall D2Win_10042_TEXTBOX_Create(int nX, int nY, int nWidth, int nHeight, int nInsetX, int nInsetY, D2CelFileStrc* pCellFile, int (__stdcall* pfCallback)(SMSGHANDLER_PARAMS* pMsg), unsigned int dwTextBoxFlags, int* pFontInfo, int* pScrollBarRect); // 0x004FC7A0
int __fastcall D2Win_10043_TEXTBOX_Destroy(D2WinTextBoxStrc* ptTextData); // 0x004FC960
int __fastcall TEXTBOX_AddLines(D2WinTextBoxStrc* ptTextData, const Unicode* pText, int nCount, int nValue, char nFlag); // 0x004FCC40
D2WinImageStrc* __fastcall IMAGE_Create(int nX, int nY, int nWidth, int nHeight, D2CelFileStrc* pCellFile, int nField4C, int nField50); // 0x004FD770
int __fastcall D2Win_10071_EDITBOX_Destroy(D2WinEditBoxStrc* ptEditData); // 0x004FDAA0
int __fastcall EDITBOX_SelectAll(D2WinEditBoxStrc* pEditBox); // 0x004FDD00
int __fastcall BUTTON_Destroy(D2WinButtonStrc* ptBtnData); // 0x00500930
void __fastcall BUTTON_SetText(D2WinButtonStrc* pButton, int eFont, const Unicode* wszText, int nTextColor); // 0x005009D0
int __fastcall BUTTON_OnMouseWheelScrolled(D2WinButtonStrc* ptBtnData, int nMouseWheelIncrement); // 0x00500B50
D2WinButtonStrc* __fastcall BUTTON_Create(int nX, int nY, int nWidth, int nHeight, D2CelFileStrc* pCellFile, void* pCallback, int nVirtualKey, int nBaseFrame, unsigned int dwButtonFlags, int nStringId, void* pUpdateHoverState); // 0x00501290
int __fastcall FONT_GetPartialTextWidth(const Unicode* wszText, int nTextLength); // 0x005017D0
void __fastcall D2WINFONT_DrawTickerText(const Unicode* wszText, int nX, int nY, int nColor, int nScroll, int nWidth); // 0x00501FE0
void __fastcall D2Win_10118_DrawBlendedText(const Unicode* wszText, int nX, int nY, int nColor, int bCentered, int eDrawMode); // 0x00502360
void __fastcall FONT_DrawHighlightedText(const Unicode* wszText, int nX, int nY, int nColor, int nDrawMode, int nTextColor); // 0x00502480
void __fastcall FONT_DrawTextWithBackground(const Unicode* wszText, int nX, int nY, int nWidth, int nColor, int eDrawMode, int nTextColor); // 0x005025C0
void __fastcall D2COMP_DrawCompositeShadow(D2CompositeUnitStrc* pCompositeUnit); // 0x00503A50
int __fastcall D2COMP_DrawCompositeUnit(D2CompositeUnitStrc* pCompositeUnit, int nGamma); // 0x00503BA0
void __stdcall D2COMP_SetCharInfo(D2CompositeUnitStrc* hCompositeUnit, const Unicode* pAccountName, const Unicode* pCharName, const Unicode* pGuildTag, const Unicode* pRealmName, int nCharLevel, int dwProductCode); // 0x00504270
int __cdecl D2COMP_GetFirstCompositeUnit(); // 0x00505150
D2CompositeUnitStrc* __stdcall D2COMP_GetNextCompositeUnit(D2CompositeUnitStrc* ptUnit); // 0x00505160
int __stdcall D2COMP_GetFrameCount(D2CompositeUnitStrc* ptUnit); // 0x00505230
void __fastcall D2COMP_InitEmblemColorTables(); // 0x005055D0
int __fastcall D2COMP_DrawCompositeLabel(D2CompositeUnitStrc* unit); // 0x00505810
int __fastcall D2COMP_DrawCompositeHover(D2CompositeUnitStrc* pCompositeUnit); // 0x00505A80
int __fastcall SMACK_Destroy(D2WinSmackStrc* pSmack); // 0x00506A40
void __fastcall WREGISTER_RegisterCommands(void* hWnd, D2WinCommandRegisterStrc* pCommandRegister, unsigned int nCommands); // 0x00506DA0
void __fastcall WREGISTER_UnregisterCommands(void* hWnd, D2WinCommandRegisterStrc* pCommandRegister, unsigned int nCommands); // 0x00506E00
int __fastcall LIST_Destroy(D2WinListStrc* pList); // 0x00506E60
D2WinListStrc* __fastcall LIST_Create(int nX, int nY, int nWidth, int nHeight, D2WinListInitStrc* pInit, int* pFont); // 0x005075E0
int __fastcall ACCOUNTLIST_Destroy(D2WinAccountListStrc* ptListData); // 0x00507AF0
D2WinAccountListStrc* __fastcall ACCOUNTLIST_Create(int nX, int nY, int nWidth, int nHeight, int nField4C, D2WinAccountListFontStrc* pFont); // 0x00507CA0
void __fastcall PROGRESSBAR_Destroy(void* pArg); // 0x00507DB0
D2WinProgressBarStrc* __fastcall PROGRESSBAR_Create(int nX, int nY, int nWidth, int nHeight); // 0x00507E50
void __fastcall SCROLLBAR_Destroy(D2WinScrollBarStrc* pScrollBar); // 0x00507EE0
extern "C" int __fastcall SCROLLBAR_GetScrollBarField48(D2WinScrollBarStrc* ptScrollbarData); // 0x00507EF0
int __fastcall SCROLLBAR_SetMaxSteps(D2WinScrollBarStrc* ptScrollbarData, int nMaxSteps); // 0x00507F20
int __fastcall SCROLLBAR_SetCurrentStep(D2WinScrollBarStrc* ptScrollbarData, int nCurrentStep); // 0x00507F60
extern "C" int __fastcall SCROLLBAR_GetScrollBarField4C(D2WinScrollBarStrc* ptScrollbarData); // 0x00507FA0
int __fastcall SCROLLBAR_SetTextBox(D2WinScrollBarStrc* pScrollBar, D2WinTextBoxStrc* pTextBox); // 0x00507FD0
extern "C" void __fastcall SCROLLBAR_SetPageStep(D2WinScrollBarStrc* ptScrollbarData, int nValue); // 0x005080C0
extern "C" int __fastcall SCROLLBAR_GetPageStep(D2WinScrollBarStrc* pScrollBar); // 0x005080F0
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
extern unsigned char gabStatesPalette[128][0x100]; // 0x007D6468
extern int gbPaletteFlashWaiting; // 0x00841B68
extern unsigned long gdwPaletteFlashTick; // 0x00841B6C
extern unsigned int gdwTimeoutTickCount; // 0x00841B74
extern char gszSmackFileName[260]; // 0x0087E860
extern unsigned char gnSmackVersion; // 0x0087E964
extern int gbSmackKeepFile; // 0x0087E968
extern unsigned long gdwListLastClickTick; // 0x0087E970
extern D2WinPopUpStrc* gpPopUp; // 0x0087E974
