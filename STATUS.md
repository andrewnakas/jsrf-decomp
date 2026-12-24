# Status

## 2026-11-19: clean start

| | |
|---|---|
| Target | `default.xbe` verified: sha256 `fd19055756719893c466302809b433b785ecf5732df0441286f3f605f0f3ef9c`, title id `5345000A`, linked 2002-01-28, Xbox SDK libraries version 1.0.4134 |
| Toolchain | Pinned: Microsoft Visual C++ 7.0 (`cl` 13.00.9254) under Wine, with the flags in `xbx.toml`. The compiler's files are recorded by checksum in `toolchain/checksums.sha256`. The `xbx` tools are pinned by commit in `requirements.txt`. |
| Units | 10 matched (`src/funcs/`), 0 non-matching (`src/nonmatching/`): the calibration set below |
| Merging | Steward with five gates (toolcheck, scan, split, match, build). No AI takes part. |

## Function table

`config/functions.csv` lists 9,259 functions. The headline counts 6,997 of them (1,383,124 bytes).

| Owner | Functions | Bytes | Counts toward |
|---|---|---|---|
| `game` | 5,681 (4,680 kind `func`, 1,001 kind `eh`) | 1,203,180 | the headline |
| `engine` | 473 | 67,192 | the headline |
| `musashi` | 843 (693 kind `func`, 150 kind `eh`) | 112,752 | the headline |
| `asm` | 152 | 15,510 | its own category: hand-written assembly |
| `lib:adx` | 429 | 41,908 | the library category |
| `lib:crt` | 264 (262 kind `func`, 2 kind `eh`) | 27,628 | the library category |
| `lib:d3d8` | 275 | 57,181 | the library category |
| `lib:dsound` | 720 | 115,275 | the library category |
| `lib:xapi` | 155 | 25,384 | the library category |
| `lib:xboxkrnl` | 6 | 36 | the library category |
| `lib:xgraphics` | 22 | 18,859 | the library category |
| `lib:xpp` | 239 | 30,607 | the library category |

- Kind `eh` rows are compiler-made exception-handling stubs. They are matched together with the function that
  registers them (the `parent` column) and never get a unit of their own.
- Other compiler-made functions (deleting and implicit destructors, adjustor thunks, special members emitted
  as COMDATs) are placed and proven inside the unit that carries them. `config/covered.csv` lists them so the
  progress report counts them; the match gate refuses the file if it lists one no proven unit carries. A
  maintainer refreshes it with `xbx covers --write`.
- 400 functions (23 of them `game`) have a non-empty `conv`: link-time code generation gave them a custom
  calling convention. Lanes skip them for now (AGENTS.md).

## What is in `.text`

The linker laid `.text` out in the order it took its inputs: the game's own objects, then what it pulled from
libraries. The boundaries below were found from the executable alone (2026-11-19) and three independent signs
agree on them: the code style (function alignment and padding), the order of the data each range uses, and the
order of the exception-handling stubs.

| Range | Owner | Evidence |
|---|---|---|
| `0x11000`–`0x13A570` | `game` | Every function aligned to 16 bytes. The only code that uses the game's own data. |
| `0x13A570`–`0x145560` | `lib:adx` | The only code that refers to the version strings at `0x1DEFD5` and after ("ADXT/XB Ver.7.49", "ADXF/XB Ver.6.21", "CVFS/XB Ver.2.23" and others, built 10 December 2001). It uses none of the game's data and the game uses none of its. |
| `0x145560`–`0x14B774`, `0x182B81`–`0x182C97` | `lib:xapi` | Packed, unaligned code. 90 of the first range's 150 functions call kernel imports directly; no function of the game or of ADX does. Holds the executable's entry point (`0x148023`), which ends up calling the game's `main` at `0x6F9E0`. |
| `0x14B774`–`0x14B7A0`, `0x18694A`–`0x186950` | `lib:dsound`, `lib:xboxkrnl` | One adjustor thunk into the `DSOUND` section and six `jmp [import slot]` thunks. |
| `0x14B7A0`–`0x15FA30`, `0x186950`–`0x186B80` | `engine` | Hand-written x87 and SSE vector and matrix routines, then a Direct3D rendering and resource layer with vtables and data of its own (244 calls into `D3D`, 114 into `DSOUND`). Linked after the platform libraries, so it came from a library, but 500 game functions call into it and it calls two game functions. Nothing in the executable names it. |
| `0x15FA30`–`0x17BF40` (stubs `0x18A380`–`0x18ACA2`) | `musashi` | Class-name strings at `0x1E1824` and after: "MUSASHI.MGameInput8.1", "MUSASHI.MGameSound8", "MUSASHI.MFile2", "MUSASHI.MThread" and others. Self-contained: the game calls it at three addresses and it calls back only `operator new` and `operator delete`. |
| `0x17BF40`–`0x182B81`, `0x186B80`–`0x186BA0` (stubs `0x18ACA2`–`0x18ACC0`) | `lib:crt` | The C++ frame handler, `malloc` and `free` behind `operator new` and `operator delete`, the structured exception handler with its "VC20XC00" mark, the runtime error strings (R6002 to R6028). |
| `0x182C97`–`0x18694A` | `lib:xgraphics` | Two functions that only the `XGRPH` section calls, and the ten functions only they call. |
| `0x186BA0`–`0x18A380` | `game` (stubs) | Exception-handling stubs of game functions, in the order of their parents. |
| `0x18ACC0`–`0x18CB30` | `game` | The dynamic initialisers and the destructors they register, all on game data. |

