# Matching guide (Microsoft Visual C++ 7.0 / x86 / Xbox)

How to turn one function's retail code back into C++ that the pinned compiler compiles to the same bytes.

This guide starts short on purpose. It holds the workflow, what the tools tell you, the conventions of a unit
file and the rulings. Compiler idioms go in the "Findings" section at the end, by maintainer PR, and only when a
merged unit proves one. Nothing here is carried over from other compilers.

The addresses and names in the examples are made up.

## The workflow

```sh
.venv/bin/xbx asm --small 20                                # the 20 smallest game functions with no unit yet
.venv/bin/xbx asm 0x0012A340                                # one function's retail disassembly
$EDITOR src/funcs/func_0012A340.cpp                         # write the unit
.venv/bin/xbx match src/funcs/func_0012A340.cpp             # compile and compare; explains what differs
.venv/bin/xbx match --strict src/funcs/func_0012A340.cpp    # the same, by the gate's rules
tools/gate.sh scan && tools/gate.sh match                   # what the judge runs
```

1. Read the disassembly until you can say what the function does, what it takes and what it returns.
2. Write the unit: the types and prototypes it needs, then the one function.
3. Run `xbx match`. Without `--strict` it explains instead of failing early: it tells you the addresses of
   names you have not mapped yet and marks things the gate would refuse.
4. When it says `DIFF`, read the `!` lines, then use `xbx diff` to see the retail code next to yours.
5. When it says `MATCH`, run it once more with `--strict`, then run the gates.

`xbx match` also takes several units, `--all` for every unit of a tier, `--tier nonmatching`, `-q` for one
line per unit and `--no-cache` to compile again when the object is cached. `xbx cc <source> <object> [flags...]`
compiles one file with the pinned compiler, for experiments under `work/`.

### The workbench

For near misses. `xbx help` lists every command.

| Command | What it does |
|---|---|
| `xbx diff ADDR [file]` | diagnoses a unit and shows the retail code next to ours, with the differing lines marked |
| `xbx score ADDR [files...]` | scores source variants of a function (default: the unit in the tree) |
| `xbx try ADDR variants.txt [--start base.cpp]` | scores a file of variants (separated by lines of `=====`) and records them |
| `xbx history ADDR` | shows a function's recorded variants, best first |
| `xbx triage [ADDR...]` | classifies the open functions by what kind of difference is left |
| `xbx exemplars ADDR` | finds matched functions that look like this one |
| `xbx idiom ADDR [file]` | shows where matched code uses an instruction that so far only the retail code has |
| `xbx search ADDR [--time-limit S] [--beam N]` | runs a beam search over source mutators |
| `xbx riders [ADDR...] [--workers N]` | finds open functions that need the body of a function they call (see "Riders"); a hit is a lead, not a unit |
| `xbx names [ADDR...]` | prints the declaration the tree already uses for an address |

A variant is a whole unit file; keep variants under `work/`. Every scored variant gets a line of numbers:

```
0003BEC0 work/func_0003BEC0.cpp size 58  lock    7  dist    4  sem   2  frame +0  first +0x12
  classes: semantic regs   frame retail 0x0 ours 0x0
  retail only: inc R x1
  ours only:   add R, 2 x1
   0028 cmp dword ptr [ecx], eax                       | 0028 cmp dword ptr [ecx], eax
!! 002c inc esi                                        | 002c add esi, 2
```

