# What GCC makes of C, and how to read it back

For writing and repairing functions: which C gives which instructions.

**The first section is about this game.** The others come from other games: they tell how to read the code, not what may stand in `src/`. AGENTS.md has this game's rules.

## Found in this game (SN's 2.9-991111b, -O2)

Each with a function that shows it.

### Conditions and results

- **`if (bad) { ...; return a; } return b;` against `if (good) { return b; } ...; return a;`:** the same code but for one instruction. When the original loads the upper half of an address twice, once behind a
  jump and once again in front of the code that needs it, the test for the bad case came first (GetTextAddr).
- **`if (x == 0) { return 0; }` gives `return x`:** the compiler returns the register that it has just tested. `return Btns & 8;` behind `if ((Btns & 8) == 0)` is `return 0;` (Func_GroupCSelectedTeam).
- **`x == 0 ? 0 : f(x)` in a `return`** and two `return` statements differ in where the first value is loaded.

- **`c = a < b ? p : q;`** stores once behind the two arms, `if` and `else` store twice (ActOnDDMInternal).
- **`x = x + 20 < 0 ? 0 : x + 20 > 100 ? 100 : x + 20;`** compares again and again, and `x` is set once: a macro around an expression with the variable itself (DoButton, LIMIT_PERCENT).
- **The comparisons of a `switch`** come from its groups of labels. Two groups with the same body, each with its own `break`, aren't one group (GetVarsFromMI, `case 66:`).

- **The same statements in both arms of an `if`,** which the compiler has put together: two different values go into one test, or an address is kept over the place where the two ways meet. Written once behind the `if`, or with a flag, other
  registers come out (ProcessFixtureList_WC, 23 of 157 instructions).
- **`if (x) { ... } else { break; }` at the top of a loop** isn't `if (!x) { break; }` with the rest behind it: with the second the compiler puts a copy of the test in front of the loop (CreateCupFixtures, 71 of 97).
- **`if (f(x) > y)` and `if (y < f(x))`** differ in where the address of `y` is worked out: behind the call when the call stands first (ProcessFixtureList_WCQ, 87 of 167).
- **`if (found) { ...; break; }`** and a flag that is tested behind the loop differ in what is kept around the calls (SetupFixtureList, 183 of 283).

- **`else if (a) { x = 1; } else if (b) { x = 1; }`** and `else if (a || b)` can exchange two saved registers in the whole function (Init_M_MN27).
- **`j function` at the end, or `jal function` and the end of the function behind it:** the compiler jumps only when nothing else of the function follows. An early `return;` for the opposite condition gives `jal`, one `if` around the last statements gives `j` (clearing, OM9CheckCards).

### Loops

- **A search loop that begins with what is known already:** `for (j = 0; j < 12; j++) { x = Table[11 - j]; if (x != NONE) { break; } }` behind `x = Table[11]; if (x == NONE)`. The compiler leaves out the first round, which only repeats what it knows, and
  the count stands in front of the load. It isn't `do { } while` (Init_G_MN1, Init_M_MN27, Init_A_MN0).
- **A counter that is raised on a line of its own:** a `for` without its third part, or a second counter (WCQ_CreateFixtureListEuro, Init_A_MN0).
- **A jump from behind a message back to the call that failed,** and no address of the later texts in a register: a label and `goto`. Every kind of loop keeps those addresses (FirstInitMachine, 52 of 82).
- **A loop that counts down with `addiu -1` and `bgez`** though its counter is a `short`: `for (i = 0; i < N; i++)` that the compiler has turned round (VR_Init, 59 of 270).
- **A loop that is entered by a jump to its test, with the test worked out again on each way there:** its condition has a part in front that is always false, such as `while (isPaused || (...))` with a local
  that nothing sets (readMpeg, 38 of 153).
- **`p = &Table[i];` inside a loop** though `i` never changes: the address stands on the loop's own line (FindClosestToGrid, 52 of 89 with it in front).

### Variables and addresses

- **A global that is copied to a local** has its address on the source line of the copy, and the value is used from the local later. The records don't have such locals (FakeBallMove, 63 of 349).
- **An address that is worked out on a line of its own and used only much later:** a statement read it there, and nobody uses the result (NearestOrdering).
- **A constant in a register, multiplied with `mult`,** where the compiler would shift: a local with a start value that never changes. No register was free for it, so it has no record and each use loads the number (PredictMatch, `Chances`, 37 of 250).
- **Two values loaded one behind the other in front of two stores** went into locals first (UpdateCup, 39 of 354).
- **Only places on the stack differ:** the original has statements more that leave no code. The ordinary form is a counter that is set and raised where the listing shows numbers: `Teams[Counter][0] = 171; ...; Counter++;` (SetUpTheWorldCupFromQualifiers,
  44 of 488). The gaps in the line numbers show where they stood.
- **`Pot[PotIndex][i]` inside `if (PotIndex == 4)`** reads as `Pot[4][i]` in the listing. With the number itself the compiler makes a second address (WCQ_SortTeamsEuro, 78 of 265).
- **`static T *const xU = UNCACHED(&x);`** puts the pointer into the constants, and each use is the address itself (DoDot).
- **The address of a table in front of its index,** and a block without a variable around the whole function: `extern long Table[][4];` as the first line of the function, without the first length
  (ReturnSecondShirtColourOrFirstShortColourDependingUponShirtDesign, 6 of 19).
- **A waiting loop that loads its variable on every pass,** with the upper half of the address outside: the variable is `volatile` (DoMessageBox, Abort).
- **A second `x = 0;` that is still there** although `x` is 0 already: another variable was set to 0 in front of the first. The compiler takes the 0 from the register that had it first, so for `x` the
  second one is news (ascii2sjis, 4 of 72).
- **A parameter that gets a saved register and is never loaded:** it was tested in statements that left no code, and the compiler saw that only after it had given out the registers. Conditions with a known
  result and a calculation behind them do that; an empty `if` or an unread local goes too early (CrowdEffect, 16 of 32).
- **Only the order or the registers of static variables' addresses differ:** the compiler's table of addresses is sorted by name, and a static variable of a function is called `name.N`. N rises by 3 with
  each function in front of it, inline ones of the headers included. Compare the numbers with the original's first (SaveDataToCard, 21 of 762).
- **Sums with a constant** stand as in the source: `h - 2 + x` and `x + h - 2` give different code (DrawDDMElement).

