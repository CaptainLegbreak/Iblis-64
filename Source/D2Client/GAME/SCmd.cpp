#include "D2StateIds.h"
#include "D2LevelIds.h"
#include "D2StatIds.h"
#include "D2Client.h"
#include "D2ClientFuncs.h"
#include "D2GameClient.h"
#include "D2Primitives.h"
#include "D2Constants.h"
#include "D2DataTbls.h"
#include "D2Txt.h"
#include "D2GameTypes.h"
#include "D2Unicode.h"
#include "D2Structs.h"
#include "D2UnitData.h"
#include "D2StormTypes.h"
#include "D2Path.h"
#include "D2ClientMenus.h"
#include "D2ClientTypes.h"
#include "D2MsgRecord.h"
#include "D2MultiTypes.h"
#include "D2Win32Message.h"
#include "FogApi.h"
#include "StormApi.h"
#include "D2CommonApi.h"
#include "D2LangApi.h"
#include "FogApi.h"
#include "StormApi.h"
#include "D2Packets.h"
#include "D2CommonApi2.h"
#include "D2GfxApi.h"
#include "D2CommonApi3.h"
#include "D2Skills.h"
#include "D2ClientOverlay.h"
#include "D2ClientPacketTable.h"
#include "D2ClientUnitSpawn.h"
#include "D2GameApi.h"
#include "D2ClientApi.h"
#include "D2LangDecls.h"

struct D2ActiveRoomStrc;

#define D2_ASSERT(expr, line) if (!(expr)) { FOG_DisplayHalt("", FOG_GetReturnAddress(), line); exit(-1); }

#define SKILLSFLAGINDEX_PROGRESSIVE 2

struct D2SkillsTxt;

struct D2GameStrc;

struct D2RunesTxt;


struct D2GSPacketSrv45;

struct D2GSPacketSrv4F;

struct D2GSPacketSrv54;

struct D2GSPacketSrv66;

struct Unicode;

struct D2WinMsgStrc;

struct D2GSPacketSrv17;


struct D2SaveChunkPacketStrc;

struct D2GSPacketSrvB4;

struct D2PlayerDataStrc;



struct D2ItemStatCostTxt;

struct D2ClientUnitUpdateStrc;

struct D2GSPacketSrv27Strc;

struct D2GSPacketSrv62;

struct D2SkillLevelEntryStrc;

struct D2UnitStatPacketStrc;

struct D2PlayerStatPacketStrc;


struct D2Packet18RecordStrc;

struct D2Packet95RecordStrc;

struct D2Packet96RecordStrc;

struct D2PacketListStrc;



struct D2GSPacketSrv5F;

union D2SeedStrc;

struct D2MissileStrc;

extern "C" const char gszEmptyAssertText; // 0x006CC837



extern "C" __declspec(noreturn) void __cdecl exit(int nCode); // 0x00681E09



struct D2GSPacketSrv17
{
    unsigned char nHeader;
    unsigned char unk0x01[5];
    unsigned char unk0x06;
    unsigned char unk0x07;
    unsigned char unk0x08[2];
    unsigned char unk0x0A[2];
};


extern "C" __declspec(dllimport) void __stdcall PostQuitMessage(int nExitCode); // 0x006CC4A4

extern "C" __declspec(dllimport) int __stdcall DefWindowProcA(void* hWnd, unsigned int uMsg, int wParam, int lParam); // 0x006CC488

extern "C" __declspec(dllimport) int __stdcall PeekMessageA(D2WinMsgStrc* pMsg, void* hWnd, unsigned int nMin, unsigned int nMax, unsigned int nRemove); // 0x006CC480

extern "C" __declspec(dllimport) int __stdcall GetMessageA(D2WinMsgStrc* pMsg, void* hWnd, unsigned int nMin, unsigned int nMax); // 0x006CC484

extern "C" __declspec(dllimport) int __stdcall TranslateAcceleratorA(void* hWnd, void* hAccTable, D2WinMsgStrc* pMsg); // 0x006CC4A8

extern "C" __declspec(dllimport) int __stdcall TranslateMessage(const D2WinMsgStrc* pMsg); // 0x006CC47C

extern "C" __declspec(dllimport) int __stdcall DispatchMessageA(const D2WinMsgStrc* pMsg); // 0x006CC478

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned int nMilliseconds); // 0x006CC258

extern "C" void* __cdecl memmove(void* pDst, const void* pSrc, unsigned int nSize); // 0x00683840








Unicode* __fastcall sub_005267E0(Unicode* pDst, const Unicode* pSrc); // 0x005267E0



void __stdcall D2Win_10130_DrawFramedTextEx(const Unicode* wszText, int nX, int nY, int nArg); // 0x005022F0




void __fastcall TEXT_ClearHoverText(D2PacketSize06Strc* pPacket); // 0x0049F8C0

extern int gbRunKeyHeld; // 0x007A065C

extern Unicode gwszPopUpText[80]; // 0x007A2C80

void __fastcall QUESTLOG_SetQuestRecord(void* pPacket); // 0x004A40D0

#pragma pack(push, 1)
struct D2SaveChunkPacketStrc
{
    unsigned char f_0;
    unsigned char nLength;
    unsigned char bFirst;
    unsigned int nTotal;
    unsigned char aData[1];
};
#pragma pack(pop)

#include "D2GSPacketSrvB4.h"





void __fastcall GFX_PreloadForce(int nAct); // 0x00470B10




extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount(); // 0x006CC260






void __fastcall CUNIT_SetPlayerUnit(int nArg); // 0x00463D90

enum D2C_F23Constants
{
    ITEMSTATCOSTFLAGINDEX_SIGNED = 1,
    STAT_ID_END = 0x1FF,
    STATE_ID_END = 0xFF,
};

struct D2GSPacketSrv27Strc
{
    int nData00;
    int nData04;
    int nData08;
    int nData0C;
    int nData10;
    int f_14;
    int nData18;
    int nData1C;
    int nData20;
    int nData24;
};

extern const unsigned int gdwBitMasks[]; // 0x006CE268

extern void* gpBloodRemap; // 0x007BB384

extern "C" void* __cdecl memset(void* pDst, int nValue, unsigned int nSize); // 0x00681EF0











void __fastcall TEXT_HandleNpcTextPacket(D2GSPacketSrv27Strc* pPacket); // 0x004A1600






D2UnitStrc* __fastcall MISSILE_SubmitMissileRequest(D2UnitStrc* pUnit, int nRequest, int nX, int nY, int nA, int nB); // 0x004CDB40


D2StatListStrc* __fastcall PLRSKILLS_SetStateStat(D2UnitStrc* pUnit, D2StatListStrc* pStatList, int nState, int nStatId, int nValue, int nLayer); // 0x004D9D70















#pragma pack(push, 1)
struct D2GSPacketSrv62
{
    unsigned char nHeader;
    unsigned char nUnitType;
    int nUnitId;
};
#pragma pack(pop)

#pragma pack(push, 1)
struct D2SkillLevelEntryStrc
{
    unsigned short wSkillId;
    unsigned char nSkillLevel;
};
#pragma pack(pop)




void __fastcall NPCMENU_CopyQuestBuffer(const unsigned char* pData); // 0x004B2620









#pragma pack(push, 1)
struct D2UnitStatPacketStrc
{
    unsigned char nHeader;
    unsigned char nStat;
    int nUnitId;
    union
    {
        unsigned char nByte;
        unsigned short nWord;
        unsigned int nDword;
    };
};
#pragma pack(pop)

#pragma pack(push, 1)
struct D2PlayerStatPacketStrc
{
    unsigned char nHeader;
    union
    {
        unsigned char nByte;
        unsigned short nWord;
        unsigned int nDword;
        struct
        {
            unsigned char nStat;
            union
            {
                unsigned char nByte2;
                unsigned short nWord2;
                unsigned int nDword2;
            };
        };
    };
};
#pragma pack(pop)







#pragma pack(push, 1)
struct D2Packet18RecordStrc
{
    unsigned char nHeader;
    unsigned short nLife;
    unsigned short nMana;
    unsigned short nStamina;
    unsigned char nValue07;
    unsigned char nValue08;
    unsigned short nX;
    unsigned short nY;
    unsigned char nDeltaX;
    unsigned char nDeltaY;
};
#pragma pack(pop)

#pragma pack(push, 1)
struct D2Packet95RecordStrc
{
    unsigned char nHeader;
    unsigned short nLife;
    unsigned short nMana;
    unsigned short nStamina;
    unsigned short nX;
    unsigned short nY;
    unsigned char nDeltaX;
    unsigned char nDeltaY;
};
#pragma pack(pop)

#pragma pack(push, 1)
struct D2Packet96RecordStrc
{
    unsigned char nHeader;
    unsigned short nStamina;
    unsigned short nX;
    unsigned short nY;
    unsigned char nDeltaX;
    unsigned char nDeltaY;
};
#pragma pack(pop)



extern "C" void* __cdecl memcpy(void* pDst, const void* pSrc, unsigned int nSize); // 0x006829C0


int gnPacketBytes; // 0x007A6AF4

int gnPacketBlocks; // 0x007A6AFC

int gnLargePacketBlocks; // 0x007A6B04

unsigned char gnLastPacketId; // 0x007A5234

extern "C" const char gszSCmdSourceFile[];

int gnPacketRecordSize; // 0x007A5230


extern "C" unsigned int __cdecl strlen(const char* szString);


#pragma pack(push, 1)
struct D2GSPacketSrv5F
{
    unsigned char nHeader;
    int nPortalFlags;
};
#pragma pack(pop)









void __fastcall MONSTER_SetValue(int nGold, unsigned char nOwner); // 0x004B90D0

















void __fastcall MONSTER_HandleTradePacket(const D2GSPacketSrv77* pPacket); // 0x004B8CF0

void __fastcall sub_004B9330_UniqueEvent(const D2GSPacketSrv89* pPacket); // 0x004B9330

int gnPopUpTextX; // 0x007A2D20

int gnPopUpTextY; // 0x007A2D24

int gnPopUpTextMode; // 0x007A2D28

extern "C" void __stdcall DUNGEON_SetClientIsInSight(void* pAct, int nLevelId, int nX, int nY, void* pRoom); // 0x0061A070

extern "C" void __stdcall DUNGEON_UnsetClientIsInSight(void* pAct, int nLevelId, int nX, int nY, void* pRoom); // 0x0061A0C0

void __fastcall WARDENCLIENT_ProcessWardenRequest(unsigned char* pData, int nLength); // 0x004802E0


void __fastcall TEXT_DrawCenteredText(int nLeft, int nY, int nRight, const Unicode* wszText, int nColor); // 0x004A7080




extern int gbPopupDismissed; // 0x007A5254

static void SCMD_ReceiveSaveChunk(D2SaveChunkPacketStrc* pPacket); // 0x0045C620

#define gnGlobal_007A7430 (gtTimedBox.nValue)

#define gnGlobal_007A7434 (gtTimedBox.nColor[0])

#define gnGlobal_007A7435 (gtTimedBox.nColor[1])

#define gnGlobal_007A7436 (gtTimedBox.nColor[2])

struct D2StaticPathStrc;

struct D2MonsterDataStrc;

struct D2HotkeyStrc;


struct D2GSPacketSrv40;

struct D2GSPacketSrv91;

struct D2Packet81ArgsStrc;

struct D2ClientTimedBoxStrc;

enum D2C_CA2Constants
{
    LEVEL_8 = 8,
    LEVEL_107 = 107,
    LEVEL_108 = 108,
    VK_MENU = 0x12,
    VK_F4 = 0x73,
    NUM_HOTKEYS = 114,
    NUM_HOTKEY_COMMANDS = 0x39,
    GRID_SIZE = 48,
};






#include "D2GSPacketSrv91.h"

extern "C" __declspec(dllimport) int __stdcall IsBadCodePtr(FARPROC lpfn); // 0x006CC34C

extern "C" __declspec(dllimport) short __stdcall GetKeyState(int nVirtKey); // 0x006CC45C

void __fastcall TEXT_HandleEventMessage(D2GSPacketSrv5A* pPacket); // 0x0049EB10




void __fastcall QUEST_HandleSpecialPacket(D2GSPacketSrv50* pPacket); // 0x004B9210



void __fastcall NPCMENU_FlagNpcEntries(D2GSPacketSrv91* pPacket); // 0x004B3510

void __fastcall SKILLS_ClearUnitActionState(D2PacketSize06Strc* pPacket); // 0x004C51B0



extern int gbPopupMouseDown; // 0x007A5248

extern int gbOkCancelAccepted; // 0x007A5258

extern D2HotkeyStrc gtHotkeys_007A6F90[NUM_HOTKEYS]; // 0x007A6F90


struct D2StatListStrc;

struct D2UnitStrc;


struct D2MonStatsTxt;

struct D2MonStats2Txt;



extern "C"
__declspec(noreturn)
void __cdecl exit(int nCode); // 0x00681E09






extern D2DrlgActStrc* gpAct; // 0x007A0634
























#pragma pack(push, 1)
#pragma pack(pop)





D2UnitStrc* __fastcall CUNIT_AddClientMonster(D2UnitSpawnStrc*, unsigned char*, unsigned char*, unsigned short, int, int); // 0x00466360


void __stdcall D2COMMON_10475_PostStatToStatList(D2UnitStrc*, D2StatListStrc*, int); // 0x00626E10


void __fastcall AUTOMAP_RefreshItemStats(D2UnitStrc* pUnit);                                                            // 0x0045D3E0


static void SCMD_RefreshUnitItems(D2UnitStrc* pUnit); // 0x0045D3B0

static unsigned int gnSaveBufferSize; // 0x007A5228

static void SCMD_HandleServerError(D2GSPacketSrvB4* pPacket); // 0x0045C6D0


int gdwUnloadCompleteTick; // 0x007A0524

static void SCMD_RefreshUnitItems(D2UnitStrc* pUnit); // 0x0045D3B0

static void __stdcall SCMD_HandleStatChange(int nValue, int nStat, D2UnitStrc* pUnit); // 0x0045D4B0

void __fastcall SCMD_HandlePlayerStatUpdate(D2PlayerStatPacketStrc* pPacket); // 0x0045D780

void __fastcall SCMD_HandleAttributeUpdate(D2GSPacketSrv20Strc* pPacket); // 0x0045D880

void __fastcall SCMD_HandleMercStatUpdate(D2UnitStatPacketStrc* pPacket); // 0x0045D540

void __fastcall SCMD_ProcessPackets(unsigned char* pData, int nSize); // 0x0045F7B0

int gnViewEffectFadeIn; // 0x007B8D14

int gnViewEffectHold; // 0x007B8D18

int gnViewEffectFadeOut; // 0x007B8D1C

int gnViewEffectMagnitude; // 0x007B9534

static void SCMD_ReadVitalsUpdate(unsigned char* pData, D2Packet18RecordStrc* pRecord); // 0x0045D900

void __fastcall SCMD_HandleVitalsUpdate(unsigned char* pPacket); // 0x0045D9B0

static void SCMD_ReadVitalsAndPosition(unsigned char* pData, D2Packet95RecordStrc* pRecord); // 0x0045DA90

void __fastcall SCMD_HandleVitalsAndPosition(unsigned char* pPacket); // 0x0045DB20

static void SCMD_ReadWalkVerify(unsigned char* pData, D2Packet96RecordStrc* pRecord); // 0x0045DBE0

void __fastcall SCMD_HandleWalkVerify(unsigned char* pPacket); // 0x0045DC50

static D2PacketListStrc* SCMD_GrowPacketBuffer(D2UnitStrc* pUnit); // 0x0045F610

static void __stdcall SCMD_QueuePacket(unsigned char* pPacket, int nLength, D2UnitStrc* pUnit); // 0x0045F730


enum { USE_RESULT = 0 };





struct D2LaunchMsgStrc;


struct D2MsgRecordStrc;

struct D2MsgRecordChunkStrc;








struct D2MsgHandlerEntryStrc;


// 0x00452090
void __stdcall SCMD_HandleResetMessage(SMSGHANDLER_PARAMS* pMsg)
{
    TEXT_ClearListFlags();
    pMsg->bReturn = 1;
    pMsg->lResult = 0;
    SMsgBreakHandlerChain(pMsg);
}


