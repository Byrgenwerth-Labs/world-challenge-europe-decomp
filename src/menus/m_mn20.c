// m_mn20.c -- the options of a match or a competition. A friendly match has all of them, a competition only the length of its matches

#include "common.h"

extern short PitchType;
static short Func_TeamAKeeper(HOTSPOT_ITEM *HS_Ptr);
static short Func_TeamABall(HOTSPOT_ITEM *HS_Ptr);
static short Func_TeamBKeeper(HOTSPOT_ITEM *HS_Ptr);
static short Func_TeamBBall(HOTSPOT_ITEM *HS_Ptr);
static short Func_Random_Ball(HOTSPOT_ITEM *HS_Ptr);
static short Func_Random_Pitch(HOTSPOT_ITEM *HS_Ptr);
static short Func_Ball(HOTSPOT_ITEM *HS_Ptr);
static short Func_ExtraTime2(HOTSPOT_ITEM *HS_Ptr);
static short Func_ExtraTime1(HOTSPOT_ITEM *HS_Ptr);
static short Func_Pitch(HOTSPOT_ITEM *HS_Ptr);
static short Func_Referee(HOTSPOT_ITEM *HS_Ptr);
static short Func_Random(HOTSPOT_ITEM *HS_Ptr);
static short Func_Random_DayNight(HOTSPOT_ITEM *HS_Ptr);
static short Func_DayNight(HOTSPOT_ITEM *HS_Ptr);
static short Func_GameSpeed(HOTSPOT_ITEM *HS_Ptr);
static short Func_GraphicOptions(HOTSPOT_ITEM *HS_Ptr);
static short Func_ExtraTime(HOTSPOT_ITEM *HS_Ptr);
static short Func_Length(HOTSPOT_ITEM *HS_Ptr);
static short Func_Subs(HOTSPOT_ITEM *HS_Ptr);
static short Func_Wind(HOTSPOT_ITEM *HS_Ptr);
static short Func_ProffesionalFoul(HOTSPOT_ITEM *HS_Ptr);
static short Func_Pushing(HOTSPOT_ITEM *HS_Ptr);
static short Func_Offside(HOTSPOT_ITEM *HS_Ptr);
static short Func_Backpass(HOTSPOT_ITEM *HS_Ptr);
static short Func_Done(HOTSPOT_ITEM *HS_Ptr);
static void GoodbyeFromM_MN20(void);

// no table uses the functions for the teams, the ball, the pitch, the referee, the time of day and the speed

static short Mode;
static short OldBallType;     // what was chosen before "random", for the way back
static short OldPitchType;
static short OldDayNight;
static short SetExtraTime;
static short DrawRule;

static MENU_ITEM ExhibitionTable[];
static MENU_ITEM LeagueTable[];
static MENU_ITEM CupTable[];
static MENU_ITEM QualifierTable[];
static MENU_ITEM WorldcupTable[];

