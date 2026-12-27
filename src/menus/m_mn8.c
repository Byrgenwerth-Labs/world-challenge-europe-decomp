// m_mn8.c -- the tactics of a team: which of the six formations it plays, and where its players stand and run

#include "common.h"

extern short PitchType;
extern short DrawRule;
static short GetIconForPlayerPos(short pos);
static void DoGrid(short x, short y, short w, short h, short tabrows);
static short Func_CheckText(short Flag);
static short Func_TacticBox(HOTSPOT_ITEM *HS_Ptr);
static short Func_Pen(HOTSPOT_ITEM *HS_Ptr);
static short Func_FK(HOTSPOT_ITEM *HS_Ptr);
static short Func_Corner(HOTSPOT_ITEM *HS_Ptr);
static short Func_Swap(HOTSPOT_ITEM *HS_Ptr);
static short Func_SwapSub(HOTSPOT_ITEM *HS_Ptr);
static short Func_Pitch_Stuff(HOTSPOT_ITEM *HS_Ptr, int x, int y);
static short Func_Pitch_X1(HOTSPOT_ITEM *HS_Ptr);
static short Func_Pitch_X2(HOTSPOT_ITEM *HS_Ptr);
static short Func_Pitch_X3(HOTSPOT_ITEM *HS_Ptr);
static short Func_Pitch_X4(HOTSPOT_ITEM *HS_Ptr);
static short Func_Pitch_X5(HOTSPOT_ITEM *HS_Ptr);
static short Func_Pitch_X6(HOTSPOT_ITEM *HS_Ptr);
static short Func_Pitch_X7(HOTSPOT_ITEM *HS_Ptr);
static short Func_Pitch_X8(HOTSPOT_ITEM *HS_Ptr);
static short Func_Pitch_X9(HOTSPOT_ITEM *HS_Ptr);
static short Func_Pitch_X10(HOTSPOT_ITEM *HS_Ptr);
static short Func_Pitch_X11(HOTSPOT_ITEM *HS_Ptr);
static short Func_Pitch_X12(HOTSPOT_ITEM *HS_Ptr);
static short Func_Pitch_X13(HOTSPOT_ITEM *HS_Ptr);
static short Func_Pitch_X14(HOTSPOT_ITEM *HS_Ptr);
static short Func_Pitch_X15(HOTSPOT_ITEM *HS_Ptr);
static short Func_Pitch_X16(HOTSPOT_ITEM *HS_Ptr);
static short Func_Pitch_X17(HOTSPOT_ITEM *HS_Ptr);
static short Func_Pitch_X18(HOTSPOT_ITEM *HS_Ptr);
static short Func_SubsOrNot(HOTSPOT_ITEM *HS_Ptr);
static void Func_Bye(void);
static void DoTactic(short x, short y, short w, short h, short tabrows);
static short Func_Tac_442(HOTSPOT_ITEM *HS_Ptr);
static short Func_Tac_532(HOTSPOT_ITEM *HS_Ptr);
static short Func_Tac_352(HOTSPOT_ITEM *HS_Ptr);
static short Func_Tac_433(HOTSPOT_ITEM *HS_Ptr);
static short Func_Tac_523(HOTSPOT_ITEM *HS_Ptr);
static short Func_Tac_424(HOTSPOT_ITEM *HS_Ptr);
static short Func_Done(HOTSPOT_ITEM *HS_Ptr);
static void DisplayArrows(short x, short y, short w, short h, short tabrows);
static void DoCursor(short x, short y, short w, short h, short tabrows);

// Func_TacticBox, the functions of the pitch and those that swap players and choose takers belong to no table: only the formation can be chosen

static short SelectedPlayer = -1;    // the player that is to be swapped; -1 when none is chosen
static short TacticPlayer = -1;      // the player whose place on the pitch is to be changed; -1 when none is chosen
static short MakingRun = -1;
static short TacticStyle;
static short CursorStuff;    // TRUE while the pointer is on the pitch