extern "C" __declspec(dllimport) int __cdecl wsprintfA(char* szOut, const char* szFormat, ...);             // 0x006CC468

// 0x00452270
Unicode* __fastcall SCMD_AppendDigitText(Unicode* pText, int nValue)
{
    char szNumber[4];
    unsigned short wszNumberBuf[3];
    Unicode* wszNumber = (Unicode*)wszNumberBuf;
    D2_ASSERT(UNICODE_StrLen(pText) < 500, 0x36C);
    Unicode::strcat(pText, D2LANG_GetStringFromTblIndex(0xF9A));
    wszNumber[0].wChar = 0;
    wszNumber[1].wChar = 0;
    wszNumber[2].wChar = 0;
    wsprintfA(szNumber, "%c", (char)(nValue + '0'));
    Unicode::win2Unicode(wszNumber, szNumber, 2);
    Unicode::strcat(pText, wszNumber);
    return pText;
}

// 0x00452300
Unicode* __fastcall SCMD_StripColorCodes(Unicode* pString)
{
    D2_ASSERT(UNICODE_StrLen(pString) < 500, 0x37F);

    const Unicode* pPattern = D2LANG_GetStringFromTblIndex(0xF9A);
    const int nLength = UNICODE_StrLen(pPattern);
    Unicode* pFound = UNICODE_FindSubstring(pString, pPattern);
    while (pFound && pFound[nLength].wChar)
    {
        memmove(pFound, &pFound[nLength + 1], sizeof(Unicode) * (UNICODE_StrLen(pFound) - nLength));
        pFound = UNICODE_FindSubstring(pString, pPattern);
    }

    return pString;
}

void __fastcall sub_00526F20_ToUnicode(Unicode* pDst, const char* szSrc, int nMaxLength);                  // 0x00526F20

// 0x004523A0
Unicode* __fastcall SCMD_FormatRangeText(Unicode* pText, int nFirst, int nSecond)
{
    if (pText->wChar)
    {
        D2_ASSERT(UNICODE_StrLen(pText) < 500, 0x39A);
        unsigned short wszBufferBuf[0x200];
        Unicode* wszBuffer = (Unicode*)wszBufferBuf;
        wszBuffer[0].wChar = 0;
        for (int i = 1; i < 0x200; i++)
        {
            wszBuffer[i].wChar = 0;
        }
        unsigned short wszDigitBuf[4];
        Unicode* wszDigit = (Unicode*)wszDigitBuf;
        wszDigit[0].wChar = 0;
        wszDigit[1].wChar = 0;
        wszDigit[2].wChar = 0;
        sub_005267E0(wszBuffer, D2LANG_GetStringFromTblIndex(0xF9A));
        char szDigit[4];
        wsprintfA(szDigit, "%c", (char)(nFirst + '0'));
        sub_00526F20_ToUnicode(wszDigit, szDigit, 2);
        Unicode::strcat(wszBuffer, wszDigit);
        Unicode::strcat(wszBuffer, pText);
        Unicode::strcat(wszBuffer, D2LANG_GetStringFromTblIndex(0xF9A));
        wsprintfA(szDigit, "%c", (char)(nSecond + '0'));
        sub_00526F20_ToUnicode(wszDigit, szDigit, 2);
        Unicode::strcat(wszBuffer, wszDigit);
        sub_005267E0(pText, wszBuffer);
    }
    return pText;
}

// 0x004524D0
void __fastcall SCMD_SetPopUpText(const Unicode* wszText, int nA, int nB, int nC)
{
    gwszPopUpText[0].wChar = 0;
    if (wszText)
    {
        sub_005267E0(gwszPopUpText, wszText);
        gnPopUpTextX = nA;
        gnPopUpTextY = nB;
        gnPopUpTextMode = nC;
    }
}

// 0x00452510
void __stdcall SCMD_ShowPopUpText(const Unicode* wszText, int nX, int nY, int nArg)
{
    D2Win_10130_DrawFramedTextEx(wszText, nX, nY, nArg);
}

// 0x0045C300
unsigned int __fastcall SCMD_ReadVarUnsigned(D2BitBufferStrc* pBuffer)
{
    if (!BITMANIP_Read(pBuffer, 1))
        return BITMANIP_Read(pBuffer, 8);
    if (!BITMANIP_Read(pBuffer, 1))
        return BITMANIP_Read(pBuffer, 0x10);
    return BITMANIP_Read(pBuffer, 0x20);
}

// 0x0045C340
unsigned int __fastcall SCMD_ReadVarUnsignedShort(D2BitBufferStrc* pBuffer)
{
    if (!BITMANIP_Read(pBuffer, 1))
        return BITMANIP_Read(pBuffer, 8);
    return BITMANIP_Read(pBuffer, 0x10);
}

inline unsigned __int64 SEED_RollRandomNumberInline(D2SeedStrc* pSeed)
{
    unsigned __int64 lSeed = pSeed->nHighSeed + 0x6AC690C5i64 * pSeed->nLowSeed;
    pSeed->nHighSeed = (unsigned int)(lSeed >> 32);
    pSeed->nLowSeed = (unsigned int)lSeed;
    return lSeed;
}

// 0x0045C370
unsigned __int64 __fastcall SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned __int64 lSeed = pSeed->nHighSeed + 0x6AC690C5i64 * pSeed->nLowSeed;
    pSeed->nHighSeed = (unsigned int)(lSeed >> 32);
    pSeed->nLowSeed = (unsigned int)lSeed;
    return lSeed;
}

// 0x0045C390
unsigned int __fastcall SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;

    if ((nMax - 1) & nMax)
        return (unsigned int)SEED_RollRandomNumberInline(pSeed) % nMax;

    return SEED_RollRandomNumberInline(pSeed) & (nMax - 1);
}


// 0x0045C430
void __fastcall SCMD_SetUnitFlagEx(D2UnitStrc* pUnit, unsigned int dwFlag, int bSet)
{
    if (pUnit)
    {
        if (bSet)
            pUnit->dwFlagEx |= dwFlag;
        else
            pUnit->dwFlagEx &= ~dwFlag;
    }
}

// 0x0045C4E0
int __cdecl SCMD_GetSkillsTxtRecordCount()
{
    return sgptDataTables->nSkillsTxtRecordCount;
}

// 0x0045C620
static void SCMD_ReceiveSaveChunk(D2SaveChunkPacketStrc* pPacket)
{
    if (gpSaveBuffer && pPacket->bFirst)
    {
        FOG_Free(gpSaveBuffer, ".\\GAME\\SCmd.cpp", 0x5B, 0);
        gpSaveBuffer = 0;
        gnSaveBufferSize = 0;
    }

    if (!gpSaveBuffer)
        gpSaveBuffer = (unsigned char*)FOG_Alloc(pPacket->nTotal, ".\\GAME\\SCmd.cpp", 0x62, 0);

    unsigned int nSize = gnSaveBufferSize;
    unsigned char* pDest = gpSaveBuffer + nSize;
    const unsigned char* pSource = pPacket->aData;
    for (int i = 0; i < pPacket->nLength; i++)
        pDest[i] = pSource[i];

    gnSaveBufferSize += pPacket->nLength;
    if (pPacket->nTotal == gnSaveBufferSize)
    {
        GAME_SaveCharFile();
        FOG_Free(gpSaveBuffer, ".\\GAME\\SCmd.cpp", 0x71, 0);
        gpSaveBuffer = 0;
        gnSaveBufferSize = 0;
    }
}

// 0x0045C6D0
static void SCMD_HandleServerError(D2GSPacketSrvB4* pPacket)
{
    switch (pPacket->nErrorCode)
    {
    case 1: GAME_ShowLoadingMessage(0); return;
    case 2: GAME_ShowLoadingMessage(1); return;
    case 3: GAME_ShowLoadingMessage(2); return;
    case 4: GAME_ShowLoadingMessage(3); return;
    case 5: GAME_ShowLoadingMessage(4); return;
    case 6: GAME_ShowLoadingMessage(5); return;
    case 7: GAME_ShowLoadingMessage(0x0A); return;
    case 8: GAME_ShowLoadingMessage(0x0B); return;
    case 9: GAME_ShowLoadingMessage(0x0C); return;
    case 10: GAME_ShowLoadingMessage(0x0D); return;
    case 11: GAME_ShowLoadingMessage(0x0E); return;
    case 12: GAME_ShowLoadingMessage(0x0F); return;
    case 13: GAME_ShowLoadingMessage(0x10); return;
    case 14: GAME_ShowLoadingMessage(0x11); return;
    case 15: GAME_ShowLoadingMessage(0x12); return;
    case 16: GAME_ShowLoadingMessage(0x13); return;
    case 17: GAME_ShowLoadingMessage(0x14); return;
    case 18: GAME_ShowLoadingMessage(0x15); return;
    case 19: GAME_ShowLoadingMessage(0x16); return;
    case 20: GAME_ShowLoadingMessage(0x17); return;
    case 21: GAME_ShowLoadingMessage(0x18); return;
    case 24: GAME_ShowLoadingMessage(0x1A); return;
    case 23: GAME_ShowLoadingMessage(0x19); return;
    case 26: GAME_ShowLoadingMessage(0x1C); return;
    case 25: GAME_ShowLoadingMessage(0x1B); return;
    }
    GAME_ShowLoadingMessage(9);
}

// 0x0045C850
void __fastcall SCMD_HandleSystemPacket(unsigned char* pPacket, int nSize)
{
    if (nSize == -1)
        return;

    switch (pPacket[0])
    {
    case 0xAF:
        gbGameServerReady = 1;
        return;
    case 0xB0:
        gbGameServerReady = 0;
        return;
    case 0xB3:
        SCMD_ReceiveSaveChunk((D2SaveChunkPacketStrc*)pPacket);
        return;
    case 0xB4:
        SCMD_HandleServerError((D2GSPacketSrvB4*)pPacket);
        return;
    }
}

// 0x0045C8B0
void __fastcall SCMD_HandleGameFlags(D2GSPacketSrv01* pPacket)
{
    const unsigned int dwArenaFlags = pPacket->dwArenaFlags;
    GAME_SetDifficulty(pPacket->nDifficulty);
    GAME_SetExpansion(pPacket->nExpansion);
    GAME_SetLadderFlag(pPacket->nLadder);
    CHAT_SetClientFlags(dwArenaFlags);
    UI_InitUI();
}

// 0x0045C920
int __cdecl SCMD_GetPlayerActNo()
{
    D2ActiveRoomStrc* pRoom = CUNIT_GetPlayerRoom();
    if (pRoom)
        return DRLG_GetActNoFromLevelId(DUNGEON_GetLevelIdFromRoom(pRoom));
    FOG_DisplayHalt("", FOG_GetReturnAddress(), 0x527);
    exit(-1);
}

// 0x0045C960
int __fastcall SCMD_GetUnitActNo(D2UnitStrc* pUnit)
{
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    if (pRoom)
        return DRLG_GetActNoFromLevelId(DUNGEON_GetLevelIdFromRoom(pRoom));
    FOG_DisplayHalt("", FOG_GetReturnAddress(), 0x538);
    exit(-1);
}

// 0x0045C9A0
void __fastcall SCMD_HandleLoadComplete(void* pPacket)
{
    gbPositionalSound = 1;
    gbActUnloaded = 0;
    D2ActiveRoomStrc* pRoom = CUNIT_GetPlayerRoom();
    if (pRoom)
    {
        GFX_PreloadForce(DRLG_GetActNoFromLevelId(DUNGEON_GetLevelIdFromRoom(pRoom)));
        D2UnitStrc* pPlayer = CUNIT_GetPlayerUnit();
        if (pPlayer && pPlayer->dwUnitType == UNIT_PLAYER && pPlayer->pPlayerData)
        {
            pPlayer->pPlayerData->nState = 0;
            pPlayer->pPlayerData->nMode = 0;
            pPlayer->pPlayerData->nArg1 = 0;
            pPlayer->pPlayerData->nArg2 = 0;
        }
    }
    else
    {
        FOG_DisplayHalt("", FOG_GetReturnAddress(), 0x527);
        exit(-1);
    }
}

// 0x0045CA30
void __fastcall SCMD_HandleUnloadComplete(void* pPacket)
{
    GAME_FreeWeather();
    ERRORMANAGER_FreeUnusedPoolBlocks(0);
    gbPositionalSound = 0;
    gbActUnloaded = 1;
    gdwUnloadCompleteTick = GetTickCount();
}

// 0x0045CA60
void __fastcall SCMD_HandleLogoutComplete(void* pPacket)
{
    if (gnGameType == 7 || gnGameType == 9)
    {
        if (!GAME_IsCinematicExit())
            GAME_ShowLoadingMessage(8);
    }
    if ((gnGameType == 2 || gnGameType == 3) && gbPositionalSound)
        GAME_ShowLoadingMessage(7);
    gbLeavingGame = 1;
}

// 0x0045CAB0
void __fastcall SCMD_HandleSetClientInSight(D2GSPacketSrv07* pPacket)
{
    unsigned short nX = pPacket->nX;
    unsigned short nY = pPacket->nY;
    if (!gpAct)
    {
        FOG_DisplayHalt("", FOG_GetReturnAddress(), 0x58A);
        exit(-1);
    }
    D2UnitStrc* pPlayer = CUNIT_GetPlayerUnit();
    void* pRoom = pPlayer ? UNITS_GetRoom(pPlayer) : 0;
    DUNGEON_SetClientIsInSight(gpAct, pPacket->nLevelId, nX, nY, pRoom);
}

// 0x0045CB20
void __fastcall SCMD_HandleUnsetClientInSight(D2GSPacketSrv08* pPacket)
{
    unsigned short nX = pPacket->nX;
    unsigned short nY = pPacket->nY;
    if (!gpAct)
    {
        FOG_DisplayHalt("", FOG_GetReturnAddress(), 0x59E);
        exit(-1);
    }
    D2UnitStrc* pPlayer = CUNIT_GetPlayerUnit();
    void* pRoom = pPlayer ? UNITS_GetRoom(pPlayer) : 0;
    DUNGEON_UnsetClientIsInSight(gpAct, pPacket->nLevelId, nX, nY, pRoom);
}

// 0x0045C8E0
void __fastcall SCMD_HandleLoadAct(D2GSPacketSrv03Strc* pPacket)
{
    GAME_LoadAct(pPacket->nAct, pPacket->dwGameSeed, pPacket->nObjectSeed, pPacket->nTownLevelId);
}

// 0x0045C900
void __fastcall SCMD_IgnorePacket(void* pPacket)
{
}

// 0x0045C910
void __fastcall SCMD_HandleLoadSuccessful(void* pPacket)
{
    INV_SendPacket6B();
}

// 0x0045CB90
void __fastcall SCMD_HandleAssignWarp(D2GSPacketSrv09* pPacket)
{
    const int nUnitGUID = pPacket->dwUnitGUID;
    const unsigned short nX = pPacket->nPosX;
    const unsigned short nY = pPacket->nPosY;
    D2UnitStrc* pUnit = CUNIT_AllocClientUnit(nUnitGUID, pPacket->nClassId, nX, nY, pPacket->nUnitType, 0);
    if (pUnit && pUnit->dwUnitType == UNIT_MONSTER)
        GFX_ResetMonsterModeGfx(pUnit);
}

// 0x0045CC50
void __fastcall SCMD_HandleGameHandshake(D2PacketSize06Strc* pPacket)
{
    const int nUnitGUID = pPacket->nUnitGUID;
    D2UnitStrc* pUnit = CUNIT_FindClientUnit(nUnitGUID, pPacket->nUnitType);
    if (pUnit)
        CUNIT_SetPlayerUnit((int)pUnit);
    sub_0046F360_Empty();
}

// 0x0045CC70
void __fastcall SCMD_HandleUnitHit(D2UnitStrc* pUnit, const D2GSPacketSrv0C* pPacket)
{
    int args[7] = {};
    args[0] = pPacket->nHitClass;
    args[1] = pPacket->nLife;
    sub_00480C10_UnitEvent(pPacket->nMessage, pUnit, args, 1);
}

