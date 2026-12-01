# LEGO Rock Raiders (1999, PC) decompilation

Source code reconstructed from the original `LegoRR.exe`, laid out the way the
original game's source was (the `LegoRR` game modules on the `Gods98` engine),
with the functions of each file in the order the original executable has them.
It compiles back to the same machine code as the retail game, function by
function, with the compiler that built it (Visual C++ 5.0).

This repository has **no game files**: no executable, no disc image and no
assets. To build or check anything you need your own copy of the original game.
Compiling it gives you object files to compare; the build scripts link them into a
working `LegoRR.exe`, using bytes from your own copy of the executable (see
"Building the game"). The source alone, without your game, does not make a playable game.

This is a fan project. It is not affiliated with, endorsed by or sponsored by
the LEGO Group or any other rights holder. Please support the original game and
its owners.

## Status

Measured with the steps under "Checking a build" on a fresh copy of this
repository (2026-11-30, a fresh copy built with Visual C++ 5.0 from its disc image); not edited by hand.

| Measure | Value |
|---|---|
| Function bodies in the disc executable | 3,027 |
| Strict matches reported by the comparer (`match`) | 2,721 |
| Identical bytes, a constant checked by content only (`match-data`) | 0 |
| Code differs (`diff`) | 0 |
| No source function compared (`unmapped`) | 306 |

A strict match means identical code bytes with every reference resolved to the
same target in the disc executable. These figures are per function; for the
whole program, see "Building the game" below.

The `unmapped` rows are code the original linked in from Visual C++'s runtime
and import libraries; this repository has no source for them, and the comparer
does not search the compiler's libraries.

## What it would cost at API prices

The decompilation was done with Claude models on a Claude subscription, at the
subscription's flat price: nobody paid the dollar amounts below. They are only what
the same tokens would have cost at Anthropic's API list prices (as of 2026-11-25),
given for scale. Token counts come from the project's session logs; most of the
tokens are prompt-cache reads, which cost a tenth of the normal input price.

| Model | Tokens | Equivalent at API list prices |
|---|---|---|
| Claude Opus | 11.8 billion | $4,141 |
| Claude Fable | 0.95 billion | $561 |
| Claude Sonnet | 0.23 billion | $128 |
| Claude Haiku | 0.05 billion | $131 |
| **Total** | **13.0 billion** | **$4,961** |

Treat this as a lower bound: logs from the early weeks (most of October 2026)
were lost.

## Layout

- `src/LegoRR/`: the game. `src/Gods98/`: the engine it is built on.
  `src/platform/`: the Windows and DirectX declarations they use. `src/common.h`,
  `legacy.h`, `vanilla_c.h` and `resource.h` are shared headers.
  `<Module>.vanilla.c` files hold functions that only plain C (not C++) compiles
  to the original code.
- `scripts/vcmatch/`: the verifier. `translate.py` rewrites the source into a form
  Visual C++ 5.0 accepts, `vcmatch.py` compiles each file, and
  `stock_compare_existing.py` compares every compiled function with the disc
  executable. `vc5_counter_pad.h` and the per-module options in `vcmatch.py` keep
  the compiler's internal symbol numbering where the original build had it.
- `scripts/identical/`: the byte-identical game build. `scripts/freelink/`: the
  free-layout game build for changed code.
- `tables/`: address tables the comparer and the game builds read (function and
  data addresses, sizes and names; no bytes of the game) and `function-list.txt`,
  the function names, addresses and sizes.

## Checking a build

You need Wine, Python 3, 7-Zip, and your own copies of:

- Visual C++ 5.0 (Visual Studio 97, before Service Pack 3), as a disc image. The
  game builds also need `MSVCP50.DLL`, the Visual C++ 5.0 runtime, which its linker
  loads under Wine; `setup-msvc.sh` copies it when your disc has it and otherwise
  tells you to copy it into `tools/msvc/msvc5/BIN/`.
- `bin/LegoRR.exe`, the disc executable. SHA-256 `c3d8ce23f1aa21814950c77e713ec176599506d4e71758cf1cf709525e581e0f`.
- The four Direct3D Retained Mode headers (`d3drm.h`, `d3drmdef.h`, `d3drmobj.h`,
  `d3drmwin.h`) from a DirectX SDK. They are Microsoft's and are not included here.

