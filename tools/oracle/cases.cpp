// The replay cases, shared by both runners: each calls the game's functions through replay::Functions and
// prints what they computed, one fact per line.
#include "entry_points.h"
#include "crt_points.h"
#include "../../Source/Include/D2LevelTxt.h"
#include "../../Source/Include/D2UnitData.h"

#include <stdio.h>
#include <string.h>
#include <algorithm>
#include <string>
#include <vector>

replay::Crt replay::gCrt;
void CaseCrt();                                  // crt_case.cpp

namespace
{
// Level 0: the random number generator every roll goes through.
void CaseRng(const replay::Functions& f)
{
    static const unsigned int kSeeds[] = {0, 1, 2, 666, 0x7FFFFFFF, 0x80000000, 0xFFFFFFFF, 0x12345678, 1234567};
    static const int kLimits[] = {1, 2, 3, 7, 8, 100, 1000, 1024, 0x7FFFFFFF, 0, -5};
    for (unsigned int s = 0; s < sizeof(kSeeds) / sizeof(kSeeds[0]); ++s)
    {
        D2SeedStrc seed;
        f.SEED_InitLowSeed(&seed, kSeeds[s]);
        printf("seed %08X init %08X %08X\n", kSeeds[s], seed.nLowSeed, seed.nHighSeed);
        for (int i = 0; i < 64; ++i)
        {
            const unsigned __int64 r = f.SEED_RollRandomNumber(&seed);
            printf("seed %08X roll %d %016llX\n", kSeeds[s], i, (unsigned long long)r);
        }
        for (unsigned int k = 0; k < sizeof(kLimits) / sizeof(kLimits[0]); ++k)
            for (int i = 0; i < 16; ++i)
            {
                const unsigned int r = f.SEED_RollLimitedRandomNumber(&seed, kLimits[k]);
                printf("seed %08X limit %d roll %d %u state %08X %08X\n", kSeeds[s], kLimits[k], i, r, seed.nLowSeed,
                       seed.nHighSeed);
            }
    }
}

// Level 0: the bit buffer that saves, items and packets are written and read through, and the save checksum.
void CaseBitBuffer(const replay::Functions& f)
{
    unsigned int x = 0x2545F491;                    // the case's own generator, for the values written
    unsigned char data[256];
    D2BitBufferStrc buf;
    for (int run = 0; run < 8; ++run)
    {
        memset(data, 0, sizeof(data));
        const int nSize = run == 7 ? 16 : (int)sizeof(data);   // the last run writes past its end
        f.BITMANIP_Initialize(&buf, data, nSize);
        int values[200], bits[200], n = 0;
        while (n < 200)
        {
            x = x * 1103515245 + 12345;
            bits[n] = 1 + (x >> 16) % 32;
            x = x * 1103515245 + 12345;
            values[n] = (int)(x ^ (x << 7));
            f.BITMANIP_Write(&buf, values[n], bits[n]);
            if (n % 37 == 36)
                f.BITMANIP_GoToNextByte(&buf);
            ++n;
        }
        printf("bitbuf run %d size %d state %d %d %d %d\n", run, f.BITMANIP_GetSize(&buf), buf.nBits, buf.nPos,
               buf.nPosBits, buf.bFull);
        for (int i = 0; i < nSize; i += 32)
        {
            printf("bitbuf run %d bytes %03d", run, i);
            for (int k = i; k < i + 32 && k < nSize; ++k)
                printf(" %02X", data[k]);
            printf("\n");
        }
        f.BITMANIP_Initialize(&buf, data, nSize);
        for (int i = 0; i < n; ++i)
        {
            const unsigned int u = f.BITMANIP_ReadBits(&buf, bits[i]);
            printf("bitbuf run %d read %d bits %d %08X", run, i, bits[i], u);
            if (i % 37 == 36)
                f.BITMANIP_GoToNextByte(&buf);
            printf(" state %d %d %d\n", buf.nPos, buf.nPosBits, buf.bFull);
        }
        f.BITMANIP_Initialize(&buf, data, nSize);
        for (int i = 0; i < 40; ++i)
            printf("bitbuf run %d signed %d %d\n", run, i, f.BITMANIP_ReadSigned(&buf, 1 + i % 31));
        printf("bitbuf run %d checksum %08X\n", run, f.FOG_ComputeChecksum(data, nSize));
    }
}

std::vector<const char*> gMpqs;                 // --mpq PATH, for the cases that read the game's archives

unsigned int Crc32(const unsigned char* p, size_t n)
{
    unsigned int c = 0xFFFFFFFF;
    for (size_t i = 0; i < n; ++i)
    {
        c ^= p[i];
        for (int k = 0; k < 8; ++k)
            c = (c >> 1) ^ (0xEDB88320 & (0 - (c & 1)));
    }
    return ~c;
}

bool ReadWhole(const replay::Functions& f, void* hMpq, const char* szName, std::vector<unsigned char>* pOut)
{
    void* hFile = 0;
    if (!f.SFileOpenFileEx(hMpq, szName, 0, &hFile) || !hFile)
        return false;
    const int nSize = f.SFileGetFileSize(hFile, 0);
    pOut->assign(nSize > 0 ? nSize : 0, 0);
    int nRead = 0;
    const int ok = nSize <= 0 || f.SFileReadFile(hFile, pOut->data(), nSize, &nRead, 0);
    f.SFileCloseFile(hFile);
    if (ok && nRead < nSize)
        pOut->resize(nRead);
    return ok != 0;
}

// Level 1: Storm reading the player's archives (--mpq PATH, repeatable): each archive's (listfile), then every
// 25th file it lists (and the first 40), as name, size and CRC32. Through Storm's own SFile functions, so the
// engine side runs the engine's Storm and its open PKWARE explode.
void CaseSFile(const replay::Functions& f)
{
    for (size_t m = 0; m < gMpqs.size(); ++m)
    {
        void* hMpq = 0;
        if (!f.SFileOpenArchive(gMpqs[m], 0, 0, &hMpq) || !hMpq)
        {
            printf("sfile archive %u: can't open\n", (unsigned)m);
            continue;
        }
        std::vector<unsigned char> list, data;
        if (!ReadWhole(f, hMpq, "(listfile)", &list))
        {
            printf("sfile archive %u: no (listfile)\n", (unsigned)m);
            continue;
        }
        printf("sfile archive %u listfile %u bytes crc %08X\n", (unsigned)m, (unsigned)list.size(),
               Crc32(list.data(), list.size()));
        std::string name;
        int n = 0;
        for (size_t i = 0; i <= list.size(); ++i)
        {
            const char c = i < list.size() ? (char)list[i] : '\n';
            if (c != '\r' && c != '\n' && c != ';')
            {
                name += c;
                continue;
            }
            if (!name.empty() && (n < 40 || n % 25 == 0))
            {
                if (ReadWhole(f, hMpq, name.c_str(), &data))
                    printf("sfile archive %u file %s size %u crc %08X\n", (unsigned)m, name.c_str(),
                           (unsigned)data.size(), Crc32(data.data(), data.size()));
                else
                    printf("sfile archive %u file %s unreadable\n", (unsigned)m, name.c_str());
            }
            if (!name.empty())
                ++n;
            name.clear();
        }
    }
}

// Level 1: proves the oracle's startup (Game.exe's own C runtime) and that the cases still run after it.
void CaseStartup(const replay::Functions& f)
{
    printf("startup reached\n");
    CaseRng(f);
    CaseBitBuffer(f);
}

// Opens the --mpq archives with the priorities the game gives them (ARCHIVE_LoadArchives, 0x004FAB90).
bool OpenGameArchives(const replay::Functions& f)
{
    bool bOk = true;
    for (size_t m = 0; m < gMpqs.size(); ++m)
    {
        const char* szName = strrchr(gMpqs[m], '\\') ? strrchr(gMpqs[m], '\\') + 1 : gMpqs[m];
        const int nPriority = !_stricmp(szName, "patch_d2.mpq") ? 5000 : !_stricmp(szName, "d2exp.mpq") ? 3000 : 1000;
        void* hMpq = 0;
        if (!f.SFileOpenArchive(gMpqs[m], nPriority, 0, &hMpq) || !hMpq)
        {
            printf("archive %s: can't open\n", szName);
            bOk = false;
        }
    }
    return bOk;
}

// Level 2: the data tables, loaded from the player's archives as the game loads them (DATATBLS_LoadAllTxts),
// then the record count of each table.
// Level 2's setup: the start of the game's own GameInit/GameStart (0x004064C0, 0x00405C30) up to the archives:
// Fog's log and error manager, Storm, Fog's async reads and Huffman tables, then the player's archives.
bool Level2(const replay::Functions& f)
{
    f.FOG_SetLogPrefix("D2");
    f.FOG_InitErrorMgr("Diablo II", "v1.14", 1);
    f.MAINMENUS_InitStorm(0, 0);
    f.FOG_AsyncDataInitialize(1, 0);
    f.FOG_InitHuffman();
    if (!OpenGameArchives(f))
        return false;
    f.STRTABLE_GetLanguage();
    // The string tables, as the client loads them before its data tables (D2Client CORE/WINMAIN.CPP): the txt
    // loaders look names up in them.
    if (!f.STRTABLE_LoadStringTables(0, 0, 0))
    {
        printf("level 2: string tables didn't load\n");
        return false;
    }
    return true;
}

void CaseTables(const replay::Functions& f)
{
    if (!Level2(f))
        return;
    static const char* const kProbe[] = {"data\\global\\excel\\arena.bin", "data\\global\\excel\\armor.bin", "data\\global\\excel\\armtype.bin", "data\\global\\excel\\automagic.bin", "data\\global\\excel\\automap.bin", "data\\global\\excel\\belts.bin", "data\\global\\excel\\bodylocs.bin", "data\\global\\excel\\books.bin", "data\\global\\excel\\charstats.bin", "data\\global\\excel\\chartemplate.bin", "data\\global\\excel\\colors.bin", "data\\global\\excel\\compcode.bin", "data\\global\\excel\\composit.bin", "data\\global\\excel\\cubemain.bin", "data\\global\\excel\\difficultylevels.bin", "data\\global\\excel\\elemtypes.bin", "data\\global\\excel\\events.bin", "data\\global\\excel\\experience.bin", "data\\global\\excel\\gamble.bin", "data\\global\\excel\\gems.bin", "data\\global\\excel\\hiredesc.bin", "data\\global\\excel\\inventory.bin", "data\\global\\excel\\itemratio.bin", "data\\global\\excel\\itemstatcost.bin", "data\\global\\excel\\itemtypes.bin", "data\\global\\excel\\leveldefs.bin", "data\\global\\excel\\levels.bin", "data\\global\\excel\\lowqualityitems.bin", "data\\global\\excel\\lvlmaze.bin", "data\\global\\excel\\lvlprest.bin", "data\\global\\excel\\lvltypes.bin", "data\\global\\excel\\lvlwarp.bin", "data\\global\\excel\\magicprefix.bin", "data\\global\\excel\\magicsuffix.bin", "data\\global\\excel\\misc.bin", "data\\global\\excel\\misscalc.bin", "data\\global\\excel\\monai.bin", "data\\global\\excel\\monitempercent.bin", "data\\global\\excel\\monlvl.bin", "data\\global\\excel\\monmode.bin", "data\\global\\excel\\monplace.bin", "data\\global\\excel\\monpreset.bin", "data\\global\\excel\\monprop.bin", "data\\global\\excel\\monseq.bin", "data\\global\\excel\\monsounds.bin", "data\\global\\excel\\monstats.bin", "data\\global\\excel\\montype.bin", "data\\global\\excel\\monumod.bin", "data\\global\\excel\\npc.bin", "data\\global\\excel\\objects.bin", "data\\global\\excel\\objgroup.bin", "data\\global\\excel\\objmode.bin", "data\\global\\excel\\objtype.bin", "data\\global\\excel\\overlay.bin", "data\\global\\excel\\pettype.bin", "data\\global\\excel\\playerclass.bin", "data\\global\\excel\\plrmode.bin", "data\\global\\excel\\plrtype.bin", "data\\global\\excel\\properties.bin", "data\\global\\excel\\qualityitems.bin", "data\\global\\excel\\rareprefix.bin", "data\\global\\excel\\raresuffix.bin", "data\\global\\excel\\runes.bin", "data\\global\\excel\\sets.bin", "data\\global\\excel\\shrines.bin", "data\\global\\excel\\skillcalc.bin", "data\\global\\excel\\skilldesc.bin", "data\\global\\excel\\skills.bin", "data\\global\\excel\\sounds.bin", "data\\global\\excel\\states.bin", "data\\global\\excel\\storepage.bin", "data\\global\\excel\\superuniques.bin", "data\\global\\excel\\treasureclassex.bin", "data\\global\\excel\\uniqueappellation.bin", "data\\global\\excel\\uniqueitems.bin", "data\\global\\excel\\uniqueprefix.bin", "data\\global\\excel\\uniquesuffix.bin", "data\\global\\excel\\uniquetitle.bin", "data\\global\\excel\\weapons.bin"};
    for (int i = 0; i < (int)(sizeof(kProbe) / sizeof(kProbe[0])); ++i)
    {
        void* h = 0;
        const int ok = f.SFileOpenFileEx(0, kProbe[i], 0, &h);
        if (!ok || !h)
            printf("tables missing %s\n", kProbe[i]);
        else
            f.SFileCloseFile(h);
    }
    fflush(stdout);
    f.DATATBLS_LoadAllTxts(0, 0, 0);
    const D2DataTablesStrc& t = *f.sgtDataTables;
    printf("tables levels %d lvlprest %d monstats %d monstats2 %d superuniques %d missiles %d skills %d skilldesc %d\n",
           t.nLevelsTxtRecordCount, t.nLvlPrestTxtRecordCount, t.nMonStatsTxtRecordCount, t.nMonStats2TxtRecordCount,
           t.nSuperUniquesTxtRecordCount, t.nMissilesTxtRecordCount, t.nSkillsTxtRecordCount, t.nSkillDescTxtRecordCount);
    printf("tables itemstatcost %d itemtypes %d uniqueitems %d sets %d setitems %d properties %d states %d charstats %d\n",
           t.nItemStatCostTxtRecordCount, t.nItemTypesTxtRecordCount, t.nUniqueItemsTxtRecordCount, t.nSetsTxtRecordCount,
           t.nSetItemsTxtRecordCount, t.nPropertiesTxtRecordCount, t.nStatesTxtRecordCount, t.nCharStatsTxtRecordCount);
    printf("tables montype %d monumod %d monprop %d hireling %d npc %d difficultylevels %d overlay %d pettype %d\n",
           t.nMonTypeTxtRecordCount, t.nMonUModTxtRecordCount, t.nMonPropTxtRecordCount, t.nHirelingTxtRecordCount,
           t.nNpcTxtRecordCount, t.nDifficultyLevelsTxtRecordCount, t.nOverlayTxtRecordCount, t.nPetTypeTxtRecordCount);
    // lvlprest.txt record by record (no pointers in it): what map generation reads for each preset
    for (int i = 0; i < t.nLvlPrestTxtRecordCount; ++i)
    {
        const D2LvlPrestTxt& r = t.pLvlPrestTxt[i];
        printf("tables lvlprest %d def %d level %d files %d size %d %d crc %08X\n", i, r.dwDef, r.dwLevelId, r.dwFiles,
               r.nSizeX, r.nSizeY, Crc32((const unsigned char*)&r, sizeof(r)));
    }
}

// Level 2: Fog's system information as the game's start leaves it (the record SKILLS_InitGfxCaches reads when a
// game starts: captured, OS kind, and whether the memory it found passes the game's minimum). Not the machine's
// numbers, which differ from one computer to another.
void CaseSysInfo(const replay::Functions& f)
{
    if (!Level2(f))
        return;
    const int* p = f.FOG_GetSystemInfo();
    printf("sysinfo record %s\n", p ? "present" : "null");
    if (p)
        printf("sysinfo captured %d memory %s\n", p[0], (unsigned int)p[3] >= 0x167D000 ? "enough" : "too little");
}


int gnLevel4Guid;

// Level 4's setup: a server game as a realm server creates one (SrvCreateNewEmptyGame, with the seed fixed by
// GAME_SetInitSeed), locked, with its first act allocated the way the server allocates it when a player enters.
D2GameStrc* Level4Game(const replay::Functions& f, int nDifficulty, unsigned int nSeed, unsigned int nFlags = 0)
{
    static bool bServer = false;
    if (!bServer)
    {
        f.SERVER_Initialize(1, 1);                // single player's local server (WINMAIN_StartSession, 0x0044BC30)
        f.GAME_InitGameDataTable(f.gtGameDataTable, f.gtGameList);
        f.GAME_Initialize();
        bServer = true;
    }
    f.GAME_SetInitSeed((int)nSeed);
    static int nGames = 0;
    char szName[16];
    sprintf(szName, "replay%d", ++nGames);
    unsigned short nGameId = 0;
    if (!f.SrvCreateNewEmptyGame(szName, "", "", 0x100000 | nFlags | ((unsigned int)nDifficulty << 12), 0, 0xFF, 8, &nGameId))
        return 0;
    gnLevel4Guid = f.GAME_GetGameGUIDFromGameId(nGameId);
    D2GameStrc* pGame = f.GAME_LockGame(gnLevel4Guid);
    if (pGame && !pGame->pAct[0])
        pGame->pAct[0] = f.DUNGEON_AllocAct(0, pGame->dwInitSeed, 0, pGame, (unsigned char)nDifficulty, pGame->pMemoryPool,
                                            f.DUNGEON_GetTownLevelIdFromActNo(0), 0, 0);
    return pGame;
}

void PrintItem(const char* szWhat, int i, D2UnitStrc* pItem)
{
    const D2ItemDataStrc* d = pItem->pItemData;
    printf("%s item %d class %d quality %d level %d seed %08X flags %08X file %d rare %d %d auto %d"
           " prefix %d %d %d suffix %d %d %d gfx %d", szWhat, i, pItem->dwClassId, d ? d->dwQualityNo : -1,
           d ? d->dwItemLevel : -1, pItem->dwInitSeed, d ? d->dwItemFlags : 0, d ? d->dwFileIndex : -1,
           d ? d->wRarePrefix : 0, d ? d->wRareSuffix : 0, d ? d->wAutoAffix : 0, d ? d->wMagicPrefix[0] : 0,
           d ? d->wMagicPrefix[1] : 0, d ? d->wMagicPrefix[2] : 0, d ? d->wMagicSuffix[0] : 0,
           d ? d->wMagicSuffix[1] : 0, d ? d->wMagicSuffix[2] : 0, d ? d->nInvGfxIdx : 0);
    if (pItem->pStatListEx)
    {
        const D2StatsArrayStrc& a = pItem->pStatListEx->FullStats;
        printf(" stats");
        for (int k = 0; k < a.nStatCount; ++k)
            printf(" %u:%u=%d", a.pStat[k].nStat, a.pStat[k].nLayer, a.pStat[k].nValue);
    }
    printf("\n");
}

// Level 4: item drops. For each difficulty and game seed, a monster of each of a few classes spawned at the Blood
// Moor's entrance, and from it a run of treasure classes dropped (ITEMS_DropTreasureClassById, as a kill drops
// them): every item with its class, quality, level, seed, flags, affixes, graphics index and stats.
void CaseDrops(const replay::Functions& f)
{
    if (!Level2(f))
        return;
    f.DATATBLS_LoadAllTxts(0, 1, 0);
    static const unsigned int kSeeds[] = {1, 666, 0x12345678};
    static const int kMonsters[] = {2, 19, 5};                // monstats.txt rows: zombie, fallen, a skeleton
    for (int nDifficulty = 0; nDifficulty < 3; ++nDifficulty)
        for (unsigned int s = 0; s < sizeof(kSeeds) / sizeof(kSeeds[0]); ++s)
        {
            D2GameStrc* pGame = Level4Game(f, nDifficulty, kSeeds[s]);
            printf("drops diff %d seed %08X game %s\n", nDifficulty, kSeeds[s], pGame ? "created" : "none");
            fflush(stdout);
            if (!pGame || !pGame->pAct[0])
                continue;
            int nX = 0, nY = 0;
            D2ActiveRoomStrc* pRoom = f.DUNGEON_FindActSpawnLocationEx(pGame->pAct[0], 2, 0, &nX, &nY, 2);
            printf("drops room %s at %d %d\n", pRoom ? "found" : "none", nX, nY);
            if (!pRoom)
                continue;
            for (unsigned int m = 0; m < sizeof(kMonsters) / sizeof(kMonsters[0]); ++m)
            {
                D2UnitStrc* pMonster = f.D2GAME_SpawnMonster(pGame, pRoom, nX + 4 * (int)m, nY, kMonsters[m], 1, -1, 0);
                printf("drops monster %d %s seed %08X %08X\n", kMonsters[m], pMonster ? "spawned" : "none",
                       pMonster ? pMonster->pSeed.nLowSeed : 0, pMonster ? pMonster->pSeed.nHighSeed : 0);
                if (!pMonster)
                    continue;
                for (int nTC = 1; nTC < 900; nTC += 5)
                {
                    D2UnitStrc* apItems[32] = {0};
                    int nDropped = 0;
                    f.ITEMS_DropTreasureClassById(pGame, pMonster, 0, nTC, 0, 0, 0, apItems, &nDropped, 32);
                    printf("drops tc %d dropped %d\n", nTC, nDropped);
                    char szWhat[64];
                    sprintf(szWhat, "drops tc %d", nTC);
                    for (int i = 0; i < nDropped && i < 32; ++i)
                        if (apItems[i])
                            PrintItem(szWhat, i, apItems[i]);
                    fflush(stdout);
                }
            }
            f.SrvFreeGame(gnLevel4Guid, pGame);    // the game's pools go back: a server holds only a few
        }
}

// Level 4: new characters' saves. For each class, difficulty and game seed: a client added to the game as a local
// server adds one, its new player created (D2GAME_SAVE_GetUnitDataFromFile with no save, as character creation does:
// stats, start items, start skill) and the save written (PLRSAVE2_CreateSaveFile). Every byte of the .d2s, with the
// last-played time (the clock, at 0x30) set to 0 and the checksum (0x0C) computed again over that.
void CaseSave(const replay::Functions& f)
{
    if (!Level2(f))
        return;
    f.DATATBLS_LoadAllTxts(0, 1, 0);
    static const unsigned int kSeeds[] = {1, 0x12345678};
    int nClientId = 0;
    for (int nDifficulty = 0; nDifficulty < 3; ++nDifficulty)
        for (unsigned int s = 0; s < sizeof(kSeeds) / sizeof(kSeeds[0]); ++s)
            for (int nClass = 0; nClass < 7; ++nClass)
            {
                D2GameStrc* pGame = Level4Game(f, nDifficulty, kSeeds[s]);
                printf("save diff %d seed %08X class %d game %s\n", nDifficulty, kSeeds[s], nClass,
                       pGame ? "created" : "none");
                fflush(stdout);
                if (!pGame)
                    continue;
                D2ClientStrc* pClient = f.ClientAddToGame(pGame, ++nClientId, (unsigned char)nClass, "Replay", "", 0, 0, 0, 0);
                D2UnitStrc* pPlayer = 0;
                const int nError = pClient ? f.D2GAME_SAVE_GetUnitDataFromFile(pGame, pClient, "Replay", 0, &pPlayer, 0, 0, 0) : -1;
                printf("save client %s player %s error %d\n", pClient ? "added" : "none", pPlayer ? "created" : "none", nError);
                fflush(stdout);
                if (pPlayer)
                {
                    static unsigned char aData[0x2000];
                    memset(aData, 0, sizeof(aData));
                    unsigned int nSize = 0;
                    const int nResult = f.PLRSAVE2_CreateSaveFile(pGame, pPlayer, aData, &nSize, sizeof(aData), 0, 0);
                    if (nSize >= 0x34 && nSize <= sizeof(aData))
                    {
                        memset(aData + 0x30, 0, 4);
                        memset(aData + 0x0C, 0, 4);
                        const unsigned int nChecksum = (unsigned int)f.FOG_ComputeChecksum(aData, (int)nSize);
                        memcpy(aData + 0x0C, &nChecksum, 4);
                    }
                    printf("save result %d size %u\n", nResult, nSize);
                    for (unsigned int i = 0; i < nSize && i < sizeof(aData); i += 32)
                    {
                        printf("save %04X", i);
                        for (unsigned int k = i; k < i + 32 && k < nSize; ++k)
                            printf(" %02X", aData[k]);
                        printf("\n");
                    }
                    fflush(stdout);
                }
                f.SrvFreeGame(gnLevel4Guid, pGame);
            }
}

// Level 4: movement. For each class and game seed: a new player spawned in the Rogue Encampment as a joining client
// is spawned (CLIENTS_SpawnPlayer), then a fixed script of client commands (walk, run, and the Shift-held left skill
// that attacks in place) each followed by game ticks (GAME_UpdateProgress, the server's frame): per tick the
// player's mode, 16.16 position, animation frame and path target.
struct MoveStep
{
    int nCommand;   // 1 walk, 3 run, 8 Shift + left skill (stand still)
    int nDX, nDY;   // target, from the spawn point
    int nTicks;
};

void CaseMovement(const replay::Functions& f)
{
    if (!Level2(f))
        return;
    f.DATATBLS_LoadAllTxts(0, 1, 0);
    static const unsigned int kSeeds[] = {1, 0x12345678};
    static const MoveStep kScript[] = {{1, 8, 0, 40}, {3, 8, 12, 40}, {8, 14, 12, 30}, {1, 0, 6, 10},
                                       {8, -6, 6, 20}, {3, -10, -4, 40}, {1, 2, -2, 10}, {8, 2, -2, 6},
                                       {1, 6, -2, 30}};
    int nClientId = 100;
    for (unsigned int s = 0; s < sizeof(kSeeds) / sizeof(kSeeds[0]); ++s)
        for (int nClass = 0; nClass < 7; ++nClass)
        {
            // Flag 4: the arena record's "update clients" bit (GAME_UpdateAllClients asserts it), set for every game a client
            // joins and ticks.
            D2GameStrc* pGame = Level4Game(f, 0, kSeeds[s], 4);
            printf("move seed %08X class %d game %s\n", kSeeds[s], nClass, pGame ? "created" : "none");
            fflush(stdout);
            if (!pGame || !pGame->pAct[0])
                continue;
            D2ClientStrc* pClient = f.ClientAddToGame(pGame, ++nClientId, (unsigned char)nClass, "Replay", "", 0, 0, 0, 0);
            D2UnitStrc* pPlayer = 0;
            if (pClient)
                f.D2GAME_SAVE_GetUnitDataFromFile(pGame, pClient, "Replay", 0, &pPlayer, 0, 0, 0);
            if (pPlayer)
                f.CLIENTS_SpawnPlayer(pClient, pPlayer, pGame, 0, 0, 0);
            D2DynamicPathStrc* pPath = pPlayer ? pPlayer->pDynamicPath : 0;
            printf("move player %s path %s\n", pPlayer ? "spawned" : "none", pPath ? "yes" : "no");
            fflush(stdout);
            if (!pPath)
            {
                f.SrvFreeGame(gnLevel4Guid, pGame);
                continue;
            }
            const int nX0 = pPath->wPosX, nY0 = pPath->wPosY;
            printf("move spawn %d %d\n", nX0, nY0);
            for (unsigned int k = 0; k < sizeof(kScript) / sizeof(kScript[0]); ++k)
            {
                const MoveStep& step = kScript[k];
                unsigned char aPacket[5];
                const int nX = nX0 + step.nDX, nY = nY0 + step.nDY;
                aPacket[0] = (unsigned char)step.nCommand;
                aPacket[1] = (unsigned char)nX;
                aPacket[2] = (unsigned char)(nX >> 8);
                aPacket[3] = (unsigned char)nY;
                aPacket[4] = (unsigned char)(nY >> 8);
                const int nResult = step.nCommand == 1 ? f.D2GAME_PACKETCALLBACK_Rcv0x01_Walk(pGame, pPlayer, aPacket, 5)
                                    : step.nCommand == 3 ? f.D2GAME_PACKETCALLBACK_Rcv0x03_Run(pGame, pPlayer, aPacket, 5)
                                    : f.D2GAME_PACKETCALLBACK_Rcv0x08_ShiftLeftSkillHold(pGame, pPlayer, aPacket, 5);
                printf("move step %u command %d to %d %d result %d\n", k, step.nCommand, nX, nY, nResult);
                for (int t = 0; t < step.nTicks; ++t)
                {
                    f.GAME_UpdateProgress(pGame);
                    pPath = pPlayer->pDynamicPath;
                    printf("move tick %d mode %d pos %08X %08X frame %d/%d %d target %d %d\n", pGame->dwGameFrame,
                           pPlayer->dwAnimMode, pPath ? pPath->dwPrecisionX : 0, pPath ? pPath->dwPrecisionY : 0,
                           pPlayer->dwSeqFrame, pPlayer->dwSeqFrameCount, pPlayer->nSeqCurrentFramePrecise,
                           pPath ? pPath->tTargetCoord.X : 0, pPath ? pPath->tTargetCoord.Y : 0);
                }
                fflush(stdout);
            }
            f.SrvFreeGame(gnLevel4Guid, pGame);
        }
}

// Level 4: combat. For each class and game seed: a new player placed at the Blood Moor's entrance, three monsters
// spawned beside it, and the player attacking them with its left skill (the client's left click on a unit, packet
// 0x06) every 8 ticks while the monsters' AI fights back. Per tick: the player's mode, life and experience, and each
// monster's mode and life, until 400 ticks or the monsters are gone.
void CaseFight(const replay::Functions& f, bool bSkill)
{
    if (!Level2(f))
        return;
    f.DATATBLS_LoadAllTxts(0, 1, 0);
    static const unsigned int kSeeds[] = {1, 0x12345678};
    static const int kMonsters[] = {2, 19, 5};
    int nClientId = 200;
    for (unsigned int s = 0; s < sizeof(kSeeds) / sizeof(kSeeds[0]); ++s)
        for (int nClass = 0; nClass < 7; ++nClass)
        {
            D2GameStrc* pGame = Level4Game(f, 0, kSeeds[s], 4);
            printf("combat seed %08X class %d game %s\n", kSeeds[s], nClass, pGame ? "created" : "none");
            fflush(stdout);
            if (!pGame || !pGame->pAct[0])
                continue;
            int nX = 0, nY = 0;
            D2ActiveRoomStrc* pRoom = f.DUNGEON_FindActSpawnLocationEx(pGame->pAct[0], 2, 0, &nX, &nY, 2);
            D2ClientStrc* pClient = f.ClientAddToGame(pGame, ++nClientId, (unsigned char)nClass, "Replay", "", 0, 0, 0, 0);
            D2UnitStrc* pPlayer = 0;
            if (pClient && pRoom)
                f.D2GAME_SAVE_GetUnitDataFromFile(pGame, pClient, "Replay", 0, &pPlayer, 0, 0, 0);
            if (pPlayer)
                f.CLIENTS_SpawnPlayer(pClient, pPlayer, pGame, pRoom, nX, nY);
            printf("combat player %s at %d %d\n", pPlayer && pPlayer->pDynamicPath ? "placed" : "none", nX, nY);
            if (!pPlayer || !pPlayer->pDynamicPath)
            {
                f.SrvFreeGame(gnLevel4Guid, pGame);
                continue;
            }
            const unsigned int nPlayerGUID = pPlayer->dwUnitId;
            int anGUID[3];
            for (int m = 0; m < 3; ++m)
            {
                D2UnitStrc* pMonster = f.D2GAME_SpawnMonster(pGame, pRoom, nX + 5 + 2 * m, nY + 2 * m - 2, kMonsters[m], 1, 4, 0);
                anGUID[m] = pMonster ? (int)pMonster->dwUnitId : -1;
                printf("combat monster %d guid %d\n", kMonsters[m], anGUID[m]);
            }
            int nTarget = 0;
            for (int t = 0; t < 400; ++t)
            {
                D2UnitStrc* pMe = f.SUNIT_GetServerUnit(pGame, 0, (int)nPlayerGUID);
                if (!pMe)
                {
                    printf("combat tick %d player gone\n", pGame->dwGameFrame);
                    break;
                }
                while (nTarget < 3 && (anGUID[nTarget] < 0 || !f.SUNIT_GetServerUnit(pGame, 1, anGUID[nTarget]) ||
                                       f.SUNIT_GetServerUnit(pGame, 1, anGUID[nTarget])->dwAnimMode == 12 ||
                                       f.STATLIST_UnitGetStatValue(f.SUNIT_GetServerUnit(pGame, 1, anGUID[nTarget]), 6, 0) <= 0))
                    ++nTarget;
                if (nTarget == 3)
                {
                    printf("combat tick %d monsters done\n", pGame->dwGameFrame);
                    break;
                }
                if (t % 8 == 0)
                {
                    unsigned char aPacket[9] = {(unsigned char)(bSkill ? 0x0D : 6), 1, 0, 0, 0};
                    memcpy(aPacket + 5, &anGUID[nTarget], 4);
                    const int nResult = bSkill ? f.D2GAME_PACKETCALLBACK_Rcv0x0D_RightSkillOnUnit(pGame, pMe, aPacket, 9)
                                               : f.D2GAME_PACKETCALLBACK_Rcv0x06_LeftSkillOnUnit(pGame, pMe, aPacket, 9);
                    printf("combat attack %d result %d\n", anGUID[nTarget], nResult);
                }
                f.GAME_UpdateProgress(pGame);
                pMe = f.SUNIT_GetServerUnit(pGame, 0, (int)nPlayerGUID);
                if (!pMe)
                    continue;
                printf("combat tick %d player mode %d life %d xp %d", pGame->dwGameFrame, pMe->dwAnimMode,
                       f.STATLIST_UnitGetStatValue(pMe, 6, 0), f.STATLIST_UnitGetStatValue(pMe, 13, 0));
                if (bSkill)
                    printf(" mana %d skill %d", f.STATLIST_UnitGetStatValue(pMe, 8, 0),
                           pMe->pPlayerData ? pMe->pPlayerData->nRightSkillId : -1);
                printf(" pos %08X %08X",
                       pMe->pDynamicPath ? pMe->pDynamicPath->dwPrecisionX : 0, pMe->pDynamicPath ? pMe->pDynamicPath->dwPrecisionY : 0);
                for (int m = 0; m < 3; ++m)
                {
                    D2UnitStrc* pMonster = anGUID[m] < 0 ? 0 : f.SUNIT_GetServerUnit(pGame, 1, anGUID[m]);
                    if (pMonster)
                        printf(" | m%d mode %d life %d pos %08X %08X", m, pMonster->dwAnimMode,
                               f.STATLIST_UnitGetStatValue(pMonster, 6, 0),
                               pMonster->pDynamicPath ? pMonster->pDynamicPath->dwPrecisionX : 0,
                               pMonster->pDynamicPath ? pMonster->pDynamicPath->dwPrecisionY : 0);
                    else
                        printf(" | m%d gone", m);
                }
                printf("\n");
                fflush(stdout);
            }
            f.SrvFreeGame(gnLevel4Guid, pGame);
        }
}

void CaseCombat(const replay::Functions& f)
{
    CaseFight(f, false);
}

// Level 4: skills. The combat case with the player's right-button skill on the monster (packet 0x0D): each class's
// start skill where charstats.txt gives one (Fire Bolt, Raise Skeleton, ...), otherwise its plain attack; per tick
// mana and the skill in hand as well.
void CaseSkills(const replay::Functions& f)
{
    CaseFight(f, true);
}

// Level 2: the cinematics' files, as the renderers open them for Bink (GLIDE_PlayVideoFile and its D2DDraw and
// D2Direct3D twins): each movie the main menu plays, opened through Storm with scope 0 (the menu's presence check),
// 4 and 5 (the Win32 handle, placed at the movie's data in its archive, that Bink reads with BINKFILEHANDLE).
// For a handle: its file type, its position, its size and the first 16 bytes read from it.
extern "C" __declspec(dllimport) unsigned long __stdcall GetFileType(void*);
extern "C" __declspec(dllimport) unsigned long __stdcall SetFilePointer(void*, long, long*, unsigned long);
extern "C" __declspec(dllimport) unsigned long __stdcall GetFileSize(void*, unsigned long*);
extern "C" __declspec(dllimport) int __stdcall ReadFile(void*, void*, unsigned long, unsigned long*, void*);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void*);