// 0x0045CCC0
void __fastcall SCMD_HandlePlayerStop(D2UnitStrc* pUnit, const D2GSPacketSrv0D* pPacket)
{
    const int nUnitGUID = pPacket->dwUnitGUID;
    int args[7];
    args[0] = pPacket->nX;
    args[1] = pPacket->nY;
    args[2] = pPacket->nHitType;
    sub_00480C10_UnitEvent(pPacket->nHitClass, pUnit, args, 1);
    if (pPacket->nUnitType == UNIT_PLAYER)
    {
        ROSTER_SetPartyLife(nUnitGUID, pPacket->nUnitLifePct);
    }
}

// 0x0045CD10
void __fastcall SCMD_HandleObjectState(D2UnitStrc* pUnit, const D2GSPacketSrv0EStrc* pPacket)
{
    int args[7];
    args[0] = pPacket->bTargetable;
    args[1] = pPacket->nAnimMode;
    sub_00480C10_UnitEvent(pPacket->nEvent, pUnit, args, 1);
}

// 0x0045CD40
void __fastcall SCMD_HandlePlayerMove(D2UnitStrc* pUnit, const D2GSPacketSrv0FStrc* pPacket)
{
    int args[7];
    args[0] = pPacket->nDestPosX;
    args[1] = pPacket->nDestPosY;
    args[2] = pPacket->nHitClass;
    UNITMODE_SetPosition(pUnit, pPacket->nCurrentPosX, pPacket->nCurrentPosY, 0, 0, 0);
    sub_00480C10_UnitEvent(pPacket->nFlags, pUnit, args, 1);
}

// 0x0045CD90
void __fastcall SCMD_HandlePlayerMoveToTarget(D2UnitStrc* pUnit, const D2GSPacketSrv10Strc* pPacket)
{
    int args[7];
    args[0] = pPacket->nTargetType;
    args[1] = pPacket->nTargetGUID;
    UNITMODE_SetPosition(pUnit, pPacket->nCurrentPosX, pPacket->nCurrentPosY, 0, 0, 0);
    sub_00480C10_UnitEvent(pPacket->nFlags, pUnit, args, 1);
}

// 0x0045CDE0
void __fastcall SCMD_HandleMonsterMove(D2UnitStrc* pUnit, const D2GSPacketSrv67* pPacket)
{
    int args[7];
    args[0] = pPacket->nX;
    args[1] = pPacket->nY;
    args[2] = pPacket->nUnitLife;
    args[3] = pPacket->nPathType;
    args[4] = pPacket->nVelocity;
    args[5] = pPacket->nMaxDistance;
    args[6] = pPacket->nHitClass;
    sub_00480C10_UnitEvent(pPacket->nMessage, pUnit, args, 1);
}

// 0x0045CE30
void __fastcall SCMD_HandleMonsterMoveToTarget(D2UnitStrc* pUnit, const D2GSPacketSrv68* pPacket)
{
    int args[7];
    args[0] = pPacket->nTargetUnitType;
    args[1] = pPacket->nTargetUnitGUID;
    args[2] = pPacket->nUnitLife;
    args[3] = pPacket->nPathType;
    args[4] = pPacket->nVelocity;
    args[5] = pPacket->nMaxDistance;
    args[6] = pPacket->nHitClass;
    UNITMODE_SetPosition(pUnit, pPacket->nX, pPacket->nY, 0, 0, 0);
    sub_00480C10_UnitEvent(pPacket->nMessage, pUnit, args, 1);
}

// 0x0045CEA0
void __fastcall SCMD_HandleMonsterState(D2UnitStrc* pUnit, const D2GSPacketSrv69* pPacket)
{
    int args[7];
    args[0] = pPacket->nX;
    args[1] = pPacket->nY;
    args[2] = pPacket->nUnitLife;
    args[3] = 2;
    args[4] = 0;
    args[5] = 4;
    args[6] = pPacket->nHitClass;
    sub_00480C10_UnitEvent(pPacket->nMessage, pUnit, args, 1);
}

// 0x0045CEF0
void __fastcall SCMD_HandleMonsterTargetEvent(D2UnitStrc* pUnit, const D2GSPacketSrv6A* pPacket)
{
    int args[7];
    args[0] = pPacket->nTargetUnitType;
    args[1] = pPacket->nTargetUnitGuid;
    args[2] = pPacket->nDirection;
    args[3] = 2;
    args[4] = 0;
    args[5] = 4;
    sub_00480C10_UnitEvent(pPacket->nMessage, pUnit, args, 1);
}

// 0x0045CF40
void __fastcall SCMD_HandleMonsterAction(D2UnitStrc* pUnit, const D2GSPacketSrv6B* pPacket)
{
    int args[7];
    UNITMODE_SetPosition(pUnit, pPacket->nX, pPacket->nY, 0, 0, 0);
    args[0] = pPacket->nTargetX;
    args[1] = pPacket->nTargetY;
    args[2] = pPacket->nUnitLife;
    args[3] = 2;
    args[4] = 0;
    args[5] = 4;
    args[6] = pPacket->nHitClass;
    sub_00480C10_UnitEvent(pPacket->nMessage, pUnit, args, 1);
}

// 0x0045CFB0
void __fastcall SCMD_HandleMonsterAttack(D2UnitStrc* pUnit, const D2GSPacketSrv6C* pPacket)
{
    int args[7];
    UNITMODE_SetPosition(pUnit, pPacket->nX, pPacket->nY, 0, 0, 0);
    args[0] = pPacket->nTargetUnitType;
    args[1] = pPacket->nTargetUnitGUID;
    args[2] = pPacket->nUnitLife;
    args[3] = 2;
    args[4] = 0;
    args[5] = 4;
    sub_00480C10_UnitEvent(pPacket->nMessage, pUnit, args, 1);
}

// 0x0045D0F0
void __fastcall SCMD_HandleSetOverlay(const D2GSPacketSrv11* pPacket)
{
    const int nUnitType = pPacket->nUnitType;
    const int nUnitId = pPacket->dwUnitGUID;
    const unsigned short wOverlay = pPacket->wOverlay;
    D2UnitStrc* pUnit = CUNIT_FindClientUnit(nUnitId, nUnitType);
    if (pUnit && wOverlay < sgptDataTables->nOverlayTxtRecordCount)
    {
        CUNIT_SetOverlayWithSound(pUnit, wOverlay, 0);
    }
}

// 0x0045D130
void __fastcall sub_0045D130_PacketNop(const unsigned char* pPacket)
{
}

// 0x0045D140
void __fastcall sub_0045D140_PacketNop(const unsigned char* pPacket)
{
}

// 0x0045D150
void __fastcall sub_0045D150_PacketNop(const unsigned char* pPacket)
{
}

// 0x0045D160
void __fastcall SCMD_HandleReassignUnit(const D2GSPacketSrv15* pPacket)
{
    const unsigned short nX = pPacket->nPosX;
    const unsigned short nY = pPacket->nPosY;
    D2UnitStrc* pUnit = CUNIT_FindClientUnit(pPacket->dwUnitGUID, pPacket->nUnitType);
    if (!pUnit)
        return;
    CUNIT_SetUnitPosition(pUnit, nX, nY, pPacket->bReassign);
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    if (pRoom)
    {
        pUnit->nAct = DRLG_GetActNoFromLevelId(DUNGEON_GetLevelIdFromRoom(pRoom));
        pUnit->pDrlgAct = gpAct;
        if (pUnit->pDynamicPath)
        {
            if (pUnit->dwUnitType == UNIT_PLAYER)
            {
                PATH_RefreshCollisionPattern(pUnit);
                PATH_SetMoveTestCollisionMask(pUnit->pDynamicPath, 0x1C09);
            }
            else if (pUnit->dwUnitType == UNIT_MONSTER && !MONSTERS_IsDead(pUnit))
            {
                PATH_SetFootprintCollisionMask(pUnit->pDynamicPath, 0x100);
            }
        }
        if (pUnit == CUNIT_GetPlayerUnit())
        {
            D2_ASSERT(!DUNGEON_GetActNoFromRoom(UNITS_GetRoom(pUnit)), 0x81E);
            GAME_ExtendDelay(3000);
        }
    }
    else
    {
        D2_ASSERT(pRoom, 0x538);
    }
}

// 0x0045D2E0
void __fastcall SCMD_HandleUnitsUpdate(const D2GSPacketSrv16* pPacket)
{
    D2_ASSERT(pPacket->nCount, 2133);

    const D2ClientUnitUpdateStrc* pUpdate = (const D2ClientUnitUpdateStrc*)pPacket->entries;
    for (int i = 0; i < pPacket->nCount; ++i)
    {
        unsigned short nX = pUpdate->nX;
        unsigned short nY = pUpdate->nY;
        D2UnitStrc* pUnit = CUNIT_FindClientUnit(pUpdate->nUnitGUID, pUpdate->nUnitType);
        if (pUnit)
        {
            UNITMODE_SetPosition(pUnit, nX, nY, 0, 0, 0);
        }
        ++pUpdate;
    }
}

// 0x0045D370
void __fastcall SCMD_HandleNpcInteract(const D2GSPacketSrv28* pPacket)
{
    NPCMENU_NpcInteractPacket(pPacket->nUnitType, pPacket->nUnitGUID, (unsigned char*)pPacket->pData, pPacket->nTerminateType);
}

// 0x0045D390
void __fastcall SCMD_HandleUnitRemoved(const D2GSPacketSrv62* pPacket)
{
    NPCMENU_OnUnitRemoved(pPacket->nUnitType, pPacket->nUnitId);
}

// 0x0045D3A0
void __fastcall SCMD_HandleGameQuestInfo(const unsigned char* pPacket)
{
    NPCMENU_CopyQuestBuffer(pPacket + 1);
}

// 0x0045D3B0
static void SCMD_RefreshUnitItems(D2UnitStrc* pUnit)
{
    if (pUnit)
    {
        const int nUnitType = pUnit ? pUnit->dwUnitType : UNIT_INVALID;
        const int nUnitId = pUnit->dwUnitId;
        D2GSPacketSrv47 tPacket;
        tPacket.nHeader = 0x47;
        tPacket.nUnitType = (unsigned char)nUnitType;
        tPacket.nUnitGUID = nUnitId;
        ITEM_RefreshUnitItemsFromPacket(&tPacket, 0);
    }
}

// 0x0045D3E0
void __fastcall AUTOMAP_RefreshItemStats(D2UnitStrc* pUnit)
{
    if (!pUnit || !pUnit->pInventory)
    {
        return;
    }
    int nLeftSkillId = pUnit->pSkills->pLeftSkill ? pUnit->pSkills->pLeftSkill->pSkillsTxt->nSkillId : 0;
    int nRightSkillId = pUnit->pSkills->pRightSkill ? pUnit->pSkills->pRightSkill->pSkillsTxt->nSkillId : 0;
    D2UnitStrc* pNext;
    for (D2UnitStrc* pItem = INVENTORY_GetFirstItem(pUnit->pInventory); pItem; pItem = pNext)
    {
        pNext = INVENTORY_GetNextItem(pItem);
        D2UnitStrc* pCheckedItem = INVENTORY_UnitIsItem(pItem);
        int bStatNotDynamic = 0;
        if (pCheckedItem && pCheckedItem->dwUnitType == UNIT_ITEM && STATLIST_GetOwner(pCheckedItem, &bStatNotDynamic))
        {
            STATLIST_ExpireUnitStatlist(pUnit, pCheckedItem);
            STATLIST_MergeStatLists(pUnit, pCheckedItem, bStatNotDynamic);
        }
    }
    SKILLS_SetLeftActiveSkill(pUnit, nLeftSkillId, -1);
    SKILLS_SetRightActiveSkill(pUnit, nRightSkillId, -1);
}

// 0x0045D4B0
static void __stdcall SCMD_HandleStatChange(int nValue, int nStat, D2UnitStrc* pUnit)
{
    if (!pUnit)
        return;

    switch (nStat)
    {
    case 6:
        if (nValue && pUnit->dwAnimMode == 0x11)
        {
            UNITMODE_SetUnitMode(pUnit, 5);
            CUNIT_UpdateAttackableFlag(pUnit);
        }
        break;

    case 0xC:
        SCMD_RefreshUnitItems(CUNIT_GetPlayerUnit());
        if (pUnit != CUNIT_GetPlayerUnit())
            break;
        AUTOMAP_RefreshItemStats(pUnit);

    case 0:
    case 2:
        ITEM_RefreshUnitEquipment(pUnit);
        break;
    }
}

// 0x0045D260
void __fastcall SCMD_HandleUnitEventAtPosition(D2UnitStrc* pUnit, const D2GSPacketSrv17* pPacket)
{
    if (pUnit != CUNIT_GetPlayerUnit())
    {
        D2_ASSERT(pUnit, 0x841);

        int args[7];
        unsigned short pos[2];
        pos[0] = *(const unsigned short*)*(const unsigned short*)pPacket->unk0x08;
        pos[1] = *(const unsigned short*)*(const unsigned short*)pPacket->unk0x0A;
        args[0] = pPacket->unk0x06 >> 1;
        args[1] = (int)pos;
        sub_00480C10_UnitEvent(pPacket->unk0x07, pUnit, args, 1);
    }
}

// 0x0045D780
void __fastcall SCMD_HandlePlayerStatUpdate(D2PlayerStatPacketStrc* pPacket)
{
    const unsigned char nHeader = pPacket->nHeader;
    int nValue = 0;
    int nStat = -1;
    D2UnitStrc* pPlayer = CUNIT_GetPlayerUnit2();
    D2_ASSERT(pPlayer, 0x9AA);

    switch (nHeader)
    {
    case 0x19:
        nStat = 0xE;
        nValue = STATLIST_UnitGetStatValue(pPlayer, nStat, 0) + pPacket->nByte;
        break;
    case 0x1A:
        nStat = 0xD;
        nValue = STATLIST_UnitGetStatValue(pPlayer, nStat, 0) + pPacket->nByte;
        break;
    case 0x1B:
        nStat = 0xD;
        nValue = STATLIST_UnitGetStatValue(pPlayer, nStat, 0) + pPacket->nWord;
        break;
    case 0x1C:
        nValue = pPacket->nDword;
        nStat = 0xD;
        break;
    case 0x1D:
        nValue = pPacket->nByte2;
        nStat = pPacket->nStat;
        break;
    case 0x1E:
        nValue = pPacket->nWord2;
        nStat = pPacket->nStat;
        break;
    case 0x1F:
        nValue = pPacket->nDword2;
        nStat = pPacket->nStat;
        break;
    }

    STATLIST_SetUnitStat(pPlayer, nStat, nValue, 0);
    SCMD_HandleStatChange(nValue, nStat, pPlayer);
}

// 0x0045D880
void __fastcall SCMD_HandleAttributeUpdate(D2GSPacketSrv20Strc* pPacket)
{
    const int nValue = pPacket->nValue;
    D2UnitStrc* pUnit = CUNIT_FindClientUnit(pPacket->dwUnitGUID, 0);
    if (pUnit)
    {
        const int nStat = pPacket->nStat;
        STATLIST_SetUnitStat(pUnit, nStat, nValue, 0);
        SCMD_HandleStatChange(nValue, nStat, pUnit);
    }
}

// 0x0045D8C0
static void __stdcall SCMD_AddSignedByteOffsets(short nBaseY, short* pX, short* pY, short nBaseX, unsigned char nDY, unsigned char nDX)
{
    int nOffsetX = nDX;
    int nOffsetY = nDY;
    if (nOffsetX > 0x80)
        nOffsetX -= 0x100;

    if (nOffsetY > 0x80)
        nOffsetY -= 0x100;

    *pX = nBaseX + nOffsetX;
    *pY = nBaseY + nOffsetY;
}

// 0x0045CBD0
void __fastcall SCMD_HandleAssignObject(D2GSPacketSrv51* pPacket)
{
    CUNIT_CreateObjectUnit(pPacket->dwUnitGUID, pPacket->nObject, pPacket->nPosX, pPacket->nPosY, pPacket->nUnitType, 0, pPacket->nObjectParam, pPacket->nInteractType);
}