- **Only the places of addresses on the stack differ,** or a vector is copied word by word where the original has `lq` and `sq`: Sony's vectors and matrices are aligned to 16 bytes by their types, not by an attribute at each variable (DisplayFlares, 195 of 427).
- **Such places are given out in the order of a table whose size depends on the number of statements,** those that leave no code included. If a few assignments more that nobody reads change the order, statements are missing (PreDisplayPlayer).
- **The address of a global is ready in front of the call whose result it gets:** a conversion stands between the two, such as `volatile sceDmaChan *p = f();` with a function that returns `sceDmaChan *` (InitChannels, 17 of 24).
- **`x[i + 1]` through a pointer,** with `i + 1` worked out once for both the address and the next round: `p = x[0] + (i + 1) * 4;` (InitPolymanDrawing, 3 of 378 with `p = x[i + 1];`).
- **A value tested straight from its table and copied to a local only behind the test** (GetMotionFrames, 103 of 348 with the local set first).

### Numbers

- **`abs(x)`** is `bltzl x,+1; negu x,x`: always the C library's name, never `x < 0 ? -x : x` (FindDistance, bar_top).
- **A `short` that is counted or worked out** is cut with `sll 16; sra 16` where its value is used. `x * 65536 - 0x10000 < 0` in a machine reading is a test of the `short` that was just counted down:
  `Scroll--; if (Scroll < 0)` (Func_ScrollSelectedUp). A loop with a `short` counter counts in steps of 65,536.
- **`x / 2` of a `short`:** `srl` by 31 of the value moved up by 16, an addition, `sra` by 1 (FindDistance).
- **`x / 2` and `x >> 1` of an unsigned number** give the same instructions for the value, but can change the ones around it (LoadSoundDataFileIntoSRAM, 27 of 179).
- **64 bits:** `long` is 64 bits wide. `ld`/`sd` on a global mean `long` (xvball); a `lw` from a `long` is one that was cut to an `int`, for `abs()` for example (bar_top).
- **`x == 3` known from an `if`:** `Table[x][i]` keeps the offset in the load, `Table[3][i]` makes an address of its own.
- **`x = a * b; x += 100;`** gives `sll 16; lui; addu`, `x = a * b + 100;` gives `addiu; sll 16` (NewGenerate).
- **`fptodp`, `dpmul`, `dpadd`, `dptofp`** are the compiler's own functions for `double`: a constant without an `f` in the source (`x * 0.7`). `__muldi3` is the product of two `long`.
- **`x + 0x20000000`** with a constant address is the UNCACHED() macro of include/library.h; `| 0x20000000` on a pointer is written out.

### Calls

- **A constant that is loaded again behind an `if`,** though a register still has it: a label with two jumps to it stood in between, so the condition had two parts, and one of them was certain (player_running_to_help, 13 of 203).
- **A call without a declaration** returns an `int`: its register stays in use behind the call, so the next values go one register further, and a `short` argument isn't cut (Func_Return, SelectWorldControls, activate_corner). An empty block in the records goes with it.
- **Two calls that end two arms,** `if (x) { return f(a, 1); } else { return f(-1, 1); }`, become one call with the argument chosen before (Func_HotspotFunction).
- **`jal exit` with nothing behind it,** not even the end of the function: statements follow the call in the source, and the compiler has dropped them. `exit(0);` as the last statement, or with a `return;`
  behind it, is a jump (`j exit`). Texts that no code reads can show what the statements were (BlockRemoteCalls, 4 of 9).

### What the records tell

- **An empty block** where ours has none has two common reasons. When a call and the test of its result have different source lines, it was a local that lives only in the call's register, so the records lost it:
  `Btns = GetHotspotButtons();` and then `if (Btns & 1)` (Func_TeamAKeeper; the type counts, `short` or `int` instead of `long` changes the code). When everything is on one line, the original mostly called a
  function without a prototype: the compiler then declares it in the block of the call (Init_M_MN0, Init_A_MN13, main). The code is the same with one, so the source has the prototype and not the block.
- **`match -l NAME` after a match:** `structure:` lines say where the recorded lines suggest another form: an early `return` or `continue`, a value that is set before the condition, `else { if`. They are nearly
  always right.
- **Tables behind the functions:** the menus' tables stand at the end of their files. Texts stand in the order in which the file uses them, so a table in the wrong place moves the others.

## From another game of 2002 (SN's 2.9-991111b, -O2 -ffast-math: the same compiler)

Each with a function of that game that shows it.

### What the records tell

- **A local without a record:** the result of a call that is used at once stays in the call's own value, so the name is gone (`safe` in Mem_NewHeap, `mode` in Snd_StreamGetMode). A pointer that a loop turns into a counter of addresses is gone as well (`pHeap` in Mem_Term). Both are real locals: declare them, with `// our name`.
- **An extra block in our records** means that such a local was declared too far inside: in Mem_Term and Mem_LogHeap it belongs to the top of the function.
- **An inline function of a header** is a block with its parameters, and its lines have the header's name. `float` in the records is `float` in the source, not `f32`.

### Statements and their order

- **`Vec3_Scale(&v, -1.0f); v.y = 0.0f;`** and the two the other way round differ: a component that is overwritten later leaves its multiplication away (Anim_MoveToOrigin).
- **A constant that is worked into others:** `u32 maxBlk = 5000;` at the declaration, then `gMemStart += maxBlk * sizeof(...)`. With the assignment further down, 31 of 88 instructions have other registers (Mem_NewHeap).
- **`if (lp != count) { return lp; }` first,** instead of `if (lp == count) { ... }` around the rest: the returned value is in its register before the jump (Mem_NewLogItem).
- **`(n - 1) - (lp + 1)`** isn't the same as `n - (lp + 2)`: the first adds 2 to lp and subtracts once, the second subtracts twice (Mem_DefragHeap).

### Loops and jumps

- **The code for "found" stands behind the `return` for "not found":** a `goto` out of the loop (Mem_Malloc). With `break` and a second test 39 of 78 instructions differ.
- **A jump back without a loop:** an expression with the loop's variable is worked out in front of the label, but one that depends on that isn't. With `do { } while` it is moved out, too (Mem_DefragHeap).
- **`*(m44->f + *p_ct++)`** adds the index to the address, `m44->f[*p_ct++]` the other way round (GetCofactorDeterminant).

### Calls

