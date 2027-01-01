<picture>
  <source media="(prefers-color-scheme: dark)" srcset="docs/readme/banner-dark.svg">
  <img src="docs/readme/banner-light.svg" alt="World Challenge. Europe, a build of April 2002. A month before the other. With the share of its functions and code matched so far." width="100%">
</picture>

<div align="center">

*A byte-matching decompilation of Sven-Goeran Eriksson's World Challenge*<br>
*(PlayStation 2, Europe): C that the original compiler turns back*<br>
*into the game's own instructions, function by function.*

</div>

<div align="center">

<sub>[status](docs/status.svg) &nbsp;·&nbsp; [what the code revealed](NOTES.md) &nbsp;·&nbsp; [which C gives which code](docs/idioms.md) &nbsp;·&nbsp; [the source rules](AGENTS.md)</sub>

</div>

<br>

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="docs/readme/heading-how-it-works-dark.svg">
  <img src="docs/readme/heading-how-it-works-light.svg" alt="How it works" width="100%">
</picture>

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="docs/readme/how-it-works-dark.svg">
  <img src="docs/readme/how-it-works-light.svg" alt="The source in src/ is compiled again with the original compiler and options, and compared with the original, function by function." width="100%">
</picture>

A byte-matching decompilation of **Sven-Goeran Eriksson's World Challenge** for the PlayStation 2, SLES-50852, in the build of 23 April 2002. Its executable still has the debug info, so types, names, source files and lines are the originals. It is C, and optimised.

**State: finished but for 14 functions.** 1,839 of the 1,853 C functions of the game's own code compile to the original's bytes, 547,048 of 568,928 bytes (96.15 %). Those 14 are nearly right and stand in `notes/open/`, each with what still differs. Five more functions, 676 bytes, are assembly for vector unit 0 in the original. They aren't written.

NOTES.md says how the compiler was found, what the executable holds, which odd forms the source has and why, and what is still open.

<a id="setup"></a>

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="docs/readme/heading-setup-dark.svg">
  <img src="docs/readme/heading-setup-light.svg" alt="Setup" width="100%">
</picture>

1. Put the game's executable, `SLES_508.52`, in `orig/` (4,588,222 bytes). SHA-1: `aa4ab7d4b191f65222d4e47521bc81cfa6e899d2`
2. Unpack these two compilers into folders of their names under one folder in WSL, and enter it as "compilers" in `config/toolchain.json`, or set `HH_COMPILERS` in both Windows and WSL:

   | File | SHA-1 |
   |---|---|
   | `ee-gcc2.9-991111b/lib/gcc-lib/ee/2.9-ee-991111/cc1.exe`, SN's compiler | `401245d4d6e54dd8028ee7e799ca97e3d8de18a1` |
   | `ee-gcc2.9-991111b/ee/bin/as.exe`, its assembler | `ed3d3d82c8f99608cd797a6b47bb0bcaaa8afaf0` |
   | `ee-gcc2.9-991111a/bin/ee-gcc`, Sony's, only as the preprocessor | `df20c0ccd691b54780edfd9c51c836d3b7deb0cc` |

   SN's programs are Windows ones and run through WSL as they are. The scripts are written for Windows; plain Linux isn't tested.
3. `python tools/extract.py`, then `python tools/build.py --types`: all 2,118 layout checks must pass.
4. Build the C tools with the host `gcc` in WSL: `wsl.exe -e make -C tools`. They go to `build/bin/`.
5. `python tools/compare.py` must say `1839 of 1853 functions match (547,048 of 568,928 bytes, 96.15%); 5 more have a body of assembly and are counted apart, 0 of them are written and identical; 3 files count without their lost texts` and end with exit code 0, and `wsl.exe -e build/bin/rules` must report 0 [match] findings.

You need Python 3.9 or later. `pip install capstone` adds instruction text to the listings.

<a id="working-on-a-function"></a>

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="docs/readme/heading-working-dark.svg">
  <img src="docs/readme/heading-working-light.svg" alt="Working on a function" width="100%">
</picture>

