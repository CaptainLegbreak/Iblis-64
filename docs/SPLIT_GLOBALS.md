# Split globals

The source labels every global with its 1.14d address (`int gnFoo; // 0x007A6AD8`, or a `gData_007A6AD8` name).
Where the source defines two variables at one address, 1.14d has one: the code that writes one copy and the code that
reads the other no longer meet. These bugs look like "a button that does nothing" or "a pointer that's always null".
Two of them reached the user first: the help screen's Close button (0042-help-close) and the scroll of identify
crash (0043-cursor-cel, since fixed in Codex).

Codex is fixing them at the source (tools/split_globals.py is in Codex too). At f16449d (#575) it had joined 7: the
cursor cel, the message-record chunk, the urn cluster count, character select's selection, the two expansion flags
and the frame rate. At ef352f8 (#576) it joined inv_0048BC10.cpp and inv_0048DD90.cpp back into inv.cpp, which removes the inventory splits with the files. On the synced source the tool reports 49.

    python3 tools/split_globals.py --x64        # the patched x64 tree (x64/tree/Source)
    python3 tools/split_globals.py Source       # the synced source

It reports:

- **defined N times**: one address, more than one variable. That covers two names, or one `static` name in two
  files. A `static` and an `extern ... = value` of one name in one file are one variable, so they don't count.
- **inside**: an address inside an array of known size defined at a lower address (`gapCursorCels[7]` at
  0x007A6AC0 holds `gpCursorCel` at 0x007A6AD8).

Each line is parsed on its own. Only the build's own branch of an `#ifdef _WIN64` counts. Array sizes come from
literals, `#define`s and enum members; arrays of struct type have no known size, so the inside check skips them.
Exit status is 1 when there's a finding not listed in tools/split_globals_known.txt (one address per line, with a
note), for any that are checked and left as they are.

## The fix: x64/patches/0044-split-globals

0044 joins every split the tool still finds on x64 (53 addresses, 25 files at Codex ef352f8) into one variable under `_WIN64`. The copy
that keeps the definition is the one with an initializer (1.14d's data), else a non-`static` one. A `static` that
keeps the definition becomes global. Each other copy becomes `extern` and a `#define` to the kept name if its name
differs. Where its type differs too (one case: the weather particle array), it's a cast of the kept variable to its
own type. After 0044 the tool reports nothing on x64.

Among the joined copies:

- the inventory, stash, trade and cube panel buttons (`inv.cpp` with `inv_0048BC10.cpp`, 20 flags);
- the weather state (`Gfx.cpp` with `Unknown_00472210.cpp`);
- the view's fade timings (`SCmd.cpp` with `View.cpp`);
- the dialog list (`dialog.cpp`, `text.cpp`, `Monster.cpp`);
- the character-select screen (`CharSel.cpp` with `CharSel_0042E600.cpp`, `MainMenus.cpp`, D2Multi);
- the message-record chunk (`Record.cpp`, where a null copy shadowed the initialized one);
- the urn cluster count in D2Game's `Objects.cpp`, which was 0 instead of 1.14d's 5;
- the help button's pressed frame.

The 32-bit port (removed 2026-12-05) had the same splits: its link list (x86/tools/link_aliases.py) binds references by address but not
static or duplicate definitions. It gets no x64 patches, so it's left as is. The fix belongs in the source
reconstruction.
