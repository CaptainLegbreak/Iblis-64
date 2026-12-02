# Link aliases that disagree in width (step 6b)

`x64/link/link_aliases.cpp` binds 1.14d's declarations to their definitions by name (docs/X64_LINK.md). Where a
declaration passes a value as an `int` and its definition takes a pointer (or the reverse), a pointer that
crosses the `int` side is cut to 32 bits on x64. `python3 tools/x64_alias_args.py width` lists those pairs.

There were 60. 0028 fixed three that faulted (`SPELLSEL_GetSkillIconCel`, `PLRSKILLS_SetStateStat`,
`CelDrawShadow`). The other 57 were reviewed by reading how the definition uses the value:

| What | Pairs | Done |
|---|---|---|
| A pointer reaches a pointer through an `int` | 6 | widened in 0031 (below) |
| `D2GAME_SAVE_SerializeItem`: its extra leading arguments | 1 | forwarded in 0030 (docs/X64_REPLAY.md); the alias is no longer referenced |
| The `int` side never reads the value (quest iterators, the debug stubs, `D2COMMON_10251/10267_Return`, `D2Common_10230`'s second parameter, `MISSMODE_SetElementalLength`, `NPCMENU_SetInvRequest`, `SKILLITEM_TimerCallback_ReanimateMonster`'s last two, `SUNITPROXY_InitializeNpcEventChain`, `UNITMODE_SendUnitActionPacket`, `UNITS_GetRunAndWalkSpeedForPlayer`, `SKILLDESC_ToggleStateOff`, `CelFileNormalize`, `sub_0066A220`, `GAME_LoadingTimerCallback`, `WINMAIN_DispatchConnectPacket`, the chat dialog's cancel and wait handlers, `sub_004435D0`, `D2GameDataTableStrc::Ptr`, `ACT2Q1/ACT2Q5` creation hooks) | 27 | none needed |
| The value is an integer carried in a pointer-typed slot: sound handles (`SOUNDINST_*`, `sub_004B9610_FindHint`), client ids (`D2GAME_PACKETS_SendGameListEntry`), gamma (`D2GFX_SetGamma`, `VIEW_SetGamma`), a level id (`DATATBLS_GetAutomapCellId`), a chat time, a store level (`SUNITNPC_RollTraderItems`, which gets it through the NPC event's unit slot), a boolean (`GAME_DrawGameView`, called with 0), a menu value (`CHARSEL_OnCharSelectOk`) | 15 | none needed |
| `this` passed as the first argument (`BNGatewayAccess::Name`, `Realm`, `SetCurGateway`): the same register on x64 | 3 | none needed |
| A pointer-wide return whose low half is the value used (`STATLIST_GetSkillId`, `INVENTORY_GetUnitGUIDFromCorpse`, `BNDOWNLOAD_GetAlignedData`) | 3 | none needed |
| `MAINMENUS_SetGatewayValue`: a function pointer stored in an `int` global that nothing reads | 1 | none needed |
| `WARDENCLIENT_ProcessWardenRequest`: hands a buffer pointer to the Warden module's `Slot2(int, ...)`. The Warden module is x86 code that Battle.net sends, which an x64 process can't run in any case | 1 | not applicable |

Fixed in 0031 (each value is now `D2_INTPTR`, which is `int` on x86, and the alias names were updated by hand):

- `AUTOMAP_UpdatePathAndMove`: the unit's new room, passed on to `D2Common_10230` as a room.
- `MISSILE_InitMissileUnit`: the missile's room, passed on to `PATH_AllocDynamicPath`.
- `CUNITEVENT_AddCltUnitEvent`: the event's callback, kept in `nParam3` (already pointer-wide) and called later.
  Its return is now pointer-wide too, in the skills wrapper's declaration.
- `CUNITEVENT_RunCltUnitEvents`: the missile unit, passed to the event callback (`SKILLDESC_OwnerMissileEvent`
  reads it as a unit).
- `CHATDLG_RequestCharCreate`: the new character's name, passed on to the realm's character-creation request.
- `sub_004DF9D0_CheckCacheEntry`: returns the sound channel's slot pointer, which is tested for zero; a pointer
  whose low half is zero would have read as no channel.

The tool now lists 51 pairs: the 50 marked "none needed" or "not applicable", and `D2GAME_SAVE_SerializeItem`'s unused alias. The replay cases
(docs/X64_REPLAY.md) are server-side, so they don't reach these client paths; the replays still pass, and a run into
the game still walks with no fault.