/*
================
Init_M_MN20

Chooses the heading and the table for the kind of competition, and writes the options as they are set into PCVar1[],
which the tables show
================
*/
void Init_M_MN20(void)
{
    static char String1[10];
    static char String2[10];
    static char String3[10];
    static char String4[10];
    static char String5[10];
    static char String6[10];
    static char String7[10];
    static char String8[10];
    static char String9[10];
    static char String10[10];
    static char String11[11];
    static char String12[12];
    static char String13[13];
    static char String14[14];
    short halflengthvalue;

    if (IsItNewMenu()) {
        EmployButton(BUTTON_TRIANGLE, Func_Done);

        if (CompetitionFlag == COMPETITION_NONE) {
            TablePtr1 = ExhibitionTable;
            Var1[0] = 1204;
        } else if (CompetitionFlag == COMPETITION_LEAGUE) {
            TablePtr1 = LeagueTable;
            Var1[0] = 930;
        } else if (CompetitionFlag == COMPETITION_CUP) {
            TablePtr1 = CupTable;
            Var1[0] = 931;
        } else if (CompetitionFlag == COMPETITION_QUALIFIER) {
            TablePtr1 = QualifierTable;
            Var1[0] = 1030;
        } else if (CompetitionFlag == COMPETITION_WORLDCUP) {
            TablePtr1 = WorldcupTable;
            Var1[0] = 1029;
        }
    }

    switch (HalfLength) {
    case 0:
        halflengthvalue = 3;
        break;
    case 1:
        halflengthvalue = 5;
        break;
    case 2:
        halflengthvalue = 10;
        break;
    case 3:
        halflengthvalue = 15;
        break;
    }

    sprintf(String1, "%d", halflengthvalue);
    PCVar1[1] = String1;

    sprintf(String2, "%s", GetTextAddr(WindOption + 25));
    PCVar1[2] = String2;

    Var3[0] = SubsAllowed;

    sprintf(String4, "%s", GetTextAddr(ExtraTime + 655));
    PCVar1[4] = String4;

    sprintf(String6, "%s", GetTextAddr(ExtraTime + 1011));
    PCVar1[6] = String6;

    sprintf(String7, "%s", GetTextAddr(Pushing + 655));
    PCVar1[7] = String7;

    sprintf(String8, "%s", GetTextAddr(Backpass + 655));
    PCVar1[8] = String8;

    sprintf(String9, "%s", GetTextAddr(Offside + 655));
    PCVar1[9] = String9;

    sprintf(String10, "%s", GetTextAddr(Proffesional + 655));
    PCVar1[10] = String10;

    sprintf(String12, "%s", GetTextAddr(BallControl[0] + 21));
    PCVar1[12] = String12;
}

/*
================
Func_TeamAKeeper

The next of the four levels of the first team's goalkeeper, or the one before with the second button
================
*/
static short Func_TeamAKeeper(HOTSPOT_ITEM *HS_Ptr)
{
    long Btns;    // our name

    Btns = GetHotspotButtons();
    if (Btns & EXINP_CMD1) {
        KeeperSkill[0]++;
        if (KeeperSkill[0] > 3) {
            KeeperSkill[0] = 0;
        }
    } else {
        KeeperSkill[0]--;
        if (KeeperSkill[0] < 0) {
            KeeperSkill[0] = 3;
        }
    }
    return MENU_REDRAW;
}

/*
================
Func_TeamABall

The next of the three levels of the first team's ball control, or the one before with the second button
================
*/
static short Func_TeamABall(HOTSPOT_ITEM *HS_Ptr)
{
    long Btns;    // our name

    Btns = GetHotspotButtons();
    if (Btns & EXINP_CMD1) {
        BallControl[0]++;
        if (BallControl[0] > 2) {
            BallControl[0] = 0;
        }
    } else {
        BallControl[0]--;
        if (BallControl[0] < 0) {
            BallControl[0] = 2;
        }
    }
    return MENU_REDRAW;
}

/*
================
Func_TeamBKeeper

The next of the four levels of the second team's goalkeeper, or the one before with the second button
================
*/
static short Func_TeamBKeeper(HOTSPOT_ITEM *HS_Ptr)
{
    long Btns;    // our name

    Btns = GetHotspotButtons();
    if (Btns & EXINP_CMD1) {
        KeeperSkill[1]++;
        if (KeeperSkill[1] > 3) {
            KeeperSkill[1] = 0;
        }
    } else {
        KeeperSkill[1]--;
        if (KeeperSkill[1] < 0) {
            KeeperSkill[1] = 3;
        }
    }
    return MENU_REDRAW;
}

/*
================
Func_TeamBBall

The next of the three levels of the second team's ball control, or the one before with the second button
================
*/
static short Func_TeamBBall(HOTSPOT_ITEM *HS_Ptr)
{
    long Btns;    // our name

    Btns = GetHotspotButtons();
    if (Btns & EXINP_CMD1) {
        BallControl[1]++;
        if (BallControl[1] > 2) {
            BallControl[1] = 0;
        }
    } else {
        BallControl[1]--;
        if (BallControl[1] < 0) {
            BallControl[1] = 2;
        }
    }
    return MENU_REDRAW;
}