// 0x0045CC00
void __fastcall SCMD_HandleQuestLog(void* pPacket)
{
    QUESTLOG_SetQuestRecord(pPacket);
}

// 0x0045CC10
void __fastcall SCMD_HandleRemoveObject(D2PacketSize06Strc* pPacket)
{
    const int nUnitGUID = pPacket->nUnitGUID;
    if (pPacket->nUnitType == 1 && nUnitGUID == ROSTERPETS_FindPetIdByOwner(CUNIT_GetPlayerUnit(), 7, 1))
        return;
    CUNIT_RemoveClientSideUnit(nUnitGUID, pPacket->nUnitType);
}

// 0x0045D010
void __fastcall SCMD_HandleMonsterStop(D2UnitStrc* pUnit, const unsigned char* p)
{
    if (!pUnit)
        return;
    if (!p)
        return;

    const unsigned short nX = *(const unsigned short*)(p + 5);
    const unsigned short nY = *(const unsigned short*)(p + 7);
    int args[7] = { nX, nY, p[9], 2, 0, 4, 0 };
    UNITMODE_SetPosition(pUnit, nX, nY, 0, 0, 0);
    STATLIST_SetUnitStat(pUnit, STAT_PIERCE_IDX, STATLIST_GetUnitBaseStat(pUnit, STAT_PIERCE_IDX, 0) + 1, 0);
    sub_00480C10_UnitEvent(7, pUnit, args, 1);
}

// 0x0045D0A0
void __fastcall sub_0045D0A0_UnitPacketNop(D2UnitStrc* pUnit, const unsigned char* pPacket)
{
}

// 0x0045D0B0
void __fastcall sub_0045D0B0_UnitPacketNop(D2UnitStrc* pUnit, const unsigned char* pPacket)
{
}

// 0x0045D0C0
void __fastcall sub_0045D0C0_UnitPacketNop(D2UnitStrc* pUnit, const unsigned char* pPacket)
{
}

static inline D2SkillsTxt* SKILLS_GetSkillsTxtRecord(int nSkillId)
{
    if (nSkillId >= 0 && nSkillId < sgptDataTables->nSkillsTxtRecordCount)
    {
        return &sgptDataTables->pSkillsTxt[nSkillId];
    }
    return 0;
}

// 0x0045D0D0
void __fastcall sub_0045D0D0_UnitPacketNop(D2UnitStrc* pUnit, const unsigned char* pPacket)
{
}

static inline D2SkillsTxt* GetSkillRecord(int nSkillId)
{
    if (nSkillId >= 0 && nSkillId < sgptDataTables->nSkillsTxtRecordCount)
        return &sgptDataTables->pSkillsTxt[nSkillId];
    return 0;
}

// 0x0045D0E0
void __fastcall sub_0045D0E0_UnitPacketNop(D2UnitStrc* pUnit, const unsigned char* pPacket)
{
}

// 0x0045D540
void __fastcall SCMD_HandleMercStatUpdate(D2UnitStatPacketStrc* pPacket)
{
    int bAdd = 0;
    int nValue;
    int nStat;
    switch (pPacket->nHeader)
    {
    case 0x9E:
        nValue = pPacket->nByte;
        nStat = pPacket->nStat;
        break;
    case 0xA0:
        nValue = pPacket->nDword;
        nStat = pPacket->nStat;
        break;
    case 0xA1:
        nValue = pPacket->nByte;
        bAdd = 1;
        nStat = pPacket->nStat;
        break;
    case 0xA2:
        bAdd = 1;

    case 0x9F:
        nValue = pPacket->nWord;
        nStat = pPacket->nStat;
        break;
    default:
        return;
    }

    D2UnitStrc* pUnit = CUNIT_FindClientUnit(pPacket->nUnitId, 1);
    if (pUnit)
    {
        if (nStat == 0xC)
            SCMD_RefreshUnitItems(pUnit);

        if (bAdd)
            STATLIST_AddUnitStat(pUnit, nStat, nValue, 0);
        else
            STATLIST_SetUnitStat(pUnit, nStat, nValue, 0);
    }
}

// 0x0045D5E0
void __fastcall SCMD_HandleUnitSkill(D2GSPacketSrvA3* pPacket)
{
    D2UnitStrc* pUnit = CUNIT_FindClientUnit(pPacket->nUnitGUID, pPacket->nUnitType);
    if (!pUnit)
    {
        return;
    }

    D2UnitStrc* pTarget = CUNIT_FindClientUnit(pPacket->nTargetGUID, pPacket->nTargetType);
    const int nX = pPacket->nX;
    const int nY = pPacket->nY;
    const short nSkillId = pPacket->nSkillId;
    const short nSkillLevel = pPacket->nSkillLevel;
    D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(nSkillId);
    if (!pSkillsTxtRecord)
    {
        return;
    }

    if (pSkillsTxtRecord->nFlags[SKILLSFLAGINDEX_PROGRESSIVE >> 3] & gdwBitMasks[SKILLSFLAGINDEX_PROGRESSIVE & 7])
    {
        SKILLS_DoSkill(pUnit, pTarget, nSkillId, nSkillLevel, nX, nY, pPacket->nSeed);
    }
    else
    {
        SKILLS_DoSkillPrgFunc(pUnit, pTarget, nSkillId, nSkillLevel, nX, nY, pPacket->nSeed);
    }
}

// 0x0045D6A0
void __fastcall SCMD_HandleSkillEnd(D2GSPacketSrvA5* pPacket)
{
    D2UnitStrc* pUnit;
    const int nUnitType = pPacket->nUnitType;
    const int nUnitId = pPacket->nUnitGUID;
    const unsigned short nSkillId = pPacket->nSkillId;
    pUnit = CUNIT_FindClientUnit(nUnitId, nUnitType);
    if (!pUnit)
        return;
    D2SkillsTxt* pSkill = GetSkillRecord(nSkillId);
    if (!pSkill)
        return;
    switch (pSkill->wSrvDoFunc)
    {
    case 67:
        SKILLS_EndCharge(pUnit, nSkillId);
        break;
    case 77:
    case 78:
        SKILLSBAR_ResetLeapCollision(pUnit);
        break;
    case 76:
        SKILLS_EndLoopSoundSkill(pUnit, nSkillId);
        break;
    }
    STATES_ToggleState(pUnit, 18, 0);
}

// 0x0045D760
void __fastcall SCMD_HandlePreloadMonster(const D2GSPacketSrvA4* pPacket)
{
    const unsigned short wMonsterId = pPacket->nMonStatsId;
    if (wMonsterId < sgptDataTables->nMonStatsTxtRecordCount)
    {
        GFX_LoadMonsterCofs(wMonsterId, 0);
    }
}

void __fastcall sub_U05_Emit_0045D8C0(unsigned char* pBytes, short* pBase, short* pOut)
{
    SCMD_AddSignedByteOffsets(pBase[1], &pOut[0], &pOut[1], pBase[0], pBytes[1], pBytes[0]);
    SCMD_AddSignedByteOffsets(pBase[3], &pOut[2], &pOut[3], pBase[2], pBytes[3], pBytes[2]);
}

// 0x0045D900
static void SCMD_ReadVitalsUpdate(unsigned char* pData, D2Packet18RecordStrc* pRecord)
{
    D2BitBufferStrc tBuffer;
    BITMANIP_Initialize(&tBuffer, pData, 0xF);
    pRecord->nHeader = BITMANIP_Read(&tBuffer, 8);
    pRecord->nLife = BITMANIP_Read(&tBuffer, 15);
    pRecord->nMana = BITMANIP_Read(&tBuffer, 15);
    pRecord->nStamina = BITMANIP_Read(&tBuffer, 15);
    pRecord->nValue07 = BITMANIP_Read(&tBuffer, 7);
    pRecord->nValue08 = BITMANIP_Read(&tBuffer, 7);
    pRecord->nX = BITMANIP_Read(&tBuffer, 16);
    pRecord->nY = BITMANIP_Read(&tBuffer, 16);
    pRecord->nDeltaX = BITMANIP_Read(&tBuffer, 8);
    pRecord->nDeltaY = BITMANIP_Read(&tBuffer, 8);
}

// 0x0045D9B0
void __fastcall SCMD_HandleVitalsUpdate(unsigned char* pPacket)
{
    D2Packet18RecordStrc tRecord;
    SCMD_ReadVitalsUpdate(pPacket, &tRecord);
    D2UnitStrc* pPlayer = CUNIT_GetPlayerUnit2();
    if (!pPlayer)
    {
        return;
    }
    int nLife = tRecord.nLife << 8;
    STATLIST_SetUnitStat(pPlayer, STAT_HITPOINTS, nLife, 0);
    STATLIST_SetUnitStat(pPlayer, STAT_MANA, tRecord.nMana << 8, 0);
    STATLIST_SetUnitStat(pPlayer, STAT_STAMINA, tRecord.nStamina << 8, 0);
    STATLIST_SetUnitStat(pPlayer, STAT_HPREGEN, tRecord.nValue07, 0);
    STATLIST_SetUnitStat(pPlayer, STAT_MANARECOVERY, tRecord.nValue08, 0);
    int nDeltaX = tRecord.nDeltaX;
    int nDeltaY = tRecord.nDeltaY;
    if (nDeltaX > 0x80) nDeltaX -= 0x100;
    if (nDeltaY > 0x80) nDeltaY -= 0x100;
    UNITMODE_SetPosition(pPlayer, tRecord.nX, tRecord.nY, 0, (unsigned short)(tRecord.nX + nDeltaX), (unsigned short)(tRecord.nY + nDeltaY));
    if (nLife && pPlayer->dwAnimMode == 0x11)
    {
        UNITMODE_SetUnitMode(pPlayer, 5);
        CUNIT_UpdateAttackableFlag(pPlayer);
    }
}

// 0x0045DA90
static void SCMD_ReadVitalsAndPosition(unsigned char* pData, D2Packet95RecordStrc* pRecord)
{
    D2BitBufferStrc tBuffer;
    BITMANIP_Initialize(&tBuffer, pData, 0xD);
    pRecord->nHeader = BITMANIP_Read(&tBuffer, 8);
    pRecord->nLife = BITMANIP_Read(&tBuffer, 15);
    pRecord->nMana = BITMANIP_Read(&tBuffer, 15);
    pRecord->nStamina = BITMANIP_Read(&tBuffer, 15);
    pRecord->nX = BITMANIP_Read(&tBuffer, 16);
    pRecord->nY = BITMANIP_Read(&tBuffer, 16);
    pRecord->nDeltaX = BITMANIP_Read(&tBuffer, 8);
    pRecord->nDeltaY = BITMANIP_Read(&tBuffer, 8);
}

// 0x0045DB20
void __fastcall SCMD_HandleVitalsAndPosition(unsigned char* pPacket)
{
    D2Packet95RecordStrc tRecord;
    SCMD_ReadVitalsAndPosition(pPacket, &tRecord);
    D2UnitStrc* pPlayer = CUNIT_GetPlayerUnit2();
    if (!pPlayer)
    {
        return;
    }
    int nLife = tRecord.nLife << 8;
    STATLIST_SetUnitStat(pPlayer, STAT_HITPOINTS, nLife, 0);
    STATLIST_SetUnitStat(pPlayer, STAT_MANA, tRecord.nMana << 8, 0);
    STATLIST_SetUnitStat(pPlayer, STAT_STAMINA, tRecord.nStamina << 8, 0);
    int nDeltaX = tRecord.nDeltaX;
    int nDeltaY = tRecord.nDeltaY;
    if (nDeltaX > 0x80) nDeltaX -= 0x100;
    if (nDeltaY > 0x80) nDeltaY -= 0x100;
    UNITMODE_SetPosition(pPlayer, tRecord.nX, tRecord.nY, 0, (unsigned short)(tRecord.nX + nDeltaX), (unsigned short)(tRecord.nY + nDeltaY));
    if (nLife && pPlayer->dwAnimMode == 0x11)
    {
        UNITMODE_SetUnitMode(pPlayer, 5);
        CUNIT_UpdateAttackableFlag(pPlayer);
    }
}

// 0x0045DBE0
static void SCMD_ReadWalkVerify(unsigned char* pData, D2Packet96RecordStrc* pRecord)
{
    D2BitBufferStrc tBuffer;
    BITMANIP_Initialize(&tBuffer, pData, 9);
    pRecord->nHeader = BITMANIP_Read(&tBuffer, 8);
    pRecord->nStamina = BITMANIP_Read(&tBuffer, 15);
    pRecord->nX = BITMANIP_Read(&tBuffer, 16);
    pRecord->nY = BITMANIP_Read(&tBuffer, 16);
    pRecord->nDeltaX = BITMANIP_Read(&tBuffer, 8);
    pRecord->nDeltaY = BITMANIP_Read(&tBuffer, 8);
}

// 0x0045DC50
void __fastcall SCMD_HandleWalkVerify(unsigned char* pPacket)
{
    D2Packet96RecordStrc tRecord;
    SCMD_ReadWalkVerify(pPacket, &tRecord);
    D2UnitStrc* pPlayer = CUNIT_GetPlayerUnit2();
    if (!pPlayer)
    {
        return;
    }
    STATLIST_SetUnitStat(pPlayer, STAT_STAMINA, tRecord.nStamina << 8, 0);
    int nDeltaX = tRecord.nDeltaX;
    int nDeltaY = tRecord.nDeltaY;
    if (nDeltaX > 0x80) nDeltaX -= 0x100;
    if (nDeltaY > 0x80) nDeltaY -= 0x100;
    UNITMODE_SetPosition(pPlayer, tRecord.nX, tRecord.nY, 0, (unsigned short)(tRecord.nX + nDeltaX), (unsigned short)(tRecord.nY + nDeltaY));
}

// 0x0045DCD0
void __fastcall SCMD_HandleAssignSkill(const D2GSPacketSrv21* pPacket)
{
    const unsigned short wSkillId = pPacket->nSkillId;
    D2UnitStrc* pUnit = CUNIT_FindClientUnit(pPacket->nUnitGUID, pPacket->nUnitType);
    if (pUnit)
    {
        SKILLS_AssignSkill(pUnit, wSkillId, pPacket->nSkillLevel, pPacket->bRemove, ".\\GAME\\SCmd.cpp", 2700);
        INV_ClearSkillPointsHighlight();
    }
}

// 0x0045F7A0
void __stdcall sub_0045F7A0_Nop(int nUnused1, int nUnused2)
{
}

// 0x0045F9F0
void __fastcall SCMD_FreePacketBuffer(D2UnitStrc* pUnit)
{
    D2PacketListStrc* pBuffer = CUNIT_GetPacketList(pUnit);
    if (pBuffer)
    {
        FOG_Free(pBuffer->pData, ".\\GAME\\SCmd.cpp", 0x1516, 0);
        FOG_Free(pBuffer, ".\\GAME\\SCmd.cpp", 0x1517, 0);
        CUNIT_SetPacketList(pUnit, 0);
    }
}