void CaseVideo(const replay::Functions& f)
{
    if (!Level2(f))
        return;
    static const char* const kMovies[] = {"d2intro", "Act02start", "Act03start", "Act04start", "Act04end", "Act05start"};
    static const char* const kExp[] = {"D2x_Intro_", "D2x_Out_"};
    static const char* const kSizes[] = {"640x292", "640x146", "640x480", "800x600"};
    std::vector<std::string> names;
    for (unsigned int i = 0; i < sizeof(kMovies) / sizeof(kMovies[0]); ++i)
        for (unsigned int k = 0; k < 2; ++k)
            names.push_back(std::string("data\\local\\video\\ENG\\") + kMovies[i] + kSizes[k] + ".bik");
    for (unsigned int i = 0; i < sizeof(kExp) / sizeof(kExp[0]); ++i)
        for (unsigned int k = 0; k < 4; ++k)
            names.push_back(std::string("data\\local\\video\\ENG\\") + kExp[i] + kSizes[k] + ".bik");
    names.push_back("data\\local\\video\\BlizNorth640x480.bik");
    names.push_back("data\\local\\video\\New_Bliz640x480.bik");
    static const unsigned int kScopes[] = {0, 4, 5};
    for (size_t n = 0; n < names.size(); ++n)
        for (unsigned int s = 0; s < 3; ++s)
        {
            void* h = 0;
            const int ok = f.SFileOpenFileEx(0, names[n].c_str(), kScopes[s], &h);
            printf("video %s scope %u open %d %s", names[n].c_str(), kScopes[s], ok, h ? "handle" : "none");
            if (ok && h && kScopes[s] != 0)
            {
                unsigned long nHigh = 0, nRead = 0;
                const unsigned long nType = GetFileType(h);
                const unsigned long nPos = SetFilePointer(h, 0, 0, 1);
                const unsigned long nSize = GetFileSize(h, &nHigh);
                unsigned char a[16] = {0};
                const int bRead = ReadFile(h, a, 16, &nRead, 0);
                printf(" type %lu pos %lu size %lu read %d %lu:", nType, nPos, nSize, bRead, nRead);
                for (int b = 0; b < 16; ++b)
                    printf(" %02X", a[b]);
                CloseHandle(h);
            }
            else if (ok && h)
                f.SFileCloseFile(h);
            printf("\n");
        }
}