`dist` is the number of instructions that differ after the two sides are aligned, `sem` the difference with
registers and stack slots ignored (the code does something else), `lock` the instruction-by-instruction count,
`frame` the difference in stack frame size and `first` the offset of the first difference. `MATCH` is the
gate's strict verdict, nothing less. Steer by `dist` and `sem`, not by `lock`: one extra instruction early
shifts every later one. The full description of every command and number is
[docs/WORKBENCH.md](https://github.com/andrewnakas/decompathon-xbox/blob/main/docs/WORKBENCH.md) in the tools'
repository.

Whatever a search or a mutator finds must still pass the rulings below. A variant that matches by a banned
construct is not a match.

## Reading `xbx asm`

The format (an illustration, not a real function):

```
; func_0012A340  52 bytes  game func
0012a340  push    esi
0012a341  mov     esi, ecx
0012a343  mov     eax, dword ptr [esi + 4]
0012a346  push    eax
0012a347  call    0x1ba8a0    ; func_001BA8A0
0012a34c  mov     ecx, dword ptr [0x1efc88]    ; data_001EFC88 (.data)
0012a352  push    0x1c5a10    ; data_001C5A10 (.rdata) "stage%02d"
...
```

| You see | It is | In the unit |
|---|---|---|
| `; func_001BA8A0` on a `call` or `jmp` | a function start in the table | a prototype (or member declaration) named `func_001BA8A0` |
| `; data_001EFC88 (.data)` | a global | `extern T data_001EFC88;` |
| `; data_001C5A10 (.rdata) "text"` | a string constant | the string literal |
| `; data_001C4F00 (.rdata)` with no string | a constant in read-only data: a float or double literal when an x87 instruction loads it, otherwise a table or a vtable | the literal, or what the section below says for vtables |
| `; kernel import #N` | a slot of the kernel import table | the name `config/symbols.csv` gives that slot |
| `; code 0x...` | an address inside a code section that is not a function start | nothing by itself; if it should be a function start, open a `tooling` issue |
| `dd 0x...` lines after the last instruction | the function's switch table | a `switch`; the table is part of the function's bytes |
| `reads eax at entry` in the header line | a `conv` row | see "Functions with a `conv` entry" |
| `game eh` in the header line | an exception-handling stub | no unit; it is matched with the function that registers it (the table's `parent` column) |

## The unit file

```cpp
struct Node {
    unsigned int flags;
    Node *next;

    void func_0012A340(unsigned int mask);
};

extern int data_001EFC88;
void func_001BA8A0(Node *node);

// Calls func_001BA8A0 on every node of the list whose flags meet the mask, and counts them.
void Node::func_0012A340(unsigned int mask)
{
    for (Node *node = this; node; node = node->next) {
        if (node->flags & mask) {
            func_001BA8A0(node);
            data_001EFC88++;
        }
    }
}
```

- The file is `src/funcs/func_0012A340.cpp`: the function's retail address, 8 uppercase hex digits.
- The unit's function is named `func_0012A340`, as a free function or as a member of the class it belongs to.
  Define it out of line: a function defined inside the class body or marked `inline` is refused.
- Every other function or global is declared in the unit and named `func_XXXXXXXX` or `data_XXXXXXXX` after its
  own retail address. The address is read out of the compiler's decorated name
  (`?func_0012A340@Node@@QAEXI@Z`, `_func_0012A340@8`, `?data_001EFC88@@3HA`), so there is nothing else to
  declare.
- The unit is self-contained. The judge copies only unit files, so declare every type and prototype you need in
  the file. You may include only headers already on `main` under `include/`.
- Classes, members, parameters and locals are yours to name. Use real names when the binary gives a reason;
  for fields you do not understand, a padding array (`char unknown_08[0x20];`) keeps the offsets right.
- A comment above the function saying what it does is welcome when you know.

### One address, one decorated name

The decorated name encodes the class, the calling convention, the parameter types and the return type. Across
all units an address may be referenced under only one decorated name, and that is the name its own unit
defines. So the first merged declaration of a function is the contract for everyone after it. The match gate
names the declaration already in the tree:

```
PROBLEM src/funcs/func_0012A340.cpp: 0x1ba8a0 is declared as ?func_001BA8A0@@YAXPAUNode@@@Z here and as ?func_001BA8A0@@YAHPAUNode@@@Z in src/funcs/func_0012B000.cpp: one address, one declaration (use the same class, calling convention and types)
```

Before you declare a callee, search `src/` for its address and copy the declaration you find, class name
included. If that declaration is wrong (the callee's own code proves another signature), say so in the PR and
fix the units that use it together; the owner rule in RULES.md applies to units that are not yours.

Declare game functions with ordinary C++ linkage, so the decorated name carries the whole signature. Library and
runtime functions use the names in `config/symbols.csv`.

## Reading the matcher's output

The format (again an illustration):

```
0012A340 DIFF     52 bytes  ?func_0012A340@Node@@QAEXI@Z  first@+0x1c differing=6
    ! code differs: 2 bytes, first at +0x1c
    ! ?func_0012A340@Node@@QAEXI@Z+0x21: ?func_001BA8A0@@YAXPAUNode@@@Z is 0x1ba8a0, retail refers to 0x1ba9c0
    . +0x30: `cmp eax, 0x20000` holds 0x20000, a number in the image's address range; if it is a number add /* const: 0x20000 */, if it is an address use a symbol
    ? ?helper@@YAXXZ = 0x12b000  (no mapping; retail implies this address)
0 of 1 match
```

The first line of a unit gives its address, `MATCH` or `DIFF`, the size of our function, its decorated name and,
for a `DIFF`, the first differing offset and the number of differing bytes.

- **`!` is a problem.** Any one of them makes the unit a `DIFF`.
- **`.` is a note.** It does not fail the unit in the default mode. Most notes are problems under `--strict`,
  so clear them before you open a PR.
- **`?` is an assumed address.** The name carries no address and nothing maps it, so the matcher assumed the
  address the retail bytes imply and went on. Read the address off the line and rename the declaration
  (`func_0012B000`), or add a `/* sym: */` line if it is a special member or an override. Under `--strict` every `?` is a
  failure.

Compare sizes first. If the sizes differ, the structure is wrong (a missing branch, a wrong loop, a wrong type
width); fix that before you look at registers.

| Message | Meaning | Do |
|---|---|---|
| `code differs: N bytes, first at +0x..` | our instructions are not retail's | `xbx diff` |
| `size: ours is N bytes, retail's function is M` | the function is shorter than retail's, or runs into the next one | fix the structure |
| `size: ours is N bytes, the function table says M` | every byte may equal retail and the table row be short | if the bytes agree, open a `tooling` issue |
| `NAME is 0x.., retail refers to 0x..` | a call, global or member refers to the wrong address | fix the name: the retail address is the one printed last |
| `NAME at 0x.. differs from retail: N of M bytes` | a string, float, table or vtable our object carries is not what retail has there | fix the literal, the table or the slot |
| `NAME is at 0x.. by an earlier reference, retail refers to 0x.. here` | one constant of ours stands for two different retail addresses | they are two different things in retail; write them so |
| `the object defines no function for this unit` | no function is named `func_<address>` | rename it, or add the `/* sym: */` line for a special member or an override |
| `is emitted as an inline copy` | the unit's function is defined in the class body or marked `inline` | define it out of line |
| `a second function rides in this unit` | a helper was not inlined, so it is a real function in retail | declare it as a prototype named after its address |
| `the unit defines a global` / `uninitialised data` / `data it should only declare` | the unit owns data | declare it `extern` as `data_XXXXXXXX` |
| `the unit emits .CRT$...` | a dynamic initialiser or thread-local data | a unit may not have one |
| `unverified code/data in the object` | something in the object is referenced by nothing that was compared | remove it |
| `reads or writes the address 0x.. written as a number` | an address was typed as a number | declare `data_XXXXXXXX` |
| `holds 0x.., a number in the image's address range` | a number that could be an address | add `/* const: */` if it is a number, use the symbol if it is an address |
| `is not a function start in the function table` | a name declared as a function points at no row | check the address; if it really is a function, open a `tooling` issue |
| `is a compiler-made eh stub` | the file is named for an exception-handling row | write the unit for the function it belongs to |
| `has no address (retail implies 0x..)` | (`--strict`) an unmapped name | rename it after that address, or map it |
| `/* sym: NAME */ is not used by the object` / `/* const: 0x.. */ excuses nothing` | (`--strict`) a directive line the unit does not need | remove the line |
| `does not compile` | the compiler's messages follow | fix the C++ |

## Calling conventions: what the code shows

These are Microsoft's documented x86 conventions. Read them off the callee and its call sites.

| The code shows | It is |
|---|---|
| callers remove the arguments after the call (`add esp, N`); the callee ends with a plain `ret` | `__cdecl` |
| the callee reads its arguments from the stack only and ends with `ret N` | `__stdcall`, with N bytes of arguments |
| the callee reads `ecx`, then `edx`, as its first two arguments and removes any others with `ret N` | `__fastcall` |
| the callee uses `ecx` as an object pointer, takes the other arguments on the stack and ends with `ret N` | a member function |
| the callee reads `eax`, `ebx`, `esi` or `edi` before writing it | not a standard convention: a `conv` row |

- A function with no stack arguments ends with a plain `ret` under every convention; look at the registers it
  reads.
- Integers and pointers return in `eax`, 64-bit integers in `edx:eax`, floating point in `st(0)`.
- `ebx`, `esi`, `edi` and `ebp` survive a call; `eax`, `ecx` and `edx` do not.

## Member functions

A function that takes `this` in `ecx` is a member function. This compiler has no `__thiscall` keyword (Microsoft
added it in Visual C++ 2005), so the only way to get the convention is to write a member of a class.

- Declare the class in the unit with the fields the function touches, at their offsets, and the members it calls.
- A callee that is a member function is declared as a member too: `void func_0012B000(int);` inside the class,
  called as `node->func_0012B000(1)`.
- Use the class name other units already use for the same class; it is part of the decorated name. If no unit
  names the class yet, choose a plain name for what the code shows it is.

## Virtual calls

A call through a pointer loaded from the object's first word (`mov eax, dword ptr [ecx]` then
`call dword ptr [eax + 8]`) is a virtual call: here, the slot at offset 8.

- Declare the class with virtual functions in slot order and call the one in that slot. A virtual call refers
  to no symbol, so the slot needs no address.
- Declare virtual functions; do not define them in a unit that is not theirs.
- Check that the offset the code reads the vtable pointer from is where your class puts it.

### Units whose object carries a vtable

A constructor or destructor stores the class's vtable pointer, so its object usually carries the vtable. The
matcher places that vtable at the address the retail code stores and compares it slot by slot: each slot must
resolve to the function the retail table holds there.

So in such a unit every virtual function is declared in slot order and named `func_XXXXXXXX` after the function
in its slot. Run `xbx match` once with any names: the `?` lines give the address each slot implies. Code the
compiler generates for the class (a deleting destructor, for example) is placed and compared in the same way.

#### Folded functions

The linker folds identical functions into one: a bare `ret` can be a dozen different empty virtual functions,
and then fills several slots of one vtable. C++ cannot give two of a class's virtual functions the same name,
so an address the project lists under `[names] folded` in `xbx.toml` may also be written
`func_XXXXXXXX_1`, `func_XXXXXXXX_2`, ... up to `_99`. Each alias is the same address and counts as an address
of its own for the one-declaration rule, so number them in slot order within a class:

```cpp
struct Node {
    virtual ~Node();
    virtual void func_00011C90();       // slot 1
    virtual void func_00011C90_1();     // slot 2: the same folded function
    virtual void func_00011C80(int);    // slot 3
    virtual void func_00011C90_2();     // slot 4
};
```

The evidence for a folded address is one function filling two slots of the same vtable. An alias on an address
that is not listed is refused; ask a maintainer to list it.

#### Overrides

An override keeps the name of the virtual function it overrides, so it cannot carry its own address. Give it
one with a `sym:` line, in its own unit and in every unit whose object carries the class's vtable:

```cpp
/* sym: ?func_00011C90@Derived@@UAEXXZ = 0x000728D0 */
struct Derived : Node {
    virtual ~Derived();
    virtual void func_00011C90();       // overrides Node's slot 1; this one is at 0x728D0
};
```

Only a virtual member function's name may take another address this way. A slot the class does not override
keeps the base's name and address. If one override's code fills the same slot of two unrelated classes, the
linker folded them: the address goes under `[names] folded`, and each class keeps its own override name.

A class that declares no destructor gets an implicit one. When a deleting destructor in the object calls it,
the matcher places and compares it like the deleting destructor; declaring an empty destructor instead adds a
vtable store that retail does not have.

#### Functions retail inlined

Retail sometimes inlined a function into its caller (usually one from the same source file). Write the callee as
an `inline` helper in the caller's unit and call it: the compiler inlines it the same way. The out-of-line copy
it also emits is a COMDAT that nothing refers to, which the linker drops; the matcher notes it and ignores it.
The callee's own unit is still written separately at its own address.

## `/* sym: */`: special members

Constructors, destructors, operators and vtables have decorated names that start with `??` and cannot carry an
address. Map each one the unit refers to, one per line:

```cpp
/* sym: ??0Node@@QAE@XZ = 0x0012A300 */
/* sym: ??1Node@@QAE@XZ = 0x0012A320 */
```

- When the unit's own function is a special member, the file is still named for its address
  (`func_0012A300.cpp`) and carries the `sym:` line that gives its decorated name that address.
- Copy the decorated name from the matcher's output (the `?` line, or the list of functions it prints when it
  finds none named for the unit). Do not compose decorations by hand.
- `sym:` is only for `??` names and for virtual overrides ("Overrides" above). Everything else is named `func_`
  or `data_`.
- The one-name-per-address contract covers these too (folded addresses excepted).

## `/* const: */`: numbers that look like addresses

The image spans `0x10000` to `0x288620`. A 32-bit number in that range that no relocation covers could be an
address someone typed as a number, so the matcher points it out.

- If it is a number (a size, a mask, a count, a colour), add `/* const: 0x20000 */` on a line of its own.
- If it is an address, use the symbol: `data_XXXXXXXX` or `func_XXXXXXXX`.
- A direct read or write of an address written as a number is always refused.

Addresses outside the image (hardware registers, for example) are ordinary numbers and need no directive.

## Strings, floats, switch tables, exception handling

All of these are legal in a unit, because all of them are verified.

- **Strings.** Write the literal. The compiler puts it in the object; the matcher places it at the address the
  retail instruction refers to and compares the bytes. Spell it exactly, escapes included.
- **Floats and doubles.** Write the literal with enough digits to give the same bits. It is placed and compared
  like a string.
- **Switch tables.** Write the `switch`. The table follows the function's instructions and is compared with
  them; every entry must land on the same offset. Never invent a `case` to shape the table (see the rulings).
- **Exception handling.** A function with objects to unwind registers a handler. The handler stub and the
  unwind funclets are the kind `eh` rows of the function table; the compiler generates them with their tables,
  and the matcher places and compares each one. Write the C++ that needs them; never write a unit for an `eh`
  row.

## Functions with a `conv` entry

The `conv` column of `config/functions.csv` lists the registers (`eax ebx esi edi`) a function reads at entry.
No standard convention passes arguments there. A non-empty `conv` means the retail linker's link-time code
generation gave the function a custom calling convention. `xbx asm` prints `reads ... at entry` in its header line.

**Together with all its callers it can match** (owner rulings, 2026-12-17: first for exactly one caller, later
the same day for several). Written as an ordinary `static` function with its callers in the same unit, the
compiler picks the argument registers itself, and they can be retail's:
`func_0014E580` takes its table in `eax`, `func_001509F0` its records in `edi` and `esi`. The conditions:

- Every caller in the whole executable is known: the PR cites the call sites (`xbx callsites 0xADDR`) and
  shows that no data holds a pointer to the function.
- The callee and each caller have their own unit in `src/funcs/` (already, or in the same PR), and each matches
  byte for byte. Every one of these units holds the same source: the callee's body and the bodies of ALL its
  callers, because the compiler picks a static function's registers from every call in view. Each unit gets
  credit for its own function only; the other bodies ride along.
- With several callers, all of them and the callee go in one PR (the 20-unit limit still applies). A chain
  (A calls B, B calls C) follows the same rule at each link.
- The argument registers are the compiler's own choice. No inline assembly, no `__declspec(naked)`, no
  convention keyword and no steering code to get them.

**Otherwise:**

- Skip the function.
- Before you start any function, check the functions it calls (the `calls` column, or `xbx asm` on each). If
  one has a `conv` entry, the call site in your function loads a register for it where a standard convention
  would push an argument, and it will not match either unless that function can be matched as above. Skip it too.
- If you want the C++ on record anyway, write it as equivalent code (the register value becomes an ordinary
  parameter, with a comment saying which register retail uses) and put it in the non-matching tier.
- Never chase a custom convention with inline assembly, `__declspec(naked)` or steering code.

## Not matching yet: `src/nonmatching/`

After about 15 compiles on a small function or 25 on a large one, stop. If your C++ is equivalent, it goes in
`src/nonmatching/func_XXXXXXXX.cpp` with a `/* fuzzy: NN.N */` line. If it is not, keep it under `work/` with
a note on what differs.

```sh
.venv/bin/xbx match --write-fuzzy src/nonmatching/func_0012A340.cpp    # writes the /* fuzzy: */ line
```

The score is the share of instructions that line up with the retail code, from 0 to 100. `xbx match` prints it
for every `DIFF`. It only ranks unfinished work. A score never makes a function count as matched. The match
gate computes it again and rejects a line that differs, and it rejects a non-matching unit that matches: that
one belongs in `src/funcs/`.

Equivalence needs evidence at the instruction level. Every claim that the C++ does what the retail code does
(the address arithmetic, the width of a store, the arguments a callee receives) should be checkable against
the disassembly, and where it is not obvious a comment cites the retail addresses. An exact match is proof. A
higher fuzzy score is not.

## Rulings

These carry over from the earlier Decompathon projects and hold here from the first unit. The scan gate
catches bare expression statements, self-assignments and `do { } while (0)` wrappers. The rest are rules all
the same. Since 2026-12-20 a unit may break them only as a marked fakematch (below).

### The instruction test

A statement whose result is never read is allowed **only if every instruction it produces exists in the retail
function**. Then the original source had it and the compiler kept it. Add a comment citing the retail addresses.

A statement that only steers the compiler is banned: one that emits nothing of its own, or emits instructions
the retail function does not have, and is there to change a register, an order or a stack slot somewhere else.

Ordinary choices of form are not steering: the order of statements, how an expression is split across
statements, the type and scope of a local, the order of operands, `for` or `while`. That is how the original
was written. Each choice must still read as code a programmer would write.

### Banned constructs

- **Bare expression statements**: `count;`, `(void)node->flags;`, `a, b;`. A read that does nothing.
- **Self-assignments**: `x = x;`, `p = (Node *)p;`.
- **Empty branches**: `if (c) { }`, an empty `else { }`, a `case` with no retail evidence.
- **`do { ... } while (0)` wrappers**, and anything used the same way (`if (1) { ... }`, a loop with an
  unconditional `break`): a loop that never loops, written to move code or change a register.
- **Alias temporaries**: a local that only renames another variable (`Node *n2 = node;`, `int count2 = count;`)
  when the retail code keeps no second copy. If the retail code really holds the copy (a second register or a
  stack slot that is written and later read), the copy is real code: write it and cite the instructions.
- **Dead stores and dead initialisations** that the compiler removes, and comma tricks.
- **`volatile` to force a reload or a store.** Declare something `volatile` only when hardware or another
  thread really touches it, and say which in a comment.
- **Per-unit flags as a lever.** The allow-list in `xbx.toml` is the whole list (with `fakematch_cflags` for
  units with a FAKEMATCH note). A flag is a claim about how the
  original source file was compiled; a maintainer adds one only with evidence that the matched neighbours from
  the same source file still match with it.

### Fakematches

Owner ruling, 2026-12-20. Some functions match only when the source steers the compiler, because the retail
build saw code we cannot reconstruct or was built by a slightly different compiler. Other decomp projects
accept such a unit as a marked fakematch, and so does this one. The rules above still say what the honest form
is. A fakematch is the last resort after the honest forms, the permuter and the levers in "Findings" fail.

- Put a `// FAKEMATCH: <why>` comment next to the steering code. It says what the code steers (a register,
  an order, a loop pad, an inline decision) and what retail shows that the honest form misses, with addresses.
  `xbx scan` refuses steering forms in a unit without the note, and refuses a note with no reason.
- Allowed with the note: the banned constructs above, `#pragma auto_inline(off/on)` around a rider,
  `__declspec(noinline)`, and the flags in `fakematch_cflags` (`/Ob1`).
- Never allowed: inline assembly and naked functions (but see the next points), `__emit`, other pragmas, and
  untruthful callee declarations. A wrong declaration is a wrong claim about another function, not a steer.
- Owner ruling, 2026-12-22: retail holds instructions the compiler does not write from C++ in `0x7AF90`,
  `0x14C910`, `0x15F0F0` and `0x15FA20`. Those four units may write them in `__asm`, only the
  instructions `xbx.toml` lists for each under `[rules.assembly]`, and each `__asm` has a `// FAKEMATCH:` note
  right before it. The rest of the function stays C++.
- The same ruling leaves the assembler's filler after the `ret` of `0x14C2B0`, `0x14C620`, `0x14C640` and `0x15FA20` (a `jmp`
  over `lea esp, [esp]` to the next 16-byte boundary) out of the comparison: `jump_filler` in `xbx.toml`. Every
  byte up to the `ret` must match, and any other bytes there are compared as usual.
