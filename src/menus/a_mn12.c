// a_mn12.c -- the menu in which a league is put together: its rules and how many teams it has

#include "common.h"

static short Func_LegsL(HOTSPOT_ITEM *HS_Ptr);
static short Func_ChangeSort(HOTSPOT_ITEM *HS_Ptr);
static short Func_TeamsL(HOTSPOT_ITEM *HS_Ptr);
static short Func_GameModes(HOTSPOT_ITEM *HS_Ptr);
static short Func_Quit(HOTSPOT_ITEM *HS_Ptr);
static short Func_CheckText(short Flag);
static short Func_EnterName(HOTSPOT_ITEM *HS_Ptr);
static short Func_Points(HOTSPOT_ITEM *HS_Ptr);
static short Func_LegsR(HOTSPOT_ITEM *HS_Ptr);
static short Func_TeamsR(HOTSPOT_ITEM *HS_Ptr);
static short Func_Done(HOTSPOT_ITEM *HS_Ptr);
static short Func_MainMenu(HOTSPOT_ITEM *HS_Ptr);

static short SubsRule = 3;
static short PointsForWin = 3;
static short Legs = 2;
static short Teams = 8;
static short PitchType;
short LeagueTeams[18][2];
LeagueDataT LeagueDesigner;
static short Duration;
static short SortFlag;
static short Sort1;
static short Sort2;
static short Sort3;
static char String1[10];
static char String2[10];
static char String3[10];
static char String4[300];
static char String5[10];
static char String6[10];
static char String7[10];
static char LeagueNameString[32];

/*
================
Init_A_MN12

Resets the league settings on first entry and fills the text, button icons and colours shown by the menu
================
*/
void Init_A_MN12(void)
{
    if (IsItNewMenu()) {
        EmployButton(BUTTON_TRIANGLE, Func_MainMenu);
        EmployButton(BUTTON_CIRCLE, Func_Done);

        if (FirstTimeEntry) {
            FirstTimeEntry = FALSE;
            PitchType = 4;
            Duration = 1;
            SubsRule = 3;
            PointsForWin = 3;
            Legs = 2;
            SortFlag = 0;
            Sort1 = 0;
            Sort2 = 1;
            Sort3 = 2;
            Teams = 8;
            sprintf(LeagueNameString, "");
        }
    }

    CompetitionFlag = COMPETITION_LEAGUE;

    sprintf(String1, "%d", SubsRule);
    sprintf(String2, "%d", PointsForWin);
    sprintf(String3, "%d", Legs);

    Var11[0] = 1007;

    sprintf(String5, "%d", Teams);

    PCVar1[0] = GetTextAddr(930);

    Var1[0] = GetTextForPitchType(PitchType);
    Var1[1] = GetTextForDurationType(Duration);
    PCVar1[1] = String1;
    PCVar1[2] = String2;
    PCVar1[3] = String3;
    PCVar1[5] = String5;
    PCVar1[6] = String6;

    if (Sort1 == 0) {
        Var10[0] = I_SButIn1;
        Var10[1] = I_SButIn;
        Var10[2] = I_SButIn;
        Var10[3] = I_SButIn1;
    } else {
        Var10[0] = I_SButIn;
        Var10[1] = I_SButIn1;
        Var10[2] = I_SButIn1;
        Var10[3] = I_SButIn;
    }

    if (Sort1 == 0) {
        Var11[0] = 1005;
        Var11[1] = 1006;
    } else {
        Var11[0] = 1006;
        Var11[1] = 1005;
    }

    if (Sort1 == 0) {
        Var15[0] = FCOL_Yellow;
        Var15[1] = FCOL_White;
        Var15[2] = FCOL_White;
        Var15[3] = FCOL_Yellow;
    } else {
        Var15[0] = FCOL_White;
        Var15[1] = FCOL_Yellow;
        Var15[2] = FCOL_Yellow;
        Var15[3] = FCOL_White;
    }
}

/*
================
Func_Points

A win gives two or three points
================
*/
static short Func_Points(HOTSPOT_ITEM *HS_Ptr)
{
    if (PointsForWin == 2) {
        PointsForWin = 3;
    } else {
        PointsForWin = 2;
    }
    return MENU_REDRAW;
}

/*
================
Func_LegsR

One or two matches between two teams
================
*/
static short Func_LegsR(HOTSPOT_ITEM *HS_Ptr)
{
    Legs++;

    if (Legs > 2) {
        Legs = 1;
    }

    return MENU_REDRAW;
}

/*
================
Func_LegsL
================
*/
static short Func_LegsL(HOTSPOT_ITEM *HS_Ptr)
{
    Legs--;
    if (Legs < 1) {
        Legs = 2;
    }

    return MENU_REDRAW;
}

/*
================
Func_ChangeSort

Swaps the first two rules that decide between teams with the same points
================
*/
static short Func_ChangeSort(HOTSPOT_ITEM *HS_Ptr)
{
    if (Sort1 == 0) {
        Sort1 = 1;
        Sort2 = 0;
    } else {
        Sort1 = 0;
        Sort2 = 1;
    }

    return MENU_REDRAW;
}

/*
================
Func_TeamsR

A league has 3 to 18 teams. Behind the last number comes the first one.
================
*/
static short Func_TeamsR(HOTSPOT_ITEM *HS_Ptr)
{
    Teams++;

    if (Teams > 18) {
        Teams = 3;
    }
    return MENU_REDRAW;
}

/*
================
Func_TeamsL
================
*/
static short Func_TeamsL(HOTSPOT_ITEM *HS_Ptr)
{
    Teams--;

    if (Teams < 3) {
        Teams = 18;
    }
    return MENU_REDRAW;
}