// Level 4: a save round trip. For each class: a new player placed at the Blood Moor's entrance fights a zombie for
// 160 ticks (left skill every 8), then is saved (save 1); a second game loads save 1 as a joining player's save is
// loaded (PLRSAVE_ReadSaveData) and saves it again (save 2). Both saves' bytes, clock zeroed and checksum
// recomputed; save 2 equal to save 1 is 1.14d's own round trip, the oracle's save 1 equal to the engine's means a
// save either writes the other reads the same.
static unsigned int WriteSave(const replay::Functions& f, D2GameStrc* pGame, D2UnitStrc* pPlayer, unsigned char* aData,
                              unsigned int nMax)
{
    memset(aData, 0, nMax);
    unsigned int nSize = 0;
    f.PLRSAVE2_CreateSaveFile(pGame, pPlayer, aData, &nSize, nMax, 0, 0);
    if (nSize >= 0x34 && nSize <= nMax)
    {
        memset(aData + 0x30, 0, 4);
        memset(aData + 0x0C, 0, 4);
        const unsigned int nChecksum = (unsigned int)f.FOG_ComputeChecksum(aData, (int)nSize);
        memcpy(aData + 0x0C, &nChecksum, 4);
    }
    return nSize;
}

static void PrintSave(const char* szWhat, const unsigned char* aData, unsigned int nSize, unsigned int nMax)
{
    printf("%s size %u\n", szWhat, nSize);
    for (unsigned int i = 0; i < nSize && i < nMax; i += 32)
    {
        printf("%s %04X", szWhat, i);
        for (unsigned int k = i; k < i + 32 && k < nSize; ++k)
            printf(" %02X", aData[k]);
        printf("\n");
    }
}

