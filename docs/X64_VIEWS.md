# Partial record views (step 6c)

Many files in the reconstruction declare their own cut-down copy of a record they don't own: padding up to the
field they need, then that field (`struct Game { unsigned char pad00[112]; int expansion; };`). The padding keeps
1.14d's x86 offsets. Where the record it stands for holds pointers before that field, x64 moves the field and the
view reads something else. Fifteen of these were found earlier by faults and wrong replays (0025, 0028, 0030).

`tools/x64_views.py` lists every structure of that shape that has no x64 branch yet. Each one was reviewed by working
out what it views (its casts, the global it is aliased to in the link lists, the function it is passed to) and
comparing the field's offset in the viewed record on x86 and x64. The layouts come from the compiler
(`/d1reportAllClassLayout`, each `Include/` header compiled once for x86 and once for x64).

## Fixed in 0032

| View | Stands for | What moved on x64 |
|---|---|---|
| ItemMode.cpp `Game` | `D2GameStrc` | `bExpansion` 0x70 → 0x94: cube, belt and drop moves used the classic inventory grids in expansion games |
| ItemMode.cpp `Unit`, `StaticPath` | `D2UnitStrc`, `D2StaticPathStrc` | the unit id, mode, path, inventory and flags, and the path's position |
| CharSel.cpp `D2LaunchCharSelectStrc` | `D2ConfigStrc` (packed) | everything after its two pointers (0x211, 0x225) moves 8: the character's components, colours, level and flags |
| Storm SCMD.CPP `OptionInfoStrc` | the record a command-line option's handler receives | the option's string was copied through an `int` (`nValue`); on x64 it carries `CMDDEF`'s `szValue` at pointer width |
| `D2SCmdParamsStrc` (D2SCmdArgs.h), WINMAIN.CPP `D2CmdLineArgStrc` | Storm's `OptionInfoStrc` | its value moves 0x18 → 0x20 (`-set`, `-mode` and the other command-line options) |
| inv.cpp `D2ClientInterfaceStrc` | `D2ComInterfaceStrc` (function pointers) | `pfnGetVersion` 0x5C → 0xB8 |
| D2AiCallbackArgs.h `D2Unk005EAD50ArgStrc`, `D2Unk005EAD50CounterStrc` | `D2AiTickParamStrc`, `D2AiControlStrc` | the shadow warrior's and master's skill check: the monster-stats pointer (0x1C → 0x28) and the AI counter (`dwAiParam`, 0x14 → 0x1C) |

Each fixed view has a compile-time check against the real record where the file can see it.

## Reviewed, nothing to change

- **Views in `Include/` whose users are never called:** the text box field views (`D2TextFieldA4Strc`,
  `D2TextStateStrc`, `D2TextWidthStrc`, `D2TextBoxPosStrc`), the gfx state owner, D2Net's `D2Net52BE10Strc`.
  The other padded structures in `Include/` are the records themselves (their padding is their own unknown bytes)
  or file and packet layouts (saves, the character save list, txt records).
- **Views whose users are never called:** the data-table views (`TablesView` in text.cpp, `DataTables` in
  D2Game.h, `TablesPartial` and its records in Unknown_00555C90.cpp), `Monster`, `AiControl`, D2Game.h's
  `D2ServerCallbacks`, Preset.cpp's 00667030 and 00667420 views (D2Common exports nothing calls), IDAStar's bounds
  context, D2Sound's copies of client functions (`ROSTER_*`, `UNITSND_GetLinkFirst`), Storm's field testers
  (`sub_00416A90/00416AB0`), CelCmp's game-data and lock stubs (destructor stubs only).
- **Records with no pointers before the field,** so the same on x64: the views of `D2ConfigStrc` before 0x211
  (`D2CharInfo`), of the items table (`D2ClientStateStrc` = `D2ItemsTxt`), of `D2GfxSettingsStrc` (D3D's
  `WindowOptions`), the D3D vertex colour, the text-table records (`D2SkillsTxt` and the others keep their size).
- **Records the file owns** (the padding is unknown bytes of its own record): item labels, quest panel values,
  sprite cache and tile-compiler records, the queue server's client (`D2QClientStrc`), Storm's file record
  (`FILEREC`), timer tables.
- **File images:** PE and VxD headers, DC6 cells (converted on load since 0016), the legacy save header.
- **Battle.net only** (not reachable in single player or TCP/IP): the message queue, game details, the realm
  reply views. These are listed by the tool and left for when Battle.net is looked at.

Debug-only: the automap's unit-point view (`D2ClientUnitPointStrc`, the tile list drawn by an automap debug mode)
reads a list whose record isn't identified; it is left as it is.