/*
================
GetIconForPlayerPos

The picture for a player's position: goalkeeper, defender, midfielder or attacker
================
*/
static short GetIconForPlayerPos(short pos)
{
    if (pos == 0) {
        return I_Keeper_Tactic;
    }
    if (pos >= 1 && pos <= 4) {
        return I_Defender_Tactic;
    }
    if (pos >= 5 && pos <= 9) {
        return I_Midfielder_Tactic;
    }
    if (pos >= 10 && pos <= 12) {
        return I_Attacker_Tactic;
    }
    return I_SButIn;
}

static bool ShowingSubs = 0;

/*
================
Init_M_MN8

Shows the name of the team and marks its formation
================
*/
void Init_M_MN8(void)
{
    short i;
    static char String[10];
    static char String1[2];
    static char String2[2];
    static Pstruct tempplr;
    short MouseX, MouseY;
    long Btns;

    if (IsItNewMenu()) {
        SelectTactic = Tactic[SelectTeam];
        SelectedPlayer = -1;
        TacticPlayer = -1;
        TacticStyle = 1;

        ReplaceCursorAt(129, 377);
        DoMouseCoords(&MouseX, &MouseY, &Btns);
        CursorStuff = MouseX >= 120 && MouseY >= 82 && MouseX < 535 && MouseY < 353;

        EmployButton(BUTTON_TRIANGLE, Func_Done);
    }

    PCVar2[0] = KOTeamBuffer[SelectTeam].Name;
    sprintf(String, "%s %s", GetTextAddr(189), KOTeamBuffer[SelectTeam].TacticBuffer[Tactic[SelectTeam]].Name);
    PCVar2[1] = String;

    for (i = 0; i < 6; i++) {
        Var1[i] = FCOL_White;
        Var2[i] = I_SButIn;
    }

    switch (Tactic[SelectTeam]) {
    case 0:
        Var1[0] = FCOL_Yellow;
        Var2[0] = I_SButIn1;
        break;
    case 1:
        Var1[1] = FCOL_Yellow;
        Var2[1] = I_SButIn1;
        break;
    case 2:
        Var1[2] = FCOL_Yellow;
        Var2[2] = I_SButIn1;
        break;
    case 3:
        Var1[3] = FCOL_Yellow;
        Var2[3] = I_SButIn1;
        break;
    case 4:
        Var1[4] = FCOL_Yellow;
        Var2[4] = I_SButIn1;
        break;
    case 5:
        Var1[5] = FCOL_Yellow;
        Var2[5] = I_SButIn1;
        break;
    default:
        Var1[0] = FCOL_Yellow;
        break;
    }

    sprintf(String1, "%s", GetTextAddr(41));
    sprintf(String2, "%s", GetTextAddr(14));
}

/*
================
DoTactic

Draws the first eleven players on the pitch, with their numbers
================
*/
static void DoTactic(short x, short y, short w, short h, short tabrows)
{
    short tempx;
    short tempy;
    short i;

    for (i = 0; i < 11; i++) {
        tempx = KOTeamBuffer[SelectTeam].TacticBuffer[SelectTactic].Player[i].x * 18;
        tempy = KOTeamBuffer[SelectTeam].TacticBuffer[SelectTactic].Player[i].y * 23;
        DoColour(1, FCOL_White);
        if (i == TacticPlayer || i == SelectedPlayer) {
            DoColour(1, FCOL_Red);
        }
        DoColour(1, FCOL_White);    // BUG: the chosen player's number is never red

        DoGraphic(tempy + 131, tempx + 93, GetIconForPlayerPos(KOTeamBuffer[SelectTeam].Player[i].Pos), ALIGN_CENTRE);
        DoNumber(tempy + 129, tempx + 93, i + 1, ALIGN_CENTRE);
        DoColour(1, FCOL_White);
    }
}