void CaseRoundTrip(const replay::Functions& f)
{
    if (!Level2(f))
        return;
    f.DATATBLS_LoadAllTxts(0, 1, 0);
    static unsigned char aSave1[0x2000], aSave2[0x2000];
    int nClientId = 300;
    for (int nClass = 0; nClass < 7; ++nClass)
    {
        D2GameStrc* pGame = Level4Game(f, 0, 0x2468ACE0u + nClass, 4);
        if (!pGame || !pGame->pAct[0])
            continue;
        int nX = 0, nY = 0;
        D2ActiveRoomStrc* pRoom = f.DUNGEON_FindActSpawnLocationEx(pGame->pAct[0], 2, 0, &nX, &nY, 2);
        D2ClientStrc* pClient = f.ClientAddToGame(pGame, ++nClientId, (unsigned char)nClass, "Replay", "", 0, 0, 0, 0);
        D2UnitStrc* pPlayer = 0;
        if (pClient && pRoom)
            f.D2GAME_SAVE_GetUnitDataFromFile(pGame, pClient, "Replay", 0, &pPlayer, 0, 0, 0);
        if (pPlayer)
            f.CLIENTS_SpawnPlayer(pClient, pPlayer, pGame, pRoom, nX, nY);
        printf("trip class %d player %s\n", nClass, pPlayer ? "placed" : "none");
        if (!pPlayer)
        {
            f.SrvFreeGame(gnLevel4Guid, pGame);
            continue;
        }
        const int nPlayerGUID = (int)pPlayer->dwUnitId;
        D2UnitStrc* pMonster = f.D2GAME_SpawnMonster(pGame, pRoom, nX + 5, nY, 2, 1, 4, 0);
        const int nMonsterGUID = pMonster ? (int)pMonster->dwUnitId : -1;
        for (int t = 0; t < 160; ++t)
        {
            D2UnitStrc* pMe = f.SUNIT_GetServerUnit(pGame, 0, nPlayerGUID);
            if (!pMe)
                break;
            if (t % 8 == 0 && nMonsterGUID >= 0 && f.SUNIT_GetServerUnit(pGame, 1, nMonsterGUID))
            {
                unsigned char aPacket[9] = {6, 1, 0, 0, 0};
                memcpy(aPacket + 5, &nMonsterGUID, 4);
                f.D2GAME_PACKETCALLBACK_Rcv0x06_LeftSkillOnUnit(pGame, pMe, aPacket, 9);
            }
            f.GAME_UpdateProgress(pGame);
        }
        pPlayer = f.SUNIT_GetServerUnit(pGame, 0, nPlayerGUID);
        const unsigned int nSize1 = pPlayer ? WriteSave(f, pGame, pPlayer, aSave1, sizeof(aSave1)) : 0;
        PrintSave("trip save1", aSave1, nSize1, sizeof(aSave1));
        f.SrvFreeGame(gnLevel4Guid, pGame);
        fflush(stdout);
        if (!nSize1)
            continue;

        pGame = Level4Game(f, 0, 0x13579BDFu + nClass, 4);
        if (!pGame)
            continue;
        pClient = f.ClientAddToGame(pGame, ++nClientId, (unsigned char)nClass, "Replay", "", 0, 0, 0, 0);
        if (pClient)
            f.CLIENTS_SetPlayerUnitAlive(pClient);    // as ClientAddPlayerToGame does before it loads the save
        D2UnitStrc* pLoaded = 0;
        static unsigned char aLoad[0x2000];
        memcpy(aLoad, aSave1, nSize1);
        const int nError = pClient ? f.PLRSAVE_ReadSaveData(pGame, pClient, aLoad, nSize1, &pLoaded, 0, 0, 0) : -1;
        printf("trip load error %d player %s level %d xp %d\n", nError, pLoaded ? "loaded" : "none",
               pLoaded ? f.STATLIST_UnitGetStatValue(pLoaded, 12, 0) : 0, pLoaded ? f.STATLIST_UnitGetStatValue(pLoaded, 13, 0) : 0);
        if (pLoaded)
        {
            const unsigned int nSize2 = WriteSave(f, pGame, pLoaded, aSave2, sizeof(aSave2));
            PrintSave("trip save2", aSave2, nSize2, sizeof(aSave2));
            printf("trip same %d\n", nSize2 == nSize1 && !memcmp(aSave1, aSave2, nSize1));
        }
        f.SrvFreeGame(gnLevel4Guid, pGame);
        fflush(stdout);
    }
}