- **A float in an ordinary register, as a double** (`ori a0,zero,0xffc0; dsll32 a0,a0,14` is 1.0): the file had seen no prototype of the function (LightEffect). NOTES.md lists the functions.
- **A `j` at the end of a function** is a call as its last statement.

### Constants

- `0.06355562f` is `1000.0f / 15734.25f` and `0.064f` is `1000.0f / 15625.0f`: the thousandths of a second that a line of the picture takes, NTSC and PAL (Timer_Init).
- `9.5873799242852573e-05` is 2 pi / 65536, `10430.378350470453` is 65536 / 2 pi (Trig_Init).
- `-ffast-math` turns a division by a constant into a multiplication.

## Found in XGIII (SN's 2.9-991111b, -O2 -ffast-math: the same compiler)

A function that shows the point is named in brackets.

### What the records tell

- **What isn't recorded:** a local that got no register, because it was folded into an expression, has no record at all (XGRA's compiler lists it with "-"). `match` still finds it: `checksum = ResCalcChecksum(...); if (checksum != ...)` has one
  line record more than the call inside the `if`, and the note says "a statement of its own inside this condition" (ResFixupRBF). A u8 local for a u8 member leaves none, a u32 local does (RiderStatsRandomiseBikes).
- **A pointer to a global structure at the top of a function, without a record,** `sFrontEndClass *pFEVar = &gFrontEndVar;`, is the commonest one. It decides registers in the whole function: FERender (1,203 instructions) had 63 that differed with `gFrontEndVar.x`,
  and none with the pointer. Its signs: `lui; addiu` of the address again and again in front of its uses (direct accesses are `lui; lw %lo(gX+12)`), all saved registers taken, a member loaded at the end of several arms (FontRender, WorldRender, LoadSaveAutoLoadGameConfig).
- A local that copies a global which the function has loaded already has no record, though it has a register: `s32 numDynamic = gNumExtents;` behind a line with the same global (OC_MergeSortStaticObjectsWithDynamics). Its line stays free in the records.
- A pointer to a part of a structure that is set just in front of the loop that uses it leaves no record either; set further up it has one (SkeletonCreate, FETaskRaceResultTop: `addiu s3,s2,16` in front of the first loop).
- **A function can begin with the line of the brace that ends the one before it.** That is the compiler's doing, not a statement; `match` leaves it out.
- **The line of an inline function's `{`** is where its parameters are loaded. A single line of a header in front of a function is that, not a function of its own.
- **An empty block `{ }`** is an inline function without parameters or with constant ones (XTimeBarStart), or a local that vanished. All blocks of a stretch without a jump are gathered at its start, and only the first keep their lines: count the blocks,
  not the lines (GameLoop has 32 such calls). A block around part of a function is recorded when it declares something, even without a register.
- **An empty inline function without a parameter** leaves an operation in the compiler that changes registers; with a constant argument it leaves none (XTimeBarStart takes a number).
- Line numbers in brackets in a listing (`|10500 [10497]`) belong to statements whose instructions carry another line. They give the order of the statements (FEProcessEntryPointsOnceBuilt).
- **A line without code between two others** is a statement whose code is gone. Before you invent one, look for a recorded local without a second use: `o` in VfxScreenFX was used once more in the fog, and 79 differing instructions became 0.
- An inline function's parameter of type `short` that gets the result of another inline function is recorded twice (NowLoadingStart). One that is declared as `u8` or `u16` and called with it isn't inlined at all: a copy of the function
  stands at the end of each file that calls it (CycleApplyVibration).

### Inline functions, loops and jumps

- **`static inline` on a prototype changes nothing at `-O2` except that the function is inlined.** A static function that stands at its own place in the file and is called was not `inline` (MemFragBlockCreate).
- **Loops built with goto.** A loop that tries again after an error, with the way out in its middle, is `tryAgain: ... goto loaded; retry: ... goto tryAgain; loaded:` when the code behind the loop stands after the retry code and the counters are in the
  frame. `for (;;)` with `break` moves the retry code to the front (ResLoadBlock). A search that starts over with a backward `goto` is right twice more: `while (true)` with `continue` differs in 93 of 179 and 43 of 112 instructions (FEProcessMenuLink, FEProcessMenuPress).
