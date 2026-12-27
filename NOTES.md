# What is known about this game

## State

Started on 2026-12-26, finished on 2026-12-27 but for 14 functions. 1,839 of the 1,853 C functions match, 547,048 of 568,928 bytes. Five more functions are assembly in the original (below). `src/` has all 97 files. What stands where:

- the start of the program and its data: `main.c`, `gameinfo.c`, `gfxlib/keyboard.c`, `gamecode/manager3.c`
- the basics: files (`gfxlib/file.c`, `newfile.c`), memory (`gfxlib/memory.c`), the timer (`gfxlib/timerint.c`), pads (`gfxlib/ps2pad.c`), sound (`sound.c`), the texts (`menutext.c`), the saves on the memory card (`disk.c`, `newdisk.c`), the players' figures of a match (`football.c`)
- the film player, all of `intro/`
- all of `menus/`: the menu system (`machine.c`, `exmenu.c`, `menucont.c`), what it needs of the PlayStation 2 (`menups2.c`), the kits (`kittab.c`), and the menus of matches, leagues, cups, the World Cup and its qualifiers, teams, tactics, pads, volume and memory card
- the competitions, all of `complib/`: `league.c`, `cups.c`, `worldcup.c`, `wc_qual.c`
- the way from the menus to a match, `pmw/play.c`
- the match, all of `gamecode/`: its beginning and its end (`ko/initgame.c`, `game.c`), its course (`game_log.c`), what the person with the pad does (`humans.c`), what the players do (`players.c`), the referee and the linesmen (`extras.c`), how players move, pass and shoot (`global98.c`), the goalkeepers (`keepers.c`), the tactics (`tactics.c`), the animations (`animator.c`), what is drawn over the picture (`ko/watch.c`), the cameras (`ko/ps2cam.c`), and the crowd, the nets and the bar with news (`ko/ps2ware.c`)
- the pictures of a match, `ko/`: the players, the ball, their shadows and the panels (`polyman.c`), the stadium with its nets, skid marks and flares (`stadium.c`), the animations (`motions.c`), the replay (`interact.c`), the messages (`panmess.c`), the pads (`ps2input.c`), the camera's matrix (`vu0.c`)

Seven more files have only variables or nothing.

**Open,** each with a note in `notes/open/`; the other functions of their files match:

| function | what differs |
|---|---|
| LogRecord (`menus/m_mn13.c`) | 54 of 333 instructions |
| DoMenuMMN9 (`menus/m_mn9.c`) | 35 of 435 instructions, the two conditions of its loop |
| DropDown_Init (`menus/menucont.c`) | 25 of 110 instructions, a search through a table |
| Func_Pitch_Stuff (`menus/m_mn8.c`) | 57 of 387 instructions, the registers of some addresses |
| ball_deflection (`gamecode/ko4_ball.c`) | 2 of 546 instructions, one register |
| check_proximity (`gamecode/global.c`) | 17 of 37 instructions, the order of three `return` statements |
| SaveDataToCard (`disk.c`) | 21 of 762 instructions; none with 22 unused inline functions in front of it |
| IsTeamCumputerOrHuman (`funcs.c`) | 87 of 91 instructions, the form of its two loops |
| ResetDesignerTeams (`funcs.c`) | 37 of 432 instructions, addresses that are worked out twice |
| ResetADesignerTeam (`funcs.c`) | 43 of 425 instructions, the same |
| PreDisplayPlayer (`ko/polyman.c`) | 38 of 640 instructions, only the places of six addresses on the stack |
| DisplayBallLine (`ko/polyman.c`) | 5 of 317 instructions, the place of one store |
| DisplayFlares (`ko/stadium.c`) | 5 of 416 instructions, only the places of two addresses on the stack |
| BuildDMAChainForObject (`ko/stadium.c`) | 160 of 539 instructions, registers over long stretches |

**Assembly in the original** (`config/original_asm.csv`), counted apart: Anacoluthon, Ignarus, ALifeApart, SilverAndGold and TheModernThings (`ko/vu0.c`), 676 bytes. Each instruction has a source line of its own, the registers of vector unit 0
follow a fixed plan, and the pointers are moved with `addi`, which this compiler never writes. They project and light the points of the models. The source says what each one works out, but doesn't have them.

## What the executable holds

`SLES_508.52` has debug info in the form that GCC writes (stabs within .mdebug): types, functions with parameters and locals, the source line of every instruction, and the names of the source files.

