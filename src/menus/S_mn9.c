// S_mn9.c -- the players of a team: the first eleven and the substitutes, how good they are, and the exchange of two of them

#include "common.h"

extern short PitchType;
extern short DrawRule;
static short Func_CheckText(short Flag);
static short Func_Pen(HOTSPOT_ITEM *HS_Ptr);
static short Func_FK(HOTSPOT_ITEM *HS_Ptr);
static short Func_Corner(HOTSPOT_ITEM *HS_Ptr);
static void Func_Bye(void);
static short Func_Done(HOTSPOT_ITEM *HS_Ptr);
static short Func_Tactics(HOTSPOT_ITEM *HS_Ptr);
static short Func_Swap(HOTSPOT_ITEM *HS_Ptr);
static short Func_SwapSub(HOTSPOT_ITEM *HS_Ptr);
static void SetTableRowSpecial(short x, short y, short w, short h, short tabrow);

static short SelectedPlayer = -1;    // the player that is to be swapped; -1 when none is chosen
static short TacticPlayer = -1;
static short MakingRun = -1;
// how much each ability counts for a position, in percent: keeping, tackling, passing and shooting
short SkillTable[13][4] = {
    { 95, 5 },
    { 0, 90, 5, 5 },
    { 0, 90, 10 },
    { 0, 50, 40, 10 },
    { 0, 75, 25 },
    { 0, 30, 50, 20 },
    { 0, 60, 40 },
    { 0, 5, 75, 20 },
    { 0, 0, 30, 70 },
    { 0, 0, 50, 50 },
    { 0, 0, 10, 90 },
    { 0, 0, 20, 80 },
    { 0, 0, 5, 95 }
};
// the same for pace, stamina, resilience and power
short PhysicalTable[13][4] = {
    { 40, 30, 0, 30 },
    { 60, 30, 0, 10 },
    { 10, 30, 0, 60 },
    { 55, 30, 0, 15 },
    { 5, 30, 0, 65 },
    { 30, 30, 0, 40 },
    { 0, 30, 0, 70 },
    { 25, 30, 0, 45 },
    { 45, 30, 0, 25 },
    { 70, 30 },
    { 10, 30, 0, 60 },
    { 50, 30, 0, 20 },
    { 65, 30, 0, 5 }
};
static short TacticStyle;
static short TempTeam;
static short Counter;    // how many substitutes the team has

/*
================
RatePlayer

How good a player is at their position: Skill with the ball, and Physical for strength
================
*/
void RatePlayer(Pstruct *tempplr, short *Skill, short *Physical)
{
    short Stat1;    // our name
    short Stat2;    // our name
    short Stat3;    // our name
    short Stat4;    // our name
    short Total;    // our name

    Stat1 = tempplr->Pace * PhysicalTable[tempplr->Pos][0];
    Stat2 = tempplr->Stamina * PhysicalTable[tempplr->Pos][1];
    Stat3 = tempplr->Resilience * PhysicalTable[tempplr->Pos][2];
    Stat4 = tempplr->Power * PhysicalTable[tempplr->Pos][3];
    Stat1 += tempplr->Pace;
    Stat2 += tempplr->Stamina;
    Stat3 += tempplr->Resilience;
    Stat4 += tempplr->Power;

    Total = Stat1 + Stat2 + Stat3 + Stat4;
    Total /= 100;

    *Physical = Total;

    Stat1 = tempplr->Keeping * SkillTable[tempplr->Pos][0];
    Stat2 = tempplr->Tackling * SkillTable[tempplr->Pos][1];
    Stat3 = tempplr->Passing * SkillTable[tempplr->Pos][2];
    Stat4 = tempplr->Shooting * SkillTable[tempplr->Pos][3];
    Stat1 += tempplr->Keeping;
    Stat2 += tempplr->Tackling;
    Stat3 += tempplr->Passing;
    Stat4 += tempplr->Shooting;

    Total = Stat1 + Stat2 + Stat3 + Stat4;
    Total /= 100;

    *Skill = Total;
}

static MENU_ITEM BLANK_TABLE[] = { { M_END, { { 0, 0, 0, 0 } }, NULL, NULL } };