/*
================
DoGrid

Draws the pitch as a grid of 15 by 18 fields in two shades of green
================
*/
static void DoGrid(short x, short y, short w, short h, short tabrows)
{
    short i;
    short j;

    x++;
    y++;

    for (i = 0; i < 18; i++) {
        for (j = 0; j < 15; j++) {
            if ((i & 1) == 0) {
                if ((j & 1) == 0) {
                    DoColour(2, 0xCC00);
                    DoTransFill(x + j * w, y, w, h, 30);
                } else {
                    DoColour(2, 0xB200);
                    DoTransFill(x + j * w, y, w, h, 20);
                }
            } else {
                if ((j & 1) == 0) {
                    DoColour(2, 0xB200);
                    DoTransFill(x + j * w, y, w, h, 20);
                } else {
                    DoColour(2, 0xCC00);
                    DoTransFill(x + j * w, y, w, h, 30);
                }
            }
        }
        y += h;
    }
}

/*
================
Func_CheckText

Always 2
================
*/
static short Func_CheckText(short Flag)
{
    return 2;
}

/*
================
TacticUpdate

Keeps the formation of the first (0) or second (1) team for the rest of a league or cup, if a person plays the team
================
*/
void TacticUpdate(short Who)
{
    if (Who == 0) {
        if (CompetitionFlag == COMPETITION_LEAGUE) {
            if (LeagueDesigner.TeamInfo[HomeKO].Control == 1) {
                LeagueDesigner.TeamInfo[HomeKO].Tactic = Tactic[Who];
            }
        } else if (CompetitionFlag == COMPETITION_CUP) {
            if (LeagueDesigner.TeamInfo[HomeKO].Control == 1) {    // BUG: in a cup it should be CupDesigner
                LeagueDesigner.TeamInfo[HomeKO].Tactic = Tactic[Who];
            }
        }
    } else {
        if (CompetitionFlag == COMPETITION_LEAGUE) {
            if (LeagueDesigner.TeamInfo[AwayKO].Control == 1) {
                LeagueDesigner.TeamInfo[AwayKO].Tactic = Tactic[Who];
            }
        } else if (CompetitionFlag == COMPETITION_CUP) {
            if (LeagueDesigner.TeamInfo[AwayKO].Control == 1) {    // BUG: in a cup it should be CupDesigner
                LeagueDesigner.TeamInfo[AwayKO].Tactic = Tactic[Who];
            }
        }
    }
}

/*
================
Func_Tac_442
================
*/
static short Func_Tac_442(HOTSPOT_ITEM *HS_Ptr)
{
    SelectTactic = 0;
    Tactic[SelectTeam] = 0;
    TacticUpdate(SelectTeam);
    return MENU_REDRAW;
}

/*
================
Func_Tac_532
================
*/
static short Func_Tac_532(HOTSPOT_ITEM *HS_Ptr)
{
    SelectTactic = 1;
    Tactic[SelectTeam] = 1;
    TacticUpdate(SelectTeam);
    return MENU_REDRAW;
}

/*
================
Func_Tac_352
================
*/
static short Func_Tac_352(HOTSPOT_ITEM *HS_Ptr)
{
    SelectTactic = 2;
    Tactic[SelectTeam] = 2;
    TacticUpdate(SelectTeam);
    return MENU_REDRAW;
}

/*
================
Func_Tac_433
================
*/
static short Func_Tac_433(HOTSPOT_ITEM *HS_Ptr)
{
    SelectTactic = 3;
    Tactic[SelectTeam] = 3;
    TacticUpdate(SelectTeam);
    return MENU_REDRAW;
}

/*
================
Func_Tac_523
================
*/
static short Func_Tac_523(HOTSPOT_ITEM *HS_Ptr)
{
    SelectTactic = 4;
    Tactic[SelectTeam] = 4;
    TacticUpdate(SelectTeam);
    return MENU_REDRAW;
}

/*
================
Func_Tac_424
================
*/
static short Func_Tac_424(HOTSPOT_ITEM *HS_Ptr)
{
    SelectTactic = 5;
    Tactic[SelectTeam] = 5;
    TacticUpdate(SelectTeam);
    return MENU_REDRAW;
}

/*
================
Func_Done

Goes back to the menu with the players
================
*/
static short Func_Done(HOTSPOT_ITEM *HS_Ptr)
{
    MenuOption = MENU_S_MN9;
    return MENU_EXIT;
}