// 0x00462F60
void __fastcall SCMD_DropUnitItems(D2GSPacketSrv74* pPacket)
{
    if (!pPacket->bAssign)
        return;
    D2UnitStrc* pUnit = CUNIT_FindClientUnit(pPacket->nPlayerGUID, 0);
    if (!pUnit)
        return;
    if (!CUNIT_IsDeadOrDying(pUnit))
        UNITMODE_SetUnitMode(pUnit, 0);
    if (pUnit == CUNIT_GetPlayerUnit())
    {
        D2UnitStrc* pOther = CUNIT_FindClientUnit(pPacket->nCorpseGUID, 0);
        if (!pOther)
            return;
        D2DynamicPathStrc* pPath = pOther->pDynamicPath;
        PATH_SetMoveTestCollisionMask(pPath, 0);
        PATH_SetUnitCollisionPattern(pOther, 5);
        D2_ASSERT(PATH_PlaceUnitAtDestination(pPath, pOther, UNITS_GetRoom(pUnit), CLIENTS_GetUnitX(pUnit), CLIENTS_GetUnitY(pUnit)), 0xABA);
        PATH_SetDirection(pOther->pDynamicPath, PATH_GetDirection(pUnit->pDynamicPath));
    }
    D2InventoryStrc* pInventory = pUnit->pInventory;
    D2UnitStrc* pItem = INVENTORY_GetFirstItem(pInventory);
    while (pItem)
    {
        D2UnitStrc* pNext = INVENTORY_GetNextItem(pItem);
        if (INVENTORY_GetItemNodePage(pItem) == 3)
        {
            pItem = INVENTORY_UnitIsItem(pItem);
            INVENTORY_UpdateWeaponGUIDOnRemoval(pInventory, pItem);
            GFX_ClearGfxBytes(pUnit, AUTOMAP_GetItemComponent(pUnit, pItem));
            D2UnitStrc* pRemoved = INVENTORY_RemoveItemFromInventory(pInventory, pItem);
            D2_ASSERT(pRemoved, 0xAC8);
            D2_ASSERT(pRemoved == pItem, 0xAC9);
            ITEM_UpdateItemLink(pItem, pUnit, 0, 0);
            INVENTORY_OnBodyLocChanged(pInventory, ITEMS_GetBodyLocation(pItem));
            GFX_RefreshUnitGfx(pUnit, 0);
            const int nUnitType = !pItem ? 6 : pItem->dwUnitType;
            const int nUnitId = !pItem ? -1 : pItem->dwUnitId;
            CUNIT_RemoveClientSideUnit(nUnitId, nUnitType);
        }
        pItem = pNext;
    }
}

// 0x0045DDB0
void __fastcall SCMD_HandleSetSkillQuantity(const D2GSPacketSrv22* pPacket)
{
    if (pPacket->bIsCorpse)
    {
        return;
    }
    const unsigned short wSkillId = pPacket->nSkillId;
    D2UnitStrc* pUnit = CUNIT_FindClientUnit(pPacket->nUnitGUID, 0);
    if (pUnit)
    {
        D2SkillStrc* pSkill = SKILLS_GetSkillById(pUnit, wSkillId, -1);
        D2_ASSERT(pSkill, 2774);
        SKILLS_SetQuantity(pSkill, pPacket->nQuantity);
    }
}

// 0x0045DE10
void __fastcall SCMD_HandleSetActiveSkill(const D2GSPacketSrv23* pPacket)
{
    const unsigned short wSkillId = pPacket->nSkill;
    const int nOwnerGUID = pPacket->nOwnerGUID;
    D2UnitStrc* pUnit = CUNIT_FindClientUnit(pPacket->dwUnitGUID, 0);
    if (pUnit)
    {
        if (pPacket->nPosition)
        {
            SKILLS_SetLeftActiveSkill(pUnit, wSkillId, nOwnerGUID);
        }
        else
        {
            SKILLS_SetRightActiveSkill(pUnit, wSkillId, nOwnerGUID);
        }
    }
}

// 0x0045DE50
void __fastcall SCMD_HandleSetMinionClass(const D2GSPacketSrv98* pPacket)
{
    D2GSPacketSrv98 tPacket = *pPacket;
    MONSTER_SetMinionSpawnClass(&tPacket);
}

// 0x0045DE80
void __fastcall SCMD_HandleTriggerSkillOnUnit(const D2GSPacketSrv99* pPacket)
{
    D2UnitStrc* pUnit = CUNIT_FindClientUnit(pPacket->nSourceUnitGUID, pPacket->nSourceUnitType);
    if (pUnit)
    {
        D2UnitStrc* pTarget = CUNIT_FindClientUnit(pPacket->nUnitGUID, pPacket->nUnitType);
        if (pTarget)
        {
            SKILLS_TriggerSkillOnUnit(pUnit, pPacket->nSkillId, pPacket->nSkillLevel, (int)pTarget, pPacket->nItemEffect);
        }
    }
}

// 0x0045DEC0
void __fastcall SCMD_HandleTriggerSkillAtPosition(const D2GSPacketSrv9A* pPacket)
{
    D2UnitStrc* pUnit=CUNIT_FindClientUnit(pPacket->nUnitGUID,pPacket->nUnitType);
    if(pUnit)
        SKILLS_DoSkillAtPosition(pUnit,(unsigned short)pPacket->nSkillId,pPacket->nSkillLevel,pPacket->nX,pPacket->nY,pPacket->nItemEffect);
}

// 0x0045DF00
void __fastcall SCMD_HandleUnitCastOnTarget(D2UnitStrc* pUnit, const D2GSPacketSrv4C* pPacket)
{
    if (pUnit)
    {
        int args[7] = {};
        args[0] = pPacket->wSkill;
        args[2] = pPacket->nTargetType;
        args[3] = pPacket->dwTargetGUID;
        args[4] = pPacket->nSkillLevel;
        args[1] = -1;
        sub_00480C10_UnitEvent(0x16, pUnit, args, 1);
    }
}

// 0x0045DF60
void __fastcall SCMD_HandleUnitCastAtPosition(D2UnitStrc* pUnit, const D2GSPacketSrv4D* pPacket)
{
    if (pUnit)
    {
        int args[7] = {};
        args[0] = pPacket->nSkillId;
        args[2] = pPacket->nX;
        args[3] = pPacket->nY;
        args[4] = pPacket->nSkillLevel;
        args[1] = -1;
        sub_00480C10_UnitEvent(0x15, pUnit, args, 1);
    }
}

// 0x0045DFC0
void __fastcall SCMD_HandleChatMessage(const D2GSPacketSrv26* pPacket)
{
    D2GSPacketSrv26 tMessage;
    const char* szName = pPacket->szName;
    tMessage.nHeader = pPacket->nHeader;
    tMessage.nMessageType = pPacket->nMessageType;
    tMessage.nLang = pPacket->nLang;
    tMessage.nUnitType = pPacket->nUnitType;
    tMessage.dwUnitGUID = pPacket->dwUnitGUID;
    tMessage.nMessageColor = pPacket->nMessageColor;
    tMessage.nNameColor = pPacket->nNameColor;
    SStrCopy(tMessage.szName, szName, 0x10);
    szName += SStrLen(szName) + 1;
    SStrCopy(tMessage.szMessage, szName, 0x100);
    TEXT_HandleChatPacket(&tMessage);
}

// 0x0045E0A0
void __fastcall SCMD_HandleHoverText(const D2GSPacketSrv27Strc* pPacket)
{
    D2GSPacketSrv27Strc tPacket = *pPacket;
    TEXT_HandleNpcTextPacket(&tPacket);
}

// 0x0045E0D0
void __fastcall SCMD_HandleNpcTransaction(const D2PacketSrv2AStrc* pPacket)
{
    D2PacketSrv2AStrc tPacket = *pPacket;
    NPCMENU_HandleNpcTransaction(&tPacket);
}

// 0x0045E110
void __fastcall SCMD_HandlePlaySound(const D2GSPacketSrv2C* pPacket)
{
    UNITSND_PlayEventSound(pPacket->dwUnitGUID, pPacket->nUnitType, pPacket->nSoundEvent);
}

// 0x0045E130
void __fastcall SCMD_HandleItemStatUpdate(D2GSPacketSrv3E* pPacket)
{
    D2BitBufferStrc tBuffer;
    BITMANIP_Initialize(&tBuffer, pPacket->pBuffer, pPacket->nSize - 2);

    unsigned int nA;
    if (!BITMANIP_Read(&tBuffer, 1))
        nA = BITMANIP_Read(&tBuffer, 8);
    else if (!BITMANIP_Read(&tBuffer, 1))
        nA = BITMANIP_Read(&tBuffer, 16);
    else
        nA = BITMANIP_Read(&tBuffer, 32);

    const unsigned char nB = BITMANIP_Read(&tBuffer, 1);
    const unsigned int nC = BITMANIP_Read(&tBuffer, 9);

    unsigned int nD;
    if (!BITMANIP_Read(&tBuffer, 1))
        nD = BITMANIP_Read(&tBuffer, 8);
    else if (!BITMANIP_Read(&tBuffer, 1))
        nD = BITMANIP_Read(&tBuffer, 16);
    else
        nD = BITMANIP_Read(&tBuffer, 32);

    unsigned short nE;
    if (!BITMANIP_Read(&tBuffer, 1))
        nE = BITMANIP_Read(&tBuffer, 8);
    else
        nE = BITMANIP_Read(&tBuffer, 16);

    ITEM_UpdateItemStat(nA, nB, nC, nD, nE);
}

// 0x0045E220
void __fastcall SCMD_HandleUseStackableItem(const D2GSPacketSrv3F* pPacket)
{
    D2GSPacketSrv3F tPacket = *pPacket;
    ITEM_HandleUseStackableItem(&tPacket);
}

// 0x0045E240
void __fastcall SCMD_HandleSetItemFlag(const D2GSPacketSrv40* pPacket)
{
    D2GSPacketSrv40 tPacket = *pPacket;
    ITEM_SetItemFlagFromPacket(&tPacket);
}

// 0x0045E270
void __fastcall SCMD_HandleClearCursor(const D2GSPacketSrv42* pPacket)
{
    D2GSPacketSrv42 tPacket = *pPacket;
    ITEM_ClearCursorItemFromPacket(&tPacket);
}

// 0x0045E290
void __fastcall SCMD_Packet45(const D2GSPacketSrv45* pPacket)
{
}

// 0x0045E2A0
void __fastcall SCMD_HandleRefreshItems(const D2GSPacketSrv47* pPacket)
{
    D2GSPacketSrv47 tPacket = *pPacket;
    ITEM_RefreshUnitItemsFromPacket(&tPacket, 1);
}

// 0x0045E2D0
void __fastcall SCMD_HandleRefreshItemsRecord(const D2GSPacketSrv48* pPacket)
{
    D2GSPacketSrv48 tPacket = *pPacket;
    ITEM_RefreshUnitItemsFromRecord(&tPacket);
}

// 0x0045E300
void __fastcall SCMD_HandleInitEnvironment(D2GSPacketSrv53* pPacket)
{
    const int nIndex = pPacket->nCycleIndex;
    const int nTicks = pPacket->nTicks;
    if (gpAct == CUNIT_GetPlayerUnit()->pDrlgAct)
    {
        ENVIRONMENT_InitializeEnvironment(gpAct, CUNIT_GetPlayerRoom(), nIndex, nTicks, pPacket->nEclipse);
        CUNIT_UpdateObjectsForPeriod();

        D2UnitStrc* pPlayer = CUNIT_GetPlayerUnit();
        if (pPlayer)
        {
            D2GSPacketSrv47 tPacket;
            const int nUnitType = !pPlayer ? 6 : pPlayer->dwUnitType;
            tPacket.nUnitType = (unsigned char)nUnitType;
            tPacket.nUnitGUID = !pPlayer ? -1 : pPlayer->dwUnitId;
            tPacket.nHeader = 0x47;
            ITEM_RefreshUnitItemsFromPacket(&tPacket, 0);
        }
    }
}

// 0x0045E370
void __fastcall SCMD_HandleUiPacket(const D2GSPacketSrv50* pPacket)
{
    D2GSPacketSrv50 tPacket = *pPacket;
    QUEST_HandleSpecialPacket(&tPacket);
}

// 0x0045E3B0
void __fastcall SCMD_Packet54(const D2GSPacketSrv54* pPacket)
{
    sub_00473CA0_Empty();
}

// 0x0045E3C0
void __fastcall SCMD_HandleClearMercList(const D2GSPacketSrv4F* pPacket)
{
    NPCMENU_ResetSlots();
}

// 0x0045E3D0
void __fastcall SCMD_HandleMercForHire(const D2GSPacketSrv4E* pPacket)
{
    D2GSPacketSrv4E tPacket = *pPacket;
    NPCMENU_StoreMessage(&tPacket);
}

// 0x0045E400
void __fastcall SCMD_HandleMonsterEnchants(const D2GSPacketSrv57* pPacket)
{
    const int nId = pPacket->dwUnitGUID;
    const unsigned short n6 = pPacket->nNameSeed;
    const unsigned short n8 = pPacket->nUMods01;
    const unsigned short nA = pPacket->nUMods23;
    const unsigned short nC = pPacket->bChampion;
    if (pPacket->nUnitType == 1)
    {
        D2UnitStrc* pUnit = CUNIT_FindClientUnit(nId, 1);
        if (pUnit)
        {
            MONUNIQUE_SetNameSeed(pUnit, n6);
            unsigned char* pBytes = MONUNIQUE_GetMonUmods(pUnit);
            pBytes[0] = (unsigned char)n8;
            pBytes[1] = (unsigned char)(n8 >> 8);
            pBytes[2] = (unsigned char)nA;
            if (nC)
            {
                MONUNIQUE_ToggleMonTypeFlag(pUnit, 4, 1);
            }
            MONUNIQUE_ToggleMonTypeFlag(pUnit, 8, 1);
            MONUNIQUE_ApplyUMods(pUnit);
        }
    }
}

// 0x0045E490
void __fastcall SCMD_HandleOpenPanel(const D2GSPacketSrv58* pPacket)
{
    D2GSPacketSrv58 tPacket = *pPacket;
    USEITEM_HandleUseItemPacket(&tPacket);
}

// 0x0045E4C0
void __fastcall SCMD_HandleAssignPlayer(const D2GSPacketSrv59* pPacket)
{
    CUNIT_CreatePlayerUnit(pPacket->dwGUID, pPacket->nClass, pPacket->nPosX, pPacket->nPosY, (char*)pPacket->szName);
}

// 0x0045E070
void __fastcall SCMD_HandleEventMessage(const D2GSPacketSrv5A* pPacket)
{
    D2GSPacketSrv5A tPacket = *pPacket;
    TEXT_HandleEventMessage(&tPacket);
}

// 0x0045E4E0
void __fastcall SCMD_HandlePlayerJoined(const D2GSPacketSrv5B* pPacket)
{
    const char* szText = pPacket->szGuildTag;
    ROSTER_AddRosterUnit(pPacket->nUnitGUID, pPacket->nClass, pPacket->szName, pPacket->nLevel, pPacket->nPartyId, pPacket->unused0x1C,
                 pPacket->nPartyFlags, pPacket->nGuildFlags, szText, szText + strlen(szText) + 1);
}

// 0x0045E530
void __fastcall SCMD_HandlePlayerLeft(const D2GSPacketSrv5C* pPacket)
{
    ROSTER_RemoveRosterUnit(pPacket->dwPlayerGUID);
}

// 0x0045E540
void __fastcall SCMD_HandleQuestEvent(const D2GSPacketSrv5D* pPacket)
{
    D2GSPacketSrv5D tPacket = *pPacket;
    TEXT_HandleQuestEvent(1, &tPacket);
}

// 0x0045E570
void __fastcall SCMD_HandleStoreText(const D2GSPacketSrv5E* pPacket)
{
    QUEST_StoreIntroFlags(pPacket);
}

// 0x0045E580
void __fastcall SCMD_HandleNpcGossipList(const D2GSPacketSrv91* pPacket)
{
    D2GSPacketSrv91 tPacket = *pPacket;
    NPCMENU_FlagNpcEntries(&tPacket);
}

// 0x0045E5B0
void __fastcall SCMD_HandleRemoveEquippedItems(const D2PacketSize06Strc* pPacket)
{
    const int nUnitGUID = pPacket->nUnitGUID;
    D2UnitStrc* pUnit = CUNIT_FindClientUnit(nUnitGUID, pPacket->nUnitType);
    if (pUnit)
    {
        ITEM_RemoveEquippedItems(pUnit);
    }
}

// 0x0045E5D0
void __fastcall SCMD_HandleSetPortalFlags(const D2GSPacketSrv5F* pPacket)
{
    const int nPortalFlags = pPacket->nPortalFlags;
    D2UnitStrc* pPlayer = CUNIT_GetPlayerUnit2();
    D2_ASSERT(pPlayer, 3349);
    UNITS_SetPlayerPortalFlags(pPlayer, nPortalFlags);
}

// 0x0045E610
void __fastcall SCMD_HandleTownPortalState(const D2GSPacketSrv60* pPacket)
{
    D2GSPacketSrv60 tPacket = *pPacket;
    D2_ASSERT(CUNIT_GetPlayerUnit2(), 3361);
    ITEM_ApplyTownPortalState(&tPacket);
}

