// a_mn15.c -- the menu in which a cup is put together: its rounds, and the rules of each of them

#include "common.h"

static short Func_RoundsD(HOTSPOT_ITEM *HS_Ptr);
static void DrawUpDown(short Index);
static void AwayGoalOnOff(short Index);
static void LegsUpDown(short Index);
static short Func_DrawRule0(HOTSPOT_ITEM *HS_Ptr);
static short Func_Legs0(HOTSPOT_ITEM *HS_Ptr);
static short Func_AwayGoal0(HOTSPOT_ITEM *HS_Ptr);
static short Func_DrawRule1(HOTSPOT_ITEM *HS_Ptr);
static short Func_Legs1(HOTSPOT_ITEM *HS_Ptr);
static short Func_AwayGoal1(HOTSPOT_ITEM *HS_Ptr);
static short Func_DrawRule2(HOTSPOT_ITEM *HS_Ptr);
static short Func_Legs2(HOTSPOT_ITEM *HS_Ptr);
static short Func_AwayGoal2(HOTSPOT_ITEM *HS_Ptr);
static short Func_DrawRule3(HOTSPOT_ITEM *HS_Ptr);
static short Func_Legs3(HOTSPOT_ITEM *HS_Ptr);
static short Func_AwayGoal3(HOTSPOT_ITEM *HS_Ptr);
static short Func_DrawRule4(HOTSPOT_ITEM *HS_Ptr);
static short Func_Legs4(HOTSPOT_ITEM *HS_Ptr);
static short Func_AwayGoal4(HOTSPOT_ITEM *HS_Ptr);
static short Func_DrawRule5(HOTSPOT_ITEM *HS_Ptr);
static short Func_CheckText(short Flag);
static short Func_EnterName(HOTSPOT_ITEM *HS_Ptr);
static short Func_RoundsUp(HOTSPOT_ITEM *HS_Ptr);
static short Func_Done(HOTSPOT_ITEM *HS_Ptr);
static short Func_Quit(HOTSPOT_ITEM *HS_Ptr);

static short SubsRule = 3;
static short Rounds = 4;
static short PitchType = 4;
static short Duration = 1;
short CupTeams[64][2];
CupDataT CupDesigner;
static short SelectRows[10];
static short Legs[6];
static short DrawRule[6];
static short AwayGoalRule[6];
static char String1[10];
static char String2[10];
static char CupNameString[32];
short Select1;
short Select2;

static MENU_ITEM Final32Tab[];
static MENU_ITEM Final16Tab[];
static MENU_ITEM QFinalTab[];
static MENU_ITEM SFinalTab[];
static MENU_ITEM FinalTab[];

/*
================
Init_A_MN15

Shows the rules and the table for the number of rounds. The rules of the single rounds go back to their usual values each time that it is called.
================
*/
void Init_A_MN15(void)
{
    short i;

    if (IsItNewMenu()) {
        EmployButton(BUTTON_TRIANGLE, Func_Quit);
        EmployButton(BUTTON_CIRCLE, Func_Done);

        CompetitionFlag = COMPETITION_CUP;

        if (FirstTimeEntry) {
            FirstTimeEntry = FALSE;
            SubsRule = 3;
            Rounds = 4;
            PitchType = 4;
            Duration = 1;
            for (i = 0; i < 32; i++) {
                Var10[i] = I_SButIn1;
            }

            sprintf(CupNameString, "");
        }
    }

    for (i = 0; i < 32; i++) {
        Var10[i] = I_BlankIcon;
        Var4[i] = -1;
        PCVar1[i] = GetTextAddr(-1);
    }

    sprintf(String1, "%d", SubsRule);
    sprintf(String2, "%d", Rounds);

    if (strcmp(CupNameString, "") != 0) {
        PCVar1[0] = CupNameString;
    } else {
        PCVar1[0] = GetTextAddr(931);
    }
    PCVar1[1] = String1;
    PCVar1[2] = String2;

    switch (Rounds) {
    case 1:
        TablePtr1 = FinalTab;
        break;
    case 2:
        TablePtr1 = SFinalTab;
        break;
    case 3:
        TablePtr1 = QFinalTab;
        break;
    case 4:
        TablePtr1 = Final16Tab;
        break;
    case 5:
        TablePtr1 = Final32Tab;
        break;
    }

    for (i = 0; i < 6; i++) {
        Legs[i] = 1;
        DrawRule[i] = 3;
        AwayGoalRule[i] = 0;

        Var4[i] = 923;

        Var10[i] = I_SButIn;
    }
}