/*
================
Func_GameModes

Back to the menu of the competitions
================
*/
static short Func_GameModes(HOTSPOT_ITEM *HS_Ptr)
{
    MenuOption = MENU_A_MN10;
    MenuCameFrom = MENU_A_MN12;

    return MENU_EXIT;
}

/*
================
Func_Quit

Back to the menu of the competitions
================
*/
static short Func_Quit(HOTSPOT_ITEM *HS_Ptr)
{
    MenuOption = MENU_A_MN10;
    return MENU_EXIT;
}

/*
================
Func_CheckText

Is meant to be called when the name of the league has been typed
================
*/
static short Func_CheckText(short Flag)
{
    return MENU_REDRAW;
}

/*
================
Func_EnterName

guess: this was meant to let the player type the name of the league. It only describes where and how that would be done, and nothing uses the
description.
================
*/
static short Func_EnterName(HOTSPOT_ITEM *HS_Ptr)
{
    EXTI_InitTextInfoT LeagueName;

    memset(&LeagueName, 0, sizeof(EXTI_InitTextInfoT));
    LeagueName.XPos = HS_Ptr->HS_XPos + 10;
    LeagueName.YPos = HS_Ptr->HS_YPos + 6;
    LeagueName.MaxWidth = HS_Ptr->HS_XSize - 20;
    LeagueName.MaxLines = 1;
    LeagueName.DestStr = LeagueNameString;
    LeagueName.EndFn = Func_CheckText;
    LeagueName.MaxChars = 32;
    LeagueName.ValidChrs = NULL;
    LeagueName.InStr = "";
    LeagueName.Flags = 0;

    return MENU_REDRAW;
}

/*
================
Func_Done

Sets up the league with these rules and goes on to the choice of its teams
================
*/
static short Func_Done(HOTSPOT_ITEM *HS_Ptr)
{
    short i;
    short TempRef;

    if (Teams >= 2) {
        LeagueSetup(&LeagueDesigner, Teams, Legs, PointsForWin, Sort1, Sort2, Sort3, SubsRule, PitchType, Duration, PCVar1[0]);

        for (i = 0; i < 18; i++) {
            LeagueTeams[i][0] = TEAM_NONE;
            LeagueTeams[i][1] = 0;
        }
        MenuOption = MENU_A_MN0;

        if (RandomRef == TRUE) {
            TempRef = 32;
        } else {
            TempRef = Referee;
        }
        LeagueSetupOptions(&LeagueDesigner, TempRef, BallType, KOSpeed, WindOption, DayNight, Proffesional, Pushing, Backpass, Offside);

        return MENU_EXIT;
    } else {
        return MENU_REDRAW;
    }
}

/*
================
Func_MainMenu

Gives up the league and goes back to the menu of the competitions
================
*/
static short Func_MainMenu(HOTSPOT_ITEM *HS_Ptr)
{
    FreeMemory_League(&LeagueDesigner);
    MenuOption = MENU_A_MN10;
    return MENU_EXIT;
}

/*
================
Func_DrawBar
================
*/
void Func_DrawBar(short x, short y, short w, short h, short tabrow)
{
    DoColour(2, 0x269999);
    DoFill(100, 149, 440, 2);
}

MENU_ITEM Menu_A_MN12[] = {
    { M_INIT, { { 0, 0, 0, 0 } }, Init_A_MN12, NULL },
    { M_BACKGROUND_IMM, { { 0, 0, 0, 0 } }, (void *) B_1Panel, NULL },
    { M_SPECIAL, { { 0, 0, 0, 0 } }, Func_DrawBar, NULL },
    { M_COMPLETE, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 3, NULL },
    { M_TEXT_IMM, { { 320, 13, ALIGN_CENTRE, 0 } }, (void *) 1000, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 3, NULL },
    { M_TEXT_IMM, { { 100, 184, ALIGN_TOPLEFT, 0 } }, (void *) 1001, NULL },
    { M_TEXT_IMM, { { 100, 259, ALIGN_TOPLEFT, 0 } }, (void *) 1002, NULL },
    { M_TEXT_IMM, { { 100, 349, ALIGN_TOPLEFT, 0 } }, (void *) 1003, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 3, NULL },
    { M_TEXT_PTR_CPTR, { { 320, 122, ALIGN_CENTRE, 0 } }, PCVar1, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 3, NULL },
    { M_TEXT_PTR_CPTR, { { 487, 184, ALIGN_TOP, 0 } }, &PCVar1[5], NULL },
    { M_ICON_IMM, { { 519, 198, ALIGN_TOPLEFT, 0 } }, (void *) I_SButIn, Func_TeamsR },
    { M_TEXT_PTR_CPTR, { { 487, 259, ALIGN_TOP, 0 } }, &PCVar1[3], NULL },
    { M_ICON_IMM, { { 519, 273, ALIGN_TOPLEFT, 0 } }, (void *) I_SButIn, Func_LegsR },
    { M_TEXT_PTR_CPTR, { { 487, 349, ALIGN_TOP, 0 } }, &PCVar1[2], NULL },
    { M_ICON_IMM, { { 519, 363, ALIGN_TOPLEFT, 0 } }, (void *) I_SButIn, Func_Points },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_ICON_IMM, { { 580, 449, ALIGN_TOP, 0 } }, (void *) I_NCircle, NULL },
    { M_ICON_IMM, { { 60, 449, ALIGN_TOP, 0 } }, (void *) I_NTriangle, NULL },
    { M_END, { { 320, 452, ALIGN_CENTRE, 0 } }, NULL, Func_NoExit }
};