// 0x0045E660
void __fastcall SCMD_HandlePlayCinematic(const D2GSPacketSrv61* pPacket)
{
    QUEST_PlayCinematicFromPacket(pPacket);
    MINIPANEL_LoadResolution();
}

// 0x0045E670
void __fastcall SCMD_HandleWaypointMenu(const D2GSPacketSrv63* pPacket)
{
    D2GSPacketSrv63 tPacket = *pPacket;
    TEXT_OpenWaypointPanel(&tPacket);
}

// 0x0045E6B0
void __fastcall SCMD_HandleKillCount(const D2GSPacketSrv65Strc* pPacket)
{
    ROSTER_SetKillCount(pPacket->dwUnitId, pPacket->nKillCount);
}

// 0x0045E6C0
void __fastcall SCMD_Packet66(const D2GSPacketSrv66* pPacket)
{
}

// 0x0045E6D0
void __fastcall SCMD_HandleCreateMissile(const D2GSPacketSrv73* pPacket)
{
    const int nX = pPacket->nX;
    const int nY = pPacket->nY;
    const int nFirstX = pPacket->nFirstX;
    const int nFirstY = pPacket->nFirstY;
    const unsigned short nCurrentFrame = pPacket->nCurrentFrame;
    const unsigned short nMissileId = pPacket->nMissileId;
    const int nUnitGUID = pPacket->nUnitGUID;

    D2UnitStrc* pOwner = CUNIT_GetPlayerUnit2();
    D2MissileStrc tMissileParams;
    memset(&tMissileParams, 0, sizeof(tMissileParams));
    tMissileParams.pOwner = pOwner;
    tMissileParams.dwFlags = 0x40000001;
    tMissileParams.nX = nX;
    tMissileParams.nY = nY;
    tMissileParams.nSkillLevel = pPacket->nLevel;
    tMissileParams.nMissile = nMissileId;
    if (nFirstX && nFirstY)
    {
        tMissileParams.dwFlags = 0x40000021;
        tMissileParams.nTargetX = nFirstX;
        tMissileParams.nTargetY = nFirstY;
    }

    D2UnitStrc* pMissile = MISSILE_CreateClientMissile(&tMissileParams);
    if (pMissile)
    {
        UNITS_StoreOwnerTypeAndGUID(pMissile, pPacket->nUnitType, nUnitGUID);
        if (pPacket->nPierce)
            STATLIST_SetUnitStat(pMissile, STAT_PIERCE_IDX, pPacket->nPierce, 0);

        MISSILE_SetCurrentFrame(pMissile, nCurrentFrame);
        pMissile->nSeqCurrentFramePrecise = ITEMS_RollLimitedRandomNumber(&pMissile->pSeed, pMissile->dwFrameCountPrecise >> 8) << 8;
    }
}

// 0x0045E7B0
void __fastcall SCMD_HandlePlayerCorpse(const D2GSPacketSrv74* pPacket)
{
    D2GSPacketSrv74 tPacket = *pPacket;
    SCMD_DropUnitItems(&tPacket);
}

// 0x0045E7E0
void __fastcall SCMD_HandleRosterUpdate(const D2GSPacketSrv75* pPacket)
{
    ROSTER_UpdateRosterUnit(pPacket->nUnitGUID, pPacket->nPartyId, pPacket->nLevel, pPacket->nFlags, pPacket->nPartyFlags);
}

// 0x0045E800
void __fastcall SCMD_HandleTradeAction(const D2GSPacketSrv77* pPacket)
{
    MONSTER_HandleTradePacket(pPacket);
}

// 0x0045E810
void __fastcall SCMD_HandleTradePartnerName(const D2GSPacketSrv78* pPacket)
{
    D2GSPacketSrv78 tPacket = *pPacket;
    TEXT_SetNameFromPacket(&tPacket);
}

// 0x0045E850
void __fastcall SCMD_HandleGoldInTrade(const D2GSPacketSrv79* pPacket)
{
    MONSTER_SetValue(pPacket->dwGold, pPacket->bOwnGold);
}

// 0x0045E050
void __fastcall SCMD_HandleClearHoverText(const D2PacketSize06Strc* pPacket)
{
    D2PacketSize06Strc tPacket = *pPacket;
    TEXT_ClearHoverText(&tPacket);
}

// 0x0045E860
void __fastcall SCMD_HandlePetAction(const D2GSPacketSrv7A* pPacket)
{
    const int nKey = pPacket->nPetGUID;
    if (pPacket->bAdd)
    {
        ROSTERPETS_SetRosterEntry(nKey, pPacket->nUnitGUID, pPacket->nPetType, pPacket->nPetClass);
    }
    else
    {
        ROSTERPETS_DropPetEntry(nKey);
    }
}

// 0x0045E930
void __fastcall SCMD_HandleSetItemState(const D2GSPacketSrv7D* pPacket)
{
    D2GSPacketSrv7D tPacket = *pPacket;
    ITEM_HandleItemStatePacket(&tPacket);
}

// 0x0045E970
void __fastcall SCMD_HandleLoadCommonCof(const D2GSPacketSrv7E* pPacket)
{
    GFX_LoadGlobalHashedFile(DRLG_GetActNoFromLevelId(DUNGEON_GetLevelIdFromRoom(UNITS_GetRoom(CUNIT_GetPlayerUnit()))));
}

// 0x0045E990
void __fastcall SCMD_HandleAllyInfo(const D2GSPacketSrv7F* pPacket)
{
    const int nUnitGUID = pPacket->nUnitGUID;
    const unsigned short nLife = pPacket->nLifePercentage;
    const unsigned short nLevelId = pPacket->nLevelId;
    if (pPacket->bIsPlayer)
    {
        ROSTER_SetLifeAndLevel(nUnitGUID, nLife, nLevelId);
    }
    else
    {
        VIEW_UpdatePetLife(nUnitGUID, nLife, nLevelId);
    }
}

// 0x0045E9C0
void __fastcall SCMD_HandlePartyPosition(const D2GSPacketSrv90* pPacket)
{
    ROSTER_SetPosition(pPacket->dwGUID, pPacket->dwPosX, pPacket->dwPosY);
}

// 0x0045E9D0
void __fastcall SCMD_HandlePortalOwnership(const D2GSPacketSrv82* pPacket)
{
    const int nOwnerGUID = pPacket->dwOwnerGUID;
    const int nPortalGUID0 = pPacket->dwPortalGUID0;
    const int nPortalGUID1 = pPacket->dwPortalGUID1;

    D2UnitStrc* pPortal = CUNIT_FindClientUnit(nPortalGUID0, UNIT_OBJECT);
    if (pPortal)
    {
        OBJECT_SetObjectOwnerName(pPortal, pPacket->szOwnerName);
    }

    if (nPortalGUID1 != -1)
    {
        pPortal = CUNIT_FindClientUnit(nPortalGUID1, UNIT_OBJECT);
        if (pPortal)
        {
            OBJECT_SetObjectOwnerName(pPortal, pPacket->szOwnerName);
        }
        ROSTER_SetPortalIds(nOwnerGUID, nPortalGUID0, nPortalGUID1);
    }
}

// 0x0045EA30
void __fastcall SCMD_HandleUniqueEvent(const D2GSPacketSrv89* pPacket)
{
    sub_004B9330_UniqueEvent(pPacket);
}

// 0x0045E890
void __fastcall SCMD_HandleAssignMerc(const D2GSPacketSrv81* pPacket)
{
    D2Packet81ArgsStrc tArgs;
    tArgs.nArg0C = pPacket->nSeed;
    tArgs.nArg10 = pPacket->nName;
    tArgs.nZero = 0;
    ROSTERPETS_AssignMercEntry(pPacket->nPetGUID, pPacket->nUnitGUID, pPacket->nPetType, pPacket->nPetClass, &tArgs);
}

// 0x0045E8D0
void __fastcall SCMD_HandleAssignHotkey(const D2GSPacketSrv7B* pPacket)
{
    const unsigned short wSkill = pPacket->nSkill;
    const int nHand = wSkill & 0x8000;
    int nSkillId = wSkill & 0xFFF;
    if (nSkillId > sgptDataTables->nSkillsTxtRecordCount)
    {
        nSkillId = -1;
    }
    SPELLSEL_SetHotkeySkillSlot(pPacket->nSlot, nSkillId, nHand != 0, pPacket->nItemGUID);
}

// 0x0045E910
void __fastcall SCMD_HandleUseScroll(const D2PacketSize06Strc* pPacket)
{
    D2PacketSize06Strc tPacket = *pPacket;
    SKILLS_ClearUnitActionState(&tPacket);
}

// 0x0045EA40
void __fastcall SCMD_HandleNpcWantsInteract(const D2GSPacketSrv8A* pPacket)
{
    D2GSPacketSrv8A tPacket = *pPacket;
    NPCMENU_OnNpcWantsInteract(&tPacket);
}

// 0x0045EA60
void __fastcall SCMD_HandlePartyRelationship(const D2GSPacketSrv8BStrc* pPacket)
{
    ROSTER_SetPartyFlags(pPacket->nUnitGUID, pPacket->bParty);
}

// 0x0045EA70
void __fastcall SCMD_HandlePvpRelationship(const D2GSPacketSrv8C* pPacket)
{
    ROSTER_SetPvpFlags(pPacket->dwPlayerGUID1, pPacket->dwPlayerGUID2, pPacket->nFlags);
}

// 0x0045EA90
void __fastcall SCMD_HandleAssignParty(const D2GSPacketSrv8D* pPacket)
{
    ROSTER_SetPartyId(pPacket->dwPlayerGUID, pPacket->nPartyGUID);
}

// 0x0045EAA0
void __fastcall SCMD_HandleCorpseAssign(const D2GSPacketSrv8E* pPacket)
{
    const int nPlayerGUID = pPacket->dwPlayerGUID;
    const int nCorpseGUID = pPacket->dwCorpseGUID;
    if (pPacket->nType)
    {
        ROSTER_AddCorpse(nPlayerGUID, nCorpseGUID);
    }
    else
    {
        ROSTER_DropCorpseEntry(nPlayerGUID, nCorpseGUID);
    }
}

// 0x0045EAC0
void __fastcall SCMD_HandleNpcMenuState(const D2GSPacketSrv9B* pPacket)
{
    NPCMENU_SetNpcMenuState(pPacket->nMercNameStringId, (unsigned short)pPacket->nReviveCost);
}

// 0x0045EAD0
void __fastcall SCMD_HandleWeaponSwitch(const D2GSPacketSrv97* pPacket)
{
    D2_ASSERT(pPacket->nHeader == 0x97, 3910);
    INV_ToggleWeaponSwitch();
}

// 0x0045EB00
void __fastcall SCMD_HandlePong(const D2GSPacketSrv8F* pPacket)
{
    GAME_StorePong(pPacket);
}

// 0x0045DD10
void __fastcall SCMD_HandleSkillLevelBonus(const D2GSPacketSrv93Strc* pPacket)
{
    const int nUnitGUID = pPacket->dwUnitGUID;
    int nValue = pPacket->nBonus;
    if (nValue > 0x80)
        nValue -= 0x100;
    const int nB = pPacket->nCharClass;
    const char nC = pPacket->nSkillTab;

    D2UnitStrc* pUnit = CUNIT_FindClientUnit(nUnitGUID, UNIT_PLAYER);
    if (pUnit)
    {
        SKILLS_ApplySkillLevelBonus(pUnit, nValue, nB, nC);
    }
}

// 0x0045DD60
void __fastcall SCMD_HandleAssignSkills(const D2GSPacketSrv94* pPacket)
{
    const int nUnitId = pPacket->nGUID;
    const unsigned char nCount = pPacket->nCount;
    const D2SkillLevelEntryStrc* pEntry = (const D2SkillLevelEntryStrc*)(pPacket + 1);
    D2UnitStrc* pUnit = CUNIT_FindClientUnit(nUnitId, 0);
    if (pUnit)
    {
        for (int i = 0; i < nCount; ++i)
        {
            SKILLS_AssignSkill(pUnit, pEntry->wSkillId, pEntry->nSkillLevel, 0, ".\\GAME\\SCmd.cpp", 2743);
            ++pEntry;
        }
    }
}

inline int __fastcall ERRORMANAGER_GetBitWidth(unsigned int nValue)
{
    if (!nValue)
    {
        return 0;
    }
    __asm
    {
        bsr eax, nValue
        inc eax
        mov nValue, eax
    }
    return nValue;
}

static inline int Log2Ceil(int nValue)
{
    return nValue < 3 ? 1 : ERRORMANAGER_GetBitWidth(nValue - 1);
}

static inline D2MonStats2Txt* GetMonStats2TxtRecordFromMonsterId(int nMonsterId)
{
    if (nMonsterId < 0 || nMonsterId >= sgptDataTables->nMonStatsTxtRecordCount) return 0;
    int nMonStatsEx = sgptDataTables->pMonStatsTxt[nMonsterId].wMonStatsEx;
    if (nMonStatsEx >= 0 && nMonStatsEx < sgptDataTables->nMonStats2TxtRecordCount)
    {
        return &sgptDataTables->pMonStats2Txt[nMonStatsEx];
    }
    return 0;
}

static inline D2ItemStatCostTxt* GetItemStatCostTxtRecord(int nStatId)
{
    if (nStatId >= 0 && nStatId < sgptDataTables->nItemStatCostTxtRecordCount)
    {
        return &sgptDataTables->pItemStatCostTxt[nStatId];
    }
    return 0;
}

// 0x0045EB10
void __fastcall SCMD_HandleItemActionWorld(const D2GSPacketSrv9C* pPacket)
{
    D2GSPacketSrv9C tPacket = *pPacket;
    D2GSPacketSrv9C* pCopy = &tPacket;
    switch (pCopy->nAction)
    {
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 0x11:
    case 0x13:
    case 0x14:
    case 0x15:
    case 0x16:
    case 0x17:
        FOG_DisplayHalt("", FOG_GetReturnAddress(), 0xF6D);
        exit(-1);
    case 0:
        ITEM_HandleAddToGround(pCopy);
        break;
    case 1:
        ITEM_HandleGroundToCursor(pCopy);
        break;
    case 2:
        ITEM_HandleDropToGround(pCopy);
        break;
    case 3:
        ITEM_HandleItemOnGround(pCopy);
        break;
    case 4:
        ITEM_HandleItemToStorage(pCopy);
        break;
    case 0xA:
        ITEM_UpdateItemFromPacket(pCopy);
        break;
    case 0xD:
        ITEM_HandleCursorBeltSwap(pCopy);
        break;
    case 0xE:
        ITEM_HandlePutInBelt(pCopy);
        break;
    case 0xF:
        ITEM_HandleRemoveFromBelt(pCopy);
        break;
    case 0x10:
        ITEM_HandleBeltSwap(pCopy);
        break;
    case 0x12:
        ITEM_HandleItemToCursor(pCopy);
        break;
    case 0xB:
    case 0xC:
        ITEM_HandleShopItem(pCopy);
        break;
    }
}

// 0x0045EC70
void __fastcall SCMD_HandleItemActionOwned(const D2GSPacketSrv9D* pPacket)
{
    D2GSPacketSrv9D tPacket = *pPacket;
    D2GSPacketSrv9D* pCopy = &tPacket;
    switch (pCopy->nAction)
    {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 0xA:
    case 0xB:
    case 0xC:
    case 0xD:
    case 0xE:
    case 0xF:
    case 0x10:
    case 0x12:
        FOG_DisplayHalt("", FOG_GetReturnAddress(), 0xFB7);
        exit(-1);
    case 5:
        ITEM_HandleItemFromStorage(pCopy);
        break;
    case 6:
        ITEM_HandleEquipItem(pCopy);
        break;
    case 7:
        ITEM_HandleIndirectSwapBodyItem(pCopy);
        break;
    case 8:
        ITEM_HandleUnequipItem(pCopy);
        break;
    case 9:
        ITEM_HandleSwapBodyItem(pCopy);
        break;
    case 0x17:
        ITEM_HandleWeaponSwitch(pCopy);
        break;
    case 0x11:
        ITEM_HandleAutoUnequip(pCopy);
        break;
    case 0x13:
        ITEM_HandleItemToSocket(pCopy);
        break;
    case 0x14:
        ITEM_HandleGridItemToBody(pCopy);
        break;
    case 0x15:
        ITEM_HandleBodyGridSwap(pCopy);
        break;
    case 0x16:
        ITEM_HandleOwnedItemToCursor(pCopy);
        break;
    }
}

