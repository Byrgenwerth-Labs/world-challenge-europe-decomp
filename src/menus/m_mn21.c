// m_mn21.c -- the menu for training: with the whole team, free kicks, corners and penalties

#include "common.h"

extern short PitchType;
extern short DrawRule;
static short Func_KeeperSkill2(HOTSPOT_ITEM *HS_Ptr);
static short Func_Done(HOTSPOT_ITEM *HS_Ptr);
static short Func_Team_Practice(HOTSPOT_ITEM *HS_Ptr);
static short Func_Free_Kick_Practice(HOTSPOT_ITEM *HS_Ptr);
static short Func_Corner_Practice(HOTSPOT_ITEM *HS_Ptr);
static short Func_Pen_Practice(HOTSPOT_ITEM *HS_Ptr);
static short Func_BallControl1(HOTSPOT_ITEM *HS_Ptr);
static short Func_Tactic1(HOTSPOT_ITEM *HS_Ptr);
static void Func_DrawLines(short x, short y, short w, short h, short tabrow);

static char *MN21HomeNames[23] = {
    "Player 1", "Player 2", "Player 3", "Player 4", "Player 5", "Player 6", "Player 7", "Player 8", "Player 9",
    "Player 10", "Player 11", "Player 12", "Player 13", "Player 14", "Player 15", "Player 16", "Player 17",
    "Player 18", "Player 19", "Player 20", "Player 21", "Player 22", "Player 23"
};
static char *MN21AwayNames[23] = {
    "Player A", "Player B", "Player C", "Player D", "Player E", "Player F", "Player G", "Player H", "Player I",
    "Player J", "Player K", "Player L", "Player M", "Player N", "Player O", "Player P", "Player Q", "Player R",
    "Player S", "Player T", "Player U", "Player V", "Player W"
};
static short UpDownPitch;    // which way the first team plays, always 1

/*
================
SetupDummyPlayerAndTeamStuff

Gives both teams and their players names that stand for nobody
================
*/
void SetupDummyPlayerAndTeamStuff(void)
{
    short i;

    sprintf(KOTeamBuffer[0].Name, "%s", GetTextAddr(1302));
    sprintf(KOTeamBuffer[1].Name, "%s", GetTextAddr(1303));

    sprintf(KOTeamBuffer[0].Filename, "");
    sprintf(KOTeamBuffer[1].Filename, "");

    for (i = 0; i < 23; i++) {
        sprintf(KOTeamBuffer[0].Player[i].Name, "%s", MN21HomeNames[i]);
        sprintf(KOTeamBuffer[1].Player[i].Name, "%s", MN21AwayNames[i]);
    }
}

static short OldTeam[] = { -1, -1 };    // the teams that were chosen before the training; -1 when none are kept

/*
================
Init_M_MN21

Keeps the chosen teams, puts two fixed ones in their place, and shows the options as they are set
================
*/
void Init_M_MN21(void)
{
    if (IsItNewMenu()) {
        if (OldTeam[0] < 0) {
            OldTeam[0] = KOTeam[0];
        }
        if (OldTeam[1] < 0) {
            OldTeam[1] = KOTeam[1];
        }

        EmployButton(BUTTON_TRIANGLE, Func_Done);

        CompetitionFlag = COMPETITION_PRACTICE;

        KOTeam[0] = 1;
        KOTeam[1] = 31;
        CopyTeams(0);
        CopyTeams(1);
    }

    TeamsCanControl[0] = 1;
    TeamsCanControl[1] = 0;

    UpDownPitch = 1;

    SetupDummyPlayerAndTeamStuff();

    if (BallControl[0] == 0) {
        Var2[0] = 21;
    } else if (BallControl[0] == 1) {
        Var2[0] = 22;
    } else {
        Var2[0] = 23;
    }

    if (KeeperSkill[1] == 0) {
        Var2[1] = 380;
    } else if (KeeperSkill[1] == 1) {
        Var2[1] = 381;
    } else if (KeeperSkill[1] == 2) {
        Var2[1] = 382;
    } else {
        Var2[1] = 627;
    }

    if (Tactic[0] == 0) {
        Var2[2] = 267;
    } else if (Tactic[0] == 1) {
        Var2[2] = 268;
    } else if (Tactic[0] == 2) {
        Var2[2] = 269;
    } else if (Tactic[0] == 3) {
        Var2[2] = 270;
    } else if (Tactic[0] == 4) {
        Var2[2] = 271;
    } else {
        Var2[2] = 272;
    }
}

/*
================
Func_Done

Goes back to the main menu with the teams that were chosen before
================
*/
static short Func_Done(HOTSPOT_ITEM *HS_Ptr)
{
    MenuOption = MENU_A_MN1;
    KOTeam[0] = OldTeam[0];
    KOTeam[1] = OldTeam[1];
    OldTeam[0] = -1;
    OldTeam[1] = -1;
    return MENU_EXIT;
}

/*
================
Func_Team_Practice

Training with the whole team
================
*/
static short Func_Team_Practice(HOTSPOT_ITEM *HS_Ptr)
{
    EnterGameInfoT *Info;

    MenuCameFrom = MenuOption;
    Info = GetEnterInfo();
    PracticeType = 1;
    Toss = 0;
    Challenge = 0;
    SetupKickOff(KOTeam[0], KOTeam[1]);
    Info->PlayOptions.WhichWay = UpDownPitch;
    Info->PlayOptions.KickOff = OFF;
    MenuOption = MENU_M_MN9;
    return MENU_EXIT;
}