`engine` and `musashi` stay in the headline because nothing in the executable says they are someone else's
product. Their hand-written assembly routines are owner `asm` since 2026-12-08: a C++ unit cannot
reproduce.

## How the flags were pinned

Ten small functions of different shapes (loops, member functions, a virtual call, floating point, a callback)
were matched by hand, then compiled again under other flag sets. The pinned set is the plainest one that
matches all ten.

| Flags | Matches of 10 |
|---|---|
| `/O2 /GX` (pinned) | 10 |
| `/O2`, `/Ox /GX`, `/O2 /GX /G6`, `/O2 /GX /GF`, `/Ogityb1 /GX` | 10 (the same code: these ten do not tell them apart) |
| `/O2 /GX /Op` | 9 |
| `/O2 /GX /G5` | 7 |
| `/O2 /GX /Gr` | 7 |
| `/O2 /GX /Oy-` | 4 |
| `/O1 /GX` | 1 |

`/GX` is pinned because the executable carries C++ exception-handling tables (1,153 compiler-made stubs); none
of the ten functions has one, so they match with or without it. A function that only matches under another
set is evidence for a per-file flag: see RULES.md.

`/Oy-` is allowed per file (2026-11-20). Four engine functions need it (`0x14DB70`, `0x154420`, `0x159890`, `0x15B240`),
and one game function (`0xC3A60`). Eleven game functions open a frame pointer
(`push ebp; mov ebp, esp`) with no stack alignment, while their neighbours have none. For ten of them the cause was found
on 2026-12-22: a global aligned to 8 or more is in use. The pinned compiler then keeps `ebp` in a function that reads
its parameters, under the pinned flags. `0x14370`, `0x47160`, `0x47230`, `0xA6DC0`, `0xD27F0`, `0xE45D0` and `0xEDC30` all
use the scratch block at `0x231D40`; declared aligned, they match without `/Oy-`, and so do the 11 other matched functions
that use it. `0x23F20`, `0x50690` and `0xA2960` match in the same way with one of their own globals aligned (which one is
inferred). A unit may ask for `/* cflags: /Oy- */` only if it matches with it and not without: try an aligned global first.
`0x3A920` uses the scratch block too and has the frame, but shifted: see below.
(20 other functions open a frame and align the stack, 19 with `and esp, -8` and `0x15520` with `and esp, -32`:
that comes from aligned locals under the pinned flags and needs no per-file flag.)

The project pinned `cl` 13.00.9466 (Visual Studio .NET 2002) until 2026-12-23. Four functions (`0x88550`, `0x88620`,
`0x88F30`, `0x3A920`) each stayed one back-end decision away from retail with it: it writes `n * S - i * S` as
`(n - i) * S`, and it never shifts the frame of a function that uses aligned data. Other builds were then compared:

| Build (`c2.dll`) | The four | Units that matched with 13.00.9466 and do not here |
|---|---|---|
| Windows XP DDK (13.00.9178) | match | 20 |
| Visual Studio .NET Beta 2 (13.00.9254) | match | 1 (`0x131720`; its source was adjusted and matches with both) |
| Windows Server 2003 DDK (13.00.9351) | do not | none of 30 tried |
| Visual Studio .NET 2002 (13.00.9466) | do not | (the old pin) |
| Visual Studio .NET 2002 SP1 (13.00.9955) | do not | none of 60 tried |

13.00.9254 is the only one of these that matches every counted function under the pinned flags, so it is the pin. That it is
the very build the game was compiled with is likely, not proven.

## Known gaps