```bash
scripts/vcmatch/setup-msvc.sh /path/to/your/vc5.iso
export VCMATCH_VC=$PWD/tools/msvc/msvc5
mkdir -p include/d3drm
cp /path/to/d3drm/headers/*.h include/d3drm/
sed -i 's/EXTERN_C __declspec(dllimport) HRESULT STDAPICALLTYPE Direct3DRMCreate/EXTERN_C HRESULT STDAPICALLTYPE Direct3DRMCreate/' include/d3drm/d3drm.h
python3 scripts/vcmatch/vcmatch.py run --compiler msvc
python3 scripts/vcmatch/stock_compare_existing.py
```

The result is `build/vcmatch/stock/results.tsv`, one row per function, compared
with the disc executable, and a summary in `build/vcmatch/stock/summary.txt`.

## Building the game

After the check above, with the same compiler and your `bin/LegoRR.exe`:

```bash
scripts/identical/build.sh
```

This links the compiled objects into `build/LegoRR.exe`, placing every function
and every piece of data at the address it has in the original. Bytes that do not
come from the source here, such as Visual C++'s own runtime library data, the
program's resources (icons, dialogs), the import table and the padding between
sections, are read from your own `bin/LegoRR.exe` while it builds; this repository
does not contain them. At the end the script compares the SHA-256 of the result
with the disc executable's and prints `IDENTICAL to the disc executable` when they
are equal. Equal hashes mean that the source, compiled by the original compiler,
rebuilds the original game exactly: the result is the original `LegoRR.exe`.

## Playing it

The build is only the program. To play, you need the game itself, installed from
your own disc. Make a copy of the installed `LegoRR.exe`, then copy
`build/LegoRR.exe` over it and start the game as usual, on Windows or with Wine.
Like the original, the 1999 code expects the game CD in the drive.

## Changing the code

The identical build has no room for change: every function sits at its original
address, so a function that gets longer or shorter no longer fits. To build the
game from changed source:

```bash
python3 scripts/vcmatch/vcmatch.py run --compiler msvc
scripts/freelink/build.sh
```

This links the same objects the normal way, with the linker choosing where each
function and global goes, into `build/freelink/LegoRR.exe`. Unchanged, it behaves
like the original game, but its bytes differ, because everything sits at different
addresses. Data that the source does not define yet (initial values of some
globals, for example) is again read from your `bin/LegoRR.exe` while it builds.

## Contributing

This repository is the original game only: fixes to names, types and comments
are welcome; changes to the game's behaviour belong in a fork.

- Keep every line where it is. Visual C++ numbers some of its symbols by line, and
  the comparer's tables follow those numbers, so adding or deleting lines in a file
  can break matches in it. Edit lines in place, and use the empty lines already
  in the files when you need room.
- A pull request must not turn any `match` into something weaker. Run the full
  check above before and after your change and compare every row of
  `build/vcmatch/stock/results.tsv`. A change can move how the compiler numbers
  things for every later function in the same file, so check the whole file, not
  just the function you edited.
- Write source, not copies: no `_emit` blocks of the original bytes and no
  assembly pasted from a disassembly.
- Never commit game files, compiler files or anything under `build/vcmatch/`.

The comment above each function, `// <LegoRR.exe @ADDR>`, gives its address in the
disc executable; its row in `build/vcmatch/stock/results.tsv` has the same address.
`// <LegoRR.exe: no separate copy>` marks a function the original compiler inlined
everywhere (or never emitted), so it has no address of its own.

## Credits

This project began from [OpenLRR](https://github.com/trigger-segfault/OpenLRR) by trigger-segfault and uses names and research from [legorockraiders-analysis](https://github.com/trigger-segfault/legorockraiders-analysis).

## Licence

The contributors' own work in this repository is released under the MIT licence;
see [LICENSE](LICENSE). The licence covers that work only. It grants no rights in
LEGO Rock Raiders itself, which belongs to its rights holders, and portions that
remain from earlier reconstructions belong to their authors.

The DirectX headers in `scripts/vcmatch/vc5dx/` are copyright the Wine project
and are under the LGPL, version 2.1 or later; see
[LICENSES/LGPL-2.1.txt](LICENSES/LGPL-2.1.txt). The two `_mingw_*` helper headers
there are public domain, from mingw-w64.