/*
================
Func_Random_Ball

Leaves the ball to chance, which is number 12, and keeps the one that was chosen
================
*/
static short Func_Random_Ball(HOTSPOT_ITEM *HS_Ptr)
{
    if (BallType != 12) {
        OldBallType = BallType;
    }
    BallType = 12;
    return MENU_REDRAW;
}

/*
================
Func_Random_Pitch

Leaves the pitch to chance, which is number 4, and keeps the one that was chosen
================
*/
static short Func_Random_Pitch(HOTSPOT_ITEM *HS_Ptr)
{
    if (PitchOption != 4) {
        OldPitchType = PitchOption;
    }
    PitchOption = 4;
    return MENU_REDRAW;
}

/*
================
Func_Ball

The next of the ten balls, or the one before with the second button. After "random" it is first the ball from before.
================
*/
static short Func_Ball(HOTSPOT_ITEM *HS_Ptr)
{
    long Btns;

    Btns = GetHotspotButtons();
    if (BallType == 12) {
        BallType = OldBallType;
    } else if (Btns & EXINP_CMD1) {
        BallType++;
        if (BallType > 9) {
            BallType = 0;
        }
    } else {
        BallType--;
        if (BallType < 0) {
            BallType = 9;
        }
    }
    return MENU_REDRAW;
}

/*
================
Func_ExtraTime2

Switches between extra time and a golden goal
================
*/
static short Func_ExtraTime2(HOTSPOT_ITEM *HS_Ptr)
{
    if (ExtraTime == 1) {
        ExtraTime = 2;
    } else {
        ExtraTime = 1;
    }
    return MENU_REDRAW;
}

/*
================
Func_ExtraTime

Switches extra time on or off
================
*/
static short Func_ExtraTime(HOTSPOT_ITEM *HS_Ptr)
{
    ExtraTime++;
    if (ExtraTime == 2) {
        ExtraTime = 0;
        return MENU_REDRAW;
    }
    return MENU_REDRAW;
}

/*
================
Func_ExtraTime1

Does the same as Func_ExtraTime()
================
*/
static short Func_ExtraTime1(HOTSPOT_ITEM *HS_Ptr)
{
    ExtraTime++;
    if (ExtraTime > 1) {
        ExtraTime = 0;
    }
    return MENU_REDRAW;
}

/*
================
Func_Length

The next of the four lengths of a half, or the one before with the second button
================
*/
static short Func_Length(HOTSPOT_ITEM *HS_Ptr)
{
    long Btns;    // our name

    Btns = GetHotspotButtons();
    if (Btns & EXINP_CMD1) {
        HalfLength++;
        if (HalfLength > 3) {
            HalfLength = 0;
        }
    } else {
        HalfLength--;
        if (HalfLength < 0) {
            HalfLength = 3;
        }
    }
    return MENU_REDRAW;
}

/*
================
Func_Subs

Switches between three and five substitutions
================
*/
static short Func_Subs(HOTSPOT_ITEM *HS_Ptr)
{
    if (SubsAllowed == 3) {
        SubsAllowed = 5;
    } else {
        SubsAllowed = 3;
    }
    return MENU_REDRAW;
}

/*
================
Func_Wind

The next strength of the wind, or the one before with the second button
================
*/
static short Func_Wind(HOTSPOT_ITEM *HS_Ptr)
{
    long Btns;    // our name

    Btns = GetHotspotButtons();
    if (Btns & EXINP_CMD1) {
        WindOption++;
        if (WindOption > 4) {
            WindOption = 0;
        }
    } else {
        WindOption--;
        if (WindOption < 0) {
            WindOption = 5;    // BUG: the strengths go from 0 to 3; a match knows neither 4 nor 5
        }
    }
    return MENU_REDRAW;
}