- **`move v0,a2; beqz v0; addiu a2,-1`** is `while (i--)`. `retries = 3; while (retries-- && !found)` works out its first test at compile time: `li s2,2` in front of the loop (LoadSaveCheckFreeSpaceOnCards).
- `while (p) { ...; p = next; }` that ends with `bnez next; move p,next` is `do { ... } while ((p = next) != NULL);` inside `if (p)` (VfxLvlTerm).
- **A counter set in its declaration and again in the `for`** (`s32 i = 0; ... for (i = 0; ...)`) moves registers, addresses and places on the stack; many functions have it (Trigger_LoadTriggers, WeaponAI_CalcGlobals, OC_Bike_Bike_Collide2, CycleKill).
- **An expression loaded once in front of a loop and again at its end, while the way in jumps over the second load:** a statement in front of the loop has the same expression (WorldRender), even one whose value is never read. Its load can stand in the slot of the jump into the loop (PlayerWepControl).
- **A comparison worked out ahead in a loop, where the original doesn't:** the compiler only does that while every way leads to the test. A condition in front of it stops it, even one that never holds and leaves no code (readMpeg).
- **The whole test of a loop in front of it, though the counter is 0** (`move a2,a0; slt v0,a2,a3`): the 0 comes from another local that gets a second value later, such as the result: `s32 ival = 0; ... ival = lapTime; return ival;` (ScriptFnBikeTotalTime).
- **A counter that the original keeps beside an offset, and ours turns into the offset:** a test of the counter stood in the loop (AINodeDetect).
- **Equal ends of arms are one:** several `Free(); goto retry;` become one copy at the last place, and the others jump there. Write each of them out. The line numbers show how many statements each arm has (VfxRenderer_Lightning).
- **`return false;` once at the end, against one in the arm,** decides how a branch far away is written (OC_Trigger_Box_Camera_Collide). Which of several equal ones survives depends on `if (x != y) { return false; }` against the other way round (FMReadDirectConcurrent).
- **A void function whose last call is a `jal` and not a jump `j`:** a statement without code follows it, or the function has a `return;` further up: `if (!f()) { return; }` (WeaponAI_Controller, UpdateInputs, FEProcessSpecialsOnceBuilt),
  or the result was looked at: a `switch` over it whose cases left nothing (CardInit; `case 0:` alone isn't enough).
- **Two cases with the same code:** `case A: x = 1; break; case B: x = 1; break;` compares A and B one by one, `case A: case B:` makes a range of them (CardGetStatus). `a == 0 || a == 1` becomes a range test, two `if`s don't (GetCameraNum).
- **Empty cases show:** `case 2: break;` gives `beq 1; slti 2; bnez 0` (OC_WorldDetectObj), an empty last case makes the table longer (FETaskMemCard), and `case 2: case 3: case 4: default:` leaves its labels in the line numbers (AINodeDetect).
- **A switch around switches:** the outer value is tested first, each inner one has its own jump table, and equal texts are shared between them (ResInit).
- `if (cond) { f = 1; } else { f = 0; }` gives `li v0,1; movn v0,zero,v1`; `f = !cond` gives `sltiu`, the arms the other way round `xori` (WorldRender, WeaponAffectPods). `(x & 2) != 0` is `sra; andi 1`, the `if` with 1 and 0 `andi 2; sltu` (GfxP2_TexExt).
- A constant that is loaded again although an earlier comparison has it: a label stands between, because the arms are the other way round (LoadSaveProcess).
- **A value that is tested and used again after a `return`** is a local: `link = p->links[i]; if (link != 255) { f(q[link]); return true; }` (FEProcessMenuLink).

### Values and registers

- **MAX(a, b) isn't MAX(b, a).** `sltu v0,A,B; movz B,A,v0` is `A >= B ? A : B`, so `MAX(A, B)` (ResLoadBlock). For a u8 only `MAX(0, x)` keeps its branch (FETaskShop). `f = x; if (f < 0.0f) { f = 0.0f; }` keeps its jump, `MAX(f, 0.0f)` is `max.s` (VfxUpdate).
  A maximum with `__a` and `__b` in the records is MAXF, one without them MAX.
- **`== 1` and `& 1`:** `xori v0,v0,1; movz` compares the whole word, `andi v0,v0,1; movn` tests the bit (ResLoadBlock).
- **The order of a sum with a constant shows in the source and decides registers:** `a * 2 + 9 + b` gives `a*2 + (b + 9)`, `a * 2 + b + 9` gives `(a*2 + b) + 9` (FontCountPrimsExact); `-128 - shadow + player * 128` against `player * 128 - 128 - shadow` changed 88 of 189
  instructions (FECheatProcess); `length - 1 - time` is `addiu time,1; subu` (SkelAnimGetPlaybackTime). `a + i * 16` against `i * 16 + a`: the order of `addu`'s operands (setLoadImageTagsGeneral).
- **Which part of a sum is worked out in front of a call** shows where the source splits it: `t = timer + n / 2; timer = t + rand() % n;` (XGSfxTriggerPlay). `-(F() + 100)` against `-F() - 100`: the order of `addiu` and `negu`.
- **Floats:** `x.a = d.a * (speed * 1.6f)` is multiplied as `(d.a * 1.6f) * speed`. Where the original does the bracket first, it was a value of its own (WeaponWobbleBike). `-f * ((n - 1.0f) * 0.5f)` and the same without the inner bracket differ (CycleShadowRender);
  `speed * speed * a * b * c` depends on the order of the factors (UpdateVelocity). `x += cond ? a : b;` adds in the slot of a likely branch, `if`/`else` doesn't (FrontEndProcess). `a < b` against `b > a` with a load on each side decides registers far away (XGSfxEnginePlay).
- **A division whose only trace is a line record and a load one step late** stands twice in the source: each keeps its check for a divisor of 0 until late (SfxBatchPreProcess).
- **A constant that the original loads twice where ours shares it:** a local set in front of the loop, which gets no register and no record (`dwADSR = 36;` in SfxBatchPreProcess). A constant whose line is earlier than its use: a local such as
  `size = regs + 2` that folds (XRenderStateSetupForPipeline).
- **A variable that is set to a constant first loses priority for its register,** but only if that is its first assignment in the text, and not when a comparison with it follows before the next jump. `if (j >= numDynamic)` right behind `j = 0` and `if (numDynamic <= 0)` are both a
  `bgtz`, but 37 of 109 instructions differ, by registers (OC_MergeSortStaticObjectsWithDynamics). An operand that is used once more, even without code, gains some.
- **`n += 1024;` between two uses against `n + 1024`** (VfxLockonRender), `n += 2` against `n = i + 2` on a global (OC_AddObjectExtentsToOverlapList): which copies the compiler keeps.
- **`if (p == 0) { v = a; } else { v = b; }`** stops the compiler from using values again that `v = b; if (v == 0) { v = a; }` lets it use (FMProcessQueue, SetDolbyVolume). `if (n != 1 || c != 0) { if (n != 1 || c != 1) {` as two nested ifs is no range check (FMBuildFileCacheList).
- **`w / 64` against `w >> 6`** for a u16: only the first lets a value that a switch had loaded be used again (STXConstructDaemon).
- **`0x6C000000 | (x | 0x8000)`** keeps x's register, `x | 0x6C008000` loads x again behind it (DMAAdd). An argument that is a constant through an inline function orders a chain of ORs differently than the plain number (`TexLog2(128)` against 7 in VfxLvlInit).
- Colours: `(a << 24) | (r << 16) | (g << 8) | b` is `or`, with `+` `addu`; the menus have both. `(s32) ((c >> 16) & 0xFF)` loads bytes for the middle parts and shifts the word for the outer ones (FontRenderChar). `(p->rgba[i] >> 8) & 0xFF` in a loop is `lbu 1(ptr)`
  with a pointer of its own (DMAPolySend).
- `f32 diff = a - b; return *(int *) &diff;` is `sub.s; mfc1` as an int (OC_CompareExtents). `lw v0` of a float as a result is `return *(s32 *) &p->fov;` (the functions for scripts).
- **int to float** is `mtc1; nop; cvt.s.w`: the nop is the assembler's. `fptodp` twice and `dpcmp; dpsub` with 0 is `sqrt(...)` and `fabs(...)` of a float (CameraForceLookAtWithHandShakeAngles).

### Memory and addresses

- **An address in a loop** is worked out again in the loop when no register is left (`lui a0,gFMVar; addiu a0,a0,gFMVar` in FMRead): that isn't a second statement.
- **`lui; addiu %lo(gX); lw 16(reg)` where ours has `lui; lw %lo(gX+16)`:** the compiler folds the address only if it is used once, so there is a second use of gX, maybe one that vanished (FESetFont). A second register for the same address (`move s1,s0`) inside one
  stretch without a jump: a test with two arms stood there (FEProcessEntryPointsOnceBuilt).
- **`&gHudVar.bEnabled` as a condition** (`lui; addiu; beqz`) is `if (gHudVar.bEnabled)` with an array: always true, a mistake of the original (WeaponControlHeatseeker).
- **Several stores of one value in an odd order are a chain:** `a[0] = a[1] = a[2] = 32.0f;` stores 0, 2, 1, and `p[0] = p[2] = x;` 0, 2; single statements in rising order come out as 2, 0, 1 (HudRenderWeaponIcons). `a = b = c = 0` stores a, c, b (VfxAddNew).
  `p->a = g.b = value;` stores into g.b first (FETaskOptionDolby). `p->list[0] = p->list[1] = v;` loads the pointer once and a `+= 2` behind it again (CycleShadowRender).
- **The same store through another pointer type:** when the original loads a member again only behind some of the stores, those have the member's type and the others don't. `*(T **) &p` made 53 differing instructions 0 (ColX_PointersFixup).
  A store through `*(u32 *) &p[2]` isn't one to an element of an array, `((u32 *) p)[2]` is: loads of globals move over the second only (TRdr_VUShape).
- **A parameter that gets another value further down** (`pVerts = verts;`) keeps loads and stores through it in order (DMAHUDSetSprite).
- **A matrix copied with `ldl/ldr/sdl/sdr`** is `memcpy(pData, m, sizeof(m))` with a `u32 *`; the pointer's type sets the alignment. A float that travels with `lw` and `sw` into such a list is a `memcpy` of 4 bytes (XRenderObject).
- `ld` of 64 bits on two neighbouring u32 members is `a == 0 && b == 0`, or `a || b` (OC_WorldDetectBike, XRenderObject). `p->MaskA | (u64) p->MaskB << 32` explains an `lwu` (SfxBatchPostProcess).
- `sVec3 min = { expr, expr, expr };` with values that aren't constant makes a temporary and copies it (OC_WorldDetectStaticBike). `s32 pos[2] = { 0 };` calls memset at its place among the declarations (FERaceReward).
- **A constant vector is multiplied out** when Vec3_Set stands directly in front of Vec3_MulMat (Rdr_SetupCamera has both forms).
- Locals in the block of an `if` and in a nameless block of a `case` take different places on the stack: places are used again only for the second (VfxAttachThisPos).
- **The slot of a branch stays empty though the load at its target could go there:** the member may be `volatile`. A cast as a probe tells at once (FETaskVolumeBGM).
- `gCycleVar.pCycles[i]->x` read again at each use, against a pointer that is set once: count the loads of the list (VfxBrakeLights, WeaponControlDisruptor).
- A parameter on the stack that is read with `lhu` or `lbu` is recorded as `int`, as it is passed, but its type is u16 or u8 (CardCreateIconHeader).
- **GCSE** moves a comparison that is needed on two ways to the earlier one.
- **A loop of few instructions gets a `nop` more** in front of its branch (against a fault of the processor). The compiler counts an `__asm__` as one instruction, whatever its text has: DISABLE_INTERRUPTS needs its `nop` as a statement of its own (setD3_CHCR).
- **Uses inside `do { ... } while (0)` count double,** which can turn a pair of registers round, but such a loop also aligns the next label to 8 bytes: look for the `nop` before you believe in a macro.
- **The compiler's own dumps** (`-da`) answer most riddles about registers: refs and life of each register (`.greg`), "redundant" and "copying" places (`.gcse`), the type class behind each `mem` (`.combine`).

## From XGRA (USA) (SN's 2.95.3-114, -O2 -ffast-math)

A function of this game that shows the point is named in brackets.

### What the records tell

- **The line numbers are nearly a transcript.** `show.py` prints them for each instruction, also in headers. A line without code only stays in the records if a block starts or ends behind it, or if a line between it and the next
  one had a record as well; so `[4219]` in front of 4223 can mean that a statement stood there whose code went elsewhere (`bStarting = 1;` in a delay slot, SoundProcessTrigger).
- **An inlined function is a block with its parameters.** The records list the locals of an inlined function in reverse at depth 1 and as declared at depth 2; its parameters the other way round. Without such a block the
  original wrote the member directly: `&gXG4CameraVar.XG4Camera[ct].pos`, not XG4CameraGetPos(ct), and the loop's registers differ (WeaponControlNuke).
- **A block without variables** is a local that the compiler removed, not a call without a prototype: `s32 pad = pParams->uParameters.scInt[0]; F(pad);` (ScriptFnFeckSetActivePad).
- **Locals that leave no record at all:** one that only holds a constant, a pointer that the loop optimiser replaces, a copy of a global's address, a register local whose address is taken. They still count: see "Locals without a record".
- A function's own block ends before the epilogue when it has a `return;` in the middle, and at its end when it hasn't (AnimObjRenderXG).
- A `static` that the code no longer uses has a record. `match` says `static X: missing`; it belongs into the function.
- The place of a global's record among the functions is its place in the file when it has a value. One without a value comes at the end.

### Declarations that change the code

- **A small array of another file that is reached with `lui`/`addiu`** was declared without a size in the original's header: `UNSIZED` in `tools/extract.py` (gInputPadMapping). A small scalar of the same file reached through `$gp` has a
  value, `int x = 0;`; without one it is common and takes `lui`.
- **`extern const` outside the file that sets it:** the bound of `for (i = 0; i < gPlayerVar.numPlayers; i++)` is read once although the loop calls functions (PickupProcessAll). `CONST_ELSEWHERE` in `tools/extract.py`.
- **The return type of a library function:** `$v0` is free behind the call only when it is `void` (sceGsSetDefDBuff, mpegStrPlay). SplineGetPosVel returns a `bool`; with `void` the next register is another one (CountDownRender).
- FLT_MAX is a constant of the compiler's own in `.sdata`, loaded with `lui; lwc1` (XAI_ModifyILTs). `ffff7f7f` in a listing is that, not a global without a name.

### Floating point under -ffast-math

- `sqrtf` and `fabsf` are single instructions; `sinf`, `cosf`, `atanf` are calls. MIN and MAX of floats become `min.s` and `max.s` by themselves (XG4ColSphereCast). MINF and MAXF, which are assembly, stood only where the records
  have `__result`, `__a` and `__b` (ControlsDampedInput).
- **Products with a constant are regrouped:** `x * 0.05f * (20.0f - y)` becomes `x * (0.05f * (20.0f - y))`, `a * (b * 15000.0f)` becomes `a * 15000 * b`. Where the original multiplies as written, the first product or the constant was in a
  local of its own: `speed = a * 225.0f; x = speed * b;` (Criteria_Update), `f32 camScale = 15000.0f;` (WeatherRainBlobControl). `a / 5.0f * c` keeps its order, `a * (c * 0.2f)` doesn't.
- `x / const` is `x * (1 / const)`. Odd factors read back: 58.823524 is `/ 0.017f`, 0.00392157 `/ 255.0f`, 0.0009765625 `/ 1024.0f`. 0x3c8efa35 is the literal 0.017453292f; `DEG2RAD(1.0f)` is one bit more (XRotate). A literal such as
  0.008333333f is the original's own when `1.0f / 120.0f` comes out one bit higher (XG4CameraParticleClip).
- **Sums and products keep the order they are written in**: the left operand is the left register of the original's `add.s` or `mul.s`. When only registers differ in vector code, exchange the operands first: `Vec3_Add(&a, &a, &b)` against
  `Vec3_Add(&a, &b, &a)` (XG4CameraFollowBikePredict), `a + b * i` against `b * i + a` (XEffectsDepthOfField). `-5.0f + x` is an `add.s`, `x - 5.0f` a `sub.s` (ObjectBikeSmallSetup).
- **Comparisons:** `if (d > max) { continue; }` is `c.olt max,d`, a nested `if` `c.ole`. `if (!(a < b))` becomes `b <= a`: when the original has `c.olt.s` and jumps over an assignment, the source had an empty branch for `a < b` and the
  assignment in its `else` (ParticleSystemUpdateGeneric). `a >= b` and `b <= a` load in another order (CardSlotCheckFreeSpace).
- `-(f32) F() * 0.001f` is `cvt, neg.s, mul.s`; `-F() * 0.001f` a `negu` in front of the `cvt` (WeatherRainCloudControl). `f = (f32) i + (f32) F();` adds floats where `i + F()` adds integers (WeaponControlLev_Gunturret).

### Integers

- `addu v0,v0,s1; andi v0,v0,0xffff` in front of a `return` of a u16: the sum went into a u32 local first (RandomGetRange2).
- A division by a constant with the check `beql c,zero; break 7` needs no local for the divisor: the plain literal gives it too (WeatherWhiteoutFade).
- `time = n + time % n;` is `addu time,n,rest`; in two statements it is `addu time,rest,n` (AnimOutputFrame). `t - (x - 400)` becomes `t + 400 - x`; written like that it becomes `(t - x) + 400` (WeatherRainCloudControl).
- `slt` between a u32 count and a s32 counter: the count is cast, `ct < (s32) gCycleVar.numCycles` (WeaponControlCannon).
- A chain of ORs takes its constant where the source has it: `t1 | t2 | t3 | 0x10001 | (x << 4)` (XRenderObject). `(u64) (u32) (a | b) << 32` for a packet word; without the `(u32)` two registers change places.
- `(x & 2) == 0` as a value is `sra; xori; andi 1`.

### Conditions, jumps and equal ends

- **Equal ends of two arms are merged, but only after scheduling.** Signs that a statement stood in both arms: code behind the `if` doesn't mix with it (WeaponControlHeatseeker); a member is stored and loaded again in the very next
  instruction (XAIGetStartGrid_t_Pos); a constant sits in a saved register outside a loop although it is used once (XReportTimeBars). `if (a) { p->h = h = 512.0f; } else { p->h = h = 480.0f; }` (DaveWeatherSetupCameraMatrix).
- `bnez x,L; b end; L:` for an early return: it had a statement that was deleted late, a store of a value the member already has: `if (!p) { v->num = 0; return; }` (PickupInit).
- **Inline functions with a condition:** `return p ? a : b;` and `if (!p) { return b; } return a;` both end as one `movn`, but only the second hides the values from the statements before it (CycleGetInput, XG4CameraGameloopUpdate).
  `if (x >= 10 && x <= 25) { return true; } return false;` is `li 1; sltu; movn`, `return x >= 10 && x <= 25;` a `sltiu` (PhysicsApplyModifiers).
- `beq 1; bnez end` in place of `beqz; beq 1`: a third `case` with only `break` (XG4CameraRaceover). A `beq` for each of several cases in place of `sltiu`: each case had its own copy of the statements (WeatherRainSetup).
- A `switch` loads its constant first, an `if` doesn't (SoundWeaponSubSetupRocket).
- A dead `li v0,1`, or a load without a branch, is an `if`/`else` with two equal arms (FogControlUpdate).
- Three compares without a branch are an inline check whose result nothing uses (Mat33_IsUnit, PhysicsInitCycle).

### Loops

- Moved out of a loop, or not: the loop optimiser counts instructions, before equal ends are merged and dead code is gone. A constant that is hoisted only on your side means that the original's loop was larger: the same statement in both arms
  (XAIWeaponBikeTargets), or locals that are set to 0 and never read (SoundProcessTrigger).
- A pointer to the element: `p = &table[n]; p->a = ...` against `table[n].a = ...` differ in the base that the loop pointer gets (TriggersFogDefault). Constants in registers in front of the loop, one address register with `+0` offsets, or a loop
  that ends in `slt` on the address, all point to a pointer local (MpegPlayAllTextures).
- `return;` in place of `break;` at the end of a `for` body leaves the test at the end; with `break` the loop is turned (Col_TriArrayOBBHierIntersect). An endless loop that is entered in its middle is `for (;;)`, not `while (1)` (XAISplineAdjustT).
- A counter over two arrays with different first index: `for (n = 255; n < 319; n++) { a[n]; b[n - 255]; }` counts down over two pointers; `a[255 + n]; b[n]` doesn't (SndKickTheIOP).
- Moving an array by one element: `memcpy(&a[i], &a[i + 1], sizeof(...))` and `a[i] = a[i + 1];` give different loops (WeaponElectricalUpdateBike). For single structures, too, `memcpy` gives other registers than `=` (ControlsGetControls).
- Two loads in a loop that ends in `while (*p != -1)`: a do-while with `x = *p++;` (XG4ColFindPolysApproxInBoxEx).
- Empty loops of five `nop`: the loop is there, what it did in a debug build isn't.

### Locals without a record

- **A class pointer** (`sWorldRenderClass *pWorldRender = &gWorldRender;`): a `lui` on a line among the declarations, and an address register that only some of the accesses share (WorldRenderProcess). Whether `gPSysClass.x` or `pPSysClass->x`
  stood in the source shows in the address: `addiu v1,a1,%lo; lw N(v1)` against `addiu a1,a1,%lo; lw N(a1)` (ParticleSystemRenderGeneric).
- **A pointer set in front of a call** decides which address the loop optimiser hoists as `lui gX+OFFSET` (ShadowDoShadows). A copy of a node pointer keeps the register of an inline function's parameter alive over a call (XAIGetLookAhead_t_Pos).
- **A local that only holds a constant** can decide which values leave a loop first, and so exchange two saved registers (setImageTag). `i = 0;` at the top *and* in the `for` gives `move i,other_zero` (FeckLibInput).
- **A recorded local in another register** than yours is often assigned once more in code that is gone (ControlsDebugInfo), or holds the argument of an inline function: `tempval = x * x + z * z; dist = Math_Sqrt(tempval);` (WeaponLev_GunturretAim).
- **An expression in two calls** lands in one register with its own temporaries; a local for it takes others when it is set elsewhere too (GameRaceUpdate).
- **Stack slots** of a block's locals are free again at the end of the *enclosing* braces: `else { if (b) { sVec3 v; } }` frees v for later blocks, `} else if (b) { sVec3 v; }` doesn't. A frame that is 16 bytes too large or too small can
  be just that (ParticleSystemUpdateGeneric).

### Where functions stand

- Inline helpers of a library's `.c` file stand at the top of the file; `show.py` gives them low line numbers. With that alone six functions of the prototype matched untouched (Collision.c).
- An inline function must be defined in front of the function that inlines it: Mat33_Det stands in front of Mat33_CopyInverse.
- Where a call of an inline function stands, in front of or behind a calculation, can change the registers of the whole function: XDMAAddFlush took XRenderObject from 344 different instructions to 32.

### When only registers differ

- Move an initialisation from the declaration to where the value is first needed, even when it leaves no code: `damageDone = damage;` inside the `if` (DestructDamageReceive).
- Exchange operands, turn comparisons round, look for a local without a record, then for an assignment that is gone. The compiler's own dumps say which variable was served first: the priority is `floor(log2(uses)) * uses / length`. In two functions
  that showed which variable had one use too few.

## Optimised files, found in Music 3000 (2026-12-24)

Ten files have `-O2`, dj_supermixer.c has `-O1`. The debug info lists most locals, but not one that was merged with another, that only holds a constant, or that comes from a division (`mflo`).

### -O2: values and registers

| code | source |
|---|---|
| a constant stays in a register for `mult`, `div` or `div.s` | a local with that value: `float nr_lines = 256.0f;`. `x / 256.0f` turns into a multiplication |
| `li v1,-1; slt t,v1,x; addiu y,x,15; movn y,x,t; sra 4` | plain `x / 16`, signed |
| `slt; movz` or `movn` | `a < b ? a : b`. `<=` and `>=` come from library.h's MIN and MAX |
| `move v1,T; movz v1,n` | `cond ? T : n`, with n read into a local before. Read in place it gives `movn` |
| `li a,1; slt c,i,n; movn a,zero,c` | `if (i >= n) { a = 1; } else { a = 0; }`. The other order, or `?:`, gives `slt; xori` |
| two of three locals change registers | the two may be initialised in a statement of their own: `maxr = maxi = 0.0f;` |
| the only difference is that two locals have each other's register | their scope: put one into the block where it is used (hum_spawn_finished), or the names are the wrong way round (findNote: the debug info gives the register) |
| `(y + r * t + 2) + t` in this order | `y + r * t + (t - 2) + 4`: write what the numbers mean (offset 4, height t - 2). Every form with a plain `+ 2 + t` failed |
| `a = 0.0f; b = 0.0f;` / `a = b = 0.0f;` | `sw zero` / `mtc1` |
| a chain of constants, or-ed in several steps | some came from locals: literals alone are folded into one |
| `lb` for a parameter on the stack that the debug info calls int | it is a `char` (NARROW in `tools/extract.py`) |
| `memcpy` that begins with `or; andi 7` and has two loops | a structure of more than 64 bytes. An assignment gives one loop |

### -O2: jumps and loops

| code | source |
|---|---|
| an early exit goes to the function's last `return`, and the variable is used once less than in your version | `break` in place of `return x`. `if (c != 0) { continue; } break;` and `if (c == 0) { break; }` differ in the jump |
| `return x; ... return y;` with the jump the other way round | `if (!(a < b)) { return y; } return x;`. For floats `a >= b` is another instruction |
| `slt; beqz; slt; xori` / two jumps to `li v0,1` | `return a && b;` / `if (a && b) { return 1; } return 0;` |
| the loop counts down | without calls in it the compiler turns `for (i = 0; i < n; i++)` round itself; with calls the source does it |
| a store never stands in the delay slot of the jump behind it, or a global is loaded twice without a store in between | the global is `volatile` |
| no tail call at the end / tail calls | `if (n <= 0) { return; }` at the top / `if (n > 0) { ... }` around everything |
| `*to++` in all arms, one `addiu` behind them | the same: the compiler joins them |
| `$v0` is free right behind a call | the function returns nothing |
| functions in another order | `inline` functions come out at the end of the file |
| 4 `nop` more before a jump back, in a loop that isn't short | the assembler, not the source (Load_Video_Library_Riff) |

### -O1

| code | source |
|---|---|
| `move v1,zero; sll v1,v1,2`; addresses worked out again in each block; lines in order | how to tell `-O1` |
| (x_offset + 75) worked out in front of the loop | `x + 75 + x_offset`; `(n - 2) + track` is `n + (track - 2)` |
| `li 2; slt; movz` / `slti; movn` | `x < 3 ? 1 : 2` / `x > 2 ? 2 : 1` |
| which of two loads leaves the loop first | the order of the operands: `info.y + xyz.y` |
| the shift stands in front of the multiplication | `(n - 1) << 1`. `* 2` lets it move |
| the compiler stops with "Internal compiler error in function const_hash" | a structure copied from a constant element of an initialised const table. The original had a local with initial values |

## Optimised files (-O2), from MTV Music Generator 2: render.c, rendfunc.c, file.c

There are no drafts and no recorded places of locals, but the debug info has the register of each local that has one.

| code | source |
|---|---|
| `sltiu` or `sltu` at the end of a loop over a table | the bound is unsigned: `i < sizeof(t) / sizeof(t[0])` |
| `(x + 4) + pos` against `x + (pos + 4)` | the grouping is kept: `(x + 4 + pos)` and `(x + pos + 4)` are different code |
| `c.lt.s` in a minimum or maximum | `a < b ? a : b`, `a > b ? a : b`; the MIN and MAX of library.h give `c.le.s` |
| `mov.s` in the slot of `bc1f`, one result | `if (r < 0.0f) { r = 0.0f; } return r;` |
| two loads of the result | `if (r < 0.0f) { return 0.0f; } return r;` |
| `slt; movz` or `movn` | `MIN(len, x)` of ints; `if (x == n) { w = ...; }` on a local |
| no `j` to the last function called, where another function has it | something stands behind the call, or the function begins with `if (!p) { return; }` |
| `lbu` from the caller's stack when the function starts | the parameter is `unsigned char`, though the debug info says `int` |
| `move` of the first register behind `sra; sll; subu` | `a / 2048` followed by `a % 2048` |
| the body of another function inside, and that function as well | it is `inline`, not `static` |
| a constant that isn't folded, `li v1,128; dsll v0,v1,8` | a variable; it leaves no record |
| two line numbers for one call | the last argument had a statement of its own: `frame = a - o * b; f(x, frame);` |
| an address that starts at `t + 16` and has a line of its own for its step | a second counter, `t[nr]` with `nr++` in the body |
| many lines between a `switch` and its first statement | each case has its own body; the compiler merged the equal ones |
| `mult a,s0,a` against `mult a,a,s0` | the order of the factors: `o * lag` against `lag * o` |
| `if` against `?:` for a limit | `if (x < a) { x = b; }` leaves constants alone that `x = x < a ? b : x` folds |
| `x + 16 > 640` in one branch and `x + 160 > 640` in the other | each branch has its own test; only the end is shared |
| `move s3,a2; move s5,s3` at the start | `local = param`: the compiler turns the two around, so s3 is the local and s5 the parameter |

The register of a recorded local says who is who: in render_save_to_mem the second loop counts in s3, and s3 is `offset`, not `i`.

## What the line and scope records give

- **A line per statement.** `.mdebug` has a `$LMn` symbol where each source line starts: its value is the address, its
  index field the line. All 1,897 functions have them. Several can sit at one address: the last is the statement there,
  the others left no code (a brace, a declaration, a statement without effect).
- **A condition has one line however long it is,** so a branch without a line of its own belongs to an expression: `&&`,
  `||`, `?:`.
- **The step of a `for` has the line of its head again.** That is how `for` and `while` are told apart.
- **`} else if (x) {`** is noted at the jump over it, not at the test.
- **Blocks.** N_LBRAC/N_RBRAC mark a nested block only when it has no variables of its own and something was declared in it
  all the same. A call without a prototype does that, because the implicit declaration belongs to the block; so does `extern`.
  The function's own block is marked when no variable is declared at its top. The game called game_SndPlaySystem,
  Magmtx_RotateY and others without a prototype. It matters for floats, which then travel as doubles in integer registers;
  see the table.
- **A nested block with variables isn't marked.** It leaves records without code instead: one for its first line, unless that
  declaration has a value, and one for its closing brace. Which variables are in it isn't recorded.
- **Code moved by the compiler.** Even at -O0 it merges a block into its only predecessor, so a loop's exit code sits at the
  exit test and a lone `return` at the end of the function. The line numbers put it back.
- `show.py NAME` prints lines and blocks now.

### Switches and copies

- The values of `switch` get their stack slots in the order in which the switches end. A slot out of order means that the nesting is
  wrong (render_raster: the switch ends before the code behind it, and each case ends in `continue`).
- `&a[i + n]` and `a + i + n` give different code: one load moves. Try both.
- A structure is copied with `ld/sd` only if its type is aligned to 8 or more, else with `ldl/ldr`.
- `(&p->color)->red` where `p->color.red` gives other code: a macro that takes the address (COLOR2INT, SET_VECTOR).
- An empty branch in a draft in front of an `else`, with a compare of doubles, is usually a plain `if`.
- **Swapped stack slots of two switches** mean that the switches stand one behind the other, not one in the other: the first one ends first and keeps the first slot (game_PlayBound).
- **`case N: break;`** can leave nothing but a wider range test, because the compiler merges it with its neighbours (GSND_PlayHolePre). The Japanese release still has the jumps,
  and its jump tables show such cases, too (GSND_JikkyoBound).

### Tables

- A table of a file that was declared as `name[]` has the record `ar1;0;-1` for its type, whatever its length. All 135 are written that way
  in src/. If ours then comes out too short (DECLARE), the original wrote the zeros at the end out: a closing 0, for example.
- `(&game->score)->point[0]`, as in ADVANTAGE_COURT(&game->score), and `game->score.point[0]` can be different code
  (game_SetServerAndReturner, game_PointProc).

### Local variables

- **`do { } while (0)` in a macro** leaves no code, but it keeps the compiler from moving the end of an outer loop in front of an inner loop's body
  (RwIm3DVertexSetRGBA in game_DrwSpecGround).
- When all loop variables rotate through several registers, and the debug info lists them before a local with a lower place on the stack, they
  were declared `register`. A `register` variable with a constant value leaves no debug record.
- **`register`.** When the debug info lists a local before others that have lower stack offsets, a whole group was declared
  `register`: k, s, scl, grav_k and bl_rs in BALL_MoveFast. Only one of them gets a register; the others go behind the ordinary locals.
- **`for (; x;)`** exists: the jump back has the line of the head, and there is nothing to step (ExAnimStop, RhSkinAnimStopAllAnims).
- **A draft's gotos** around a product may be `x * (c ? -1.0f : 1.0f) > 0.0f`: the compiler moves the product into both arms.