/*
================
DisplayArrows

Draws an arrow from each player to where they run when their team attacks, and one to where they run when it defends
================
*/
static void DisplayArrows(short x, short y, short w, short h, short tabrows)
{
    short tempx;
    short tempy;
    short i;
    short temprx;    // our name
    short tempry;    // our name
    short tempdx;    // our name
    short tempdy;    // our name

    for (i = 0; i < 11; i++) {
        if (KOTeamBuffer[SelectTeam].TacticBuffer[SelectTactic].Player[i].rx > 0
                || KOTeamBuffer[SelectTeam].TacticBuffer[SelectTactic].Player[i].ry > 0) {
            tempx = w * KOTeamBuffer[SelectTeam].TacticBuffer[SelectTactic].Player[i].x;
            tempy = KOTeamBuffer[SelectTeam].TacticBuffer[SelectTactic].Player[i].y * 18;

            temprx = w * KOTeamBuffer[SelectTeam].TacticBuffer[SelectTactic].Player[i].rx - tempx;
            tempry = tempy - KOTeamBuffer[SelectTeam].TacticBuffer[SelectTactic].Player[i].ry * 18;

            DoColour(2, 0xCCCCCC);
            DoArrow(tempx + x + w / 2, h * 18 + 73 - tempy, temprx, tempry, 0);
        }

        if (KOTeamBuffer[SelectTeam].TacticBuffer[SelectTactic].Player[i].dx > 0
                || KOTeamBuffer[SelectTeam].TacticBuffer[SelectTactic].Player[i].dy > 0) {
            tempx = w * KOTeamBuffer[SelectTeam].TacticBuffer[SelectTactic].Player[i].x;
            tempy = KOTeamBuffer[SelectTeam].TacticBuffer[SelectTactic].Player[i].y * 18;

            tempdx = w * KOTeamBuffer[SelectTeam].TacticBuffer[SelectTactic].Player[i].dx - tempx;
            tempdy = KOTeamBuffer[SelectTeam].TacticBuffer[SelectTactic].Player[i].dy * 18 - tempy;

            DoColour(2, 0xCCCCCC);
            DoArrow(tempx + x + w / 2, h * 18 + 73 - tempy, tempdx, -tempdy, 0);
        }
    }
}