/*
================
Func_Pitch

The next of the four pitches, or the one before with the second button. After "random" it is first the pitch from before.
================
*/
static short Func_Pitch(HOTSPOT_ITEM *HS_Ptr)
{
    long Btns;

    Btns = GetHotspotButtons();
    if (PitchOption == 4) {
        PitchOption = OldPitchType;
    } else if (Btns & EXINP_CMD1) {
        PitchOption++;
        if (PitchOption > 3) {
            PitchOption = 0;
        }
    } else {
        PitchOption--;
        if (PitchOption < 0) {
            PitchOption = 3;
        }
    }
    return MENU_REDRAW;
}

/*
================
Func_Referee

The next of the 32 referees, or the one before with the second button. When chance was to choose the referee, it only
ends that.
================
*/
static short Func_Referee(HOTSPOT_ITEM *HS_Ptr)
{
    long Btns;

    Btns = GetHotspotButtons();
    if (RandomRef) {
        RandomRef = FALSE;
        return MENU_REDRAW;
    }
    if (Btns & EXINP_CMD1) {
        Referee++;
        if (Referee > 31) {
            Referee = 0;
        }
        return MENU_REDRAW;
    }

    Referee--;
    if (Referee < 0) {
        Referee = 31;
    }
    return MENU_REDRAW;
}

/*
================
Func_Random

Leaves the referee to chance
================
*/
static short Func_Random(HOTSPOT_ITEM *HS_Ptr)
{
    RandomRef = TRUE;
    return MENU_REDRAW;
}

/*
================
Func_ProffesionalFoul
================
*/
static short Func_ProffesionalFoul(HOTSPOT_ITEM *HS_Ptr)
{
    Proffesional ^= 1;
    return MENU_REDRAW;
}

/*
================
Func_Pushing
================
*/
static short Func_Pushing(HOTSPOT_ITEM *HS_Ptr)
{
    Pushing ^= 1;
    return MENU_REDRAW;
}

/*
================
Func_Offside
================
*/
static short Func_Offside(HOTSPOT_ITEM *HS_Ptr)
{
    Offside ^= 1;
    return MENU_REDRAW;
}

/*
================
Func_Backpass
================
*/
static short Func_Backpass(HOTSPOT_ITEM *HS_Ptr)
{
    Backpass ^= 1;
    return MENU_REDRAW;
}

/*
================
Func_Random_DayNight

Leaves the time of day to chance, which is number 2, and keeps the one that was chosen
================
*/
static short Func_Random_DayNight(HOTSPOT_ITEM *HS_Ptr)
{
    if (DayNight != 2) {
        OldDayNight = DayNight;
    }
    DayNight = 2;
    return MENU_REDRAW;
}

/*
================
Func_DayNight

Switches between day and night. After "random" it is first the time from before.
================
*/
static short Func_DayNight(HOTSPOT_ITEM *HS_Ptr)
{
    if (DayNight == 2) {
        DayNight = OldDayNight;
    } else {
        DayNight++;
        if (DayNight > 1) {
            DayNight = 0;
        }
    }
    return MENU_REDRAW;
}

/*
================
Func_GameSpeed

The next of the three speeds, or the one before with the second button
================
*/
static short Func_GameSpeed(HOTSPOT_ITEM *HS_Ptr)
{
    long Btns;    // our name

    Btns = GetHotspotButtons();
    if (Btns & EXINP_CMD1) {
        KOSpeed++;
        if (KOSpeed > 2) {
            KOSpeed = 0;
        }
    } else {
        KOSpeed--;
        if (KOSpeed < 0) {
            KOSpeed = 2;
        }
    }
    return MENU_REDRAW;
}

