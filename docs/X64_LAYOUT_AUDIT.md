# The x64 layout audit

`tools/x64_layout_audit.py BUILD` looks for one kind of 64-bit bug: two views of one object that agree on x86 and
disagree on x64. The crash depositing gold (x64/patches/0049) was one. ui.cpp made the gold dialog's widgets through
stand-in structs that the link lists join to D2Client's real widget classes. The two were the same size on x86 and 8
bytes apart on x64, so every constructor wrote past its block.

## How it works

clang, in MSVC's ABI, dumps the layout of every record in every translation unit of the x64 build (the flags come from
the build's ninja file). It does this twice, once for x86_64 and once for i686. The tool then reports five kinds of
finding:

| Kind | What it means |
|---|---|
| ALIAS-SIZE | An alias in x64/link/link_aliases.cpp joins two types (a stand-in and the real one: a constructor's class, a parameter, a global). They are the same size on x86 and not on x64, so `new`, arrays and copies through the stand-in get the wrong size. |
| ALIAS-FIELD | The same pair, where a field both have at one x86 offset sits at different x64 offsets. |
| TYPE-SIZE | One type name is laid out at different sizes in different TUs, on x64 only. |
| TYPE-FIELD | The same for a field at a shared x86 offset. |
| ALLOC | An allocation is cast to a struct, and its size (a literal, or a `#define` in the file) is smaller than the struct's x64 size. |

A smaller view is often deliberate: a TU that only reads the leading fields of a struct, or a pointer passed along
without being dereferenced. Every finding needs a look. The run takes about 30 seconds and writes nothing to the tree.
Rerun it after a sync or a new patch.

The script reads the patched tree, so already-fixed findings drop out of a rerun. With 0050 applied, only the cleared
and open items below remain.

## Findings (2026-12-04, Codex ef352f8)

### Fixed: x64/patches/0049, 0050

- **The gold dialog's widgets (0049).** The stand-ins were 16 bytes against the widgets' 24. Every gold dialog
  corrupted Storm's heap.
- **Stat-change messages (0050, D2Game/UNIT/SUnitMsg.cpp).** `SUNITMSG_QueueStatChange` allocated
  `MESSAGE_SIZE` (24) bytes for a message whose last field ends at byte 28 on x64. Every stat change on the server
  wrote 4 bytes past its block: gold, life, experience and the rest. The other messages in that file already used
  `D2_X86_SIZE`; this one was missed because its size was behind a `#define`.
- **The fault handler list at exit (0050, D2Hell/SRC/Fault.cpp).** `TMESSAGESOURCE`, the view of
  `gFaultHandlerList` (a `D2ListStrc`), read the list head's `next` at +8. On x64 `next` is at +16 and +8 is
  `previous`. With an empty list, `previous` points at the head itself, so `FAULT_FreeHandlerList` (an `atexit`
  handler) would free the global as if it were a node.
- **UIWidget in D2Client/Unknown_004BABF0.cpp (0050).** Its field was `int`, while Include/D2ClientUiWidget.h's
  is pointer-sized. Nothing outside the edit box reads the field, so this changed nothing; it keeps the button's view
  the same as the rest.

### Cleared: findings checked and harmless

- **D2CmpTileStrc → D2TileLibraryEntryStrc (Drlg.cpp).** Drlg.cpp only passes the tile pointers along.
- **D2StormSlotListStrc and D2StormSlotArrayStrc (Include/D2CmpCache.h vs D2CMP/D2CmpStormList.h).** The
  header's `int`-array stand-ins are used by no code; CelCmp.cpp has the real ones.
- **D2DrlgTileDataStrc, D2DrlgRoomStrc and D2DrlgStrc in DrlgWarp.cpp.** An earlier patch already padded these
  views to the x64 offsets and checks them.
- **D2StormBigStrc in SBig_00425350.cpp.** A prefix view; the only allocation is in SBig.cpp, at the full size.
- **HANDLER.** Storm's SERR.CPP and SFILE.CPP each have their own list with its own struct.
- **D2CmpLoadDescStrc → AsyncDataLoadFileCallback.** `pData` and `nFileSize` line up (patched earlier).
- **D2GameDataTableStrc → D2StormHashTable00530600Strc.** Already padded (`x64pad` fields).
- **`GAME_ClearGameBlock` (Unknown_0059F440.cpp).** Its `memset` of 0x7A00 bytes from `pUnitList[4]` runs past
  the struct even on x86, but nothing calls it.

### Open: the Direct3D renderer

D2Direct3D is not x64-safe. d3dCore.cpp's `BufferPool` (28 bytes, all `int`s) is the view of D2TexPoolStrc,
D2SubtilePoolStrc and D2FloorPoolStrc, which are 48 bytes on x64. d3dCore.cpp *defines* `gLargePool`,
`gMediumPool` and `gSmallPool` at that size, so the pool initialisers write past them. d3dSprite.cpp also reads
the pools through `gaTexturePools[]`, an x86-stride (0x1C) array retargeted onto those globals, and its
`D2TexturePoolStrc` puts `pEntries` at +24 where the real one has it at +40.

None of this runs under `-sdl`, which draws through D2Gdi. It would run without `-sdl` if the video mode saved by
D2VidTst is Direct3D. Fixing it means giving d3dCore.cpp and d3dSprite.cpp the real pool type, and replacing the
retargeted array with an array of pool pointers.

## Other checks run, nothing found

- **Pointer truncation.** clang's `-Wpointer-to-int-cast`, `-Wint-to-pointer-cast` and `-Wvoid-pointer-to-int-cast`
  give 29 sites. They are offset checks in `typedef char[...]` asserts, small ids carried in pointers (client ids,
  hash keys), and 1.14d's own int-as-`this`/int-as-pointer arguments that the callee does not dereference.
- **`-Wshorten-64-to-32` with pointers.** 129 sites, all differences of two pointers into one buffer, or alignment
  tests.
- **memset/memcpy with literal sizes on structs whose size differs between x86 and x64.** 7 sites: 6 are `_WIN64`
  rebuilds of file images that copy exactly the file's bytes; the last is `GAME_ClearGameBlock`, above.
- **PKWARE work buffers** (`CMP_BUFFER_SIZE`, `EXP_BUFFER_SIZE`). pklib's `static_assert`s check that the x64
  state fits.

## What this cannot see

- **Two views of one object under different type names in different TUs, with no alias between them.** The Storm
  hash tables reconstructed per file are an example (Ignorelist.cpp's `D2StormSlotList0060EDB0Strc` and others).
  These are covered only where a link alias joins their methods.
- **Raw byte offsets in code** (`*(int*)((char*)p + 0x1C)`).
- **TUs clang cannot fully parse.** 46 of 516 have errors (missing includes, `typeid` without `<typeinfo>`). The
  layouts they do produce are used.