- **The game's own code** is 0x1000C8 to 0x18BF38, without a gap: 97 files, 1,858 functions, 569,604 bytes. They were compiled in two folders, `C:\SvenPs2\` and `C:\Work\SvenPs2\`; `src/` puts them into one. The records of seven files of `intro/` have a temporary name in the place of their own (`C:\WINDOWS\TEMP\cc....i`), so they were compiled from a preprocessed file; `config/functions.csv` has their real names from the records of their lines.

| folder | what | functions |
|---|---|---|
| `menus/` | the menus and what they are drawn with | 734 |
| `gamecode/` | the match | 474 |
| `ko/` | the match's pictures, cameras and pads | 180 |
| none | start, sound, disc, memory card | 163 |
| `complib/` | leagues, cups, the World Cup and its qualifiers | 143 |
| `intro/` | the film player, a sample of Sony's | 94 |
| `gfxlib/` | memory, files, timers, pads | 63 |
| `pmw/` | from the choice of the teams to the match | 7 |

- **Left out:** Sony's libraries, newlib, GCC's library, and a program of 4 KB for vector unit 1 (`.vutext`).
- **Names:** no map or other file with names belongs to the game's release. Everything that the project knows comes from the debug info. Names of ours are marked.
- **The disc isn't here:** `EngTextList`, the texts by number, is filled when the game loads its language, so the source has numbers where the menus name a text.
- **One header with inline functions,** `intro/defs.h`: `DmaAddr` (lines 53 and 54) and `UncAddr` (58 and 59). Their names come from the same sample of Sony's in other games. `IsPtsInRegion` is one of `intro/vibuf.c` itself; Dakar 2 has the same file, and its debug info names it.
- **A header with 22 inline functions,** which isn't known. The number behind the name of a function's static variable (`lightdir.112`) rises by 3 with each function that the compiler reads. In 30 other files these numbers are the original's; in `disk.c`, `intro/fmv.c`, `ko/watch.c`, `menus/a_mn3.c`, `menus/machine.c` and `menus/menups2.c` ours are 66 lower. It is probably one of Sony's.
- **54 names of functions occur in several files,** most of them static functions of the menus (`Func_Done`, `Func_ScrollUp`).

## The compiler

**SN's `ee-gcc2.9-991111b` with SN's `as.exe`, `-O2 -g -G0`,** for every file.

- **Whose:** in the debug info of all 97 files int's limits are written with 44 octal digits. SN's compilers do that; Sony's write fewer, as the libraries in the same executable show.
- **Which:** 1,339 functions from 88 files, written by a machine from the instructions, were compiled without changing them. With `-O2 -G0` and SN's assembler this many had the original's bytes:

| compiler | functions | bytes |
|---|---|---|
| SN 2.9-991111b | 949 | 68,744 |
| Sony 2.9-991111 | 949 | 68,744 |
| Sony 2.9-991111a | 949 | 68,744 |
| 2.9-991111-01 | 946 | 68,320 |
| 2.9-990721 | 875 | 51,880 |
| 2.95.3-136 | 517 | 14,436 |
| 2.95.2-273a | 432 | 9,260 |
| SN 2.95.3-114 | 432 | 9,260 |
| 2.96 | 367 | 5,908 |

  The first three give the same code, so the digits decide between them.
- **Assembler:** with Sony's of 2.9-991111 five functions fewer match (PreDisplayAmbulance, InitCameraView, rcos, rsin, ProcessGameLogic), and none more.
- **Options,** one changed at a time:

| option | functions |
|---|---|
| `-O2 -G0` | 949 |
| `-O2 -G0 -fno-common` | 949 |
| `-O2 -G0 -ffast-math` | 946 (rcos, rsin and find_direction don't) |
| `-O2 -G0 -funroll-loops` | 939 |
| `-O2 -G0 -fno-strict-aliasing` | 938 |
| `-O3 -G0` | 717 |
| `-O2 -G8` | 527 |
| `-O1 -G0` | 290 |

  No instruction of the game uses an address relative to `$gp`, which agrees with `-G0`. `-fno-common` can't be told from its absence.

## Relatives

- **World Manager 2002** (SLES-50794, 30 May 2002), the developer's next game: 371 functions (65,488 bytes) have the same name and the same code there, 618 the same name and other code, and 869 aren't there.
- **The film player** (`intro/`) is Sony's sample, which several other games have as well.

## Accepted forms

`config/accepted.csv` lists them function by function.

1. **Hardware registers** (`uses`), 13 functions of `intro/` and `gfxlib/timerint.c`: the instructions read and write the addresses of the timer, of the DMA channels and of the image processing unit. The source uses Sony's names, from `include/library.h`.
2. **`ExitHandler()`,** two interrupt handlers of `intro/disp.c`: `sync.l; ei` stands at their end, which C can't give. It is Sony's macro for that place.
3. **`SYNC()`,** DrawStadium (`ko/stadium.c`): a lone `sync.l` at 0x131D50 (line 2274), which C can't give. The macro's name is ours.

4. **`volatile InterruptCounter`** (`include/globals.h`): the timer's interrupt handler counts it, and the message boxes wait for it. Without `volatile` 18 of 137 instructions of DoMessageBox differ and 22 of 141 of DoMessageBox2.
5. **`static volatile int LeaveError`** (`menus/machine.c`): Abort waits for it, and its loop loads it again on every pass (0x1173F8 to 0x11740C). Without `volatile` 4 of 58 instructions differ. Nothing in the game sets it; that somebody did in the debugger is a guess.
6. **A value that nobody reads,** ProcessExInput (`menus/exmenu.c`), `Hit = &HotspotList[EXINP_OldSel];`. Proven is that a statement with EXINP_OldSel stood in front of the store of line 3830: its address is loaded for line 3827 (0x1225B4), behind the condition of line 3825, and no other code is left of it. What it did is a guess. Without it 3 of 171 instructions differ; other forms were tried (the assignment without the condition, the condition without the assignment, other conditions, an early return), and none of them matches.
7. **The macro `LIMIT_PERCENT`** (`menus/machine.c`, our name): DoButton keeps its colours between 0 and 100 with it. The code compares as `(x) < 0 ? 0 : (x) > 100 ? 100 : (x)` does; with plain `if`s more than half of the function's 425 instructions differ.
8. **An `if` whose arms nobody reads,** SetupFixtureList (`complib/league.c`). Proven is that NoOfLegs was tested at the top of the loop over the legs: it is loaded at 0x16F19C and 0x16F2D4, and nothing reads it. What the two arms did is a guess. Without the `if` 8 of 283 instructions differ. Simpler forms were tried and don't match: one arm alone, an empty `if`, the same variable in both arms, a conditional expression, a plain assignment, `return`, `break` and `continue`.
9. **A division whose result nobody reads,** SetupFixtureList, line 221: the check of the divisor NoOfTeams (`break 0, 7` at 0x16F2E8) is what is left of it. Without it 4 of 283 instructions differ. What was divided is a guess.
10. **A start value that nobody reads,** SortLeague (`complib/league.c`), `short SortRule = 0;`. Without one, two places on the stack are exchanged, 8 of 189 instructions. Which variable had it is a guess: `Temp` does as well.
11. **A declaration without parameters,** WorldCupSetUp (`complib/worldcup.c`), `byte *GetTextAddr();` inside the loop: the number of the text isn't cut to a `short` in front of the call (0x174498), and the records have a block of its own there. Without it 38 of 175 instructions differ.
12. **Two equal arms,** SetupKickOff (`pmw/play.c`): with and without a challenge the speed of the game is the same. Challenge is loaded for this test at 0x124AA0 (line 11643). With one statement 31 of 692 instructions differ. Init_A_MN3 (`menus/a_mn3.c`) has the same: for one direction of play the pictures don't depend on the toss, but Toss is loaded (0x17ECF4); 14 of 311 without.
13. **`yvball = yvball;`,** post_angle_fine_right and _left (`gamecode/ko4_ball.c`). The compiler drops the assignment. Behind each `xvball = ...` one source line has no code (1277, 1281, 1290), and case 6 is a case of its own with nothing in it. Without the assignments 16 of 37 instructions differ.
14. **A choice whose result nobody reads,** CurlingLogic (`gamecode/global98.c`): `rand() & 3` decides between two values. Without it 22 of 476 instructions differ. The two values are a guess.
15. **A value that nobody reads,** NearestOrdering (`gamecode/global98.c`), `temp = InputType[i];`. The address is worked out on line 1589 and used only at line 1607. Without the statement 242 of 595 instructions differ. What it was is a guess.
16. **A declaration without parameters,** Draw3DMiniScanner (`ko/watch.c`), `void SetViewScreenMatrix();`: the numbers go to the function as `double`, which it doesn't expect. With the prototype 32 of 287 instructions differ.
17. **Functions that no header declares:** `printf`, `CopyTeams`, `DeleteDataFromCard`, `PutInTakeOutWorldCup`, `ClrKtimers`, `FindIdealDirection`, `SetCornerDefence`, `SetNewWall`, `CheckKOEncroachment`, `EndOfHalf`, `DelayFirstDraw`, `CheckHS`, and `VSync` of Sony's library. The original's calls had no declaration in sight. Such a call returns an `int`, and that shows in the registers behind it: with a prototype 7 of 91 instructions of Func_Return (`menus/S_mn10.c`) differ, 6 of 40 of Func_ScrollDn and 6 of 80 of PutTheTeamIn (`menus/a_mn0.c`), 6 of 41 of Func_Continue (`menus/w_mn0.c`), 1 of 271 at each call of DeleteDataFromCard (`menus/s_mn0.c`), and 3 of 546 of ball_deflection. `include/functions.h` has a comment instead of each. `gamecode/players.c` declares FindIdealDirection as a function that returns nothing, though its definition returns a `short`: with `short`, `int` or no declaration 2 of the 103 instructions of player_throwing differ. `menus/a_mn2.c` and `menus/m_mn10.c` declare CopyTeams themselves, because their records have no block for the call. In `menus/a_mn6.c` SelectWorldControls is called in front of its definition (7 of 61 with a prototype). In `gamecode/game_log.c` activate_corner, wait_for_corner and activate_spfk hand an `int` to SetCornerDefence and SetNewWall that nobody cuts to a `short`: with the prototypes 8 of 256, 5 of 202 and 8 of 148 instructions differ. DoMenuMMN9 (`menus/m_mn9.c`, still open) needs DelayFirstDraw without one (74 of 435 instructions against 35). For CheckKOEncroachment, EndOfHalf and CheckHS only the records speak: a block at each call. VSync reads no argument, and its only call, in DelayWithInput (`menus/menucont.c`), gives none.
18. **An angle that nobody reads,** keeper_watching_game (`gamecode/keepers.c`), twice: two directions are compared at 0x152950 and 0x152A74, and nothing uses the result. Without the statements 102 of 1,065 instructions differ, without the part from 128 on 59. What was worked out is a guess.
19. **A division whose result nobody reads,** punching (`gamecode/keepers.c`), `dist = rand() % 7168;`: the check of the divisor is left (0x15462C). Without the statement and its condition 31 of 214 instructions differ, without a variable for it 3. The variable is a guess.
20. **A value that is set twice,** EndOfHalf (`gamecode/global.c`), `game_timer = 0;` on the lines 254 and 263. The store is left of the second, half of the address of the first. Without the first 14 of 134 instructions differ, without the second 18.
21. **A pointer that nobody reads,** `item = &sprite[player];` in keeper_caught, keeper_caught_mid, _low, _backpass_hi, _backpass_mid and _backpass_low (`gamecode/keepers.c`). The address of `sprite` alone is worked out on a line in front of all others (1565 in keeper_caught). Without the statement 29 of 41, 24 of 45 or 30 of 82 instructions differ. That it was the pointer to the goalkeeper is a guess, but most functions of the file begin so.
22. **Functions without a `return` at their end,** Func_GroupCSelectedTeam to Func_GroupHSelectedTeam (`menus/a_mn6.c`): the original has no source line for one, and with `return 0;` 3 of 55 instructions differ. They are marked as mistakes of the original.
23. **A test that is certain,** player_running_to_help (`gamecode/players.c`), `if (game_status == STATUS_GAME_IN_PROGRESS && player == position_swap_table[team][0])` on line 803: the function has returned for every other game_status before. The same line with the same body stands in player_running_to_ball and player_tactical, so it was copied. The original loads the size of a sprite a second time behind it, which a test that vanished explains. Without the first half 13 of 203 instructions differ.
24. **A counter that nobody reads,** referee_is_red (`gamecode/extras.c`): a loop over the team with three tests (0x13E3C8 to 0x13E3F4), and nothing behind them. Without the loop's body 114 of 230 instructions differ. That the players were counted is a guess, and so is the name.
25. **A statement that left no code,** player_kicked (`gamecode/players.c`), in an `else`: the records have a block with a lost local there. Without it 6 of 56 instructions differ, with an empty `else` as well. Which statement it was is a guess.
26. **A division whose result nobody reads,** player_throwing (`gamecode/players.c`): a 3 and its check as a divisor are left on line 1127 (0x160D14 to 0x160D20), and the records have `angle` in the register of the 3. Without it 7 of 103 instructions differ. What was divided is a guess.
27. **`ypos = temp_seconds = ...`,** initialise_game (`ko/initgame.c`): nobody reads temp_seconds, but the records have it in the register of this sum. Without it 23 of 2,679 instructions differ.
28. **A value that nobody reads,** start_game (`gamecode/game_log.c`), `ClokTik = InterruptCounter;` on line 363. The load is there (0x13F17C), into the register that the records give to ClokTik. Without it 28 of 177 instructions differ.
29. **A statement that left no code,** human_running_to_ball (`gamecode/humans.c`), `temp2 = which_way;`. Proven is that a statement in front of line 227 read which_way: both later tests of it (0x14CC7C, 0x14D2C4) work out its address again, though a register is free, and the lines 182 to 186 have no code. Without it 20 of 761 instructions differ. What was done with the value is a guess.
30. **A loop whose result nobody uses,** Start_Game_CloseDown (`gamecode/game_log.c`), line 3521: seven instructions are left, which count to 32 and do nothing (0x145A74). With an empty loop 11 of 198 instructions differ, with a condition alone 4, with a condition and a look into the result of the player's team none. Which condition and which member it was is a guess.
31. **A branch that is never reached,** Func_Save (`menus/m_mn25.c`): the second branch has the condition of the first. A `nop` for the start of a loop is left of it (0x181F24, line 649), behind the jump of line 645, and it has as many lines as the first branch. Without it 2 of 147 instructions differ, with the condition for the qualifiers 63. That its loops go through the groups of the qualifiers is a guess.
32. **`goto TryAgain`,** FirstInitMachine (`menus/menups2.c`): the original jumps from behind the message back to the call (0x11B49C). With a `while` loop 52 of 82 instructions differ.
33. **An `extern` line inside a function** (`extern`), ReturnSecondShirtColourOrFirstShortColourDependingUponShirtDesign (`menus/kittab.c`), `extern long DesignColTallys[][4];`. The original works out the address of the table before the index (0x1132FC to 0x11330C), and the records have a block without a variable around the whole function. With the declaration of `include/globals.h`, which has the number of the designs, 6 of 19 instructions differ.
34. **`volatile` in the film player:** `isCountVblank`, `vblankCount`, `oddeven` and `handler_error` (`intro/disp.c`), which the interrupt handler vblankHandler shares with the program, and the members `write` and `count` of VoBuf (`intro/vobuf.c`). Without the four 20 of 114 instructions of vblankHandler differ and 3 of 18 of startDisplay; each of them is needed. Without `write` or `count` four or five functions of `intro/vobuf.c` differ.
35. **`volatile PollFunctionsValid`** (`gfxlib/timerint.c`): the timer's interrupt handler reads it, and the functions that change its list switch it off meanwhile. Without `volatile` 13 of 37 instructions of InterruptPollFunction differ, and 4 in each of the three others.
36. **`static volatile short ExitExitPrintf`** (`gfxlib/debug.c`), as LeaveError of number 5: ExitPrintf waits for it and loads it again on every pass (0x1096E8 to 0x109700). Without `volatile` 6 of 63 instructions differ. Nothing in the game sets it.
37. **A variable that is always 0,** readMpeg (`intro/fmv.c`), `while (isPaused || (...))`: the loop is entered by a jump to its test, and the test is worked out again on each way there. Without it 38 of 153 instructions differ. The name is a guess: the text of usage() promises a pause.
38. **A start value that nobody reads,** ascii2sjis (`disk.c`), `int sjis_code = 0;`. The original sets `stmp` to 0 twice (0x104674, 0x1046BC), and the second one stays only when another variable was set to 0 in front of it. Without it 4 of 72 instructions differ.
39. **Two equal arms,** IngameSFX (`sound.c`), as in number 12: `match_portion` is loaded for the test, and both ways play the same sound. With one statement 11 of 590 instructions differ.
40. **Two `if`s that are never true,** CrowdEffect (`sound.c`). Proven is that TheTeam was tested: the function saves a register for it and never loads it, and the lines 2005 to 2020 have no code. Without the two 16 of 32 instructions differ. What they do is a guess, after SetUpMinFever (`gamecode/global.c`), which has the same lines in front of it.

41. **Statements behind `exit(0)`,** TransferVagToSPU2Buffer, BlockRemoteCalls, UnblockRemoteCalls, MusicPollFunction (`sound.c`). Proven is that something stood there: the original calls `exit()` with `jal` and has nothing behind it, and with `exit(0)` alone, or a `return` behind it, the call is a jump and 4 of 9 instructions differ. Two texts that no code reads prove part of BlockRemoteCalls. The rest is a guess and marked as one.
42. **`volatile sceDmaChan *dmaGif` and `*dmaVif1`** (`ko/stadium.c`): the DMA controller clears the bit STR when a transfer ends, and the loops that wait for it load it on every pass. Without `volatile` 19 of 266 instructions differ in DisplayShadows, 8 of 398 in DrawPolymen and 17 of 24 in InitChannels, and the same loops in five other functions.

**Texts whose code is lost** (`config/lost_texts.csv`): "STEVE PLEASE NOTE:sizeof(TacticKOBufferT) != sizeof(TacticBufferT)" at 0x29F988, among the texts of SetupKickOff. No code reads it. Both types have the same size, so the compiler left out the code that would have printed it. `src/` doesn't have it, because its place and its form aren't known. Three more are in `ko/watch.c`, "*** BallTexture %d ***", "*** GoalPostStyle %d ***" and "*** NetTexture %d ***" (0x2A1220 to 0x2A1258), among the texts between InitMiscGfxDrawing and NewInGameMenusStartedByStraws9thMarch2002.

Two more are in `ko/`: "deskit prob, using default" at 0x2A0AD0, in front of the table of GetFakeKit's `switch` (`polyman.c`), and the name of a file for the night, "WORLD%dN.PS2;1" at 0x2A0ED8, behind the one that InitStadiumDrawing reads (`stadium.c`).

One is in `menus/menups2.c`, "Price2str(): More than billions passed in ?!?" at 0x29E408, in front of the texts of Price2Str: a message early in that function, behind a test that the compiler could decide by itself.

Calls whose results nothing uses are the original's own and need no form: `strlen()` in SplitTextForLayout, `sceGsGetGParam()` in HourGlass, and distance and direction of the goal in DribbleLogic. FakeBallMove copies six values into locals that the records don't have; without them 63 of its 349 instructions differ.

## Mistakes of the original

- `Init_A_MN2` (menus/a_mn2.c) clears the first name ten times where it means ten names. Nobody sees it, because the names are filled in right behind it.
- `computer_manager_replacement` (gamecode/manager3.c) promises a `short` and returns nothing. Nobody calls it.
- `menus/exmenu.c`: a loop clears the first entry of MenuMetrics twenty times where it means twenty entries. A drop-down menu passes its font as the colour of its font. A function that sets an item's status uses the item's number twice and returns the status of another item.
- `LeagueSetup` (complib/league.c) multiplies by the number of the legs twice, so the list of the fixtures gets too long. Its end stays empty.
- `WhoIsBetterAfterSortRule` (complib/league.c), third rule, the matches of two teams against each other: it adds them up, compares nothing, and returns what happens to be in a register.
- `UpdateLeague` (complib/league.c) has a comma in front of `__FILE__` in a message. Harmless.
- `UpdateCup` (complib/cups.c): when two legs end in a draw, chance decides, even when the penalties have just been played, and overwrites their winner. After a round of 64 teams nobody goes on.
- `GetHomeTeam_Cup` and the functions like it (complib/cups.c) let round 6 and a slot of NoOfFixtures through; both are one too high.
- `CreateFixtureListWorldCup` (complib/worldcup.c) leaves out the last of the 63 fixtures, the final. `ProgressRound_WorldCup` has an empty format where it means `"%s"`, so the teams lose their music for the matches of the cup.
- `complib/wc_qual.c`: `SetUpTheWorldCupFromQualifiers` gives three teams no music, marker and tactic, and hands on what lies on the stack. `ProgressRound_Euro_WCQualifiers` moves the last team to a free place without these three. `GetPlayOffFromSlot` prints the address of the file's name as a number.
- `SetupKickOff` (pmw/play.c), `Func_Replay` and `ReverseGame` (menus/m_mn13.c) give a referee's Vision as Patience, too.
- `Init_M_MN13` (menus/m_mn13.c) doesn't recognise a penalty by player 0 in the list of the scorers.
- The choice of the teams (menus/a_mn0.c, g_mn1.c, m_mn27.c): the list of the chosen teams jumps to its 13th team only when more than 24 are chosen, and never to its 25th, because both tests are the same.
- `Func_Letter` (menus/S_mn10.c) writes one character behind PlayerName when a name has 16 letters.
- `Init_S_MN11` (menus/s_mn11.c) looks up the teams that the player has made in TeamNameTable, too, where they aren't.
- `menus/a_mn4.c`: ten functions test the buttons in `Btns`, which nobody has set. `Func_KeeperSkill1L` changes the goalkeeper of the second team; no table uses it.
- `menus/a_mn6.c`: Func_GroupCSelectedTeam to Func_GroupHSelectedTeam return nothing when neither of their two buttons is pressed.
- `Func_LeftSelect` and `Func_RightSelect` (menus/a_mn20.c) first take the team away from the person and then ask whether it has one, so a choice can't be taken back.
- `menus/g_mn1.c`: for `CheckTeamsHaveBeenEdited` only the last team in the list counts, so the menu can be left without a question. `Init_G_MN1` writes behind PCVar5 and Var12 when more than 32 teams were edited.
- `gamecode/global98.c`: DribbleLogic passes to the opponent who stands in the way instead of the teammate that it has found. One arm of the choice of a new direction takes 64 for 192. FakeBallMove has static variables of its own with the names of the ball's, which stay 0.
- `boundary_checks` (gamecode/ko4_ball.c) puts the left and right edge of the stadium into the ball's `ypos`.
- `smothering` (gamecode/keepers.c) takes the ball from player 0 or 1, because it takes the side of the dive for a player.
- `clear_sprite_actions` (gamecode/global.c) reads an index before it has a value. `ConvertTacticFromManagerToKickoff` (gamecode/tactics.c) reads 16 elements of an array of 11.
- `Draw3DMiniScanner` (ko/watch.c) passes `double` where `float` is expected; nobody calls it. `DrawPopUpBoxCentre` returns nothing for a fade of -1; its caller doesn't look.
- `CheckBias` (gamecode/extras.c) asks whether the referee favours the team whose player is moved just now, not the team that it was asked about.
- `SetUpPlayerFlags` (ko/initgame.c) reads the orders of 16 players of each team from an array of 11.
- `player_celebration` (gamecode/players.c) asks for `sprite_xpos` twice where it means `sprite_ypos`, in ten places. The test is never true, so in the lower half of the pitch the scorer always runs to the left.
- `gamecode/game_log.c`: `activate_corner` lets the players expect the ball at the wrong goal. `activate_substitution_on` compares with directions that joystickold never has, so right and left don't lead back to the choice of the player who comes off. `activate_substitution_off` starts the new tactic with the one from before. `activate_shootout` takes the place in the team for the player when it looks for the last scorer and sets what the winners do. `activate_half` reads one entry behind the end of linetable. `Start_Game_CloseDown` counts down the yellow cards of the second team in challenge 20, though only the first team began with some, so they get to -1.
- `gamecode/humans.c`: `human_dropkicking` passes the team where a function wants the player, so it always looks through the first team. `human_freekick_taking` kicks in the direction of the free kick before. `FindCompPassTarget` writes an angle over another variable.
- `Func_Wind` (menus/m_mn20.c) goes through six strengths of the wind; a match knows four.
- `menus/m_mn8.c`: `TacticUpdate` changes the league's teams in a cup, too. `DoTactic` never shows the number of the chosen player in red.
- `GetTeamFromMouseCoOrds` (menus/m_mn28.c): a bound is too small, so two teams of the semi-finals can't be reached with the mouse. `Init_M_MN10` (menus/m_mn10.c) gives teams that the player has made another team's name in the second leg.
- `menus/menups2.c`: `CheckLoadGraphic` goes back to its start without giving the buffer back when there is no room, and with `flag` set its reading in parts never ends. `Price2Str`, `Price2LongStr` and `Price2Str2` keep the price in a `float` and lose the last digits of one above 16,777,216.
- `Init_S_MN9` (menus/S_mn9.c) writes in front of Var3 while no player is chosen.
- `menus/m_mn25.c`: `Init_M_MN25` takes the group of the qualifiers before it corrects GroupIndex. `Func_Save` asks for the World Cup twice and never for the qualifiers, which get to the last branch.
- `LoadSoundDataFileIntoSRAM` (sound.c) sends the size of the whole file to the sound memory, though its buffer has only half of it. `IngameSFX` works out the volume of sound 40 from a variable without a value. `CrowdEffect` sets the size and the mix of the crowd to 5 each time, so the player's choice does nothing.
- `Football_GetPlayerMatchRecordText` (football.c) reads a record that the function in front of it leaves as it is, because that one is empty.
- `NewDisk_Load` (newdisk.c) hands on a size that has no value yet.
- `gfxlib/file.c`: after three failures `RetryingRead` starts the drive again for ever and never reads again. Two loops ask for the same sectors until the drive refuses. `CDMSeek` reads the first sector of the file, not the one that it was asked for.
- `gfxlib/ps2pad.c` tests the left stick twice, so the right one never gives a direction.
- `LogRecord` (menus/m_mn13.c, still open) compares a defeat with the record win, so that every defeat becomes the record.
- `GetMotionTrans` (`ko/motions.c`) lets motion 352 through, one past the end of both tables.

## Not checked

- Whether the game's files were compiled with `-fno-common`.
- Whether `C:\Work\SvenPs2\` was a second copy of the source with other headers. The types of both agree but for `QWdata`, which `ko/polyman.c` and `ko/stadium.c` declare differently.
- **More calls without a prototype.** Where the compiler has to declare a function by itself, it leaves an empty block in the records. 1,759 of the 1,839 functions have the original's records; most of the others lack such a block. Hiding the prototype gives the original's blocks and the same code for: `EmployButton` in Init_A_MN2, _MN3, _MN4, _MN12, _MN13, _MN15, Init_G_MN0, Init_W_MN0 and Init_M_MN13, `IsItNewMenu` in Init_A_MN5 and Init_M_MN0, `GetEnterInfo` in LeagueMakeOptionsValidForGame and KitPush, `ReverseGame` in Func_Reverse, `GetTextAddr` or `sprintf` in WCQ_EuroSetUp, `ShotKick` or `ShotCurlLogic` in Shot and Shooting, `SetupGoal` or `net` in boundary_checks, `PutInTakeOutEdited` in PutTheTeamIn, `RestoreOriginalTeams` in Func_RestoreTeams, `TakeOutTeamLeague` and `TakeOutTeamCup` in Func_RemoveTeamLeft and _Right. These files had no prototypes for them, others had. The source has them everywhere, because the code doesn't show the difference.
- Why the records of ForcedMovement, AtBallLogic, intelligence_toggle, DrawMiniScannerLine, InitWatch, DoMessageThing, Func_KeeperSkill1R and Func_KeeperSkill2R differ. Each lacks one to three empty blocks. In player_cornerkicking, player_passed, player_leaving, player_keeper_collision, PlayerDiveClear and initialise_game a block is missing, too, probably that of a local; in player_slide_tackle and player_slide_shot the local `skip` has no record, because two locals of ours do its work. In Func_HotspotFunction (`menus/s_mn0.c`) a local of ours has the register that the records give to `Slot`.
- The records of wait_for_foul (`gamecode/game_log.c`) fit when the two calls of SetNewWall stand without braces; the source has them, as everywhere. FirstInitGameEnvironment, LastDestroyGameEnvironment and UpdateMatchDisplay (`ko/ps2ware.c`), Init_S_MN8, Init_M_SndOpt, Func_Back (`menus/s_mn8.c`), GoodbyeFromM_MN20 and DoMainMenu lack blocks, probably of calls without a prototype. GfxGen_DrawGraphic, CheckLoadGraphic, SearchGraphicFile, Price2Str2 and ReadIconSequence have other locals or blocks than ours.
- LoadMusicVags, ChangeMusicVolume, ChangeBellVol and PlayMenuBeep (`sound.c`), six functions of `football.c`, GetNextMem (`gfxlib/memory.c`), NewDisk_CheckItemList, NewDisk_ItemSearch and NewDisk_Load (`newdisk.c`) lack one to three empty blocks; InitCardAccess (`disk.c`) and CheckTeamHasBeenEdited (`funcs.c`) have one or two too many. In setImageTag (`intro/disp.c`) and audioDecSendToIOP (`intro/audiodec.c`) a local of ours stands elsewhere or has no record.
- What the empty blocks in ProcessMenu, InitDisplayAnim and HourGlass were, and the local of ours in SplitTextForLayout (`StringEnd`), which the records don't have.
- What the empty blocks in InitPlayerGifs, GetFakeKit (`ko/polyman.c`), GetMissingControllersMessage (`ko/ps2input.c`) and CreateSkidObj (`ko/stadium.c`) were.
- InterpolateAngle and InterpolatePosition (`ko/polyman.c`) are names of ours for two inline functions. The records have their parameters and results, but no name.

## Tests of the tools

- **Two comparers:** `tools/compare.py` and `build/bin/match` gave the same verdict on each of 1,340 machine-made functions, of which 999 match.
- **Planted mistakes:** `tools/tests/planted.sh` changes one thing at a time in a copy of the project and looks for the right message: 60 cases, all as expected. They cover assembly, code that gives nothing, registers, `volatile`, the order of functions and tables, addresses in two halves, texts, tables and variables.
- **Random mistakes:** `build/bin/mutate -n 1 -r 20261226` changed one number, name, operator or text in the machine-made functions that match, one at a time: 738 changes, and `match` noticed every one.
- **`tools/selftest.sh`:** the examples of the project that the tools come from. 248 planted findings of the rule checker and those of the comparer come out as expected (exit code 0).