/*
================
Init_S_MN9

Fills the two tables with the players. The one that was chosen shows all of their abilities at the bottom of the screen.
================
*/
void Init_S_MN9(void)
{
    short i;
    static char String[32][70];
    static char String1[2];
    static char String2[2];
    static Pstruct tempplr;

    if (IsItNewMenu()) {
        SelectTactic = Tactic[SelectTeam];
        SelectedPlayer = -1;
        TacticPlayer = -1;
        TacticStyle = 1;

        EmployButton(BUTTON_TRIANGLE, Func_Done);
        EmployButton(BUTTON_SQUARE, Func_Tactics);
    }

    PCVar2[0] = KOTeamBuffer[SelectTeam].Name;
    PCVar2[1] = KOTeamBuffer[SelectTeam].TacticBuffer[Tactic[SelectTeam]].Name;

    sprintf(String1, "%s", GetTextAddr(41));
    sprintf(String2, "%s", GetTextAddr(14));

    Counter = 0;
    for (i = 0; i < 11; i++) {
        PCVar3[i] = String1;
        PCVar4[i] = String1;
        PCVar5[i] = String1;

        tempplr = KOTeamBuffer[SelectTeam].Player[i];

        Var3[i] = FCOL_Black;
        sprintf(String[i], "%s", tempplr.Name);
        Var8[i] = tempplr.Pos + 47;
        PCVar1[i] = String[i];
        Var1[i] = i + 1;

        RatePlayer(&tempplr, &Var5[i], &Var6[i]);
    }

    for (i = 11; i < 23; i++) {
        tempplr = KOTeamBuffer[SelectTeam].Player[i];

        if (KOTeamBuffer[SelectTeam].Player[i].Name[0] != '\0') {
            PCVar3[i] = String1;
            PCVar4[i] = String1;
            PCVar5[i] = String1;

            tempplr = KOTeamBuffer[SelectTeam].Player[i];

            Var3[i] = FCOL_Black;
            sprintf(String[i], "%s", tempplr.Name);
            Var8[i] = tempplr.Pos + 47;
            PCVar1[i] = String[i];
            Var1[i] = i + 1;

            RatePlayer(&tempplr, &Var5[i], &Var6[i]);

            Counter++;
        }
    }

    PCVar3[KOTeamBuffer[SelectTeam].Pen] = String2;
    PCVar4[KOTeamBuffer[SelectTeam].FK] = String2;
    PCVar5[KOTeamBuffer[SelectTeam].Corner] = String2;

    if (SelectedPlayer > -1) {
        Var3[SelectedPlayer] = FCOL_Highlight;
        tempplr = KOTeamBuffer[SelectTeam].Player[SelectedPlayer];

        Var4[0] = tempplr.Pace;
        Var4[1] = tempplr.Stamina;
        Var4[2] = tempplr.Resilience;
        Var4[3] = tempplr.Power;
        Var4[4] = tempplr.Keeping;
        Var4[5] = tempplr.Tackling;
        Var4[6] = tempplr.Passing;
        Var4[7] = tempplr.Shooting;
        Var4[8] = tempplr.Pos + 83;

        Var4[9] = 1413;
        Var4[10] = 1414;
        Var4[11] = 1415;
        Var4[12] = 1416;
        Var4[13] = 1417;
        Var4[14] = 1418;
        Var4[15] = 1419;
        Var4[16] = 1420;
    } else {
        Var3[SelectedPlayer] = FCOL_Black;    // BUG: SelectedPlayer is -1 here, so this writes in front of Var3[]

        Var4[0] = -32768;
        Var4[1] = -32768;
        Var4[2] = -32768;
        Var4[3] = -32768;
        Var4[4] = -32768;
        Var4[5] = -32768;
        Var4[6] = -32768;
        Var4[7] = -32768;
        Var4[8] = -1;

        Var4[9] = -1;
        Var4[10] = -1;
        Var4[11] = -1;
        Var4[12] = -1;
        Var4[13] = -1;
        Var4[14] = -1;
        Var4[15] = -1;
        Var4[16] = -1;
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
Func_Done

Goes back to the menu with the options of the teams
================
*/
static short Func_Done(HOTSPOT_ITEM *HS_Ptr)
{
    MenuOption = MENU_A_MN4;
    SelectedPlayer = -1;
    return MENU_EXIT;
}

/*
================
Func_Tactics

Goes to the menu with the tactics
================
*/
static short Func_Tactics(HOTSPOT_ITEM *HS_Ptr)
{
    MenuOption = MENU_M_MN8;
    return MENU_EXIT;
}

/*
================
Func_Pen

The player in the chosen line takes the penalties. No table uses this function, nor the two that follow.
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
    short SwapPlayer;    // our name

    if (SelectedPlayer < 0) {
        SelectedPlayer = HS_Ptr->HS_TabRowNum;
    } else {
        SwapPlayer = HS_Ptr->HS_TabRowNum;

        memcpy(&tempplr, &KOTeamBuffer[SelectTeam].Player[SelectedPlayer], sizeof(Pstruct));
        memcpy(&KOTeamBuffer[SelectTeam].Player[SelectedPlayer], &KOTeamBuffer[SelectTeam].Player[SwapPlayer], sizeof(Pstruct));
        memcpy(&KOTeamBuffer[SelectTeam].Player[SwapPlayer], &tempplr, sizeof(Pstruct));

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
    short SwapPlayer;    // our name

    if (SelectedPlayer < 0) {
        SelectedPlayer = HS_Ptr->HS_TabRowNum + 11;
    } else {
        SwapPlayer = HS_Ptr->HS_TabRowNum + 11;

        memcpy(&tempplr, &KOTeamBuffer[SelectTeam].Player[SelectedPlayer], sizeof(Pstruct));
        memcpy(&KOTeamBuffer[SelectTeam].Player[SelectedPlayer], &KOTeamBuffer[SelectTeam].Player[SwapPlayer], sizeof(Pstruct));
        memcpy(&KOTeamBuffer[SelectTeam].Player[SwapPlayer], &tempplr, sizeof(Pstruct));

        SelectedPlayer = -1;
    }
    return MENU_REDRAW;
}

/*
================
Func_Bye
================
*/
static void Func_Bye(void)
{
    ViewSquad = -1;
    Edit0 = 0;
    Edit1 = 0;
    CopyTeams(0);
    CopyTeams(1);
}

/*
================
SetTableRowSpecial

Gives the table of the substitutes as many lines as there are substitutes
================
*/
static void SetTableRowSpecial(short x, short y, short w, short h, short tabrow)
{
    SetMenuTableRows(Counter);
}

static MENU_ITEM Menu_Tab1[] = {
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_ICON_IMM, { { 40, 96, ALIGN_CENTRE, 0 } }, (void *) I_SButIn, Func_Swap },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, Var3, NULL },
    { M_NUMBER_SPTR, { { 40, 96, ALIGN_CENTRE, 2 } }, Var1, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_TEXT_PTR_CPTR, { { 60, 96, ALIGN_LEFT, 4 } }, PCVar1, NULL },
    { M_TEXT_SPTR, { { 195, 96, ALIGN_LEFT, 2 } }, Var8, NULL },
    { M_NUMBER_SPTR, { { 245, 96, ALIGN_CENTRE, 2 } }, Var5, NULL },
    { M_NUMBER_SPTR, { { 284, 96, ALIGN_CENTRE, 2 } }, Var6, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static MENU_ITEM Menu_Tab2[] = {
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_ICON_IMM, { { 40, 96, ALIGN_CENTRE, 0 } }, (void *) I_SButIn, Func_SwapSub },
    { M_HOTSPOT, { { 31, 91, 10, 10 } }, (void *) -1, Func_SwapSub },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, &Var3[11], NULL },
    { M_NUMBER_SPTR, { { 40, 96, ALIGN_CENTRE, 2 } }, &Var1[11], NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_TEXT_PTR_CPTR, { { 60, 96, ALIGN_LEFT, 4 } }, &PCVar1[11], NULL },
    { M_TEXT_SPTR, { { 195, 96, ALIGN_LEFT, 2 } }, &Var8[11], NULL },
    { M_NUMBER_SPTR, { { 245, 96, ALIGN_CENTRE, 2 } }, &Var5[11], NULL },
    { M_NUMBER_SPTR, { { 284, 96, ALIGN_CENTRE, 2 } }, &Var6[11], NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

MENU_ITEM Menu_S_MN9[] = {
    { M_INIT, { { 0, 0, 0, 0 } }, Init_S_MN9, NULL },
    { M_BACKGROUND_IMM, { { 0, 0, 0, 0 } }, (void *) B_RingB2, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 3, NULL },
    { M_TEXT_PTR_CPTR, { { 40, 13, ALIGN_LEFT, 0 } }, PCVar2, NULL },
    { M_TEXT_IMM, { { 600, 13, ALIGN_RIGHT, 0 } }, (void *) 952, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_COMPLETE, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_TABLE, { { 0, 0, 11, 27 } }, Menu_Tab1, NULL },
    { M_SPECIAL, { { 0, 0, 0, 0 } }, SetTableRowSpecial, NULL },
    { M_TABLE, { { 310, 0, 0, 27 } }, Menu_Tab2, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_Yellow, NULL },
    { M_TEXT_IMM, { { 245, 60, ALIGN_CENTRE, 0 } }, (void *) 1421, NULL },
    { M_TEXT_IMM, { { 284, 60, ALIGN_CENTRE, 0 } }, (void *) 1422, NULL },
    { M_TEXT_IMM, { { 555, 60, ALIGN_CENTRE, 0 } }, (void *) 1421, NULL },
    { M_TEXT_IMM, { { 594, 60, ALIGN_CENTRE, 0 } }, (void *) 1422, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_Highlight, NULL },
    { M_TEXT_SPTR, { { 142, 419, ALIGN_CENTRE, 0 } }, &Var4[9], NULL },
    { M_TEXT_SPTR, { { 190, 419, ALIGN_CENTRE, 0 } }, &Var4[10], NULL },
    { M_TEXT_SPTR, { { 238, 419, ALIGN_CENTRE, 0 } }, &Var4[11], NULL },
    { M_TEXT_SPTR, { { 286, 419, ALIGN_CENTRE, 0 } }, &Var4[12], NULL },
    { M_TEXT_SPTR, { { 362, 419, ALIGN_CENTRE, 0 } }, &Var4[13], NULL },
    { M_TEXT_SPTR, { { 410, 419, ALIGN_CENTRE, 0 } }, &Var4[14], NULL },
    { M_TEXT_SPTR, { { 458, 419, ALIGN_CENTRE, 0 } }, &Var4[15], NULL },
    { M_TEXT_SPTR, { { 506, 419, ALIGN_CENTRE, 0 } }, &Var4[16], NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_TEXT_SPTR, { { 122, 432, ALIGN_RIGHT, 0 } }, &Var4[8], NULL },
    { M_NUMBER_SPTR, { { 142, 432, ALIGN_CENTRE, 0 } }, Var4, NULL },
    { M_NUMBER_SPTR, { { 190, 432, ALIGN_CENTRE, 0 } }, &Var4[1], NULL },
    { M_NUMBER_SPTR, { { 238, 432, ALIGN_CENTRE, 0 } }, &Var4[2], NULL },
    { M_NUMBER_SPTR, { { 286, 432, ALIGN_CENTRE, 0 } }, &Var4[3], NULL },
    { M_NUMBER_SPTR, { { 362, 432, ALIGN_CENTRE, 0 } }, &Var4[4], NULL },
    { M_NUMBER_SPTR, { { 410, 432, ALIGN_CENTRE, 0 } }, &Var4[5], NULL },
    { M_NUMBER_SPTR, { { 458, 432, ALIGN_CENTRE, 0 } }, &Var4[6], NULL },
    { M_NUMBER_SPTR, { { 506, 432, ALIGN_CENTRE, 0 } }, &Var4[7], NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_ICON_IMM, { { 60, 449, ALIGN_TOP, 0 } }, (void *) I_NTriangle, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_Black, NULL },
    { M_TEXT_IMM, { { 550, 459, ALIGN_TOPRIGHT, 0 } }, (void *) 189, NULL },
    { M_ICON_IMM, { { 580, 449, ALIGN_TOP, 0 } }, (void *) I_NSquare, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_END, { { 320, 452, ALIGN_CENTRE, 0 } }, NULL, Func_NoExit }
};
