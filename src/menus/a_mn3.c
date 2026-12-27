// a_mn3.c -- the menu after the toss: which way the winner plays, and the options of the match

#include "common.h"

static short Func_Options(HOTSPOT_ITEM *HS_Ptr);
static short Func_PlayDirection(HOTSPOT_ITEM *HS_Ptr);
static short Func_Back(HOTSPOT_ITEM *HS_Ptr);
static short Func_TwoPlayer(HOTSPOT_ITEM *HS_Ptr);

static short Vibration[] = { 1, 1 };
short DrawRule = 0;
short SetExtraTime;

/*
================
Func_Options

Opens the options of the match
================
*/
static short Func_Options(HOTSPOT_ITEM *HS_Ptr)
{
    MenuOption = MENU_S_MN8;
    return MENU_EXIT;
}

/*
================
Func_PlayDirection

The winner of the toss changes the direction
================
*/
static short Func_PlayDirection(HOTSPOT_ITEM *HS_Ptr)
{
    if (PlayDirection == 1) {
        PlayDirection = 0;
    } else {
        PlayDirection = 1;
    }
    return MENU_REDRAW;
}

static MENU_ITEM Menu_mn3_Options[] = {
    { M_TEXT_SPTR, { { 496, 337, ALIGN_TOPRIGHT, 0 } }, &Var2[1], NULL },
    { M_ICON_SPTR, { { 542, 331, ALIGN_TOP, 0 } }, Var2, Func_Options },
    { M_END, { { 400, 566, ALIGN_CENTRE, 0 } }, NULL, Func_NoExit }
};

static MENU_ITEM Menu_mn3_WhichWay[] = {
    { M_ICON_IMM, { { 542, 155, ALIGN_TOP, 0 } }, (void *) I_SButIn, Func_PlayDirection },
    { M_ICON_IMM, { { 542, 255, ALIGN_TOP, 0 } }, (void *) I_SButIn, Func_PlayDirection },
    { M_END, { { 400, 566, ALIGN_CENTRE, 0 } }, NULL, Func_NoExit }
};

static MENU_ITEM Menu_mn3_Blank[] = { { M_END, { { 400, 566, ALIGN_CENTRE, 0 } }, NULL, Func_NoExit } };

/*
================
Init_A_MN3

Shows who has won the toss, which way each team plays and who the referee is. When a person has won the toss, the menu listens to that person's pad
and takes the direction from its stick.
================
*/
void Init_A_MN3(void)
{
    short dir;
    static char String[32][70];
    static char String1[70];

    if (IsItNewMenu()) {
        EmployButton(BUTTON_TRIANGLE, Func_Back);
        EmployButton(BUTTON_CIRCLE, Func_TwoPlayer);

        InputType[Toss] = HumanControlMethod[Toss];

        if (HumanControlMethod[Toss]) {
            dir = joystick[Toss];
            if (dir == 0) {
                if (Toss) {
                    PlayDirection = 0;
                } else {
                    PlayDirection = 1;
                }
            }
            if (dir == 4) {
                if (Toss) {
                    PlayDirection = 1;
                } else {
                    PlayDirection = 0;
                }
            }
        } else {
            dir = CurrentReferee % 2;
            PlayDirection = dir;
        }

        if (Toss == 0) {
            if (HumanControlMethod[0] == 256 && HumanControlMethod[1] != 0) {
                WhichPortInMenuA_MN3 = 0;
            } else if (HumanControlMethod[1] == 256 && HumanControlMethod[0] != 0) {
                WhichPortInMenuA_MN3 = 1;
            }
        } else {
            if (HumanControlMethod[0] == 257 && HumanControlMethod[1] != 0) {
                WhichPortInMenuA_MN3 = 0;
            } else if (HumanControlMethod[1] == 257 && HumanControlMethod[0] != 0) {
                WhichPortInMenuA_MN3 = 1;
            }
        }
    }

    GetEnterInfo();

    if (CompetitionFlag == COMPETITION_LEAGUE) {
        Var5[0] = 1028;
    } else if (CompetitionFlag == COMPETITION_WORLDCUP) {
        Var5[0] = 1029;
    } else if (CompetitionFlag == COMPETITION_QUALIFIER) {
        Var5[0] = 1030;
    } else if (CompetitionFlag == COMPETITION_PRACTICE) {
        Var5[0] = 355;
    } else {
        Var5[0] = 1204;
    }

    if (Toss == 0) {
        sprintf(String1, "%s %s", GetTextAddr(340), TeamNameTable[KOTeam[0]].Name);
    }
    if (Toss != 0) {
        sprintf(String1, "%s %s", GetTextAddr(340), TeamNameTable[KOTeam[1]].Name);
    }
    PCVar2[0] = String1;

    sprintf(String[0], "%s", TeamNameTable[KOTeam[0]].Name);
    PCVar3[0] = String[0];

    sprintf(String[1], "%s", TeamNameTable[KOTeam[1]].Name);
    PCVar3[1] = String[1];

    if (PlayDirection == 0) {
        if (Toss == 0) {
            Var6[0] = I_PitchLeftWon;
            Var6[1] = I_PitchRightLost;
        } else {
            Var6[0] = I_PitchLeftLost;
            Var6[1] = I_PitchRightWon;
        }
    } else if (PlayDirection == 1) {
        if (Toss == 0) {    // both cases are the same
            Var6[0] = I_PitchRightWon;
            Var6[1] = I_PitchLeftLost;
        } else {
            Var6[0] = I_PitchRightWon;    // BUG: here the other team has won the toss, but the pictures are the same as above
            Var6[1] = I_PitchLeftLost;
        }
    } else {
        Var6[0] = I_ArrowL;
        Var6[1] = I_ArrowR;
        Var1[0] = 0;
        Var1[1] = 0;
    }

    sprintf(String[2], "%s %s", GetTextAddr(20), RefereeStats[CurrentReferee].Name);
    PCVar1[0] = String[2];

    if (CompetitionFlag != COMPETITION_NONE) {
        Var2[0] = I_BlankIcon;
        Var2[1] = -1;
        TablePtr1 = Menu_mn3_Blank;
    } else {
        Var2[0] = I_SButIn;
        Var2[1] = 350;
        TablePtr1 = Menu_mn3_Options;
    }

    if (HumanControlMethod[Toss]) {
        TablePtr2 = Menu_mn3_WhichWay;
    } else {
        TablePtr2 = Menu_mn3_Blank;
    }

    if (Vibration[0] == 1) {
        Var4[0] = 25;
    } else {
        Var4[0] = 24;
    }
    if (Vibration[1] == 1) {
        Var4[1] = 25;
    } else {
        Var4[1] = 24;
    }
}