/*
================
IsTeamInTempCup

What CupTeams has for the team besides its number, or -1 when the team isn't among them
================
*/
short IsTeamInTempCup(short Team)
{
    short i;

    for (i = 0; i < 64; i++) {
        if (CupTeams[i][0] == Team) {
            return CupTeams[i][1];
        }
    }
    return -1;
}

/*
================
Func_RoundsD

One round more. Behind the fifth comes the first.
================
*/
static short Func_RoundsD(HOTSPOT_ITEM *HS_Ptr)
{
    short MouseX, MouseY;
    long Btns;

    DoMouse(&MouseX, &MouseY, &Btns);
    Btns = DoAllMouseButtons();

    if (Btns & BUTTON_CROSS) {
        Rounds++;
        if (Rounds > 5) {
            Rounds = 1;
        }
    }
    return MENU_REDRAW;
}

/*
================
Func_RoundsUp

One round less. In front of the first comes the fifth.
================
*/
static short Func_RoundsUp(HOTSPOT_ITEM *HS_Ptr)
{
    short MouseX, MouseY;
    long Btns;

    DoMouse(&MouseX, &MouseY, &Btns);
    Btns = DoAllMouseButtons();

    if (Btns & BUTTON_CROSS) {
        Rounds--;
        if (Rounds < 1) {
            Rounds = 5;
        }
    }
    return MENU_REDRAW;
}

/*
================
DrawUpDown

Changes what happens after a draw in the round Index
================
*/
static void DrawUpDown(short Index)
{
    if (Legs[Index] == 1) {
        if (DrawRule[Index] == 3) {
            DrawRule[Index] = 2;
        } else {
            DrawRule[Index] = 3;
        }
    } else {
        if (DrawRule[Index] == 2) {
            DrawRule[Index] = 3;
        } else {
            DrawRule[Index] = 2;
        }
    }
}

/*
================
AwayGoalOnOff

Whether away goals count double in the round Index. With one match only they never do.
================
*/
static void AwayGoalOnOff(short Index)
{
    AwayGoalRule[Index] ^= 1;
    if (Legs[Index] == 1) {
        AwayGoalRule[Index] = 0;
    }
}

/*
================
LegsUpDown

One or two matches in the round Index
================
*/
static void LegsUpDown(short Index)
{
    Legs[Index]++;
    if (Legs[Index] > 2) {
        AwayGoalRule[Index] = 0;
        Legs[Index] = 1;
    } else if (Legs[Index] == 2) {
        if (DrawRule[Index] != 2 && DrawRule[Index] != 3) {
            DrawRule[Index] = 2;
        }
    }
}

/*
================
Func_DrawRule0

Toggles the drawn-match rule for round 0
================
*/
static short Func_DrawRule0(HOTSPOT_ITEM *HS_Ptr)
{
    DrawUpDown(0);
    return MENU_REDRAW;
}

/*
================
Func_Legs0

Toggles the number of legs for round 0
================
*/
static short Func_Legs0(HOTSPOT_ITEM *HS_Ptr)
{
    LegsUpDown(0);
    return MENU_REDRAW;
}

/*
================
Func_AwayGoal0

Toggles the away-goals rule for round 0
================
*/
static short Func_AwayGoal0(HOTSPOT_ITEM *HS_Ptr)
{
    AwayGoalOnOff(0);
    return MENU_REDRAW;
}

/*
================
Func_DrawRule1

Toggles the drawn-match rule for round 1
================
*/
static short Func_DrawRule1(HOTSPOT_ITEM *HS_Ptr)
{
    DrawUpDown(1);

    return MENU_REDRAW;
}

/*
================
Func_Legs1

Toggles the number of legs for round 1
================
*/
static short Func_Legs1(HOTSPOT_ITEM *HS_Ptr)
{
    LegsUpDown(1);
    return MENU_REDRAW;
}