- Owner ruling, 2026-12-22 (second): two C++ functions call hand-written routines of their own source file, and
  the compiler knew which registers those routines leave alone. `0x15C600` may carry the assembly of `0x15C280`,
  and `0x15A880` that of `0x15A6A0`, `0x15A720` and `0x15A810` (`[rules.assembly_riders]` in `xbx.toml`): each a
  function whose whole body is one `__asm` block, with a `// FAKEMATCH:` note right before it, `0x15C280` naked
  (`naked_riders`). Their bytes are compared with retail like any rider's (the filler after the `ret` of the
  last three as above) and credited to nobody. The two functions themselves stay C++.
- Owner ruling, 2026-12-22 (third): `0x1BB430` may call `_ReadWriteBarrier()`, declared
  `extern "C" void __cdecl _ReadWriteBarrier(void);`. It is an intrinsic of the pinned compiler: it writes no
  instruction and no reference, and memory accesses are not moved over it. Retail loads two pointers before a test
  that the compiler's scheduler always puts first. Each call has a `// FAKEMATCH:` note. No other function may use it
  without a ruling of its own; no gate checks this, so a reviewer has to.
- Prefer the form that is most likely to be the original: a real loop whose exit the optimiser later removed
  over a `do { } while (0)`, a callee kept out of line over a reordered body.