/*
================
Func_Done

Goes back to the menu in which the competition is set up, or to the main menu
================
*/
static short Func_Done(HOTSPOT_ITEM *HS_Ptr)
{
    switch (CompetitionFlag) {
    case COMPETITION_LEAGUE:
        MenuOption = MENU_M_MN27;
        return MENU_EXIT;
    case COMPETITION_CUP:
        MenuOption = MENU_M_MN27;
        return MENU_EXIT;
    case COMPETITION_WORLDCUP:
        MenuOption = MENU_A_MN6;
        return MENU_EXIT;
    case COMPETITION_QUALIFIER:
        MenuOption = MENU_A_MN20;
        return MENU_EXIT;
    }

    MenuOption = MENU_A_MN1;
    return MENU_EXIT;
}

/*
================
Func_GraphicOptions

Leaves the menu, but chooses no other one
================
*/
static short Func_GraphicOptions(HOTSPOT_ITEM *HS_Ptr)
{
    return MENU_EXIT;
}

/*
================
GoodbyeFromM_MN20

Called when the menu closes: hands the length of the matches to the competition
================
*/
static void GoodbyeFromM_MN20(void)
{
    switch (CompetitionFlag) {
    case COMPETITION_LEAGUE:
        LeagueSetupAfterOptions(&LeagueDesigner, HalfLength);
        return;
    case COMPETITION_CUP:
        CupSetupAfterOptions(&CupDesigner, HalfLength);
        return;
    case COMPETITION_WORLDCUP:
        WorldCupSetUpAfterOptions(&WorldCupDesigner, HalfLength);
        return;
    case COMPETITION_QUALIFIER:
        WCQ_EuroSetUpAfterOptions(&WCQ_European, HalfLength);
        return;
    }
    printf("I Got Here 6\n");
}

static MENU_ITEM EmptyTable[] = { { M_END, { { 0, 0, 0, 0 } }, NULL, NULL } };