/*
================
Func_Free_Kick_Practice
================
*/
static short Func_Free_Kick_Practice(HOTSPOT_ITEM *HS_Ptr)
{
    EnterGameInfoT *Info;

    MenuCameFrom = MenuOption;
    Info = GetEnterInfo();
    PracticeType = 3;
    Toss = 0;
    Challenge = 0;
    SetupKickOff(KOTeam[0], KOTeam[1]);
    Info->PlayOptions.WhichWay = UpDownPitch;
    Info->PlayOptions.KickOff = OFF;
    MenuOption = MENU_M_MN9;
    return MENU_EXIT;
}

/*
================
Func_Corner_Practice
================
*/
static short Func_Corner_Practice(HOTSPOT_ITEM *HS_Ptr)
{
    EnterGameInfoT *Info;

    MenuCameFrom = MenuOption;
    Info = GetEnterInfo();
    PracticeType = 4;
    Toss = 0;
    Challenge = 0;
    SetupKickOff(KOTeam[0], KOTeam[1]);
    Info->PlayOptions.WhichWay = UpDownPitch;
    Info->PlayOptions.KickOff = OFF;
    MenuOption = MENU_M_MN9;
    return MENU_EXIT;
}

/*
================
Func_Pen_Practice
================
*/
static short Func_Pen_Practice(HOTSPOT_ITEM *HS_Ptr)
{
    EnterGameInfoT *Info;

    MenuCameFrom = MenuOption;
    Info = GetEnterInfo();
    Toss = 0;
    Challenge = 0;
    PracticeType = 2;
    SetupKickOff(KOTeam[0], KOTeam[1]);
    Info->PlayOptions.WhichWay = UpDownPitch;
    Info->PlayOptions.KickOff = OFF;
    MenuOption = MENU_M_MN9;
    return MENU_EXIT;
}

/*
================
Func_BallControl1

The next of the three levels of ball control; after the last comes the first
================
*/
static short Func_BallControl1(HOTSPOT_ITEM *HS_Ptr)
{
    BallControl[0]++;
    if (BallControl[0] > 2) {
        BallControl[0] = 0;
    }
    return MENU_REDRAW;
}

/*
================
Func_KeeperSkill2

The next of three levels for the other team's goalkeeper; after the last comes the first. No item of the menu calls it.
================
*/
static short Func_KeeperSkill2(HOTSPOT_ITEM *HS_Ptr)
{
    KeeperSkill[1]++;
    if (KeeperSkill[1] > 2) {
        KeeperSkill[1] = 0;
    }
    return MENU_REDRAW;
}

/*
================
Func_Tactic1

The next of five tactics; after the last comes the first
================
*/
static short Func_Tactic1(HOTSPOT_ITEM *HS_Ptr)
{
    Tactic[0]++;
    if (Tactic[0] > 4) {
        Tactic[0] = 0;
    }
    return MENU_REDRAW;
}

/*
================
Func_DrawLines

The line between the options and the kinds of training
================
*/
static void Func_DrawLines(short x, short y, short w, short h, short tabrow)
{
    DoColour(2, 0xFFFFFF);
    DoFill(100, 240, 550, 1);
}

MENU_ITEM Menu_M_MN21[] = {
    { M_INIT, { { 0, 0, 0, 0 } }, Init_M_MN21, NULL },
    { M_BACKGROUND_IMM, { { 0, 0, 0, 0 } }, (void *) B_1Panel, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 3, NULL },
    { M_TEXT_IMM, { { 320, 13, ALIGN_CENTRE, 0 } }, (void *) 355, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_COMPLETE, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_SPECIAL, { { 0, 0, 0, 0 } }, Func_DrawLines, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 3, NULL },
    { M_TEXT_IMM, { { 80, 127, ALIGN_LEFT, 0 } }, (void *) 650, NULL },
    { M_ICON_IMM, { { 566, 127, ALIGN_CENTRE, 0 } }, (void *) I_SButIn, Func_BallControl1 },
    { M_TEXT_SPTR, { { 330, 127, ALIGN_LEFT, 0 } }, Var2, NULL },
    { M_TEXT_IMM, { { 80, 180, ALIGN_LEFT, 0 } }, (void *) 189, NULL },
    { M_ICON_IMM, { { 566, 180, ALIGN_CENTRE, 0 } }, (void *) I_SButIn, Func_Tactic1 },
    { M_TEXT_SPTR, { { 330, 180, ALIGN_LEFT, 0 } }, &Var2[2], NULL },
    { M_ICON_IMM, { { 84, 271, ALIGN_LEFT, 0 } }, (void *) I_SButIn, Func_Team_Practice },
    { M_TEXT_IMM, { { 114, 271, ALIGN_LEFT, 0 } }, (void *) 900, NULL },
    { M_ICON_IMM, { { 84, 306, ALIGN_LEFT, 0 } }, (void *) I_SButIn, Func_Free_Kick_Practice },
    { M_TEXT_IMM, { { 114, 306, ALIGN_LEFT, 0 } }, (void *) 901, NULL },
    { M_ICON_IMM, { { 84, 341, ALIGN_LEFT, 0 } }, (void *) I_SButIn, Func_Corner_Practice },
    { M_TEXT_IMM, { { 114, 341, ALIGN_LEFT, 0 } }, (void *) 902, NULL },
    { M_TEXT_IMM, { { 114, 380, ALIGN_LEFT, 0 } }, (void *) 903, NULL },
    { M_ICON_IMM, { { 84, 380, ALIGN_LEFT, 0 } }, (void *) I_SButIn, Func_Pen_Practice },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_ICON_IMM, { { 60, 449, ALIGN_TOP, 0 } }, (void *) I_NTriangle, NULL },
    { M_END, { { 320, 590, ALIGN_CENTRE, 0 } }, NULL, Func_NoExit }
};