- The unit counts as matched. `xbx report` prints how many matched units carry a note, so the count stays
  visible.

### Signatures are behaviour

A callee's declaration is a statement about the callee: how many arguments it takes, how wide each is, its
calling convention, what it returns and, for a member, its class. Each can be checked against the callee's own
code and its call sites.

- Check the callee first. Before you chase a register or an instruction order in the caller, read the callee's
  code for its real argument count, convention and return value. A missing argument, a bogus `this` or a wrong
  return type shifts everything in the caller.
- Never declare a callee wrongly to steer the caller: a `void` function as `int`, an `int` function as `void`,
  an extra or missing parameter, another convention, another class.
- Parameters are what callers pass. If the retail call sites push an argument, declare it even when the callee
  ignores it, and cite a call site. Never invent a parameter that no caller passes.
- The decorated name makes this a contract: one address, one decorated name, across all units.

### File-static data and riders

Owner rulings, 2026-12-11. Retail was built with link-time code generation from multi-function source files,
so a function can see what its own file defines: data no other file can reach, and the bodies of its
neighbours. Both may be written into a unit, under these conditions. Steering forms are allowed only as a marked fakematch.

**File-static data.** A unit may define `static` data instead of an `extern` declaration (at file scope, or
as a function-local static when one function uses it):

- Retail must show that the data is referenced only by this unit's function, or only by the functions of one
  source file group: functions the evidence ties to one file (contiguous, sharing the same file-only data).
  Then each unit of the group defines its own `static` copy; the matcher places each at the same address.
- The PR cites the evidence: every instruction in the whole executable (all code sections) whose address or
  displacement falls inside the data's bytes, with the function each sits in, and that no data section holds
  a pointer to it. A global reached from another file stays `extern`.
- Keep the name `data_XXXXXXXX`; the matcher checks that the static sits at that address. Uninitialised data
  is compared with retail's zeros; an initialiser must equal retail's bytes there.
- Why it shows in the code: the address of a static whose address is never taken cannot be reached through a
  pointer, so the compiler may move its loads and stores past stores through pointers. When retail does that
  with a global, the global is file-static.

**Riders.** A unit may include the body of a function it calls (a callee from the same source file) when
retail's code shows the caller was compiled seeing the callee (link-time code generation or inlining):

- The rider is named `func_XXXXXXXX` for the callee's address and that function has its own unit in
  `src/funcs/` already (or in the same PR). The rider's code must compile byte-identical to it: the matcher
  places the rider at the callee's address and compares it with retail there, so any difference fails the
  caller's unit.
- The PR cites the callee's matched unit and the `xbx match --strict` note `rides along at 0x...`.
- The caller's unit gets no credit for the rider's bytes; the callee's own unit keeps them.
- When a callee returns a class by value, the compiler can give the returned temporary the slot of a dead argument
  only if it sees that the callee keeps no pointer to it. That takes the whole chain: a rider that only calls
  another function out of sight changes nothing, with the body of that function riding along too the slot is
  retail's (`func_00164C20`, `func_001612B0`, `func_0016EB90`, `func_0016B2D0`). The sign is `lea eax, [ebp+8]` for
  the return slot where ours has a new slot or another argument's.
- A rider is the callee's real source, not a variant written to steer the caller. A body that differs from the
  callee's matched unit is not a rider.
- Check the rider's field types against its own unit. With the wrong type a rider compiles to other code and
  can hide the effect it is there for: in the `func_00092100` family a `float` field was `int` in the caller's
  struct, so the rider called `__ftol2`, which overwrites `ecx`, and the caller then had to reload `this`.

### Case values

An empty `case` is allowed only when the binary pins its value: the table or the compare sequence shows that a
label for exactly that value existed. Never invent a case value the binary does not show.

## Findings

A finding is added here when a merged unit proves it: what the retail code shows and what C++ produces it, with
the unit that proves it.

**Loops, copies and stores**
- `lea edi; mov ecx, 8; xor eax, eax; rep stosd` is a `for` loop that zeroes 8 words. The `memset` intrinsic
  copies `this` to `edx` first and misses (`func_00039F40`).
- Eight unrolled `mov` pairs are eight element-wise assignments; a struct assignment of the same 32 bytes gives
  `rep movsd` (`func_00039F60`).
- The order of constant stores shows in the code: `a = 0; b = 1; c = 0; d = 12; return 1;` stores an immediate
  1, while the order a, c, b, d shares the 1 with the return value (`func_00031450`). `x = 0; y = arg; z = 0;`
  loads the argument first (`func_00038DA0`).
- Walking a list with the parameter itself (`while (first->next) first = first->next;`) gives `je; jmp`; a
  copy local changes the addressing (`func_00011B60`).
- `delete node;` on a class with a virtual destructor inside `while (node)` emits no null check
  (`func_00011B90`).

**Conditions and branches**
- `if (a && b) return 1; return 0;` stays branchy (`func_0003A580`). A single-condition `if (x) return 1;
  return 0;` and every equivalent spelling become `setne`.
- `return p->x == 0;` gives `mov; xor eax, eax; test; sete al` (`func_00012910`).
- The same constant stored in both arms of an if/else is hoisted above the branch and kept in a register
  (`func_001015E0`).
- A dword compare after a mask (`and edx, 7; cmp edx, 7`) where ours compares the byte (`cmp dl, 7`): the value has
  a definition in each arm. `(second ? a : b) >> n & 7` is one value and VC7 narrows its compare; an inline member
  with `if (second) return a >> n & 7; return b >> n & 7;` is not narrowed, and the equal ends of the arms are
  merged (`func_0003E7A0`, `func_0003E8B0`). For `x < 0 ? -x : x` it makes things worse.
- `jb` where ours has `jl` on an up-counter that is also an argument: look at the callee's parameter type. An
  `unsigned int` counter passed to an `int` parameter becomes a down-counter, passed to an `unsigned int` parameter
  it stays an up-counter (`func_0004EAF0`, through the value parameter of `func_000127C0`). A parameter's type is part
  of the name every unit uses for the address, so report it to a maintainer and do not change it in one unit.
- `js`/`jns` after `test eax, eax` is a top-bit test of an unsigned field (`flags & 0x80000000`); `x >= 0` on an
  `int` gives `jl`/`jge` (`func_000B9960`).
- `if (state < 3 && x) state = 3;` on an unsigned field loads 3 once and reuses it for the compare and the store
  (`func_000F44E0`).
- A switch with four cases and no default keeps the unreachable load of a pointer it never set. Guarded by
  `type <= 3` the guard merges with the switch's range test (`func_00039B50`); guarded by `type < 4` both tests
  stay (`func_00039BE0`).
- Only the nested `if (!busy) { if (index < N) { if (h) {...} else {...} } return 1; } return 0;` shape
  matched `func_00025390`; early returns changed the register assignment.
- `cmp 1; je X; cmp 2; jne Y` comes from `if (k == 1) {A} else if (k == 2) {A}` with identical blocks, not from
  `k == 1 || k == 2` (`func_000E8500`, `func_000E8280`, `func_000E08A0`).
- Where retail keeps a short "back out and return" path inline and puts the long path last, a flag set by the
  test gives that order: `int turn = 0; if (cond) turn = 1; if (!turn) { ...; return; } ...` (`func_000D4860`,
  `func_000E24B0`, `func_000D9220`). About 20 spellings with `break`, `goto`, if/else and switch did not.
  The same holds for a compound condition with both arms written out: `bool lifted = a || b; if (lifted) {A} else
  {B}` keeps A inline with its own `ret` and puts B after it, where `if (a || b) {A} else {B}` puts B first
  (`func_00132BC0`).
- `break` to a `return` after the switch and a `return` in the case are different: they decide which of several
  identical `f(); state = 5; return;` tails survives. With `break` in the first such case retail keeps that copy
  inline and the later cases jump back to it (`func_00129180`).
- `if (a && b) {X}` as a function's last test compares memory directly (`cmp [esi+N], ebx`); the nested
  `if (a) { if (b) {X} }` loads the field first (`func_0012F600`).