/*
================
Func_TacticBox

A click on the pitch. On a player it chooses them, or swaps the places of two; elsewhere it moves the chosen player there, or with
the other button sets where they run: behind their place in defence, in front of it in attack.
================
*/
static short Func_TacticBox(HOTSPOT_ITEM *HS_Ptr)
{
    short tempx;
    short tempy;
    short i;
    short MouseX, MouseY;
    long Btns;

    DoMouse(&MouseX, &MouseY, &Btns);
    Btns = DoAllMouseButtons();

    for (i = 1; i < 11; i++) {
        tempx = KOTeamBuffer[SelectTeam].TacticBuffer[SelectTactic].Player[i].x * 23;
        tempy = KOTeamBuffer[SelectTeam].TacticBuffer[SelectTactic].Player[i].y * 18;
        tempx += 131;
        tempy = 397 - tempy;
        if (MouseX < tempx + 11 && MouseX > tempx - 11 && MouseY < tempy + 9 && MouseY > tempy - 9) {
            if (TacticPlayer > 0) {
                tempx = KOTeamBuffer[SelectTeam].TacticBuffer[SelectTactic].Player[i].x;
                KOTeamBuffer[SelectTeam].TacticBuffer[SelectTactic].Player[i].x =
                        KOTeamBuffer[SelectTeam].TacticBuffer[SelectTactic].Player[TacticPlayer].x;
                KOTeamBuffer[SelectTeam].TacticBuffer[SelectTactic].Player[TacticPlayer].x = tempx;

                tempy = KOTeamBuffer[SelectTeam].TacticBuffer[SelectTactic].Player[i].y;
                KOTeamBuffer[SelectTeam].TacticBuffer[SelectTactic].Player[i].y =
                        KOTeamBuffer[SelectTeam].TacticBuffer[SelectTactic].Player[TacticPlayer].y;
                KOTeamBuffer[SelectTeam].TacticBuffer[SelectTactic].Player[TacticPlayer].y = tempy;

                tempx = KOTeamBuffer[SelectTeam].TacticBuffer[SelectTactic].Player[i].rx;
                KOTeamBuffer[SelectTeam].TacticBuffer[SelectTactic].Player[i].rx =
                        KOTeamBuffer[SelectTeam].TacticBuffer[SelectTactic].Player[TacticPlayer].rx;
                KOTeamBuffer[SelectTeam].TacticBuffer[SelectTactic].Player[TacticPlayer].rx = tempx;

                tempy = KOTeamBuffer[SelectTeam].TacticBuffer[SelectTactic].Player[i].ry;
                KOTeamBuffer[SelectTeam].TacticBuffer[SelectTactic].Player[i].ry =
                        KOTeamBuffer[SelectTeam].TacticBuffer[SelectTactic].Player[TacticPlayer].ry;
                KOTeamBuffer[SelectTeam].TacticBuffer[SelectTactic].Player[TacticPlayer].ry = tempy;

                tempx = KOTeamBuffer[SelectTeam].TacticBuffer[SelectTactic].Player[i].dx;
                KOTeamBuffer[SelectTeam].TacticBuffer[SelectTactic].Player[i].dx =
                        KOTeamBuffer[SelectTeam].TacticBuffer[SelectTactic].Player[TacticPlayer].dx;
                KOTeamBuffer[SelectTeam].TacticBuffer[SelectTactic].Player[TacticPlayer].dx = tempx;

                tempy = KOTeamBuffer[SelectTeam].TacticBuffer[SelectTactic].Player[i].dy;
                KOTeamBuffer[SelectTeam].TacticBuffer[SelectTactic].Player[i].dy =
                        KOTeamBuffer[SelectTeam].TacticBuffer[SelectTactic].Player[TacticPlayer].dy;
                KOTeamBuffer[SelectTeam].TacticBuffer[SelectTactic].Player[TacticPlayer].dy = tempy;

                TacticPlayer = -1;
            } else {
                TacticPlayer = i;
            }
            return MENU_REDRAW;
        }
    }

    if (Btns & BUTTON_CROSS) {
        if (TacticPlayer > 0) {
            tempx = MouseX - 120;
            tempx /= 23;
            tempy = MouseY - 82;
            tempy /= 18;
            tempy = 17 - tempy;
            KOTeamBuffer[SelectTeam].TacticBuffer[SelectTactic].Player[TacticPlayer].x = tempx;
            KOTeamBuffer[SelectTeam].TacticBuffer[SelectTactic].Player[TacticPlayer].y = tempy;

            KOTeamBuffer[SelectTeam].TacticBuffer[SelectTactic].Player[TacticPlayer].rx = -1;
            KOTeamBuffer[SelectTeam].TacticBuffer[SelectTactic].Player[TacticPlayer].ry = -1;

            KOTeamBuffer[SelectTeam].TacticBuffer[SelectTactic].Player[TacticPlayer].dx = -1;
            KOTeamBuffer[SelectTeam].TacticBuffer[SelectTactic].Player[TacticPlayer].dy = -1;

            TacticPlayer = -1;
        }
    } else if (Btns & BUTTON_SQUARE) {
        if (TacticPlayer > 0) {
            tempx = MouseX - 120;
            tempx /= 23;
            tempy = MouseY - 82;
            tempy /= 18;
            tempy = 17 - tempy;

            if (tempy < KOTeamBuffer[SelectTeam].TacticBuffer[SelectTactic].Player[TacticPlayer].y) {
                KOTeamBuffer[SelectTeam].TacticBuffer[SelectTactic].Player[TacticPlayer].dx = tempx;
                KOTeamBuffer[SelectTeam].TacticBuffer[SelectTactic].Player[TacticPlayer].dy = tempy;
            } else {
                KOTeamBuffer[SelectTeam].TacticBuffer[SelectTactic].Player[TacticPlayer].rx = tempx;
                KOTeamBuffer[SelectTeam].TacticBuffer[SelectTactic].Player[TacticPlayer].ry = tempy;
            }
            TacticPlayer = -1;
        }
    }

    return MENU_REDRAW;
}

