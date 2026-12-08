# Replays on x64 (PLAN step 6)

The judge for this port (CLAUDE.md): the replay cases (tools/oracle), run once against **stock 1.14d** and once against
the **x64 build**, must print the same lines. docs/REPLAY.md describes the cases and the two runners.

- **Stock 1.14d:** the 32-bit build's `replay_oracle.exe` (tools/oracle, built by x86/build.cmake with `-A Win32`). It maps the user's own Game.exe into its process and
  calls the game's functions at their 1.14d addresses.
- **x64:** `build/replay_engine.exe` (CMake target `replay_engine`, on by default). It links the x64 game as `Game`
  links it (every module whole, the link lists, the patches) and calls the same functions by name.
  `tools/replay/` holds the harness's case code (`cases.cpp`, `entry_points.h`, `engine.cpp`, `compare.py`) with
  two changes: the include paths point at the patched tree, and the `crt` and `eax` cases are left out (they
  measure the 2005 x86 runtime and the x86 `eax` register, which x64 doesn't have). `engine_crash.cpp` reports a
  crash with x64 unwinding.

## Running

    tools/x64_replay.sh ORACLE_EXE GAMEDIR OUTDIR [CASE...]

`ORACLE_EXE` is the 32-bit build's `replay_oracle.exe`. `RUNNER` picks the runner to check: the x64 build's by
default, or the 32-bit port's `replay_engine.exe`, which also runs `crt` and `eax`. `GAMEDIR` holds the user's 1.14d Game.exe and MPQs (d2data,
d2exp, d2sfx, Patch_D2). Each case writes `o_CASE.txt` (stock) and `e_CASE.txt` (x64) in `OUTDIR`, and
`tools/replay/compare.py` names the first differing line. The script exits 1 if any case differs.

## State

With patches 0001–0030, under Wine, against the user's 1.14d install:

| Case | Lines | Result |
|---|---|---|
| `rng` | 2,169 | identical |
| `bitbuf` | 1,993 | identical |
| `startup` | 4,163 | identical |
| `sfile` | 938 | identical |
| `tables` | 1,094 | identical |
| `drlg` | 174,393 | identical |
| `sysinfo` | 2 | identical |
| `drops` | 11,578 | identical |
| `save` | 1,416 | identical |
| `movement` | 3,332 | identical |
| `combat` | 6,082 | identical |
| `skills` | 5,434 | identical |
| `roundtrip` | 465 | identical |
| `video` | 66 | identical |
| `state` | 13,904 | identical (added with F2, docs/REPLAY.md; measured with Iblis Engine's x64 build, this repo's code with the engine's patches, which single player leaves as 1.14d) |

All 15 cases print the same as stock 1.14d.

## What the cases found (patch 0030)

| Case | What differed | Cause |
|---|---|---|
| `drops` | crash freeing the first game | `SUNITPROXY_FreeNpcControl` read the NPC record through 1.14d byte offsets (`NPCREC_FIELD`); on x64 they are mapped to the record's own fields. |
| `drops` | items in Nightmare and Hell had Normal's levels | `CLIENTS_SetGameData` is handed the game record as a client record and clears "client" fields 0x88 and 0x8C, which are the game's client list and count on x86. On x64 those client offsets fall on the game's difficulty, so every game was created as Normal. The game's fields are written by name. |
| `save` | halt in item serialisation | `D2GAME_SAVE_SerializeItem` is declared `__fastcall` with `pGame` and `pPlayer` first, and defined `__stdcall` without them. On x86 the two register arguments are ignored and the stack lines up; on x64 the definition got `pGame` as the item. The x64 declaration forwards the six real arguments. |
| `combat` | stopped after the first kills | `MISSMODE_FillDamageParams`: the same `__fastcall`/`__stdcall` shape, forwarded the same way. |

A scan of the link aliases (`x64/link/link_aliases.cpp`) for declarations with more parameters than their
definitions finds 28 pairs. Most only drop trailing arguments, which x64 passes harmlessly. Three shift their
arguments: the two above and the spinner's `OnLButtonDown`, which reaches `EDITBOX_HandleSpinnerPress`. 0030 also
gives that method an x64 body, and gives its record view (`D2ButtonPairStrc`) the spinner class's x64 layout, with
checks. The other 25 are listed by `tools/x64_alias_args.py`.