static MENU_ITEM ExhibitionTable[] = {
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 0, NULL },
    { M_TEXT_IMM, { { 35, 140, ALIGN_TOPLEFT, 0 } }, (void *) 640, NULL },
    { M_TEXT_IMM, { { 35, 180, ALIGN_TOPLEFT, 0 } }, (void *) 68, NULL },
    { M_TEXT_IMM, { { 35, 220, ALIGN_TOPLEFT, 0 } }, (void *) 73, NULL },
    { M_TEXT_IMM, { { 35, 260, ALIGN_TOPLEFT, 0 } }, (void *) 641, NULL },
    { M_TEXT_IMM, { { 35, 300, ALIGN_TOPLEFT, 0 } }, (void *) 645, NULL },
    { M_TEXT_IMM, { { 35, 340, ALIGN_TOPLEFT, 0 } }, (void *) 646, NULL },
    { M_TEXT_IMM, { { 35, 380, ALIGN_TOPLEFT, 0 } }, (void *) 647, NULL },
    { M_TEXT_IMM, { { 35, 420, ALIGN_TOPLEFT, 0 } }, (void *) 644, NULL },
    { M_ICON_IMM, { { 580, 193, ALIGN_TOPLEFT, 0 } }, (void *) I_SButIn, Func_Length },
    { M_TEXT_PTR_CPTR, { { 570, 195, ALIGN_TOP, 0 } }, &PCVar1[1], NULL },
    { M_ICON_IMM, { { 580, 163, ALIGN_TOPLEFT, 0 } }, (void *) I_SButIn, Func_Wind },
    { M_TEXT_PTR_CPTR, { { 570, 165, ALIGN_TOP, 0 } }, &PCVar1[2], NULL },
    { M_ICON_IMM, { { 580, 223, ALIGN_TOPLEFT, 0 } }, (void *) I_SButIn, Func_Subs },
    { M_NUMBER_SPTR, { { 570, 225, ALIGN_TOP, 0 } }, Var3, NULL },
    { M_ICON_IMM, { { 580, 253, ALIGN_TOPLEFT, 0 } }, (void *) I_SButIn, Func_ExtraTime },
    { M_TEXT_PTR_CPTR, { { 570, 255, ALIGN_TOP, 0 } }, &PCVar1[4], NULL },
    { M_ICON_IMM, { { 580, 283, ALIGN_TOPLEFT, 0 } }, (void *) I_SButIn, Func_Pushing },
    { M_TEXT_PTR_CPTR, { { 570, 285, ALIGN_TOP, 0 } }, &PCVar1[7], NULL },
    { M_ICON_IMM, { { 580, 313, ALIGN_TOPLEFT, 0 } }, (void *) I_SButIn, Func_Backpass },
    { M_TEXT_PTR_CPTR, { { 570, 315, ALIGN_TOP, 0 } }, &PCVar1[8], NULL },
    { M_ICON_IMM, { { 580, 343, ALIGN_TOPLEFT, 0 } }, (void *) I_SButIn, Func_Offside },
    { M_TEXT_PTR_CPTR, { { 570, 345, ALIGN_TOP, 0 } }, &PCVar1[9], NULL },
    { M_ICON_IMM, { { 580, 373, ALIGN_TOPLEFT, 0 } }, (void *) I_SButIn, Func_ProffesionalFoul },
    { M_TEXT_PTR_CPTR, { { 570, 375, ALIGN_TOP, 0 } }, &PCVar1[10], NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static MENU_ITEM LeagueTable[] = {
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_TEXT_IMM, { { 35, 140, ALIGN_TOPLEFT, 0 } }, (void *) 68, NULL },
    { M_TEXT_IMM, { { 35, 180, ALIGN_TOPLEFT, 0 } }, (void *) 73, NULL },
    { M_TEXT_IMM, { { 35, 220, ALIGN_TOPLEFT, 0 } }, (void *) 641, NULL },
    { M_TEXT_IMM, { { 35, 260, ALIGN_TOPLEFT, 0 } }, (void *) 645, NULL },
    { M_TEXT_IMM, { { 35, 300, ALIGN_TOPLEFT, 0 } }, (void *) 647, NULL },
    { M_TEXT_IMM, { { 35, 340, ALIGN_TOPLEFT, 0 } }, (void *) 644, NULL },
    { M_TEXT_IMM, { { 280, 140, ALIGN_TOPLEFT, 0 } }, (void *) 25, NULL },
    { M_TEXT_IMM, { { 280, 180, ALIGN_TOPLEFT, 0 } }, (void *) 921, NULL },
    { M_TEXT_IMM, { { 280, 220, ALIGN_TOPLEFT, 0 } }, (void *) 25, NULL },
    { M_TEXT_IMM, { { 280, 260, ALIGN_TOPLEFT, 0 } }, (void *) 24, NULL },
    { M_TEXT_IMM, { { 280, 300, ALIGN_TOPLEFT, 0 } }, (void *) 24, NULL },
    { M_TEXT_IMM, { { 280, 340, ALIGN_TOPLEFT, 0 } }, (void *) 24, NULL },
    { M_TEXT_IMM, { { 335, 180, ALIGN_TOPLEFT, 0 } }, (void *) 942, NULL },
    { M_ICON_IMM, { { 580, 180, ALIGN_TOPLEFT, 0 } }, (void *) I_SButIn, Func_Length },
    { M_TEXT_PTR_CPTR, { { 570, 180, ALIGN_TOPRIGHT, 0 } }, &PCVar1[1], NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_TEXT_IMM, { { 175, 100, ALIGN_CENTRE, 0 } }, (void *) 651, NULL },
    { M_TEXT_IMM, { { 480, 100, ALIGN_CENTRE, 0 } }, (void *) 350, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static MENU_ITEM CupTable[] = {
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_TEXT_IMM, { { 35, 140, ALIGN_TOPLEFT, 0 } }, (void *) 68, NULL },
    { M_TEXT_IMM, { { 35, 180, ALIGN_TOPLEFT, 0 } }, (void *) 73, NULL },
    { M_TEXT_IMM, { { 35, 220, ALIGN_TOPLEFT, 0 } }, (void *) 641, NULL },
    { M_TEXT_IMM, { { 35, 260, ALIGN_TOPLEFT, 0 } }, (void *) 645, NULL },
    { M_TEXT_IMM, { { 35, 300, ALIGN_TOPLEFT, 0 } }, (void *) 647, NULL },
    { M_TEXT_IMM, { { 35, 340, ALIGN_TOPLEFT, 0 } }, (void *) 644, NULL },
    { M_TEXT_IMM, { { 35, 380, ALIGN_TOPLEFT, 0 } }, (void *) 1010, NULL },
    { M_TEXT_IMM, { { 280, 140, ALIGN_TOPLEFT, 0 } }, (void *) 25, NULL },
    { M_TEXT_IMM, { { 280, 180, ALIGN_TOPLEFT, 0 } }, (void *) 921, NULL },
    { M_TEXT_IMM, { { 280, 220, ALIGN_TOPLEFT, 0 } }, (void *) 24, NULL },
    { M_TEXT_IMM, { { 280, 260, ALIGN_TOPLEFT, 0 } }, (void *) 24, NULL },
    { M_TEXT_IMM, { { 280, 300, ALIGN_TOPLEFT, 0 } }, (void *) 24, NULL },
    { M_TEXT_IMM, { { 280, 340, ALIGN_TOPLEFT, 0 } }, (void *) 24, NULL },
    { M_TEXT_IMM, { { 234, 380, ALIGN_TOPLEFT, 0 } }, (void *) 165, NULL },
    { M_TEXT_IMM, { { 335, 180, ALIGN_TOPLEFT, 0 } }, (void *) 942, NULL },
    { M_ICON_IMM, { { 580, 180, ALIGN_TOPLEFT, 0 } }, (void *) I_SButIn, Func_Length },
    { M_TEXT_PTR_CPTR, { { 570, 180, ALIGN_TOPRIGHT, 0 } }, &PCVar1[1], NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_TEXT_IMM, { { 175, 100, ALIGN_CENTRE, 0 } }, (void *) 651, NULL },
    { M_TEXT_IMM, { { 480, 100, ALIGN_CENTRE, 0 } }, (void *) 350, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static MENU_ITEM QualifierTable[] = {
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_TEXT_IMM, { { 35, 140, ALIGN_TOPLEFT, 0 } }, (void *) 68, NULL },
    { M_TEXT_IMM, { { 35, 180, ALIGN_TOPLEFT, 0 } }, (void *) 73, NULL },
    { M_TEXT_IMM, { { 35, 220, ALIGN_TOPLEFT, 0 } }, (void *) 641, NULL },
    { M_TEXT_IMM, { { 35, 260, ALIGN_TOPLEFT, 0 } }, (void *) 645, NULL },
    { M_TEXT_IMM, { { 35, 300, ALIGN_TOPLEFT, 0 } }, (void *) 647, NULL },
    { M_TEXT_IMM, { { 35, 340, ALIGN_TOPLEFT, 0 } }, (void *) 644, NULL },
    { M_TEXT_IMM, { { 280, 140, ALIGN_TOPLEFT, 0 } }, (void *) 25, NULL },
    { M_TEXT_IMM, { { 280, 180, ALIGN_TOPLEFT, 0 } }, (void *) 921, NULL },
    { M_TEXT_IMM, { { 280, 220, ALIGN_TOPLEFT, 0 } }, (void *) 25, NULL },
    { M_TEXT_IMM, { { 280, 260, ALIGN_TOPLEFT, 0 } }, (void *) 24, NULL },
    { M_TEXT_IMM, { { 280, 300, ALIGN_TOPLEFT, 0 } }, (void *) 24, NULL },
    { M_TEXT_IMM, { { 280, 340, ALIGN_TOPLEFT, 0 } }, (void *) 24, NULL },
    { M_TEXT_IMM, { { 335, 180, ALIGN_TOPLEFT, 0 } }, (void *) 942, NULL },
    { M_ICON_IMM, { { 580, 180, ALIGN_TOPLEFT, 0 } }, (void *) I_SButIn, Func_Length },
    { M_TEXT_PTR_CPTR, { { 570, 180, ALIGN_TOPRIGHT, 0 } }, &PCVar1[1], NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_TEXT_IMM, { { 175, 100, ALIGN_CENTRE, 0 } }, (void *) 651, NULL },
    { M_TEXT_IMM, { { 480, 100, ALIGN_CENTRE, 0 } }, (void *) 350, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static MENU_ITEM WorldcupTable[] = {
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_TEXT_IMM, { { 35, 140, ALIGN_TOPLEFT, 0 } }, (void *) 68, NULL },
    { M_TEXT_IMM, { { 35, 180, ALIGN_TOPLEFT, 0 } }, (void *) 73, NULL },
    { M_TEXT_IMM, { { 35, 220, ALIGN_TOPLEFT, 0 } }, (void *) 641, NULL },
    { M_TEXT_IMM, { { 35, 260, ALIGN_TOPLEFT, 0 } }, (void *) 645, NULL },
    { M_TEXT_IMM, { { 35, 300, ALIGN_TOPLEFT, 0 } }, (void *) 647, NULL },
    { M_TEXT_IMM, { { 35, 340, ALIGN_TOPLEFT, 0 } }, (void *) 644, NULL },
    { M_TEXT_IMM, { { 280, 140, ALIGN_TOPLEFT, 0 } }, (void *) 25, NULL },
    { M_TEXT_IMM, { { 280, 180, ALIGN_TOPLEFT, 0 } }, (void *) 921, NULL },
    { M_TEXT_IMM, { { 280, 220, ALIGN_TOPLEFT, 0 } }, (void *) 25, NULL },
    { M_TEXT_IMM, { { 280, 260, ALIGN_TOPLEFT, 0 } }, (void *) 24, NULL },
    { M_TEXT_IMM, { { 280, 300, ALIGN_TOPLEFT, 0 } }, (void *) 24, NULL },
    { M_TEXT_IMM, { { 280, 340, ALIGN_TOPLEFT, 0 } }, (void *) 24, NULL },
    { M_TEXT_IMM, { { 35, 368, ALIGN_TOPLEFT, 0 } }, (void *) 943, NULL },
    { M_TEXT_IMM, { { 35, 383, ALIGN_TOPLEFT, 0 } }, (void *) 944, NULL },
    { M_TEXT_IMM, { { 335, 180, ALIGN_TOPLEFT, 0 } }, (void *) 942, NULL },
    { M_ICON_IMM, { { 580, 180, ALIGN_TOPLEFT, 0 } }, (void *) I_SButIn, Func_Length },
    { M_TEXT_PTR_CPTR, { { 570, 180, ALIGN_TOPRIGHT, 0 } }, &PCVar1[1], NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_TEXT_IMM, { { 175, 100, ALIGN_CENTRE, 0 } }, (void *) 651, NULL },
    { M_TEXT_IMM, { { 480, 100, ALIGN_CENTRE, 0 } }, (void *) 350, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

MENU_ITEM Menu_M_MN20[] = {
    { M_INIT, { { 0, 0, 0, 0 } }, Init_M_MN20, NULL },
    { M_BACKGROUND_IMM, { { 0, 0, 0, 0 } }, (void *) B_RingB2, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 3, NULL },
    { M_TEXT_SPTR, { { 320, 13, ALIGN_CENTRE, 0 } }, Var1, NULL },
    { M_COMPLETE, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_TABLE_PTR, { { 0, 0, 1, 0 } }, &TablePtr1, NULL },
    { M_ICON_IMM, { { 60, 449, ALIGN_TOP, 0 } }, (void *) I_NTriangle, NULL },
    { M_END, { { 320, 452, ALIGN_CENTRE, 0 } }, GoodbyeFromM_MN20, Func_NoExit }
};