/*
================
Func_Pen

The player in the chosen line takes the penalties
================
*/
static short Func_Pen(HOTSPOT_ITEM *HS_Ptr)
{
    KOTeamBuffer[SelectTeam].Pen = HS_Ptr->HS_TabRowNum;
    return MENU_REDRAW;
}

/*
================
Func_FK

The player in the chosen line takes the free kicks
================
*/
static short Func_FK(HOTSPOT_ITEM *HS_Ptr)
{
    KOTeamBuffer[SelectTeam].FK = HS_Ptr->HS_TabRowNum;
    return MENU_REDRAW;
}

/*
================
Func_Corner

The player in the chosen line takes the corners
================
*/
static short Func_Corner(HOTSPOT_ITEM *HS_Ptr)
{
    KOTeamBuffer[SelectTeam].Corner = HS_Ptr->HS_TabRowNum;
    return MENU_REDRAW;
}

/*
================
Func_Swap

Chooses one of the first eleven players, or swaps them with the one that was chosen before
================
*/
static short Func_Swap(HOTSPOT_ITEM *HS_Ptr)
{
    Pstruct tempplr;
    short plr;    // our name

    if (SelectedPlayer < 0) {
        SelectedPlayer = HS_Ptr->HS_TabRowNum;
    } else {
        plr = HS_Ptr->HS_TabRowNum;

        memcpy(&tempplr, &KOTeamBuffer[SelectTeam].Player[SelectedPlayer], sizeof(Pstruct));
        memcpy(&KOTeamBuffer[SelectTeam].Player[SelectedPlayer], &KOTeamBuffer[SelectTeam].Player[plr], sizeof(Pstruct));
        memcpy(&KOTeamBuffer[SelectTeam].Player[plr], &tempplr, sizeof(Pstruct));

        SelectedPlayer = -1;
    }

    return MENU_REDRAW;
}

/*
================
Func_SwapSub

Chooses a substitute, or swaps them with the player that was chosen before
================
*/
static short Func_SwapSub(HOTSPOT_ITEM *HS_Ptr)
{
    Pstruct tempplr;
    short plr;    // our name

    if (SelectedPlayer < 0) {
        SelectedPlayer = HS_Ptr->HS_TabRowNum + 11;
    } else {
        plr = HS_Ptr->HS_TabRowNum + 11;

        memcpy(&tempplr, &KOTeamBuffer[SelectTeam].Player[SelectedPlayer], sizeof(Pstruct));
        memcpy(&KOTeamBuffer[SelectTeam].Player[SelectedPlayer], &KOTeamBuffer[SelectTeam].Player[plr], sizeof(Pstruct));
        memcpy(&KOTeamBuffer[SelectTeam].Player[plr], &tempplr, sizeof(Pstruct));

        SelectedPlayer = -1;
    }

    return MENU_REDRAW;
}

/*
================
Func_Pitch_X1

A click in the line of the pitch whose name the function has. HS_TabRowNum says which of the 15 columns it was.
================
*/
static short Func_Pitch_X1(HOTSPOT_ITEM *HS_Ptr)
{
    return Func_Pitch_Stuff(HS_Ptr, 15 - HS_Ptr->HS_TabRowNum, 0);
}

/*
================
Func_Pitch_X2
================
*/
static short Func_Pitch_X2(HOTSPOT_ITEM *HS_Ptr)
{
    return Func_Pitch_Stuff(HS_Ptr, 15 - HS_Ptr->HS_TabRowNum, 1);
}

/*
================
Func_Pitch_X3
================
*/
static short Func_Pitch_X3(HOTSPOT_ITEM *HS_Ptr)
{
    return Func_Pitch_Stuff(HS_Ptr, 15 - HS_Ptr->HS_TabRowNum, 2);
}

/*
================
Func_Pitch_X4
================
*/
static short Func_Pitch_X4(HOTSPOT_ITEM *HS_Ptr)
{
    return Func_Pitch_Stuff(HS_Ptr, 15 - HS_Ptr->HS_TabRowNum, 3);
}