- Link-time code generation is rare in the game's own code: 33 `game` functions read a register no standard
  calling convention passes arguments in. The per-object compile cannot reproduce those; everything else is in
  reach.
- 84 two-byte rows (75 in `engine`, 9 in hand-written game routines) were short jumps over filler to the next
  routine, the alignment padding of hand-written assembly. Since 2026-11-20 they are listed under `not_starts` and
  belong to the routine before them.
- Some rows inside `lib:xapi` and `lib:crt` are fragments of hand-written routines, and the 8-byte row at
  `0x180498` is the text "VC20XC00". They are library rows and do not affect the headline.
- `config/symbols.csv` holds only the names the compiler itself emits (see `config/README.md`).

## History

| Date | Milestone |
|---|---|
| 2026-11-19 | Project started. Executable verified, compiler pinned, function table generated, Steward and CI configured. 10 calibration units matched by hand. |
| 2026-11-19 | Steward installed and judging; the first pull request merged by itself after all five gates. Progress page live on bytematch.dev. |
| 2026-11-19 | Library code inside `.text` identified from the executable and tagged: the headline went from 8,101 functions to 7,234. Three function-table rows corrected. Runtime names the compiler emits added to `config/symbols.csv`. |
| 2026-12-08 | Hand-written assembly moved out of the headline (owner ruling): 120 functions, 88 from `engine` and 32 from the game's `MMATRIX` section. 118 use SSE or MMX instructions, which the pinned flags never emit; `0x1BA9B0` and `0x1BAC50` have code after `ret` and pass arguments in registers. They are owner `asm`, listed by range in `xbx.toml`. |
| 2026-12-10 | 25 more `engine` functions (555 bytes) moved to owner `asm` under the same ruling: x87 `fpatan`, `fcmov`, `fyl2x`/`f2xm1`/`fscale`, `cmov`, SSE `cvtss2si`, float-to-int by `fistp` into a fixed `.data` slot, `push ebx, esi, edi, ebp`, code after `ret`, and seven 11-byte `jmp; lea esp, [esp+0]; jmp` padding rows. Listed one per function in `xbx.toml`. |
| 2026-12-11 | Owner rulings: a unit may define file-static data and may carry a same-file callee's body (a rider) that compiles to the callee's matched bytes (AGENTS.md, MATCHING_GUIDE "Rulings"). Tools pinned at `075f7ba`, which verifies both; the probe no longer reads `lea ebx, [ebx+0]` padding as an argument, so 12 rows (10 `game`) lose a false `ebx` conv. |
| 2026-12-17 | Owner ruling: a function with register arguments may be matched as a `static` function together with its only caller (AGENTS.md, MATCHING_GUIDE "Rulings"). Tools pinned at `3de3af6`, which adds `xbx riders`; nothing that judges a unit changed. |
| 2026-12-22 | Owner ruling: inline assembly in five functions only, for the instructions the compiler does not write from C++, and the assembler's filler after the `ret` of `0x14C2B0`, `0x14C620` and `0x14C640` is not compared (MATCHING_GUIDE "Fakematches"). Both are listed by address in `xbx.toml`. Tools pinned at `8da0a76`. |
| 2026-12-22 | Second owner ruling on the same point: `0x14C910` may also use `fld`; the filler after the `ret` of `0x15FA20` is not compared; `0x15F630` and `0x154C10` (121 bytes) move to owner `asm`, so the headline is 7,002 functions; the units of `0x15C600` and `0x15A880` may carry the assembly of the hand-written routines they call (`0x15C280`; `0x15A6A0`, `0x15A720`, `0x15A810`), `0x15C280` as a naked function (MATCHING_GUIDE "Fakematches"). Tools pinned at `a7e8b9b`. |
| 2026-12-22 | Third owner ruling: `0x15AB50` and `0x15F3D0` (189 bytes) move to owner `asm`, so the headline is 7,000 functions. Neither was matched. The evidence is how they save registers and where they sit, not an instruction C++ cannot give, so it is not proof (`xbx.toml`). If somebody finds C++ that matches one, it goes back to `engine`. |
| 2026-12-23 | Fourth owner ruling: `0x14C620`, `0x14C640` and `0x1BAA50` (52 bytes) move to owner `asm`, so the headline is 6,997 functions. All three were matched, each with a FAKEMATCH steer. The evidence is an assembler's filler after the `ret`, where compiler code has `0x90`, and instructions the compiler reorders or folds. It is not proof (`xbx.toml`). If somebody finds C++ that matches one without a steer, it goes back. |