- A compare that cannot fail (`cmp ecx, ecx; jne`) is a condition the source tests twice: `if (mode >= 3 &&
  (column != 1 || row == 1))` followed by a separate `column == 1` test inside it (`func_00138290`).
- A `goto` to a shared tail gives retail's load, operate, store with one cross-jumped store (`func_000D87E0`).

**Registers and evaluation order**
- An expression repeated in two statements and the same expression named as a local give different register
  assignments (`func_00039E80`).
- `return t[i] ? (o->*t[i])(arg) : 1;` keeps the index in `ecx` and the handler in `edx`; the if/else spelling
  puts both in `edx` (`func_000256C0`).
- `Object *o = (Object *)game->f(7); return o->g(a, b);` finds the object before pushing the arguments; written
  as one expression the arguments are pushed first (`func_000256A0`).
- `int result = 0; p = lookup(); if (p) result = p->f(); return result;` gives `xor esi, esi ... mov eax, esi`
  on the null path and a tail `jmp` on the other (`func_00107AB0`).
- `time = owner->step + time;` gives `fld [owner+N]; fadd [this+M]`: the operand order of a float sum shows
  (`func_000E6980`). Likewise `position.x += velocity.x` and `+= at->x` load in opposite orders
  (`func_000D9220`).
- An array pointer read from an address-taken local struct is reloaded on every pass of a loop; copied to a
  pointer local before the loop it becomes retail's single advancing pointer (`func_000E5EA0`).
- Parentheses that leave the value alone still change the code of float expressions. `x = x - (n * d);` and
  `x -= (n * d);` give one order of loads, stores, pops and `lea`, `x -= n * d;` gives another. The same goes for a
  difference (`level = (1.0f - fade);`, `func_001191D0`), an argument (`f((time + 8.0f))`, `func_000EAFC0`) and a whole
  right-hand side with a call in it (`func_0005EAF0`). It also works the other way: `func_00153A90` needed a pair
  removed. Neighbouring lines often have to change together: in `func_0007F140` (89.9% before) one wrapped product
  closed less than half of the difference, in `func_00082FB0` all nine are wrapped. Try it when only the order differs.
- x87 stack slots follow how often each value is used, not the order of declaration; a separate temporary
  changed them to retail's (`func_00044F00`).
- Quad drawers match when each vertex field repeats its sum inline (`x + w[i]`): the compiler merges the
  repeats into stack temporaries itself, and sums computed into locals first do not match (`func_00120F40`,
  `func_00132290`).
- Equality tests on a field read from memory are not jump-threaded; the same tests on a local copy are
  (`func_00123240`).
- A jump table whose entries land in the middle of blocks comes from cases that fall through into the next
  (`func_000EC990`).
- `!(a < b)` on floats gives `test ah, 5; jnp`, `a >= b` gives `test ah, 1; jne` (`func_000993D0`).
- `if (x) f(k, 1); else f(k, 0);` gives two pushes of constants; `f(k, x ? 1 : 0)` gives `setne`
  (`func_00098100`). The two calls are merged into one: the shared argument work sits before the test and
  only the constant is pushed in the arms. The arm written first falls through: `je; push 1; jmp; push 0` is
  `if (x) f(1); else f(0);` (`func_000585E0`), so retail's `jne; push 0; jmp; push 1` is
  `if (!x) f(0); else f(1);`. A `bool` parameter, `x != 0` and `x ? 1 : 0` all give `setne`.
- VC7 lays out switch case bodies in source order. To check a switch with a jump table, rank its targets by
  address in retail (the `dd` lines `xbx asm` prints) and in our object file and compare the two rank lists in
  table order: a case in a different place has its body in a different place in the source
  (`func_000585E0`, `func_000F9090`), and a whole run shifted by one is a wrong set of case labels
  (`func_00129180`).
- Separate case labels with identical bodies (`case 1: A; break; case 2: A; break;`) are merged into one block
  that both labels reach: a `sub; dec; dec` chain into one block in `func_000585E0`, repeated targets in a jump
  table. Grouped labels (`case 1: case 2: A`) give a range compare instead. A dword table with repeated targets
  therefore means separate labels.
  Retail does not always merge them: in `func_0002F7F0` retail keeps case 3 apart from 11..14 and 5/16 apart
  from 6..10 although the bodies do the same work; ours merges them, and grouped labels do not give retail's
  code either (62.5 -> 45.2). Still open.
- `size = size + (a + b)` keeps retail's order of additions; `size += a + b` is reassociated
  (`func_001063A0`).
- MSVC cross-jumps identical tails only when each arm carries the full copy (`func_000A0610`,
  `func_001045D0`, `func_000F4FF0`).
- A float a loop assigns after a call stays on the x87 stack across passes; taking a pointer to its field
  before the call (`float *distance = &faces[i].distance;`) gives retail's store (`func_000C9860` went from
  lock 144 to 5).
- Before naming the cases of a switch with a byte map, read the whole map (`xbx asm` prints it in rows of
  four, the last row may be short): an empty case shifts every label after it (`func_000BB7B0`).
- MSVC unrolls small constant-count loops completely (2 passes in `func_000B6ED0`, 4 in `func_000A5070`), but
  not every one (`func_000A4D80`). With an `unsigned int` index a 2- or 4-pass loop keeps retail's countdown
  counter in memory; an `int` index gives a pointer compare (`func_000EFFF0`, `func_000DC490`).
- Struct copies written in both arms of an if/else are merged into one shared copy through a pointer
  (`func_000DA3E0`).
- `x * 45.0f * 182.04445f` folds the two constants into one; an inline helper that multiplies by the second
  keeps both `fmul`s (`func_000AFA90`).
- Copies through a walking pointer (`*v = template[i]; ... v++;`) match where indexed `vertex[i]` keeps a
  base register (`func_0005FAF0`).
- Computing a derived pointer before its base (`data = pack + off + 0x10; chunk = pack + off;`) gives retail's
  `lea` and registers (`func_0002E1C0`, `func_0002E4C0`, `func_00033920`).
- An inline helper's argument is evaluated inside the helper's loop; computed into a local first, it is
  evaluated once, as in retail (`func_0004FE50`).
- `return f() != 0;` and `if (f()) return 1; return 0;` place the shared return differently
  (`func_00016DA0`); success returns written out on each path keep retail's duplicated blocks
  (`func_00016A30`).
- The same call or the same tail written out in every switch case (then `break`) and one shared copy after the
  switch merge to the same blocks but give different registers (`func_0012B0A0`, `func_001247F0`).
  This also holds for a switch that only picks a value, or fills a block, before one shared call or run of stores.
  In `func_00159890` each of the eight cases makes its own last call: retail keeps one copy of the call with its
  pushes mixed into that case's stores, and the other cases jump to a shared copy. In `func_00150170` each case
  makes the stores and returns 0 itself; a `break` to one `return 0` after the switch leaves two instructions
  different. Try this first on a switch whose cases differ only in a constant.
- A conditional expression in one of several stores through the same base (`p[3] = x ? 0 : 0xff`) moves the
  loop's strength-reduced base away from that store; an if/else with two stores keeps retail's `+3` pointer as the
  base (`func_0012DFC0`).
- Stack words that are stored but hardly read can be the fields of a small local struct: `func_00127080` keeps
  four words for a `{alpha, red, green, blue}` local although two of the fields live in registers.
- An `unsigned int` outer index with `table[row * 4 + column]` keeps retail's countdown counter in memory; an `int`
  index or walking pointers do not (`func_001387A0`).
- Float literals need the digits that round to retail's bits: `5.5555556f` is one bit off `0x40B1C71C`,
  `5.5555553f` matches (`func_000C55F0`).
- Where retail stores the last word of a struct copy (`a = b;`) several stores later than ours, write the copy
  after the stores retail does first. VC7 still loads the source words and stores the first ones where the
  statement is, and leaves the last store in place (`func_0009AA70`, `func_000836F0`; `func_00090640` 96.8 ->
  97.3, not matching yet).
- A run of element copies written as a loop (`for (k = 0; k < 3; k++) angles[k] = start[k] = ...;`) and the same
  copies unrolled into six statements give different schedules. In `func_000836F0` only the loop put retail's
  `lea edi, &position` in the right place.
- A pointer local to an array element (`Entry *row = &table->entries[entry];`) makes the compiler compute the
  address once and share it. Where retail computes the address again in each if/else arm, write
  `table->entries[entry].x` in each arm (`func_000A0F10` 81.4 -> 94.9 together with its rider, not matching yet).

**Classes**
- A pointer to a member of a class that is only forward-declared takes the 16-byte general form and a thunked
  call. Defining the class first (an empty body is enough) gives the 4-byte form and `call edx`
  (`func_00025700`, `func_00025740`).