/*
================
Func_Pitch_X5
================
*/
static short Func_Pitch_X5(HOTSPOT_ITEM *HS_Ptr)
{
    return Func_Pitch_Stuff(HS_Ptr, 15 - HS_Ptr->HS_TabRowNum, 4);
}

/*
================
Func_Pitch_X6
================
*/
static short Func_Pitch_X6(HOTSPOT_ITEM *HS_Ptr)
{
    return Func_Pitch_Stuff(HS_Ptr, 15 - HS_Ptr->HS_TabRowNum, 5);
}

/*
================
Func_Pitch_X7
================
*/
static short Func_Pitch_X7(HOTSPOT_ITEM *HS_Ptr)
{
    return Func_Pitch_Stuff(HS_Ptr, 15 - HS_Ptr->HS_TabRowNum, 6);
}

/*
================
Func_Pitch_X8
================
*/
static short Func_Pitch_X8(HOTSPOT_ITEM *HS_Ptr)
{
    return Func_Pitch_Stuff(HS_Ptr, 15 - HS_Ptr->HS_TabRowNum, 7);
}

/*
================
Func_Pitch_X9
================
*/
static short Func_Pitch_X9(HOTSPOT_ITEM *HS_Ptr)
{
    return Func_Pitch_Stuff(HS_Ptr, 15 - HS_Ptr->HS_TabRowNum, 8);
}

/*
================
Func_Pitch_X10
================
*/
static short Func_Pitch_X10(HOTSPOT_ITEM *HS_Ptr)
{
    return Func_Pitch_Stuff(HS_Ptr, 15 - HS_Ptr->HS_TabRowNum, 9);
}

/*
================
Func_Pitch_X11
================
*/
static short Func_Pitch_X11(HOTSPOT_ITEM *HS_Ptr)
{
    return Func_Pitch_Stuff(HS_Ptr, 15 - HS_Ptr->HS_TabRowNum, 10);
}

/*
================
Func_Pitch_X12
================
*/
static short Func_Pitch_X12(HOTSPOT_ITEM *HS_Ptr)
{
    return Func_Pitch_Stuff(HS_Ptr, 15 - HS_Ptr->HS_TabRowNum, 11);
}

/*
================
Func_Pitch_X13
================
*/
static short Func_Pitch_X13(HOTSPOT_ITEM *HS_Ptr)
{
    return Func_Pitch_Stuff(HS_Ptr, 15 - HS_Ptr->HS_TabRowNum, 12);
}

/*
================
Func_Pitch_X14
================
*/
static short Func_Pitch_X14(HOTSPOT_ITEM *HS_Ptr)
{
    return Func_Pitch_Stuff(HS_Ptr, 15 - HS_Ptr->HS_TabRowNum, 13);
}

/*
================
Func_Pitch_X15
================
*/
static short Func_Pitch_X15(HOTSPOT_ITEM *HS_Ptr)
{
    return Func_Pitch_Stuff(HS_Ptr, 15 - HS_Ptr->HS_TabRowNum, 14);
}

/*
================
Func_Pitch_X16
================
*/
static short Func_Pitch_X16(HOTSPOT_ITEM *HS_Ptr)
{
    return Func_Pitch_Stuff(HS_Ptr, 15 - HS_Ptr->HS_TabRowNum, 15);
}

/*
================
Func_Pitch_X17
================
*/
static short Func_Pitch_X17(HOTSPOT_ITEM *HS_Ptr)
{
    return Func_Pitch_Stuff(HS_Ptr, 15 - HS_Ptr->HS_TabRowNum, 16);
}

/*
================
Func_Pitch_X18
================
*/
static short Func_Pitch_X18(HOTSPOT_ITEM *HS_Ptr)
{
    return Func_Pitch_Stuff(HS_Ptr, 15 - HS_Ptr->HS_TabRowNum, 17);
}

/*
================
Func_SubsOrNot

Switches between the first eleven and the substitutes
================
*/
static short Func_SubsOrNot(HOTSPOT_ITEM *HS_Ptr)
{
    if (ShowingSubs == 1) {
        ShowingSubs = 0;
    } else {
        ShowingSubs = 1;
    }
    return MENU_REDRAW;
}