```
python tools/show.py GetTextAddr                # instructions with source lines, variables with registers
python tools/show.py a_mn13.c                   # a file's functions, in order
python tools/texts.py GetTextAddr               # the texts that a function, or a file, uses
python tools/compare.py --todo 20               # the smallest functions still to do
python tools/compare.py                         # the gate: build what changed and compare everything
python tools/records.py mfunc.c                 # variables and blocks in the debug info, ours against the original's (no file: all of src/)
```

The C tools run in WSL. From PowerShell, put `wsl.exe -e` in front:

```
build/bin/match GetTextAddr                     # compile, compare, and show what differs by statement (-a: every instruction)
build/bin/match mfunc.c                         # one line for each function in the file
build/bin/draft mfunc.c                         # the variables at the top of a file, with their values
build/bin/near keeper_push                      # near-twins in this game
build/bin/rules                                 # check src/ against the source rules (exit code 1: a [match] rule is broken)
```

- A name that several files have is written with its file: `match a_mn12.c Func_Done`.
- Below a MATCH, `structure:` means that the bytes are right but the records of the lines suggest another form of source.
- `CONSTANTS`, `ORDER`, `VALUE` and `DECLARE` lines are about the constants and variables of a file as a whole. They count.
- To use another source folder: `match -s DIR`; `HH_SRC` for `near` and `rules`; `HH_SRC` and `HH_BUILD` for `compare.py`. `HH_JOBS` limits the parallel jobs.

A function counts as matched when its length and every instruction are identical, every address points at the same function, variable or constant as in the original, and it declares the same static variables. It must also pass the [match] rules (`rules`); until then it stands in `notes/open/`, not in `src/`.

<table>
<tr>
<td>
<details>
<summary><b>The progress map</b></summary>

<img src="docs/status.svg" alt="Progress map" width="780">