// Level 3: map generation. For each difficulty, act and seed: the act allocated as the server allocates it
// (DUNGEON_AllocAct, no client, no automap), every level of the act initialised (DRLG_GetLevel, DRLG_InitLevel), and
// per level its type, position and size and each room's seed, position, size, type, flags and status, in the
// game's own room order. Then the act is freed.
void CaseDrlg(const replay::Functions& f)
{
    if (!Level2(f))
        return;
    f.DATATBLS_LoadAllTxts(0, 1, 0);
    static const int kFirstLevel[6] = {1, 40, 75, 103, 109, 137};   // levels.txt: each act's first level id
    static const unsigned int kSeeds[] = {1, 2, 3, 666, 0x12345678, 0x7FFFFFFF, 0xDEADBEEF, 1234567};
    for (int nDifficulty = 0; nDifficulty < 3; ++nDifficulty)
        for (int nAct = 0; nAct < 5; ++nAct)
            for (unsigned int s = 0; s < sizeof(kSeeds) / sizeof(kSeeds[0]); ++s)
            {
                D2DrlgActStrc* pAct =
                    f.DUNGEON_AllocAct((unsigned char)nAct, kSeeds[s], 0, 0, (unsigned char)nDifficulty, 0,
                                       kFirstLevel[nAct], 0, 0);
                printf("drlg diff %d act %d seed %08X act %s town %d\n", nDifficulty, nAct, kSeeds[s],
                       pAct ? "allocated" : "null", pAct ? pAct->nTownId : -1);
                if (!pAct)
                    continue;
                for (int nLevel = kFirstLevel[nAct]; nLevel < kFirstLevel[nAct + 1]; ++nLevel)
                {
                    D2DrlgLevelStrc* pLevel = f.DRLG_GetLevel(pAct->pDrlg, nLevel);
                    if (!pLevel)
                    {
                        printf("drlg level %d none\n", nLevel);
                        continue;
                    }
                    printf("drlg level %d init\n", nLevel);
                    fflush(stdout);
                    f.DRLG_InitLevel(pLevel);
                    printf("drlg level %d type %d leveltype %d pos %d %d size %d %d rooms %d seed %08X %08X\n",
                           pLevel->eLevelId, pLevel->nDrlgType, pLevel->nLevelType, pLevel->nPosX, pLevel->nPosY,
                           pLevel->nWidth, pLevel->nHeight, pLevel->nRooms, pLevel->pSeed.nLowSeed,
                           pLevel->pSeed.nHighSeed);
                    fflush(stdout);                 // a crash in the next level leaves this one's lines
                    int n = 0;
                    for (D2DrlgRoomStrc* pRoom = pLevel->ptRoomFirst; pRoom; pRoom = pRoom->pDrlgRoomNext, ++n)
                        printf("drlg level %d room %d seed %08X at %d %d size %d %d type %d flags %08X status %d\n",
                               pLevel->eLevelId, n, pRoom->dwInitSeed, pRoom->pDrlgCoord.nPosX,
                               pRoom->pDrlgCoord.nPosY, pRoom->pDrlgCoord.nWidth, pRoom->pDrlgCoord.nHeight,
                               pRoom->nType, pRoom->dwFlags, pRoom->fRoomStatus);
                }
                fflush(stdout);
                f.DUNGEON_FreeAct(pAct);
            }
}

