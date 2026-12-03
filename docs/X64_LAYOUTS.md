# Struct copies and their x64 layout

Some files declare their own copy of a shared struct: a partial view, older field names, or a stand-in kept so
the file matches the 1.14d image. On x86 every copy was checked against the image, so it agrees with the shared
struct. On x64 a pointer-wide field moves everything after it, and a copy that wasn't ported reads the wrong field.
The waypoint panel's copy of `D2GfxDataStrc` passed its cel file at x86's offset and crashed every waypoint (0039).

`tools/x64_layouts.py --x86 BUILD32` checks every struct defined more than once with a pointer in some definition.
It lays out each definition with the compiler (`/d1reportAllClassLayout`) for x86 (the 32-bit port's build of
Source/) and for x64 (build/, x64/tree), each in a translation unit that sees it: the copy's own .cpp, or for a
header a .cpp that includes it (from Ninja's dependency log). It then checks each copy against the canonical
definition, the one in Source/Include or else the largest. A copy field at x86 offset O must sit at the x64 offset
where the canonical field at O sits. Fields named unk*, pad* or unused* are padding and skipped, because the named
field after them shows any shift.

The output has three kinds of lines:

- `MISMATCH`: a named field at the wrong x64 offset. This is a bug wherever the copy touches shared memory.
- `size`: the copy is smaller than the canonical on x64 only. This is harmless unless the copy's own size
  allocates, copies or embeds the object.
- "field lists differ": the copy has an `#ifdef _WIN64` layout of its own, which was ported by hand.

Results (Dec 2 2026, through 0041; 68 structs, about a minute with 12 jobs):

| Line | Verdict |
|---|---|
| `D2StormSlotListStrc`, `D2StormSlotArrayStrc`, `D2StormEntryArrayStrc` (D2CMP/D2CmpStormList.h vs Include/D2CmpCache.h) | Include's are opaque int stand-ins, used only in `D2GameHashTableStrc`, which nothing uses. The D2CMP definitions are the real ones. Not a bug. |
| `D2StormListStrc` (D2Hell/Unknown_00517623.cpp) | The copy's `D2StormLinkStrc` is empty, so `tTerminator` sits at 4. It's used only in `sub_00517658_Destroy`, an emitted function nothing calls. Not a bug. |
| size: `D2GameStrc` (Storm/Unknown_00421EA0.cpp), `D2StormBigStrc` (Storm/SOURCE/SBig_00423100.cpp) | The first is declarations only; the second is used only through pointers to its first member. Not bugs. |
| Hand-ported: `D2DrlgLevelStrc`, `D2GfxDataStrc` (0039), `D2ImageHlpStackFrameStrc`, `D2SpritePixelsStrc`, the D2Launch animation tables (0037) | `#ifdef _WIN64` layouts, checked. |

So no struct copy is left reading the wrong field. Run the tool again after a sync that adds or changes copies.