// 0x0045EDC0
void __fastcall SCMD_HandleRunesRecord(const D2GSPacketSrvA6* pPacket)
{
    if (!pPacket->nType)
    {
        DATATBLS_AddOrChangeRunesTxtRecord(pPacket->wArg, (D2RunesTxt*)pPacket->data);
    }
}

// 0x0045EDE0
void __fastcall SCMD_HandleDelayedState(const D2GSPacketSrvA7* pPacket)
{
    D2UnitStrc* pUnit = CUNIT_FindClientUnit(pPacket->nUnitId, pPacket->nUnitType);
    if (pUnit)
    {
        const int nState = pPacket->nState;
        PLRSKILLS_BeginState(pUnit, nState);
        PLRSKILLS_StartClientState(pUnit, nState);
    }
}

static inline void sub_0045F7B0_FindStoppedPlayer(const unsigned char* pPacket)
{
    const int nUnitId = *(const int*)(pPacket + 2);
    __assume((nUnitId | 1) != 0);
    if (pPacket[1] == 1)
    {
        CUNIT_FindClientUnit(nUnitId, 1);
    }
}

// 0x0045EE20
void __fastcall SCMD_HandleSetState(D2GSPacketSrvA8* pPacket)
{
    D2UnitStrc* pUnit = CUNIT_FindClientUnit(pPacket->nUnitId, pPacket->nUnitType);
    if (!pUnit)
        return;

    const int nState = pPacket->nState;
    PLRSKILLS_BeginState(pUnit, nState);

    D2BitBufferStrc tBuffer;
    BITMANIP_Initialize(&tBuffer, pPacket->pData, pPacket->nSize - 8);
    D2StatListStrc* pStatList = 0;
    int nStatId = BITMANIP_Read(&tBuffer, 9);
    while (nStatId < STAT_ID_END)
    {
        if (nStatId < 0 || nStatId >= sgptDataTables->nItemStatCostTxtRecordCount)
            return;
        D2ItemStatCostTxt* pItemStatCostTxtRecord = &sgptDataTables->pItemStatCostTxt[nStatId];
        if (!pItemStatCostTxtRecord)
            return;
        if (pItemStatCostTxtRecord->nSendBits <= 0)
            return;

        int nLayer = 0;
        if (pItemStatCostTxtRecord->nSendParamBits > 0)
            nLayer = (unsigned short)BITMANIP_ReadSigned(&tBuffer, pItemStatCostTxtRecord->nSendParamBits);

        int nValue;
        if (pItemStatCostTxtRecord->nSendBits < 32 && pItemStatCostTxtRecord->nItemStatFlags[ITEMSTATCOSTFLAGINDEX_SIGNED >> 3] & gdwBitMasks[ITEMSTATCOSTFLAGINDEX_SIGNED & 7])
            nValue = BITMANIP_ReadSigned(&tBuffer, pItemStatCostTxtRecord->nSendBits);
        else
            nValue = BITMANIP_Read(&tBuffer, pItemStatCostTxtRecord->nSendBits);

        pStatList = PLRSKILLS_SetStateStat(pUnit, pStatList, nState, nStatId, nValue, nLayer);
        nStatId = BITMANIP_Read(&tBuffer, 9);
    }

    PLRSKILLS_StartClientState(pUnit, nState);
}

// 0x0045EF60
void __fastcall SCMD_HandleEndState(const D2GSPacketSrvA9* pPacket)
{
    D2UnitStrc* pUnit = CUNIT_FindClientUnit(pPacket->nUnitId, pPacket->nUnitType);
    if (pUnit)
    {
        const int nState = pPacket->nState;
        PLRSKILLS_EndClientState(pUnit, nState);
        PLRSKILLS_EndState(pUnit, nState);
    }
}


// 0x00460730
void __fastcall SCMD_SetMonsterClientFlags(D2UnitStrc* pUnit, unsigned short nFlags, int bSet)
{
    if (pUnit && pUnit->dwUnitType == UNIT_MONSTER && pUnit->pMonsterData)
    {
        if (bSet)
        {
            pUnit->pMonsterData->nClientFlags |= nFlags;
        }
        else
        {
            pUnit->pMonsterData->nClientFlags &= ~nFlags;
        }
    }
}

// 0x0045EFA0
void __fastcall SCMD_HandleAddUnitStates(D2GSPacketSrvAA* pPacket)
{
    D2UnitStrc* pUnit = CUNIT_FindClientUnit(pPacket->nUnitId, pPacket->nUnitType);
    if (!pUnit)
        return;

    D2BitBufferStrc tBuffer;
    BITMANIP_Initialize(&tBuffer, pPacket->pStream, pPacket->nSize - 7);
    int nState = BITMANIP_Read(&tBuffer, 8);
    while (nState < STATE_ID_END)
    {
        PLRSKILLS_BeginState(pUnit, nState);
        if (BITMANIP_Read(&tBuffer, 1))
        {
            D2StatListStrc* pStatList = 0;
            int nStatId = BITMANIP_Read(&tBuffer, 9);
            while (nStatId < STAT_ID_END)
            {
                if (nStatId < 0 || nStatId >= sgptDataTables->nItemStatCostTxtRecordCount)
                    return;
                D2ItemStatCostTxt* pItemStatCostTxtRecord = &sgptDataTables->pItemStatCostTxt[nStatId];
                if (!pItemStatCostTxtRecord)
                    return;
                if (pItemStatCostTxtRecord->nSendBits <= 0)
                    return;

                int nLayer = 0;
                if (pItemStatCostTxtRecord->nSendParamBits > 0)
                    nLayer = (unsigned short)BITMANIP_ReadSigned(&tBuffer, pItemStatCostTxtRecord->nSendParamBits);

                int nValue;
                if (pItemStatCostTxtRecord->nSendBits < 32 && pItemStatCostTxtRecord->nItemStatFlags[ITEMSTATCOSTFLAGINDEX_SIGNED >> 3] & gdwBitMasks[ITEMSTATCOSTFLAGINDEX_SIGNED & 7])
                    nValue = BITMANIP_ReadSigned(&tBuffer, pItemStatCostTxtRecord->nSendBits);
                else
                    nValue = BITMANIP_Read(&tBuffer, pItemStatCostTxtRecord->nSendBits);

                pStatList = PLRSKILLS_SetStateStat(pUnit, pStatList, nState, nStatId, nValue, nLayer);
                nStatId = BITMANIP_Read(&tBuffer, 9);
            }
        }
        PLRSKILLS_StartClientState(pUnit, nState);
        nState = BITMANIP_Read(&tBuffer, 8);
    }
}

// 0x0045F120
void __fastcall SCMD_HandleUnitLife(D2GSPacketSrvAB* pPacket)
{
    D2UnitStrc* pUnit = CUNIT_FindClientUnit(pPacket->dwUnitGUID, pPacket->nUnitType);
    if (!pUnit)
        return;
    if (pUnit == CUNIT_GetPlayerUnit2())
        return;
    const int bFlag = (pUnit->dwFlags >> 9) & 1;
    if (bFlag)
        return;
    if (pUnit->dwUnitType == UNIT_MONSTER)
        STATLIST_SetUnitStat(pUnit, STAT_HITPOINTS, pPacket->nLife << 8, bFlag);
    else
        ROSTER_SetPartyLife(pPacket->dwUnitGUID, pPacket->nLife * 100 / 128);
}

// 0x0045F190
void __fastcall sSCmd_NewMonsterEx(D2GSPacketSrvAC* pPacket)
{
    unsigned int nUnitId = pPacket->dwUnitGUID;
    unsigned short nX = pPacket->nPosX;
    unsigned short nY = pPacket->nPosY;
    short nClassId = pPacket->nUnitIndex;
    D2BitBufferStrc tBuffer;
    unsigned char aComponents[16];
    unsigned char aMods[9];
    BITMANIP_Initialize(&tBuffer, pPacket->bitstream, pPacket->nPacketLength - 13);
    unsigned char nMode = (unsigned char)BITMANIP_Read(&tBuffer, 4);
    unsigned char* pComponents = 0;
    if (BITMANIP_Read(&tBuffer, 1))
    {
        D2MonStats2Txt* pRecord = GetMonStats2TxtRecordFromMonsterId(nClassId);
        if (!pRecord) return;
        pComponents = aComponents;
        for (int i = 0; i < 16; ++i)
            aComponents[i] = (unsigned char)BITMANIP_Read(&tBuffer, Log2Ceil(pRecord->nComponentChoiceCounts[i]));
    }
    unsigned char* pMods = 0;
    unsigned short nFlags = 0;
    int nOwnerGUID = -1;
    int nSpecial = 0;
    unsigned short nPalette = 0;
    if (BITMANIP_Read(&tBuffer, 1))
    {
        nFlags = BITMANIP_Read(&tBuffer, 1) ? 4 : 0;
        nFlags |= BITMANIP_Read(&tBuffer, 1) ? 8 : 0;
        nFlags |= BITMANIP_Read(&tBuffer, 1) ? 2 : 0;
        nFlags |= BITMANIP_Read(&tBuffer, 1) ? 16 : 0;
        nFlags |= BITMANIP_Read(&tBuffer, 1) ? 64 : 0;
        if (nFlags & 2) nSpecial = (unsigned short)BITMANIP_ReadSigned(&tBuffer, 16);
        for (int i = 0; i < 9; ++i) aMods[i] = 0;
        pMods = aMods;
        int nModIndex = 0;
        for (unsigned char nMod = (unsigned char)BITMANIP_Read(&tBuffer, 8); nMod; nMod = (unsigned char)BITMANIP_Read(&tBuffer, 8))
            aMods[nModIndex++] = nMod;
        nPalette = (unsigned char)BITMANIP_Read(&tBuffer, 16);
        if (BITMANIP_Read(&tBuffer, 1)) nOwnerGUID = BITMANIP_Read(&tBuffer, 32);
    }
    D2UnitSpawnStrc tSpawn;
    memset(&tSpawn, 0, sizeof(tSpawn));
    tSpawn.nUnitId = nUnitId;
    tSpawn.nClassId = nClassId;
    tSpawn.nX = nX;
    tSpawn.nY = nY;
    tSpawn.tExtra.nMonTypeFlags = nFlags;
    tSpawn.tExtra.nOwnerGUID = nOwnerGUID;
    tSpawn.nMode = nMode;
    PALSHIFT_LoadPalShift(nClassId);
    D2UnitStrc* pUnit = CUNIT_AddClientMonster(&tSpawn, pComponents, pMods, nPalette, nSpecial, 0);
    if (!pUnit) return;
    GFX_ResetMonsterModeGfx(pUnit);
    if (!MONSTERS_GetHirelingTypeId(pUnit) || nUnitId != ROSTERPETS_FindPetIdByOwner(CUNIT_GetPlayerUnit(), 7, 1))
    {
        STATLIST_SetUnitStat(pUnit, STAT_MAXHP, 0x8000, 0);
        STATLIST_SetUnitStat(pUnit, STAT_HITPOINTS, pPacket->nLifePct << 8, 0);
    }
    if (MONSTERS_GetHirelingTypeId(pUnit) && nMode == 1) pUnit->dwFlagEx &= ~0x40000;
    STATLIST_SetUnitStat(pUnit, STAT_PIERCE_IDX, (unsigned short)(nX + nY), 0);
    if (BITMANIP_Read(&tBuffer, 1)) UNITS_StoreOwnerTypeAndGUID(pUnit, 0, BITMANIP_Read(&tBuffer, 31));
    if (BITMANIP_Read(&tBuffer, 1))
    {
        D2StatListStrc* pStatList = 0;
        for (int nStat = BITMANIP_Read(&tBuffer, 9); nStat < 511; nStat = BITMANIP_Read(&tBuffer, 9))
        {
            D2ItemStatCostTxt* pRecord = GetItemStatCostTxtRecord(nStat);
            if (!pRecord || pRecord->nSendBits <= 0) return;
            int nLayer = 0;
            if (pRecord->nSendParamBits > 0) nLayer = (unsigned short)BITMANIP_ReadSigned(&tBuffer, pRecord->nSendParamBits);
            int nValue;
            if (pRecord->nSendBits < 32 && (pRecord->nItemStatFlags[0] & (unsigned char)gdwBitMasks[1]))
                nValue = BITMANIP_ReadSigned(&tBuffer, pRecord->nSendBits);
            else
                nValue = BITMANIP_Read(&tBuffer, pRecord->nSendBits);
            if (!pStatList)
            {
                pStatList = STATLIST_GetStatListFromUnitStateAndFlag(pUnit, 0, 0x40);
                if (!pStatList)
                {
                    pStatList = STATLIST_AllocStatList(0, 0x40, 0, GAME_GetUnitTypeOrInvalid(pUnit), GAME_GetUnitGUID(pUnit));
                    STATLIST_SetState(pStatList, 0);
                    D2COMMON_10475_PostStatToStatList(pUnit, pStatList, 1);
                }
            }
            if (pStatList) STATLIST_SetStatIfListIsValid(pStatList, nStat, nValue, nLayer);
        }
    }
}

// 0x0045F5F0
void __fastcall SCMD_HandleWardenRequest(D2GSPacketSrvAE* pPacket)
{
    if (gnGameType == 2 || gnGameType == 3)
        WARDENCLIENT_ProcessWardenRequest(pPacket->data, pPacket->nSize);
}

inline int UNITS_GetXPositionInline(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
        return pUnit->pStaticPath->tGameCoords.nX;
    }
    return pUnit->pDynamicPath ? PATH_GetXPosition(pUnit->pDynamicPath) : 0;
}

inline int UNITS_GetYPositionInline(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
        return pUnit->pStaticPath->tGameCoords.nY;
    }
    return pUnit->pDynamicPath ? PATH_GetYPosition(pUnit->pDynamicPath) : 0;
}

// 0x0045F610
static D2PacketListStrc* SCMD_GrowPacketBuffer(D2UnitStrc* pUnit)
{
    if (!gnPacketRecordSize)
    {
        for (int i = 0; i < 0xAF; ++i)
        {
            if (gaPacketTable[i].pfnUnitHandler && gaPacketTable[i].nSize > gnPacketRecordSize)
            {
                gnPacketRecordSize = gaPacketTable[i].nSize;
            }
        }
        gnPacketRecordSize += 5;
    }
    D2PacketListStrc* pBuffer = CUNIT_GetPacketList(pUnit);
    if (!pBuffer)
    {
        pBuffer = (D2PacketListStrc*)FOG_Alloc(0x10, ".\\GAME\\SCmd.cpp", 0x1266, 0);
        memset(pBuffer, 0, 0x10);
        CUNIT_SetPacketList(pUnit, pBuffer);
    }
    int nNewMax = pBuffer->nMax + 5;
    unsigned char* pData = (unsigned char*)FOG_Alloc(gnPacketRecordSize * nNewMax, ".\\GAME\\SCmd.cpp", 0x126B, 0);
    memset(pData, 0, gnPacketRecordSize * nNewMax);
    if (pBuffer->pData)
    {
        memcpy(pData, pBuffer->pData, pBuffer->nMax * gnPacketRecordSize);
        FOG_Free(pBuffer->pData, ".\\GAME\\SCmd.cpp", 0x126F, 0);
    }
    pBuffer->nMax = nNewMax;
    pBuffer->pData = pData;
    return pBuffer;
}

void __stdcall CURSOR_MsgHandler(SMSGHANDLER_PARAMS* pMsg); // 0x00467EF0

// 0x0045F730
static void __stdcall SCMD_QueuePacket(unsigned char* pPacket, int nLength, D2UnitStrc* pUnit)
{
    D2PacketListStrc* pBuffer = CUNIT_GetPacketList(pUnit);
    if (!pBuffer || pBuffer->nCount + 1 == pBuffer->nMax)
    {
        pBuffer = SCMD_GrowPacketBuffer(pUnit);
    }
    D2_ASSERT(nLength <= gnPacketRecordSize, 0x127F);
    memcpy(pBuffer->pData + pBuffer->nCount * gnPacketRecordSize, pPacket, nLength);
    ++pBuffer->nCount;
}