// The value a void function leaves in eax, read the way the game's callers read it (docs/FROM-CODEX-LANE12.md):
// the function called through an int-returning pointer type of the same convention and arguments.
template <class R, class... A> unsigned int Eax(void(__stdcall* pfn)(A...), A... args)
{
    return (unsigned int)((R(__stdcall*)(A...))pfn)(args...);
}

// Level 1: Storm's big-number calls that Bnclient, Warden and the game return to their own callers as values
// (SBigAdd, SBigSub, SBigShl, SBigMod, SBigDiv, SBigFromBinary, SBigDel): what eax holds after each, on numbers
// of every size, with each result's value so a wrong computation shows too.
void CaseEax(const replay::Functions& f)
{
    static const unsigned int kValues[] = {0, 1, 2, 3, 7, 255, 256, 65535, 65536, 0x7FFFFFFF, 0x80000000, 0xFFFFFFFF};
    const int n = sizeof(kValues) / sizeof(kValues[0]);
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
        {
            void *a = 0, *b = 0, *r = 0;
            f.SBigNew(&a);
            f.SBigNew(&b);
            f.SBigNew(&r);
            f.SBigFromUnsigned(a, kValues[i]);
            f.SBigFromUnsigned(b, kValues[j]);
            unsigned int v = 0;
            const unsigned int eAdd = Eax<int>(f.SBigAdd, r, a, b);
            f.SBigToUnsigned(r, &v);
            printf("eax add %08X %08X -> %08X eax %08X\n", kValues[i], kValues[j], v, eAdd);
            if (kValues[i] >= kValues[j])
            {
                const unsigned int eSub = Eax<int>(f.SBigSub, r, a, b);
                f.SBigToUnsigned(r, &v);
                printf("eax sub %08X %08X -> %08X eax %08X\n", kValues[i], kValues[j], v, eSub);
            }
            const unsigned int eShl = Eax<int>(f.SBigShl, r, a, kValues[j] & 63);
            f.SBigToUnsigned(r, &v);
            printf("eax shl %08X %u -> %08X eax %08X\n", kValues[i], kValues[j] & 63, v, eShl);
            if (kValues[j])
            {
                const unsigned int eMod = Eax<int>(f.SBigMod, r, a, b);
                f.SBigToUnsigned(r, &v);
                printf("eax mod %08X %08X -> %08X eax %08X\n", kValues[i], kValues[j], v, eMod);
                const unsigned int eDiv = Eax<int>(f.SBigDiv, r, a, b);
                f.SBigToUnsigned(r, &v);
                printf("eax div %08X %08X -> %08X eax %08X\n", kValues[i], kValues[j], v, eDiv);
            }
            printf("eax del %08X %08X %08X\n", Eax<int>(f.SBigDel, a), Eax<int>(f.SBigDel, b), Eax<int>(f.SBigDel, r));
        }
    static const unsigned char kBytes[64] = {0x01, 0x23, 0x45, 0x67, 0x89, 0xAB, 0xCD, 0xEF, 0xFF, 0x00, 0x80, 0x7F};
    for (unsigned int nSize = 0; nSize <= 64; nSize += (nSize < 12 ? 1 : 13))
    {
        void* p = 0;
        f.SBigNew(&p);
        const unsigned int e = Eax<int>(f.SBigFromBinary, p, (const void*)kBytes, nSize);
        unsigned int v = 0;
        f.SBigToUnsigned(p, &v);
        printf("eax frombinary %u -> %08X eax %08X\n", nSize, v, e);
        f.SBigDel(p);
    }
}