/*
================
Func_Back

Back to the choice of the pads
================
*/
static short Func_Back(HOTSPOT_ITEM *HS_Ptr)
{
    MenuOption = MENU_M_MN9;
    return MENU_EXIT;
}

/*
================
Func_TwoPlayer

Starts the match with the direction and the kick-off that the toss has given. Day and night take turns from match to match.
================
*/
static short Func_TwoPlayer(HOTSPOT_ITEM *HS_Ptr)
{
    EnterGameInfoT *Info;

    KOSpeed = 2;

    if (DayNight == 0) {
        DayNight = 1;
    } else {
        DayNight = 0;
    }

    SetupKickOff(KOTeam[0], KOTeam[1]);
    Info = GetEnterInfo();

    if (Toss != 0) {
        Info->PlayOptions.WhichWay = PlayDirection;
    } else {
        Info->PlayOptions.WhichWay = PlayDirection ^ 1;
    }
    Info->PlayOptions.WhichWay = PlayDirection;
    Info->PlayOptions.KickOff = Toss ^ 1;
    MenuOption = MENU_MATCH;
    return MENU_EXIT;
}

/*
================
Func_DrawLine
================
*/
void Func_DrawLine(short x, short y, short w, short h, short tabrow)
{
    DoColour(2, 0xFFFFFF);

    DoShadedFillWithAlpha(100, 120, 470, 4, 255, 255, 255, 128, 255, 255, 255, 0, 255, 255, 255, 128, 255, 255, 255, 0);
}

/*
================
Func_SetPortBack

The first pad controls the menus again
================
*/
void Func_SetPortBack(void)
{
    WhichPortInMenuA_MN3 = 0;
    PadRead();
}

MENU_ITEM Menu_A_MN3[] = {
    { M_INIT, { { 0, 0, 0, 0 } }, Init_A_MN3, NULL },
    { M_BACKGROUND_IMM, { { 0, 0, 0, 0 } }, (void *) B_1Panel, NULL },
    { M_SPECIAL, { { 0, 0, 0, 0 } }, Func_DrawLine, NULL },
    { M_COMPLETE, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_TABLE_PTR, { { 0, 0, 1, 1 } }, &TablePtr1, NULL },
    { M_TABLE_PTR, { { 0, 0, 1, 1 } }, &TablePtr2, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 3, NULL },
    { M_TEXT_SPTR, { { 320, 13, ALIGN_CENTRE, 0 } }, Var5, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_TEXT_PTR_CPTR, { { 320, 95, ALIGN_TOP, 0 } }, PCVar2, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 3, NULL },
    { M_TEXT_PTR_CPTR, { { 100, 145, ALIGN_TOPLEFT, 0 } }, PCVar3, NULL },
    { M_TEXT_PTR_CPTR, { { 100, 245, ALIGN_TOPLEFT, 0 } }, &PCVar3[1], NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_ICON_SPTR, { { 452, 145, ALIGN_TOP, 0 } }, Var6, NULL },
    { M_ICON_SPTR, { { 452, 245, ALIGN_TOP, 0 } }, &Var6[1], NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_TEXT_PTR_CPTR, { { 320, 379, ALIGN_TOP, 0 } }, PCVar1, NULL },
    { M_ICON_IMM, { { 60, 449, ALIGN_TOP, 0 } }, (void *) I_NTriangle, NULL },
    { M_ICON_IMM, { { 580, 449, ALIGN_TOP, 0 } }, (void *) I_NCircle, NULL },
    { M_END, { { 320, 452, ALIGN_CENTRE, 0 } }, Func_SetPortBack, NULL }
};