<sub>Left: every function in address order; green is matched, yellow-green is open. Right: every source file, sized by its functions, filled from the bottom with its matched share. Grey is assembly in the original, which is counted apart. `python tools/status_chart.py` redraws it from `config/functions.csv` and `notes/open/`. `python tools/progress_report.py FILE` writes an objdiff report for [ByteMatch](https://bytematch.dev); it counts every function, the libraries included.</sub>

<!-- status:figures -->1,839 of 1,853 functions matched (99.24%), 547,048 of 568,928 bytes (96.15%).

<!-- whole:figures -->With the libraries that the program contains: 2,489 of 2,688 functions (92.60%), 662,208 of 734,432 bytes (90.17%). [ByteMatch](https://bytematch.dev/Byrgenwerth-Labs/world-challenge-europe-decomp) shows these.

<!-- linked:figures -->Linked: 63 of 90 files, 228,464 of 569,604 bytes (40.11%), come out of the linker as they are in the original, with their constants and variables. [`config/linked.csv`](config/linked.csv) says why the others don't yet: a function is open, or variables stand in another order. `python tools/link.py --write` repeats it, after `tools/compare.py`. What this project doesn't have is known to the linker only by its address.

</details>
<details>
<summary><b>What is missing</b></summary>

The map and the first line of figures count the code of `src/`: 568,928 of the 744,264 bytes of code in the executable (76%). The rest isn't here:

| What | Functions | Bytes | |
|---|---|---|---|
| Functions of the game that are assembly in the original | 5 | 676 | listed in `config/original_asm.csv` |
| Libraries that come with the tools: Sony's, the C library, GCC's | 110 | 19,472 | part of every PS2 game |
| Without a name: the space between functions, and small pieces of the libraries |  | 4,904 |  |

The programs for the vector units, 4,016 bytes, are here: 1 file in [`vu/`](vu), in the language of Sony's assembler. `python tools/vu.py check orig/SLES_508.52 vu` compares them with the original, and all are identical. The figures don't count them.

More of the program's code is in [`named/`](named), compared by the functions' names alone, because it has no debug info or isn't the studio's: those parts of Sony's libraries, of the C library (newlib) and of GCC's own functions that are solved in one of these projects and have exactly the same instructions here (`named/shared/`). Of its 725 functions 650 match (115,160 bytes), with everything they refer to; 75 still differ. `python tools/named.py` compiles and compares them, and [`config/named.csv`](config/named.csv) lists each with its state. These are first versions; the names of types, members, parameters and of some files are ours. The map doesn't count them; the figures with the libraries do. newlib and GCC's library are other people's work under their own licences: `named/shared/newlib/COPYING.NEWLIB`, `named/shared/newlib/COPYING.GCC` and the heads of the files.

[`config/left_out.csv`](config/left_out.csv) names every function of it.

**Before any code is left out of this project, for whatever reason, the project's owner has to be asked.** That goes for people and for AI agents alike.

</details>
<details>
<summary><b>What counts</b></summary>

1,858 functions, 569,604 bytes, in 97 C files: all of the game's own code, five of them assembly. GCC's library, newlib and Sony's libraries are not among them; `named/` has a part of these (NOTES.md, "What the executable holds").

</details>
<details>
<summary><b>Compiler</b></summary>

| | |
|---|---|
| Compiler | SN Systems ProDG for PS2, `ee-gcc2.9-991111b` (`cc1.exe`), C |
| Assembler | SN's `as.exe` |
| Preprocessor | Sony's `2.9-ee-991111a` |
| Flags | `-O2 -g -G0` for all files, assembler `-g -G0` |

</details>
<details>
<summary><b>Layout</b></summary>

| Path | |
|---|---|
| `src/` | the decompiled C, in the original's folders: `src/` is its `C:\SvenPs2\` |
| `include/types.h`, `functions.h`, `globals.h` | generated from the debug info; don't edit |
| `include/library.h` | what the game uses of other people's libraries: functions, registers and values. Written by hand |
| `include/names.h` | names of ours for numbers that several files use |
| `config/functions.csv`, `headers.csv`, `header_lines.csv`, `variables.csv`, `symbols.csv` | generated by `extract.py` |
| `config/inlines.csv` | which inline function stands on which lines of a header |
| `config/accepted.csv`, `proposed.csv` | places with odd forms: those that are accepted, function by function, and those that wait for a decision |
| `config/lost_texts.csv` | texts of the original whose code is lost, so that `src/` can't have them |
| `config/toolchain.json` | compiler, flags, the original's folder, the encoding |
| `docs/idioms.md` | which C gives which instructions. The first section is about this game |
| `notes/open/` | the best version of each function that isn't in `src/`, `NAME.c` |
| `NOTES.md` | what is known about the game and the compiler, and what is open |
| `AGENTS.md` | the source rules |

</details>
<details>
<summary><b>Is the comparison to be trusted?</b></summary>

There are two comparers, `tools/compare.py` and `build/bin/match`, written apart from each other: they gave the same verdict on each of 1,340 machine-made versions of functions. NOTES.md, "Tests of the tools", has more.

The tools have tests of their own: `bash tools/selftest.sh FOLDER`, in WSL, where FOLDER is that of Hard Hitter Tennis's decompilation, the project they come from. They need that game's executable in its `orig/`, and its compiler, `ee-gcc2.96`, beside this game's.

</details>
<details>
<summary><b>Credits</b></summary>

The tools come from the earlier projects of the same series, Hard Hitter Tennis first.

</details>
<details>
<summary><b>Licence</b></summary>

The project's own work is dedicated to the public domain under [CC0 1.0](LICENSE). That isn't every file: [LICENSE](LICENSE) names what it doesn't cover, among it code and libraries by others, which keep their own licences (some the GNU General Public License), the pictures of this page, and the game itself.

</details>
<details>
<summary><b>Disclaimer</b></summary>

No executable, picture, sound or other file of the game is in this repository, and neither is a compiler. You need your own copy of the game. The texts and tables that stand in the code are here, because the source doesn't match without them. They belong to their owners.
This is an unofficial project, not connected with the game's developer or publishers, or with anybody whose name it uses.

Rights holders who have a concern about this repository can write to the e-mail address on
[the organization's GitHub profile](https://github.com/Byrgenwerth-Labs).

</details>
</td>
</tr>
</table>