// Level 1: the C runtime functions the game calls (crt_case.cpp, docs/RUNTIME.md), with the game's runtime started.
void CaseRuntime(const replay::Functions&)
{
    CaseCrt();
}

// Level 4: the whole server game's state, tick by tick (docs/ARCHITECTURE.md's F2, desync detection, in the
// replays). Two players placed at the Blood Moor's entrance with six monsters spawned beside them; one attacks with
// its left skill, the other casts its right skill, and every 60 ticks they walk and run to new places, for 500
// ticks while the monsters' AI, missiles, deaths, drops and the area's own monsters and objects go on. After each
// tick: every unit of the game (players, monsters, objects, missiles, items) is hashed from what the server keeps
// of it (class, GUID, mode, position, random seed, animation, owner, flags, stats, item data). A unit's line is
// printed when it appears, changes or goes, and the tick's line holds the game's seed and the hash of every unit,
// so the first line that differs from 1.14d's names the tick and the unit where a build's game state left 1.14d's.
static unsigned int StateHash(unsigned int h, unsigned int v)
{
    for (int i = 0; i < 4; ++i)
        h = (h ^ ((v >> (8 * i)) & 0xFF)) * 16777619u;       // FNV-1a
    return h;
}

static unsigned int StateStats(const D2StatsArrayStrc& tStats, unsigned int h)
{
    h = StateHash(h, (unsigned int)tStats.nStatCount);
    for (int i = 0; tStats.pStat && i < tStats.nStatCount; ++i)
    {
        h = StateHash(h, ((unsigned int)tStats.pStat[i].nLayer << 16) | tStats.pStat[i].nStat);
        h = StateHash(h, (unsigned int)tStats.pStat[i].nValue);
    }
    return h;
}

struct StateUnit
{
    int nType, nClass;
    unsigned int nGUID;
    int nMode, nX, nY;
    unsigned int nStats, nHash;
};

static bool StateUnitLess(const StateUnit& a, const StateUnit& b)
{
    return a.nType != b.nType ? a.nType < b.nType : a.nGUID < b.nGUID;
}

static StateUnit StateOf(D2UnitStrc* p)
{
    StateUnit s;
    s.nType = p->dwUnitType;
    s.nClass = p->dwClassId;
    s.nGUID = p->dwUnitId;
    s.nMode = p->dwAnimMode;
    const bool bDynamic = s.nType == 0 || s.nType == 1 || s.nType == 3;
    s.nX = !p->pStaticPath ? 0 : bDynamic ? (int)p->pDynamicPath->dwPrecisionX : p->pStaticPath->nXPos;
    s.nY = !p->pStaticPath ? 0 : bDynamic ? (int)p->pDynamicPath->dwPrecisionY : p->pStaticPath->nYPos;
    s.nStats = 2166136261u;
    if (p->pStatListEx)
        s.nStats = StateStats(p->pStatListEx->FullStats, StateStats(p->pStatListEx->Stats, s.nStats));
    unsigned int h = 2166136261u;
    const unsigned int aFields[] = {(unsigned int)s.nType, (unsigned int)s.nClass, s.nGUID, (unsigned int)s.nMode,
                                    (unsigned int)s.nX, (unsigned int)s.nY, p->pSeed.nLowSeed, p->pSeed.nHighSeed,
                                    (unsigned int)p->dwSeqFrame, (unsigned int)p->nSeqCurrentFramePrecise,
                                    (unsigned int)p->dwOwnerType, (unsigned int)p->dwOwnerGUID, p->dwFlags,
                                    p->dwFlagEx, s.nStats};
    for (unsigned int i = 0; i < sizeof(aFields) / sizeof(aFields[0]); ++i)
        h = StateHash(h, aFields[i]);
    if (s.nType == 4 && p->pItemData)
    {
        const D2ItemDataStrc* d = p->pItemData;
        const unsigned int aItem[] = {(unsigned int)d->dwQualityNo, d->pSeed.nLowSeed, d->pSeed.nHighSeed,
                                      d->dwInitSeed, d->dwItemFlags, (unsigned int)d->dwFileIndex,
                                      (unsigned int)d->dwItemLevel, d->wMagicPrefix[0], d->wMagicSuffix[0],
                                      d->nBodyLoc, (unsigned int)(unsigned char)d->nInvPage};
        for (unsigned int i = 0; i < sizeof(aItem) / sizeof(aItem[0]); ++i)
            h = StateHash(h, aItem[i]);
    }
    s.nHash = h;
    return s;
}

static void StateTick(D2GameStrc* pGame, std::vector<StateUnit>& aLast)
{
    std::vector<StateUnit> aNow;
    for (int t = 0; t < 5; ++t)
        for (int i = 0; i < 128; ++i)
            for (D2UnitStrc* p = pGame->pUnitList[t][i]; p; p = p->pListNext)
                aNow.push_back(StateOf(p));
    std::sort(aNow.begin(), aNow.end(), StateUnitLess);
    unsigned int h = StateHash(StateHash(2166136261u, pGame->pGameSeed.nLowSeed), pGame->pGameSeed.nHighSeed);
    size_t i = 0, k = 0;
    while (i < aNow.size() || k < aLast.size())
    {
        if (k == aLast.size() || (i < aNow.size() && StateUnitLess(aNow[i], aLast[k])))
        {
            const StateUnit& s = aNow[i++];
            printf("state tick %d new %d %d %u mode %d at %08X %08X stats %08X hash %08X\n", pGame->dwGameFrame,
                   s.nType, s.nClass, s.nGUID, s.nMode, s.nX, s.nY, s.nStats, s.nHash);
            h = StateHash(h, s.nHash);
        }
        else if (i == aNow.size() || StateUnitLess(aLast[k], aNow[i]))
        {
            const StateUnit& s = aLast[k++];
            printf("state tick %d gone %d %d %u\n", pGame->dwGameFrame, s.nType, s.nClass, s.nGUID);
        }
        else
        {
            const StateUnit& s = aNow[i++];
            if (s.nHash != aLast[k++].nHash)
                printf("state tick %d unit %d %d %u mode %d at %08X %08X stats %08X hash %08X\n", pGame->dwGameFrame,
                       s.nType, s.nClass, s.nGUID, s.nMode, s.nX, s.nY, s.nStats, s.nHash);
            h = StateHash(h, s.nHash);
        }
    }
    printf("state tick %d seed %08X %08X units %u hash %08X\n", pGame->dwGameFrame, pGame->pGameSeed.nLowSeed,
           pGame->pGameSeed.nHighSeed, (unsigned int)aNow.size(), h);
    aLast.swap(aNow);
}