/*
================
Func_AwayGoal1

Toggles the away-goals rule for round 1
================
*/
static short Func_AwayGoal1(HOTSPOT_ITEM *HS_Ptr)
{
    AwayGoalOnOff(1);
    return MENU_REDRAW;
}

/*
================
Func_DrawRule2

Toggles the drawn-match rule for round 2
================
*/
static short Func_DrawRule2(HOTSPOT_ITEM *HS_Ptr)
{
    DrawUpDown(2);

    return MENU_REDRAW;
}

/*
================
Func_Legs2

Toggles the number of legs for round 2
================
*/
static short Func_Legs2(HOTSPOT_ITEM *HS_Ptr)
{
    LegsUpDown(2);
    return MENU_REDRAW;
}

/*
================
Func_AwayGoal2

Toggles the away-goals rule for round 2
================
*/
static short Func_AwayGoal2(HOTSPOT_ITEM *HS_Ptr)
{
    AwayGoalOnOff(2);
    return MENU_REDRAW;
}

/*
================
Func_DrawRule3

Toggles the drawn-match rule for round 3
================
*/
static short Func_DrawRule3(HOTSPOT_ITEM *HS_Ptr)
{
    DrawUpDown(3);

    return MENU_REDRAW;
}

/*
================
Func_Legs3

Toggles the number of legs for round 3
================
*/
static short Func_Legs3(HOTSPOT_ITEM *HS_Ptr)
{
    LegsUpDown(3);
    return MENU_REDRAW;
}

/*
================
Func_AwayGoal3

Toggles the away-goals rule for round 3
================
*/
static short Func_AwayGoal3(HOTSPOT_ITEM *HS_Ptr)
{
    AwayGoalOnOff(3);
    return MENU_REDRAW;
}

/*
================
Func_DrawRule4

Toggles the drawn-match rule for round 4
================
*/
static short Func_DrawRule4(HOTSPOT_ITEM *HS_Ptr)
{
    DrawUpDown(4);
    return MENU_REDRAW;
}

/*
================
Func_Legs4

Toggles the number of legs for round 4
================
*/
static short Func_Legs4(HOTSPOT_ITEM *HS_Ptr)
{
    LegsUpDown(4);
    return MENU_REDRAW;
}

/*
================
Func_AwayGoal4

Toggles the away-goals rule for round 4
================
*/
static short Func_AwayGoal4(HOTSPOT_ITEM *HS_Ptr)
{
    AwayGoalOnOff(4);
    return MENU_REDRAW;
}

/*
================
Func_DrawRule5

Toggles the drawn-match rule for round 5
================
*/
static short Func_DrawRule5(HOTSPOT_ITEM *HS_Ptr)
{
    DrawUpDown(5);
    return MENU_REDRAW;
}

/*
================
Func_Done

Sets up the cup with these rules and goes on to the choice of its teams
================
*/
static short Func_Done(HOTSPOT_ITEM *HS_Ptr)
{
    short i;
    short TempRef;

    for (i = 0; i < 64; i++) {
        CupTeams[i][0] = TEAM_NONE;
        CupTeams[i][1] = 0;
    }
    MenuOption = MENU_A_MN0;
    CupSetup(&CupDesigner, Rounds, Legs, DrawRule, AwayGoalRule, SubsAllowed, PitchOption, HalfLength, PCVar1[0]);
    if (RandomRef == TRUE) {
        TempRef = 32;
    } else {
        TempRef = Referee;
    }
    CupSetupOptions(&CupDesigner, TempRef, BallType, KOSpeed, WindOption, DayNight, Proffesional, Pushing, Backpass, Offside);
    return MENU_EXIT;
}

/*
================
Func_Quit

Gives up the cup and goes back to the menu of the competitions
================
*/
static short Func_Quit(HOTSPOT_ITEM *HS_Ptr)
{
    FreeMemory_Cup(&CupDesigner);
    MenuOption = MENU_A_MN10;
    return MENU_EXIT;
}