- Several functions end in `ret N` and never read `ecx`, but every caller loads `ecx` with an object first: they
  match as member functions that do not use `this` (`func_000C1440`, `func_000C1810`).

**Calls and results**
- A function that keeps one `result` and returns once often sets it first and then tests it: `if (block) result = 0;
  else result = 0x8007000E; if (result >= 0) { ... }`. Joining the two tests (`if (!block) return 0x8007000E;`, or the
  work placed in the first arm) gives another block order (`func_0016B8D0` 76.0, `func_001766D0` 73.7,
  `func_00175F60` 83.9, `func_00166800` 89.8 before the change; all match with it).
- When the only difference left is which of `eax`, `ecx` and `edx` carries each argument of a Direct3D or DirectSound
  library call, put the call in a small inline forwarding helper, as a C++ header's methods do:
  `static inline unsigned long Release(void *object) { return func_00192990(object); }`. The helper's parameters are
  copies, and they move the rotation of the scratch registers (`func_0014D4C0`, `func_0014D5F0`, `func_00156AB0`,
  `func_0016CFF0`, `func_00171B50`). It does not help every such unit.
- A caller that keeps a value in `ecx` (or another scratch register) across a call to an ordinary C function and uses
  it afterwards with no reload was compiled seeing the callee. With the callee's body in the unit as a rider, VC7
  knows which registers the callee leaves alone and keeps the value there. The callee is not always inlined:
  `func_00135800` keeps `this` in `ecx` across `call func_00135710` and matched with that rider. Earlier notes put
  this pattern down to link-time code generation.
- A returned iterator that retail stores in the stack slot of a parameter needs the callee's body in view as a rider,
  with the copy loop written as a helper (`func_0016B5E0` with `func_0016B010`).
- Equal compares of which some are inlined and the last is a call are one function used for all of them: the inliner
  stops when its budget is spent. `func_001509F0` compares four colours through `func_001509D0`; retail has three
  inline copies and one call.
- The inliner spends its budget in source order, so one check used twice can be expanded at the first call and stay a
  call at the second. Retail's `func_0015DCE0` opens with the switches of `func_0015DC20` and then calls it: the source
  is `if (func_0015DC20(format) < 0 || func_0015DC20(source->format) < 0)`. A block at the top of a function that equals
  the body of a function called just below it is the sign.
- The order in which retail loads a static callee's registers shows its parameter order: `func_0015DC70` is
  `(unsigned long bits, int index)`.
- VC7 does not move a store ahead of a load that may alias it. When retail loads `*src`, stores a constant and then
  stores the loaded value, the value existed before the first store: an inline setter taking both values gives that
  (`SetColors` in `func_0015DCE0`).
- A store into a local struct that retail does after the pushes of the next call, right before `call`, while ours
  does it before the loads for the arguments: the struct reached the call through an inline member that takes it
  **by value** (`void insert(iterator where, Value value)`), not by `const Value &`. The copy of a small struct is
  removed, and the compiler then knows the list's loads cannot touch it. `func_00172540` and `func_0016F760` matched
  with that change. A 24-byte struct is copied instead (`func_00177E40`, `func_00175DC0` stay open).
- `sub r, N` where ours has `add r, -N`: the field and every local it passes through are `unsigned` (`func_001746E0`).
- `x->word > 0x40 ? x->word : 0x40` on an `unsigned short` field keeps the 16-bit compare (`func_0016C310`).

### Base/index operand order

With an unscaled index, `[base + index + disp]` and `[index + base + disp]` are the same instruction with the two
registers swapped (a scaled index never swaps). Observed on MSVC 7.0 (objdump order, base first):

| Shape | Order |
|---|---|
| straight line, `p[i]`, both parameters | the first parameter is the base |
| straight line, `p[i]`, both locals | the local assigned later is the base (not declaration order) |
| straight line, local and parameter | the local is the base |
| `s->arr[s->cell]`, straight line | `[cell + s]`: the loaded value is the base |
| the same inside a loop, `s` hoisted | `[s + cell]` |
| loop counter, `p[i]`, `p` a pointer variable | `[i + p]`, for every spelling (`i[p]`, `*(p + i)`, ...) |
| loop counter, `s->arr[i]` | `[s + i + disp]` |
| loop counter, `p = s->arr` hoisted, `p[i]` | `[i + s + disp]` |

In large functions the order at a site does not depend on how the site is written. Observation (lane 3, rounds
54 and 55): it flips with the parity of the number of distinct memory references the function makes before the
index value is defined. A field not accessed anywhere else, a constant kept in `.rdata`, or a field accessed with
a second type each count once; another access to a field already used, locals and temporaries do not, and
references after the definition do not. A `for` loop that zeroes an array and `memset` of it compile to the same
`rep stosd`, but only the loop counts as a reference: that is what matched `func_00121980` (memset) and
`func_00125100` (loop). Open: the rule is not always active. Removing some statements before the site (in
`func_00121980`, emptying case 0, 1, 2, 3 or 11 of its switch, or deleting `scene->alpha += 0.08f`) gives
`[cell + scene]` for either parity, and small models of the same code never flip; what switches the rule on is
not known.

Two honest causes to rule out before any steering (lane 3, round 172):

- **Hoist the pointer at the top of the function.** Retail has `[i + s + disp]` where `s->arr[i]` gives `[s + i + disp]`:
  declare `unsigned char *data = file->data;` before everything else and store through `data[i]`. In `func_0003AB60`
  that one line also fixed four registers and two cached constants (75 -> match). The same line just before the loop
  does nothing in `func_0003A920`.
- **A counter the compiler made.** An `[i + j]` with the wrong base, and the reload order of `i` and `j` with it, when `i`
  steps by 4: the source counter is `group`, and `group * 4` was strength-reduced. The new counter comes after the
  others, which flips the order. `func_0003AED0`: `entries[group * 4 + row][k]` instead of `i += 4` fixed what no form
  of the old loop moved.

### A branch where ours has `setne`

Retail `test eax, eax; je; mov eax, 1; ret; xor eax, eax; ret` for a plain "is it set" method: every ordinary form gives
`setne`. A one-pass `bool` loop round the test, with an empty one-pass `int` loop before a one-pass `return 1`, splits
the blocks and keeps the branch (`func_00034830`, `func_0002BFF0`, FAKEMATCH).

### The same statement in both arms

`if (a == b) return X; return X;` compiles to one `X`, but the uses of `a` and `b` in the test still count when
registers are given out. It turns pairs of scratch registers (`func_0003D2D0`, FAKEMATCH). Try it on the plain source, and
take every other steer out again after a match: both `func_0003D2D0` and `func_0003AB60` needed fewer than the
draft they were found from.

### Stack slot sharing

When retail's frame (`sub esp, N`, or the `mov eax, N` before `__chkstk`) is smaller than ours by the size of
whole locals, look at where the locals are declared. MSVC 7.0 lets two address-taken locals share one stack slot
only under these rules (lane 1, round 99; small models compiled with `xbx cc`):

1. **Disjoint scopes share, function scope never does.** Locals of if/else arms, sequential `{}` blocks, switch
   cases, loop bodies (including a `for` init) and the bodies of inlined functions, parameters included, can take
   the slot of a local whose scope has ended. A local declared at function scope keeps its own slot even when it
   is dead for most of the function. `func_0008F070`: declaring step/up/low/high/moved/floors in the counting
   block and side/foot/back/hit/nearest in the turning block takes the `__chkstk` size from 0x2F20 to retail's
   0x2F08. `func_000214C0`: the value out-parameter that callers ignore is a local of an inline helper around
   `func_0001F340`, and the sampled track's time then takes its slot (frame equal to retail's, 78.6 -> 87.9).
   `func_00088F30`: `hits` and `plane` declared in the sweep loop's body instead of at function scope give
   retail's 0x70 frame (was 0x7C).
   `func_0008B3E0`: the turned +z axis is a local of an inline helper, so the later `offset` vector takes its
   slot, as in retail (frame 0x90 -> 0x84, retail 0x88; 69.8 -> 72.8, not matching yet).
2. **Size.** A later local reuses a freed slot only if it is at least half the slot's size: 4 in 8, 8 in 12,
   20 in 24, 36 or 24 in 48, 48 in 96 share; 20 in 48, 44 in 96, 4 in 32 do not. The types do not matter
   (int arrays, structs and `double` in the two arms of an if/else).
3. **Exception handling turns it off.** In a function with an EH state (a `new` of a class whose constructor is
   out of line, `try`/`catch`, a local with a destructor), no local declared after the first EH construct shares
   a slot, not even identical types in the two arms of an if/else. Blocks lexically before the EH construct still
   share. So in a function with EH a shared slot can only be one variable: `func_001734B0` (new of
   `Object_001E3D30`, retail shares one slot between two values) is parked for this reason.