void CaseState(const replay::Functions& f)
{
    if (!Level2(f))
        return;
    f.DATATBLS_LoadAllTxts(0, 1, 0);
    static const unsigned int kSeeds[] = {1, 0x12345678};
    static const int kClasses[][2] = {{0, 1}, {2, 4}, {5, 1}, {6, 3}};
    static const int kMonsters[] = {2, 19, 5, 2, 19, 5};
    static const int kWalk[][2] = {{6, 0}, {0, 6}, {-6, 0}, {0, -6}, {4, 4}, {-4, -4}, {8, -2}, {-2, 8}};
    int nClientId = 400;
    for (unsigned int s = 0; s < sizeof(kSeeds) / sizeof(kSeeds[0]); ++s)
        for (unsigned int c = 0; c < 2; ++c)
        {
            const int* pClasses = kClasses[s * 2 + c];
            D2GameStrc* pGame = Level4Game(f, 0, kSeeds[s] + c, 4);
            printf("state seed %08X classes %d %d game %s\n", kSeeds[s] + c, pClasses[0], pClasses[1],
                   pGame ? "created" : "none");
            fflush(stdout);
            if (!pGame || !pGame->pAct[0])
                continue;
            int nX = 0, nY = 0;
            D2ActiveRoomStrc* pRoom = f.DUNGEON_FindActSpawnLocationEx(pGame->pAct[0], 2, 0, &nX, &nY, 2);
            unsigned int anPlayer[2] = {0, 0};
            for (int p = 0; p < 2; ++p)
            {
                D2ClientStrc* pClient =
                    f.ClientAddToGame(pGame, ++nClientId, (unsigned char)pClasses[p], p ? "Second" : "Replay", "", 0, 0, 0, 0);
                D2UnitStrc* pPlayer = 0;
                if (pClient && pRoom)
                    f.D2GAME_SAVE_GetUnitDataFromFile(pGame, pClient, p ? "Second" : "Replay", 0, &pPlayer, 0, 0, 0);
                if (pPlayer)
                    f.CLIENTS_SpawnPlayer(pClient, pPlayer, pGame, pRoom, nX + p, nY + 2 * p);
                anPlayer[p] = pPlayer ? pPlayer->dwUnitId : 0;
                printf("state player %d %s guid %u\n", p, pPlayer && pPlayer->pDynamicPath ? "placed" : "none", anPlayer[p]);
            }
            int anGUID[6];
            for (int m = 0; m < 6; ++m)
            {
                D2UnitStrc* pMonster =
                    f.D2GAME_SpawnMonster(pGame, pRoom, nX + 5 + 2 * (m % 3), nY + 2 * m - 5, kMonsters[m], 1, 4, 0);
                anGUID[m] = pMonster ? (int)pMonster->dwUnitId : -1;
                printf("state monster %d guid %d\n", kMonsters[m], anGUID[m]);
            }
            fflush(stdout);
            std::vector<StateUnit> aLast;
            for (int t = 0; t < 500; ++t)
            {
                for (int p = 0; p < 2; ++p)
                {
                    D2UnitStrc* pMe = anPlayer[p] ? f.SUNIT_GetServerUnit(pGame, 0, (int)anPlayer[p]) : 0;
                    if (!pMe || !pMe->pDynamicPath)
                        continue;
                    if (t % 60 == 30 + 10 * p)
                    {
                        const int* d = kWalk[(t / 60 + 3 * p) % 8];
                        const int nToX = nX + d[0], nToY = nY + d[1];
                        unsigned char aPacket[5] = {(unsigned char)(p ? 3 : 1), (unsigned char)nToX,
                                                    (unsigned char)(nToX >> 8), (unsigned char)nToY,
                                                    (unsigned char)(nToY >> 8)};
                        const int nResult = p ? f.D2GAME_PACKETCALLBACK_Rcv0x03_Run(pGame, pMe, aPacket, 5)
                                              : f.D2GAME_PACKETCALLBACK_Rcv0x01_Walk(pGame, pMe, aPacket, 5);
                        printf("state tick %d player %d %s to %d %d result %d\n", pGame->dwGameFrame, p,
                               p ? "run" : "walk", nToX, nToY, nResult);
                    }
                    else if (t % 8 == 4 * p)
                    {
                        int nTarget = -1;
                        for (int m = 0; m < 6 && nTarget < 0; ++m)
                        {
                            D2UnitStrc* pMonster = anGUID[m] < 0 ? 0 : f.SUNIT_GetServerUnit(pGame, 1, anGUID[m]);
                            if (pMonster && pMonster->dwAnimMode != 12 && f.STATLIST_UnitGetStatValue(pMonster, 6, 0) > 0)
                                nTarget = anGUID[m];
                        }
                        if (nTarget < 0)
                            continue;
                        unsigned char aPacket[9] = {(unsigned char)(p ? 0x0D : 6), 1, 0, 0, 0};
                        memcpy(aPacket + 5, &nTarget, 4);
                        const int nResult = p ? f.D2GAME_PACKETCALLBACK_Rcv0x0D_RightSkillOnUnit(pGame, pMe, aPacket, 9)
                                              : f.D2GAME_PACKETCALLBACK_Rcv0x06_LeftSkillOnUnit(pGame, pMe, aPacket, 9);
                        printf("state tick %d player %d skill on %d result %d\n", pGame->dwGameFrame, p, nTarget, nResult);
                    }
                }
                f.GAME_UpdateProgress(pGame);
                StateTick(pGame, aLast);
                fflush(stdout);
            }
            f.SrvFreeGame(gnLevel4Guid, pGame);
        }
}

struct Case
{
    const char* szName;
    void (*pfn)(const replay::Functions&);
    int nLevel;
};

const Case kCases[] = {{"rng", CaseRng, 0}, {"bitbuf", CaseBitBuffer, 0}, {"startup", CaseStartup, 1},
                       {"sfile", CaseSFile, 1}, {"crt", CaseRuntime, 1}, {"tables", CaseTables, 1}, {"drlg", CaseDrlg, 1}, {"sysinfo", CaseSysInfo, 1}, {"drops", CaseDrops, 1}, {"save", CaseSave, 1}, {"movement", CaseMovement, 1}, {"combat", CaseCombat, 1}, {"video", CaseVideo, 1}, {"skills", CaseSkills, 1}, {"roundtrip", CaseRoundTrip, 1}, {"state", CaseState, 1}, {"eax", CaseEax, 1}};

replay::Functions gFunctions;
const Case* gpCase;

void RunCase()
{
    gpCase->pfn(gFunctions);
}
}

int main(int argc, char** argv)
{
    const char* szCase = 0;
    for (int i = 1; i + 1 < argc; ++i)
        if (!strcmp(argv[i], "--case"))
            szCase = argv[i + 1];
    for (int i = 1; i + 1 < argc; ++i)
        if (!strcmp(argv[i], "--mpq"))
            gMpqs.push_back(argv[i + 1]);
    if (!szCase)
    {
        fprintf(stderr, "usage: %s [--game PATH\\Game.exe] --case NAME   (cases: rng, bitbuf, startup, sfile [--mpq PATH ...], crt, tables, drlg [--mpq PATH ...], eax)\n", argv[0]);
        return 2;
    }
    if (!replay::Bind(&gFunctions, argc, argv))
        return 1;
    for (unsigned int i = 0; i < sizeof(kCases) / sizeof(kCases[0]); ++i)
        if (!strcmp(kCases[i].szName, szCase))
        {
            gpCase = &kCases[i];
            return replay::Start(kCases[i].nLevel, RunCase);
        }
    fprintf(stderr, "no case %s\n", szCase);
    return 2;
}