/*
================
Func_CheckText

Is meant to be called when the name of the cup has been typed
================
*/
static short Func_CheckText(short Flag)
{
    return MENU_REDRAW;
}

/*
================
Func_EnterName

Does nothing. In the menu of the leagues the same function describes how a name is typed.
================
*/
static short Func_EnterName(HOTSPOT_ITEM *HS_Ptr)
{
    return MENU_NOEXIT;
}

/*
================
Func_DrawColor

Draws two lines across the picture
================
*/
void Func_DrawColor(short x, short y, short w, short h, short tabrow)
{
    DoColour(2, 0x269999);

    DoFill(100, 129, 440, 2);
    DoFill(100, 174, 440, 2);
}

static MENU_ITEM Final32Tab[] = {
    { M_TEXT_IMM, { { 100, 207, ALIGN_LEFT, 0 } }, (void *) 1019, NULL },
    { M_NUMBER_IMM, { { 392, 207, ALIGN_CENTRE, 0 } }, (void *) 32, NULL },
    { M_TEXT_IMM, { { 432, 207, ALIGN_LEFT, 0 } }, (void *) 936, NULL },
    { M_TEXT_IMM, { { 100, 249, ALIGN_LEFT, 0 } }, (void *) 1020, NULL },
    { M_NUMBER_IMM, { { 392, 249, ALIGN_CENTRE, 0 } }, (void *) 16, NULL },
    { M_TEXT_IMM, { { 432, 249, ALIGN_LEFT, 0 } }, (void *) 936, NULL },
    { M_TEXT_IMM, { { 100, 291, ALIGN_LEFT, 0 } }, (void *) 1022, NULL },
    { M_NUMBER_IMM, { { 392, 291, ALIGN_CENTRE, 0 } }, (void *) 8, NULL },
    { M_TEXT_IMM, { { 432, 291, ALIGN_LEFT, 0 } }, (void *) 936, NULL },
    { M_TEXT_IMM, { { 100, 333, ALIGN_LEFT, 0 } }, (void *) 1023, NULL },
    { M_NUMBER_IMM, { { 392, 333, ALIGN_CENTRE, 0 } }, (void *) 4, NULL },
    { M_TEXT_IMM, { { 432, 333, ALIGN_LEFT, 0 } }, (void *) 936, NULL },
    { M_TEXT_IMM, { { 100, 375, ALIGN_LEFT, 0 } }, (void *) 1024, NULL },
    { M_NUMBER_IMM, { { 392, 375, ALIGN_CENTRE, 0 } }, (void *) 2, NULL },
    { M_TEXT_IMM, { { 432, 375, ALIGN_LEFT, 0 } }, (void *) 936, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static MENU_ITEM Final16Tab[] = {
    { M_TEXT_IMM, { { 100, 207, ALIGN_LEFT, 0 } }, (void *) 1019, NULL },
    { M_NUMBER_IMM, { { 392, 207, ALIGN_CENTRE, 0 } }, (void *) 16, NULL },
    { M_TEXT_IMM, { { 432, 207, ALIGN_LEFT, 0 } }, (void *) 936, NULL },
    { M_TEXT_IMM, { { 100, 249, ALIGN_LEFT, 0 } }, (void *) 1022, NULL },
    { M_NUMBER_IMM, { { 392, 249, ALIGN_CENTRE, 0 } }, (void *) 8, NULL },
    { M_TEXT_IMM, { { 432, 249, ALIGN_LEFT, 0 } }, (void *) 936, NULL },
    { M_TEXT_IMM, { { 100, 291, ALIGN_LEFT, 0 } }, (void *) 1023, NULL },
    { M_NUMBER_IMM, { { 392, 291, ALIGN_CENTRE, 0 } }, (void *) 4, NULL },
    { M_TEXT_IMM, { { 432, 291, ALIGN_LEFT, 0 } }, (void *) 936, NULL },
    { M_TEXT_IMM, { { 100, 333, ALIGN_LEFT, 0 } }, (void *) 1024, NULL },
    { M_NUMBER_IMM, { { 392, 333, ALIGN_CENTRE, 0 } }, (void *) 2, NULL },
    { M_TEXT_IMM, { { 432, 333, ALIGN_LEFT, 0 } }, (void *) 936, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static MENU_ITEM QFinalTab[] = {
    { M_TEXT_IMM, { { 100, 207, ALIGN_LEFT, 0 } }, (void *) 1022, NULL },
    { M_NUMBER_IMM, { { 392, 207, ALIGN_CENTRE, 0 } }, (void *) 8, NULL },
    { M_TEXT_IMM, { { 432, 207, ALIGN_LEFT, 0 } }, (void *) 936, NULL },
    { M_TEXT_IMM, { { 100, 249, ALIGN_LEFT, 0 } }, (void *) 1023, NULL },
    { M_NUMBER_IMM, { { 392, 249, ALIGN_CENTRE, 0 } }, (void *) 4, NULL },
    { M_TEXT_IMM, { { 432, 249, ALIGN_LEFT, 0 } }, (void *) 936, NULL },
    { M_TEXT_IMM, { { 100, 291, ALIGN_LEFT, 0 } }, (void *) 1024, NULL },
    { M_NUMBER_IMM, { { 392, 291, ALIGN_CENTRE, 0 } }, (void *) 2, NULL },
    { M_TEXT_IMM, { { 432, 291, ALIGN_LEFT, 0 } }, (void *) 936, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static MENU_ITEM SFinalTab[] = {
    { M_TEXT_IMM, { { 100, 207, ALIGN_LEFT, 0 } }, (void *) 1023, NULL },
    { M_NUMBER_IMM, { { 392, 207, ALIGN_CENTRE, 0 } }, (void *) 4, NULL },
    { M_TEXT_IMM, { { 432, 207, ALIGN_LEFT, 0 } }, (void *) 936, NULL },
    { M_TEXT_IMM, { { 100, 249, ALIGN_LEFT, 0 } }, (void *) 1024, NULL },
    { M_NUMBER_IMM, { { 392, 249, ALIGN_CENTRE, 0 } }, (void *) 2, NULL },
    { M_TEXT_IMM, { { 432, 249, ALIGN_LEFT, 0 } }, (void *) 936, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static MENU_ITEM FinalTab[] = {
    { M_TEXT_IMM, { { 100, 207, ALIGN_LEFT, 0 } }, (void *) 1024, NULL },
    { M_NUMBER_IMM, { { 392, 207, ALIGN_CENTRE, 0 } }, (void *) 2, NULL },
    { M_TEXT_IMM, { { 432, 207, ALIGN_LEFT, 0 } }, (void *) 936, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

MENU_ITEM Menu_A_MN15[] = {
    { M_INIT, { { 0, 0, 0, 0 } }, Init_A_MN15, NULL },
    { M_BACKGROUND_IMM, { { 0, 0, 0, 0 } }, (void *) B_1Panel, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 3, NULL },
    { M_TEXT_IMM, { { 320, 13, ALIGN_CENTRE, 0 } }, (void *) 1009, NULL },
    { M_SPECIAL, { { 0, 0, 0, 0 } }, Func_DrawColor, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 3, NULL },
    { M_TEXT_IMM, { { 100, 153, ALIGN_LEFT, 0 } }, (void *) 1017, NULL },
    { M_COMPLETE, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 3, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 3, NULL },
    { M_TEXT_PTR_CPTR, { { 320, 102, ALIGN_CENTRE, 0 } }, PCVar1, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 3, NULL },
    { M_TABLE_PTR, { { 0, 0, 1, 0 } }, &TablePtr1, NULL },
    { M_ICON_IMM, { { 486, 141, ALIGN_TOP, 0 } }, (void *) I_SButIn, Func_RoundsUp },
    { M_TEXT_PTR_CPTR, { { 422, 153, ALIGN_CENTRE, 0 } }, &PCVar1[2], NULL },
    { M_ICON_IMM, { { 580, 449, ALIGN_TOP, 0 } }, (void *) I_NCircle, NULL },
    { M_ICON_IMM, { { 60, 449, ALIGN_TOP, 0 } }, (void *) I_NTriangle, NULL },
    { M_END, { { 320, 452, ALIGN_CENTRE, 0 } }, NULL, Func_NoExit }
};