4. **Slot order** follows the static reference count (more references, lower `esp` offset); ties put scalars
   before aggregates, then order of first use. Declaration order does not decide it.
5. **Over-aligned locals.** A `__declspec(align(32))` local (retail's `and esp, 0xffffffe0`) takes a slot 0x20
   bytes larger than its size, at its place in the rule 4 order. The local sits at the first 32-byte boundary
   inside that slot, and the rest of the slot is left empty. So the 0x20 bytes that no instruction touches show
   which local carries the alignment. If the bytes lie directly above a local, that local is the aligned one.
   If they lie on both sides of it, as 0x10 below and 0x10 above, the local had to move up to a boundary.
   Several locals may sit on 32-byte boundaries by chance, so don't choose the aligned one by its address.
   `func_00015520`: four 16-byte vectors with the gap above `offset` and `way` on a boundary below it. Moving
   the alignment from `way` to `offset` puts `normal` and `offset` at retail's offsets (89.5 -> 95.4). Small
   models (lane 1, round 108): with locals ordered a, b, c, d by reference count, aligning a leaves the gap at
   +0x10..+0x30, aligning c leaves it at +0x30..+0x50, and aligning b splits it (+0x0 and +0x30) to put b at +0x20.

Reusing a dead variable for a second value also gives a shared slot (`func_0009B4E0` reuses `targetPos`), but
only do that when it reads as the same variable; moving a local into the block that uses it is the usual fix.

### Constants kept in registers

Retail often loads a constant once (`mov ebp, 4`, `xor ebx, ebx`) and then stores or compares the register;
ours may use immediates, or the reverse. MSVC 7.0 treats each constant as one web whose definition goes at the
nearest common dominator of its uses, and caches it under these rules (lane 1, round 102; small models compiled
with `xbx cc`):

1. **Use counts.** Stores `[mem] = K` and compares `cmp x, K` count alike, and the type does not matter: an
   `int`, `unsigned`, `long`, `bool` or pointer 0 is one web. Straight-line code with no call between the uses:
   3 uses give a scratch register (`mov ecx, 4`), 2 stay immediates. Across calls (a callee-saved register is
   needed): 5 uses are always cached (all 32 store/compare mixes of five), 3 never, 4 is borderline (some
   orders yes, the same with a trailing call no). In a loop body that makes calls, 3 uses are enough.
2. **Position of the uses.** Uses that sit only in sibling switch cases or else-if arms are never cached,
   however many (6 and 8 cases each doing `state = 4`). One use in a block that dominates them turns the web on:
   the bound check `cmp eax, N` of an N+1-case switch, a compare before the switch, or an assignment in the
   head. Uses inside a single arm are counted normally.
3. **Push arguments** never use the cached register: `push 4` stays an immediate. This is about constant webs
   only: a variable that holds 0 and stays live gives its register to an equal push argument. In
   `func_00161B00`, `result = 0;` before `func_001615F0(count, 0)` gives retail's `xor ebp, ebp; push ebp`, and
   `ebp` goes on to hold `result`.
4. **Named locals** change nothing: `int k = 4;` used in place of the literal is copy-propagated, and the
   counts above apply to its uses.
5. **Zero pinning.** Once 0 is cached, `if (mem)` and `if (mem == 0)` become `cmp x, reg` and count as
   dominating uses, so an early `if (member) return 0;` hoists `xor reg, reg` to the entry and stops
   shrink-wrapping. A test of a call result (`if (f())`) is `test eax, eax` and does not anchor the web, and
   compares with 0 alone never cache 0 (they stay `test`).
6. **Float stores.** Float constants stored to address-taken stack locals are never cached, 0.0f included
   (separate stores, chained `x = y = z = 0`, inline member, default constructor, aggregate init and memset all
   give one immediate per store). Float stores through pointer parameters are cached, and int-typed stores to
   the same locals are too. So retail's `xor ebx, ebx; mov [esp+N], ebx` three times into a float local is not
   a plain float store of zero.

In large functions the constant competes with variables for `ebx`/`ebp`/`esi`/`edi`, and that contest follows
spill decisions more than the constant's own uses. `func_00133450`: writing `badgeColor = alpha | 0xff00;`
before the independent `color = ...` stops ours spilling `hundreds` and caching 0 in `ebp`, and gives retail's
`hundreds` in `ebx`, `tens` in `ebp` and `xor ebx, ebx` for the explicit `hundreds = 0` (68.6 -> 71.5, #614);
reordering the declarations of the same locals changes nothing. When the uses already match retail's in count
and position, try statement order of independent computations before anything else.

### Shrink-wrapped prologues

Retail sometimes pushes only `esi` at the entry, returns early with `pop esi; ret`, and pushes `ebx`/`ebp`/`edi`
later. The reverse also happens: everything is pushed at the entry, and the early exits pop it all. MSVC 7.0
pushes each callee-saved register in the block that dominates its uses if it can, and at the entry if it
cannot. What decides it is where the function returns (lane 1, round 104; small models compiled with
`xbx cc`/`xbx objdis`):

1. Flat early returns at the top (`if (!inner) return 2;`) never block it. The pushes move past them even when
   the rest of the function returns from inside a loop.
2. A nested guard, `if (inner) { ... } return K;` (or `else result = K;`), puts the `K` exit at the end. The
   pushes move past the guard's test only if the guarded block leaves by a single exit. A `return` inside the
   block keeps every register the block uses at the entry, whether it is inside a loop or an inner
   `if (x) return 1;`. So does an early `return` mixed with a result variable.
3. The fix is a result variable and one `return`: else-arms assign the error codes, and loops `break` and test
   the result after the loop. VC7 threads that test, so the error path still gets its own block.
   `func_00161B00` went from 70.4 to a match (#617). The matched `func_00174060` has the same shape.
4. An early test against 0 can also pin the pushes to the entry through a cached zero (rule 5 above).

Not explained yet: in `func_00174CB0`, retail pushes `edi` at the entry although only the third else-if arm uses
it. Ours moves the push into that arm with every shape tried (flat returns, else-if returns, a single result).

#### Return epilogues and merged tails

How many `ret` blocks retail has, and what they load into `eax`, also comes from the shape of the returns
(lane 1, round 106, #620):

1. **One result variable, one `return`.** When every exit assigns the result variable and the function ends in
   its only `return result;`, VC7 threads the later tests (`if (result < 0)`) for the paths that assigned a
   constant and duplicates the epilogue for each of them, with its own `xor eax, eax` or `mov eax, K`
   (`func_001772C0`, `func_0017A3E0`). If any other `return` is left in the function, the constant stays in the
   result's register instead: `xor esi, esi; jmp epilogue` and a single shared `mov eax, esi`. So retail's
   separate `mov eax, K; pop ...; ret` blocks do not mean the source had `return K;`.
2. **Loops.** Leave the loop with `break` and test after it (`if (poll < 0) result = poll;`), not
   `result = poll; break;` inside it. In `func_00161A90` the assignment inside the loop moved `edi`'s push past
   the guard; the test after the loop kept `edi` at the entry and only `ebx` late, as retail does (the matched
   `func_00164530` has the same pattern).
3. **Identical tails merge only if their stores are in the same order.** VC7 cross-jumps two tails into one block
   when they are the same instruction for instruction; the same stores written in a different order stay
   separate. In `func_00166060`, an else-if chain that only assigns the variable, followed once by the common
   stores and the `return`, gave retail's single tail. The reverse also happens: in `func_00021830` an early
   flat `return 1;` is cross-jumped into a later identical `return 1` block that sits after a late push, so the
   early exit loses its own epilogue and the push moves back to the entry (still open).
4. **Call tails merge into the function's own end, not into each other.** VC7 cross-jumps a
   `f(...); return;` arm into the function's final fall-through `f(...); }`, but not into another `return` arm.
   In `func_00082FB0` four identical `func_0007F140(out, move); return;` arms, with the three-wall code as the
   function's last statement, each keep their own call and `pop ...; add esp; ret 8`, as retail does; with the
   same call as the final statement the earlier arms became `jmp`s into it. So retail's repeated
   `call f; pop ...; ret` blocks mean the function does not end in that call; a `return` in each case (not a
   `break` to one shared call after the switch) gives them. In `func_0014EE50` a switch with a `return` per
   case keeps its three calls apart, but the same switch as the function's last statement still has its calls
   merged.

#### Flags, shared tests and locals per scope

Forms that closed large units in lane 1's round 122 (#657, #659, #660, #663):

1. **A flag set in each arm, read once.** When two arms each make their own test and then run the same code,
   write `int found = 0; if (c) { if (a()) { found = 1; } } else if (b()) { found = 1; } if (found) { ... }`.
   VC7 threads the jumps and leaves one `test eax, eax` / `je` shared by both calls. Storing the call's result
   (`found = a();`), a ternary or `&&` / `||` gives `cmp eax, reg` against a register holding 0, or another
   layout (`func_000982B0`, `func_00090640`, `func_000A0F10`, `func_0008B3E0`).
2. **A failing return placed last.** `int blocked = 0; ... blocked = 1; ... if (!blocked) { tail; return 2; }
   return g();` puts the failing path after the common tail (`func_0008FE10`).
3. **One store after the chain.** An if / else-if chain followed by a single `x = 0;` gives retail's copies of
   the tail and its jumps; leaving an arm early with its own `x = 0;` and a `goto` does not (`func_000A0F10`).
4. **A pointer or vector per block.** Locals declared in the block that uses them get retail's stack slots where
   one function-scope local shared by the blocks does not (the contact pointer of each ray in
   `func_0008B3E0`).
5. **Equal vectors side by side are an array.** Several `Vector3` at consecutive offsets in retail's frame, in
   the order they are used, were `points[4]` in `func_0008B3E0` and `ends[3]` in `func_00090640`.
6. **An unsigned flag word.** `unsigned int word = f(); if (word & 0x10) { flag = 1; } else { flag = 0; }` gives
   `movzx; shr 4; and 1` (`func_00098CF0`).
7. **Statements common to both arms move before the branch.** When both arms of an if / else open with the same
   call, VC7 emits it once, ahead of the branch, and tests its result with `test eax, eax` even while a register
   holds 0. In `func_0008D280` (#663) `if (entry) { if (f() && x) ... } else { if (f() && !x) ... }` matches; a
   local holding `f()`'s result before the `if` gives `cmp eax, ebx`.

8. **A statement copied into each arm moves a load earlier.** When retail loads a word (and the vtable) right
   after an earlier store, in a place the single statement before the `if` never gives, write the statement in
   each arm. In `func_00036970` (#748) `object->flags |= 2;` in both arms of `if (owner->unknown_5f8 == 0)` matches;
   the one statement before the `if` leaves the vtable load late in every order.
9. **Hoisted and duplicated stores.** VC7 lifts a store that both arms contain above the branch (even when it is
   not the first statement of the arms), and copies a small statement that follows the if/else into each arm. So
   the same store at the end of each retail arm is usually one store after the `if` in source. In
   `func_0008E5A0` (#750) retail stores +0x118 above the branch and +0x11c and +0xa38 in each arm; the source is
   `if (roll < 10) { value_118 = 1; value_11c = 0xc4; } else { value_118 = 1; value_11c = 0xc5; } value_a38 =
   0x10f;`. Writing `value_118 = 1` after the if/else gave the mirror image (+0xa38 hoisted, +0x118 in the arms). When ours hoists store A and retail keeps it per
   arm, move A after the `if` and write what retail hoisted in each arm.
10. **Search from a draft that fixes the meaning.** For a unit that is down to an order of two `lea` or a
   base/index pair, first fix every semantic difference by hand, then start `xbx search` from that draft rather than
   from the tree unit. `func_00084200` (#749, 3196 bytes) matched that way after several searches from the base form
   found nothing: the order of the `lea` pairs toggled with distinct references (`count_f98 = count_f9c`, `table_c90 =
   table_2a4`, a struct copy in place of `memcpy`), not with operand orders, types or signedness.
11. **A struct built in the argument list is a temporary.** When retail stores the fields of a stack struct only
   after it has loaded the callee's other arguments (the last store may even come after the pushes), the struct
   is a temporary built in the call (`f(x, Value(a, b))`, possibly through a `__forceinline` helper), not a named
   local. VC7 sinks a temporary's stores down to the call; a named local has its address taken, so its stores
   stay ahead of every later load. In `func_001726F0` (#753, lane 3) retail stores `value.first` after loading
   `head` and `head->previous` and `value.second` after the pushes; the match is a `Value(int, int)` constructor
   and `__forceinline insert(where, a, b)` that calls `func_0016E360(where, where->previous, Value(a, b))`.
   Without `__forceinline` the members with int arguments are not inlined. To find candidates, look for
   `mov [esp + N], reg` between a call's first `push` and the `call` whose slot is then passed by address
   (`lea reg, [esp + M]; push reg`). A sweep of the units below 0x100000 (lane 1, round 148) found that shape only
   where ours already has it; the late stores there are callee-save pushes, EH `this` slots or register spills.
12. **Reload order can come from the declarations above the function.** When a unit is down to the order of two
   reloads of spilled values at a join (`mov ebx, [esp+0x10]; mov ebp, [esp+0x14]` the other way round), it may not
   depend on the function body at all. In `func_001192E0` (#759) use counts, inline helpers, loop forms, renames and
   the order of the locals never moved the reloads of `slot` and `this`. Prepending N unused `extern int` lines (a
   test only, never shipped) gave retail's order for 45 of every 64 values of N and ours for the other 19: the
   pattern repeats exactly every 64. Prepended function definitions shift it by about five per function. Structs and
   locals added inside the function do not shift it. So VC7 numbers declarations across the file and takes that
   number modulo 64. The shipped fix only moves existing declarations: `Interface_002589F4` and its global are declared
   just before the function. It is not general: the matched `func_00052D10` and `func_000163D0` (199 values of N),
   six other matched units with join reloads (64 values each), and `func_00019970`, `func_0015C730` and
   `func_0015D9E0` (up to 399) never change with prepended declarations (lane 1, round 152). Test: score the unit with
   1..64 prepended dummy externs. If some counts match, look for a reordering of the declarations already in the file
   that lands in a matching window.

   Narrower than it looks (lane 1, round 153): declarations added between `func_001192E0`'s helper class and the
   function change nothing. The number that matters is the one given to the local of the inline helper `find()`,
   defined earlier in the file, whose value carries `slot` into the join. So the lever applies only when one of the
   reloaded values comes from an inline helper defined above the function. The same probe (0..63 externs at the top,
   before the function, and 0..63 small function definitions) left all 132 other open non-matching units exactly
   flat, so it is not worth running on a unit without that shape. It costs about 0.08 s per compile.
13. **A store through the full path keeps a later load behind it.** VC7's scheduler moves a load through a local
   pointer above earlier stores through the same local at other offsets (they cannot overlap), but not above a store
   written through a different expression, even when CSE puts both in the same register. In `func_00020A90` (#762)
   retail loads `head`'s vptr (hoisted out of `if (first) head->slot5(first, second); else head->slot5(0, 0);`)
   between the `+0x74` and `+0x84` stores; ours loaded it above both. The match writes the first store through the
   path the local came from, `state->items[slot]->head->unknown_74 = 2.0f;`, and keeps `head->unknown_84 = 0x102;`.
   A model (lane 1, round 154) shows the same: with `Item *head = list[slot];`, `head->a = ..; head->b = ..;
   head->call();` loads the vptr before both stores, `list[slot]->a = ..; head->b = ..;` loads it between them. The
   other way round (`head->a = ..; list[slot]->b = ..;`) also reloads `list[slot]`, since the first store might
   have changed it. To find candidates, look for a load (often a vptr) that retail places after one store through
   the same register and before another.

#### Repeated work is an inline member, expanded in each branch

Two or more branches that do the same thing are often one inline member (or file-local helper) called from each of
them. The compiler expands every copy first and merges equal tails afterwards, so the code looks shared, but registers,
stack slots and scheduling come out differently from source that does the work once after the join. When a unit is down
to swapped registers, look for such work before trying declaration orders:

- A step done on arrival, called from the rising and the falling arm, in place of a flag tested after both
  (`func_00118410`: 25 to match; `func_00116440`: a swapped `this` and index, 11 to match).
- A choice with one `return` per answer (`if (f(100) < 50) { return 0x85; } return 0x87;`). The conditional operator,
  `(f(100) >= 50) * 2 + 0x85` and a local that is returned all give other code (`func_0008D040`).
- A block repeated with other arguments (measuring one digit, three times: `func_00110330`, `func_00110B40`). A buffer
  the helper fills stays a local of the caller when retail's frame has only one: as a local of the helper it made the
  frame 4 bytes larger.
- A run of zero stores shared by several functions of a class, called before the copy that retail's stores are
  scheduled behind (`func_0008EAA0`: 39 to match; after the copy it changed nothing).
- Without a helper, the same rule holds for statements: each arm of a merge computes its own length, normal and
  distance (`func_00082FB0`: 124 to 21). The sign is an address formed before the comparison that picks the arm.

It is not a cure-all: it changed nothing where the only difference is the place of one `lea`, `cmp` or `pop`.