// 0x0045F7B0
void __fastcall SCMD_ProcessPackets(unsigned char* pData, int nSize)
{
    if (nSize == -1)
    {
        return;
    }

    int nRemaining = nSize;
    unsigned char* pPacket = pData;
    GetTickCount();
    if (nSize > 500)
    {
        ++gnLargePacketBlocks;
    }

    while (nRemaining > 0)
    {
        unsigned char nId = *pPacket;
        int nPacketSize;
        int nUnitId;
        int nUnitType;
        if (!SERVER_GetServerPacketSize(pPacket, nSize, &nPacketSize))
        {
            return;
        }

        unsigned short nLength = (unsigned short)nPacketSize;
        D2_ASSERT(nId < 0xAF, 0x1449);
        D2PacketTableEntryStrc* pEntry = &gaPacketTable[nId];
        if (pEntry->nSize != -1)
        {
            D2_ASSERT(nLength == pEntry->nSize, 0x1450);
        }

        if (pEntry->nSize == -1 || nLength == pEntry->nSize)
        {
            if (pEntry->pfnUnitHandler)
            {
                switch (nId)
                {
                case 0x67: case 0x68: case 0x69: case 0x6A: case 0x6B: case 0x6C: case 0x6D:
                    nUnitId = *(int*)(pPacket + 1);
                    nUnitType = 1;
                    break;
                default:
                    nUnitId = *(int*)(pPacket + 2);
                    nUnitType = pPacket[1];
                    break;
                }

                D2UnitStrc* pUnit = CUNIT_FindClientUnit(nUnitId, nUnitType);
                if (pUnit)
                {
                    SCMD_QueuePacket(pPacket, nLength, pUnit);
                }
            }

            switch (nId)
            {
            case 0x18:
            {
                D2Packet18RecordStrc tRecord;
                SCMD_ReadVitalsUpdate(pPacket, &tRecord);
                break;
            }
            case 0x95:
            {
                D2Packet95RecordStrc tRecord;
                SCMD_ReadVitalsAndPosition(pPacket, &tRecord);
                break;
            }
            case 0x96:
            {
                D2Packet96RecordStrc tRecord;
                SCMD_ReadWalkVerify(pPacket, &tRecord);
                break;
            }
            case 0x0D:
                sub_0045F7B0_FindStoppedPlayer(pPacket);
                break;
            }

            if (pEntry->pfnHandler)
            {
                pEntry->pfnHandler(pPacket);
            }
        }

        gnPacketBytes += nLength;
        nRemaining -= nLength;
        pPacket += nLength;
        gnLastPacketId = nId;
    }

    ++gnPacketBlocks;
}




extern "C" void __cdecl sub_0045F190(); // 0x0045F190

#pragma pack(push, 1)
struct d2data_00711490_t
{
    const void* p0;
    const void* p1;
    const void* p2;
    const void* p3;
    const void* p4;
    const void* p5;
    const void* p6;
    const void* p7;
    const void* p8;
    const void* p9;
    const void* p10;
    const void* p11;
    const void* p12;
    const void* p13;
    const void* p14;
    unsigned char b15[4];
};
#pragma pack(pop)

extern "C" struct d2data_00711490_t gData_00711490; // 0x00711490

extern D2PacketTableEntryStrc gaPacketTable[175] = {
    { (void (__fastcall *)(unsigned char*))&SCMD_IgnorePacket, 1 },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandleGameFlags, 8 },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandleLoadSuccessful, 1 },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandleLoadAct, 12 },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandleLoadComplete, 1 },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandleUnloadComplete, 1 },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandleLogoutComplete, 1 },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandleSetClientInSight, 6 },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandleUnsetClientInSight, 6 },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandleAssignWarp, 11 },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandleRemoveObject, 6 },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandleGameHandshake, 6 },
    { (void (__fastcall *)(unsigned char*))&SCMD_IgnorePacket, 9, (void (__fastcall *)(D2UnitStrc*, unsigned char*))&SCMD_HandleUnitHit },
    { (void (__fastcall *)(unsigned char*))&SCMD_IgnorePacket, 13, (void (__fastcall *)(D2UnitStrc*, unsigned char*))&SCMD_HandlePlayerStop },
    { (void (__fastcall *)(unsigned char*))&SCMD_IgnorePacket, 12, (void (__fastcall *)(D2UnitStrc*, unsigned char*))&SCMD_HandleObjectState },
    { (void (__fastcall *)(unsigned char*))&SCMD_IgnorePacket, 16, (void (__fastcall *)(D2UnitStrc*, unsigned char*))&SCMD_HandlePlayerMove },
    { (void (__fastcall *)(unsigned char*))&SCMD_IgnorePacket, 16, (void (__fastcall *)(D2UnitStrc*, unsigned char*))&SCMD_HandlePlayerMoveToTarget },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandleSetOverlay, 8 },
    { (void (__fastcall *)(unsigned char*))&sub_0045D130_PacketNop, 26 },
    { (void (__fastcall *)(unsigned char*))&sub_0045D140_PacketNop, 14 },
    { (void (__fastcall *)(unsigned char*))&sub_0045D150_PacketNop, 18 },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandleReassignUnit, 11 },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandleUnitsUpdate, -1 },
    { (void (__fastcall *)(unsigned char*))&SCMD_IgnorePacket, -1, (void (__fastcall *)(D2UnitStrc*, unsigned char*))&SCMD_HandleUnitEventAtPosition },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandleVitalsUpdate, 15 },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandlePlayerStatUpdate, 2 },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandlePlayerStatUpdate, 2 },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandlePlayerStatUpdate, 3 },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandlePlayerStatUpdate, 5 },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandlePlayerStatUpdate, 3 },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandlePlayerStatUpdate, 4 },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandlePlayerStatUpdate, 6 },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandleAttributeUpdate, 10 },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandleAssignSkill, 12 },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandleSetSkillQuantity, 12 },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandleSetActiveSkill, 13 },
    { (void (__fastcall *)(unsigned char*))&SCMD_IgnorePacket, 90 },
    { (void (__fastcall *)(unsigned char*))&SCMD_IgnorePacket, 90 },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandleChatMessage, -1 },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandleHoverText, 40 },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandleNpcInteract, 103 },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandleGameQuestInfo, 97 },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandleNpcTransaction, 15 },
    { (void (__fastcall *)(unsigned char*))&SCMD_IgnorePacket },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandlePlaySound, 8 },
    { (void (__fastcall *)(unsigned char*))&SCMD_IgnorePacket },
    { (void (__fastcall *)(unsigned char*))&SCMD_IgnorePacket },
    { (void (__fastcall *)(unsigned char*))&SCMD_IgnorePacket },
    { (void (__fastcall *)(unsigned char*))&SCMD_IgnorePacket },
    { (void (__fastcall *)(unsigned char*))&SCMD_IgnorePacket },
    { (void (__fastcall *)(unsigned char*))&SCMD_IgnorePacket },
    { (void (__fastcall *)(unsigned char*))&SCMD_IgnorePacket },
    { (void (__fastcall *)(unsigned char*))&SCMD_IgnorePacket },
    { (void (__fastcall *)(unsigned char*))&SCMD_IgnorePacket },
    { (void (__fastcall *)(unsigned char*))&SCMD_IgnorePacket },
    { (void (__fastcall *)(unsigned char*))&SCMD_IgnorePacket },
    { (void (__fastcall *)(unsigned char*))&SCMD_IgnorePacket },
    { (void (__fastcall *)(unsigned char*))&SCMD_IgnorePacket },
    { (void (__fastcall *)(unsigned char*))&SCMD_IgnorePacket },
    { (void (__fastcall *)(unsigned char*))&SCMD_IgnorePacket },
    { (void (__fastcall *)(unsigned char*))&SCMD_IgnorePacket },
    { (void (__fastcall *)(unsigned char*))&SCMD_IgnorePacket },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandleItemStatUpdate, -1 },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandleUseStackableItem, 8 },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandleSetItemFlag, 13 },
    { (void (__fastcall *)(unsigned char*))&SCMD_IgnorePacket },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandleClearCursor, 6 },
    { (void (__fastcall *)(unsigned char*))&SCMD_IgnorePacket },
    { (void (__fastcall *)(unsigned char*))&SCMD_IgnorePacket },
    { (void (__fastcall *)(unsigned char*))&SCMD_Packet45, 13 },
    { (void (__fastcall *)(unsigned char*))&SCMD_IgnorePacket },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandleRefreshItems, 11 },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandleRefreshItemsRecord, 11 },
    { (void (__fastcall *)(unsigned char*))&SCMD_IgnorePacket },
    { (void (__fastcall *)(unsigned char*))&SCMD_IgnorePacket },
    { (void (__fastcall *)(unsigned char*))&SCMD_IgnorePacket },
    { (void (__fastcall *)(unsigned char*))&SCMD_IgnorePacket, 16, (void (__fastcall *)(D2UnitStrc*, unsigned char*))&SCMD_HandleUnitCastOnTarget },
    { (void (__fastcall *)(unsigned char*))&SCMD_IgnorePacket, 17, (void (__fastcall *)(D2UnitStrc*, unsigned char*))&SCMD_HandleUnitCastAtPosition },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandleMercForHire, 7 },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandleClearMercList, 1 },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandleUiPacket, 15 },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandleAssignObject, 14 },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandleQuestLog, 42 },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandleInitEnvironment, 10 },
    { (void (__fastcall *)(unsigned char*))&SCMD_Packet54, 3 },
    { (void (__fastcall *)(unsigned char*))&SCMD_IgnorePacket },
    { (void (__fastcall *)(unsigned char*))&SCMD_IgnorePacket },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandleMonsterEnchants, 14 },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandleOpenPanel, 7 },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandleAssignPlayer, 26 },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandleEventMessage, 40 },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandlePlayerJoined, -1 },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandlePlayerLeft, 5 },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandleQuestEvent, 6 },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandleStoreText, 38 },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandleSetPortalFlags, 5 },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandleTownPortalState, 7 },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandlePlayCinematic, 2 },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandleUnitRemoved, 7 },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandleWaypointMenu, 21 },
    { (void (__fastcall *)(unsigned char*))&SCMD_IgnorePacket },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandleKillCount, 7 },
    { (void (__fastcall *)(unsigned char*))&SCMD_Packet66, 7 },
    { (void (__fastcall *)(unsigned char*))&SCMD_IgnorePacket, 16, (void (__fastcall *)(D2UnitStrc*, unsigned char*))&SCMD_HandleMonsterMove },
    { (void (__fastcall *)(unsigned char*))&SCMD_IgnorePacket, 21, (void (__fastcall *)(D2UnitStrc*, unsigned char*))&SCMD_HandleMonsterMoveToTarget },
    { (void (__fastcall *)(unsigned char*))&SCMD_IgnorePacket, 12, (void (__fastcall *)(D2UnitStrc*, unsigned char*))&SCMD_HandleMonsterState },
    { (void (__fastcall *)(unsigned char*))&SCMD_IgnorePacket, 12, (void (__fastcall *)(D2UnitStrc*, unsigned char*))&SCMD_HandleMonsterTargetEvent },
    { (void (__fastcall *)(unsigned char*))&SCMD_IgnorePacket, 16, (void (__fastcall *)(D2UnitStrc*, unsigned char*))&SCMD_HandleMonsterAction },
    { (void (__fastcall *)(unsigned char*))&SCMD_IgnorePacket, 16, (void (__fastcall *)(D2UnitStrc*, unsigned char*))&SCMD_HandleMonsterAttack },
    { (void (__fastcall *)(unsigned char*))&SCMD_IgnorePacket, 10, (void (__fastcall *)(D2UnitStrc*, unsigned char*))&SCMD_HandleMonsterStop },
    { (void (__fastcall *)(unsigned char*))&SCMD_IgnorePacket, 1, (void (__fastcall *)(D2UnitStrc*, unsigned char*))&sub_0045D0A0_UnitPacketNop },
    { (void (__fastcall *)(unsigned char*))&SCMD_IgnorePacket, 1, (void (__fastcall *)(D2UnitStrc*, unsigned char*))&sub_0045D0B0_UnitPacketNop },
    { (void (__fastcall *)(unsigned char*))&SCMD_IgnorePacket, 1, (void (__fastcall *)(D2UnitStrc*, unsigned char*))&sub_0045D0C0_UnitPacketNop },
    { (void (__fastcall *)(unsigned char*))&SCMD_IgnorePacket, 1, (void (__fastcall *)(D2UnitStrc*, unsigned char*))&sub_0045D0D0_UnitPacketNop },
    { (void (__fastcall *)(unsigned char*))&SCMD_IgnorePacket, 1, (void (__fastcall *)(D2UnitStrc*, unsigned char*))&sub_0045D0E0_UnitPacketNop },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandleCreateMissile, 32 },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandlePlayerCorpse, 10 },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandleRosterUpdate, 13 },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandleClearHoverText, 6 },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandleTradeAction, 2 },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandleTradePartnerName, 21 },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandleGoldInTrade, 6 },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandlePetAction, 13 },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandleAssignHotkey, 8 },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandleUseScroll, 6 },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandleSetItemState, 18 },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandleLoadCommonCof, 5 },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandleAllyInfo, 10 },
    { 0, 4 },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandleAssignMerc, 20 },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandlePortalOwnership, 29 },
    { (void (__fastcall *)(unsigned char*))&SCMD_IgnorePacket },
    { (void (__fastcall *)(unsigned char*))&SCMD_IgnorePacket },
    { (void (__fastcall *)(unsigned char*))&SCMD_IgnorePacket },
    { (void (__fastcall *)(unsigned char*))&SCMD_IgnorePacket },
    { (void (__fastcall *)(unsigned char*))&SCMD_IgnorePacket },
    { (void (__fastcall *)(unsigned char*))&SCMD_IgnorePacket },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandleUniqueEvent, 2 },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandleNpcWantsInteract, 6 },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandlePartyRelationship, 6 },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandlePvpRelationship, 11 },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandleAssignParty, 7 },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandleCorpseAssign, 10 },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandlePong, 33 },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandlePartyPosition, 13 },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandleNpcGossipList, 26 },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandleRemoveEquippedItems, 6 },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandleSkillLevelBonus, 8 },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandleAssignSkills, -1 },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandleVitalsAndPosition, 13 },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandleWalkVerify, 9 },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandleWeaponSwitch, 1 },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandleSetMinionClass, 7 },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandleTriggerSkillOnUnit, 16 },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandleTriggerSkillAtPosition, 17 },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandleNpcMenuState, 7 },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandleItemActionWorld, -1 },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandleItemActionOwned, -1 },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandleMercStatUpdate, 7 },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandleMercStatUpdate, 8 },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandleMercStatUpdate, 10 },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandleMercStatUpdate, 7 },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandleMercStatUpdate, 8 },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandleUnitSkill, 24 },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandlePreloadMonster, 3 },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandleSkillEnd, 8 },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandleRunesRecord, -1 },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandleDelayedState, 7 },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandleSetState, -1 },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandleEndState, 7 },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandleAddUnitStates, -1 },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandleUnitLife, 7 },
    { (void (__fastcall *)(unsigned char*))&sub_0045F190, -1 },
    { (void (__fastcall *)(unsigned char*))&SCMD_IgnorePacket },
    { (void (__fastcall *)(unsigned char*))&SCMD_HandleWardenRequest, -1 }
}; // 0x007114D0

extern "C" struct d2data_00711490_t gData_00711490 = {
    (const void*)"English",
    (const void*)"Spanish",
    (const void*)"German",
    (const void*)"French",
    (const void*)"Portuguese",
    (const void*)"Italian",
    (const void*)"Japanese",
    (const void*)"Korean",
    (const void*)"Simplified Chinese",
    (const void*)"Traditional Chinese",
    (const void*)"Polish",
    (const void*)"Russian",
    (const void*)"English with Korean Chat",
    (const void*)"Unknown",
    (const void*)"14",
    { 0x00 }
}; // 0x00711490