/*
================
DoCursor

Makes the pointer a box while it is on the pitch, and an arrow elsewhere
================
*/
static void DoCursor(short x, short y, short w, short h, short tabrows)
{
    short MouseX, MouseY;
    long Btns;

    DoMouseCoords(&MouseX, &MouseY, &Btns);
    Btns = DoAllMouseButtons();
    if (MouseX >= 120 && MouseY >= 82 && MouseX < 535 && MouseY < 353) {
        if (CursorStuff == 0) {
            MakeHighlightABox();
        }
        CursorStuff = 1;
    } else {
        if (CursorStuff != 0) {
            MakeHighlightAnIcon();
        }
        CursorStuff = 0;
    }
}

/*
================
Func_Bye
================
*/
static void Func_Bye(void)
{
    Edit0 = 0;
    Edit1 = 0;
    CopyTeams(0);
    CopyTeams(1);
}

static SPECIAL_ANIMATION UpDateCursor = { 1, 1, DoCursor };

MENU_ITEM Menu_M_MN8[] = {
    { M_INIT, { { 0, 0, 0, 0 } }, Init_M_MN8, NULL },
    { M_BACKGROUND_IMM, { { 0, 0, 0, 0 } }, (void *) B_Tactics_And_Squad, NULL },
    { M_COMPLETE, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 3, NULL },
    { M_TEXT_PTR_CPTR, { { 40, 13, ALIGN_LEFT, 0 } }, PCVar2, NULL },
    { M_TEXT_IMM, { { 600, 13, ALIGN_RIGHT, 0 } }, (void *) 189, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_ANIMATION, { { 10, 20, 100, 25 } }, &UpDateCursor, NULL },
    { M_SPECIAL, { { 0, 0, 0, 0 } }, DoCursor, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_ICON_SPTR, { { 134, 410, ALIGN_TOP, 0 } }, Var2, Func_Tac_442 },
    { M_ICON_SPTR, { { 208, 410, ALIGN_TOP, 0 } }, &Var2[1], Func_Tac_532 },
    { M_ICON_SPTR, { { 282, 410, ALIGN_TOP, 0 } }, &Var2[2], Func_Tac_352 },
    { M_ICON_SPTR, { { 356, 410, ALIGN_TOP, 0 } }, &Var2[3], Func_Tac_433 },
    { M_ICON_SPTR, { { 430, 410, ALIGN_TOP, 0 } }, &Var2[4], Func_Tac_523 },
    { M_ICON_SPTR, { { 504, 410, ALIGN_TOP, 0 } }, &Var2[5], Func_Tac_424 },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, Var1, NULL },
    { M_TEXT_IMM, { { 134, 400, ALIGN_CENTRE, 0 } }, (void *) 267, NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var1[1], NULL },
    { M_TEXT_IMM, { { 208, 400, ALIGN_CENTRE, 0 } }, (void *) 268, NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var1[2], NULL },
    { M_TEXT_IMM, { { 282, 400, ALIGN_CENTRE, 0 } }, (void *) 269, NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var1[3], NULL },
    { M_TEXT_IMM, { { 356, 400, ALIGN_CENTRE, 0 } }, (void *) 270, NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var1[4], NULL },
    { M_TEXT_IMM, { { 430, 400, ALIGN_CENTRE, 0 } }, (void *) 271, NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var1[5], NULL },
    { M_TEXT_IMM, { { 504, 400, ALIGN_CENTRE, 0 } }, (void *) 272, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_SPECIAL, { { 120, 82, 23, 15 } }, DisplayArrows, NULL },
    { M_SPECIAL, { { 120, 82, 23, 15 } }, DoTactic, NULL },
    { M_ICON_IMM, { { 60, 449, ALIGN_TOP, 0 } }, (void *) I_NTriangle, NULL },
    { M_END, { { 320, 452, ALIGN_CENTRE, 0 } }, NULL, MakeHighlightAnIcon }
};
