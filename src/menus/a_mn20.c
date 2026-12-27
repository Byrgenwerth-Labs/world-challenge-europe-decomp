// a_mn20.c -- the menu of the European qualifiers for the World Cup: their nine groups and the choice of the teams that people control

#include "common.h"

extern short SetExtraTime;
static short Func_Options(HOTSPOT_ITEM *HS_Ptr);
static short RandomiseQualGroupTeams(HOTSPOT_ITEM *HS_Ptr);
static short Func_ScrollDown(HOTSPOT_ITEM *HS_Ptr);
static short Func_ScrollUp(HOTSPOT_ITEM *HS_Ptr);
static short Func_LeftSelect(HOTSPOT_ITEM *HS_Ptr);
static short Func_RightSelect(HOTSPOT_ITEM *HS_Ptr);
static short Func_Forward(HOTSPOT_ITEM *HS_Ptr);
static short Func_Back(HOTSPOT_ITEM *HS_Ptr);
static void Func_DrawLines(short x, short y, short w, short h, short tabrow);
static void SetTableRows1(short x, short y, short w, short h, short tabrow);
static void SetTableRows2(short x, short y, short w, short h, short tabrow);

static short EuroQualifiers[50][2];
static short Counter;
static short ScrollBase;
static short DisplayOrder[50];
static short TempWorldCup2002[9][4];
static short TempWorldCup1998[9][4];
static short Rows1;
static short Rows2;
static short Index1;
static short Index2;
static char GroupString[2][20];

static MENU_ITEM OptionScrollPoint[];
static MENU_ITEM Group1ScrollPoint[];
static MENU_ITEM OneOfTwoGroupScrollPoint[];
static MENU_ITEM TwoOfTwoGroupScrollPoint[];

/*
================
Func_Options

Opens the options of the match
================
*/
static short Func_Options(HOTSPOT_ITEM *HS_Ptr)
{
    MenuOption = MENU_M_MN20;
    return MENU_EXIT;
}

/*
================
Init_A_MN20

Shows two groups of the European qualifiers at a time, and beside the first group the buttons for the options. When the menu is new, it sets up the
qualifiers with all European teams but France, the champion, and draws the groups.
================
*/
void Init_A_MN20(void)
{
    LeagueDataT *tempgrouppointer;
    short numteams;
    short i;
    short j;
    short count = 0;
    short groupleft;
    short groupright;

    if (IsItNewMenu()) {
        FreeMemory_WCQ_Euro(&WCQ_European);
        EmployButton(BUTTON_TRIANGLE, Func_Back);
        EmployButton(BUTTON_CIRCLE, Func_Forward);

        EmployButton(BUTTON_R1, Func_ScrollUp);
        EmployButton(BUTTON_R2, Func_ScrollDown);

        for (i = 0; i < 32; i++) {
            PCVar1[i] = GetTextAddr(-1);
            PCVar2[i] = GetTextAddr(-1);
            PCVar3[i] = GetTextAddr(-1);
            PCVar4[i] = GetTextAddr(-1);
            PCVar5[i] = GetTextAddr(-1);

            Var1[i] = I_SButIn;
            Var2[i] = I_SButIn;
            Var3[i] = I_SButIn;
        }

        for (Counter = 0, i = 0; i < 204; i++) {
            if (TeamNameTable[i].WorldGroup == 0 && i != 171) {    // 171 is France
                EuroQualifiers[Counter][0] = i;
                EuroQualifiers[Counter][1] = 0;
                Counter++;
            }
        }

        ScrollBase = 0;

        WCQ_EuroSetUpOptions(&WCQ_European, 32, BallType, KOSpeed, WindOption, 2, Proffesional, Pushing, Backpass, Offside);
        WCQ_EuroSetUp(&WCQ_European, 4, HalfLength);

        for (i = 0; i < 50; i++) {
            WCQ_EnterTeamIntoEuro(&WCQ_European, EuroQualifiers[i][0], EuroQualifiers[i][1]);
        }
        WCQ_SortTeamsEuro(&WCQ_European);
    }

    for (i = 0; i < 9; i++) {
        tempgrouppointer = &WCQ_European.WCQ_EuroGroup[i];
        numteams = GetNumOfTeams_League(tempgrouppointer);

        for (j = 0; j < numteams; j++) {
            DisplayOrder[count] = GetTeamNoFromPosition_League(tempgrouppointer, j + 1);
            count++;
        }
    }

    for (i = 0; i < 32; i++) {
        PCVar1[i] = GetTextAddr(-1);
        PCVar2[i] = GetTextAddr(-1);
        PCVar3[i] = GetTextAddr(-1);
        Var1[i] = I_BlankIcon;
        Var2[i] = I_BlankIcon;
        Var3[i] = I_BlankIcon;
    }

    if (ScrollBase == 0) {
        TablePtr1 = OptionScrollPoint;
        TablePtr2 = Group1ScrollPoint;
        Rows1 = 2;
        Rows2 = 6;
    } else {
        TablePtr1 = OneOfTwoGroupScrollPoint;
        TablePtr2 = TwoOfTwoGroupScrollPoint;

        if (ScrollBase < 3) {
            Rows1 = 6;
            Rows2 = 6;
        } else {
            Rows1 = 5;
            Rows2 = 5;
        }
    }

    switch (ScrollBase) {
    case 0:
        Index1 = 0;
        Index2 = 0;
        groupleft = 0;
        groupright = 1;
        break;
    case 1:
        Index1 = 6;
        Index2 = 12;
        groupleft = 2;
        groupright = 3;
        break;
    case 2:
        Index1 = 18;
        Index2 = 24;
        groupleft = 4;
        groupright = 5;
        break;
    case 3:
        Index1 = 30;
        Index2 = 35;
        groupleft = 6;
        groupright = 7;
        break;
    case 4:
        Index1 = 40;
        Index2 = 45;
        groupleft = 8;
        groupright = 9;
        break;
    }

    sprintf(GroupString[0], "%s %d", GetTextAddr(1031), groupleft);
    sprintf(GroupString[1], "%s %d", GetTextAddr(1031), groupright);

    if (ScrollBase == 0) {
        GroupString[0][0] = '\0';
    }

    PCVar5[0] = GroupString[0];
    PCVar5[1] = GroupString[1];

    if (ScrollBase == 0) {
        PCVar1[0] = GetTextAddr(38);
        PCVar1[1] = GetTextAddr(350);

        Var1[0] = I_SButIn;
        Var1[1] = I_SButIn;

        for (i = 0; i < Rows2; i++) {
            PCVar2[i] = TeamNameTable[DisplayOrder[i + Index2]].Name;

            count = GetTeamId_WCQ_Euro(&WCQ_European, DisplayOrder[i + Index2]);

            if (WCQ_European.TeamInfo[count].Control == 1) {
                Var2[i] = I_SButIn1;
            } else {
                Var2[i] = I_SButIn;
            }
        }
    } else {
        for (i = 0; i < Rows1; i++) {
            PCVar1[i] = TeamNameTable[DisplayOrder[i + Index1]].Name;

            count = GetTeamId_WCQ_Euro(&WCQ_European, DisplayOrder[i + Index1]);

            if (WCQ_European.TeamInfo[count].Control == 1) {
                Var1[i] = I_SButIn1;
            } else {
                Var1[i] = I_SButIn;
            }
        }

        for (i = 0; i < Rows2; i++) {
            PCVar2[i] = TeamNameTable[DisplayOrder[i + Index2]].Name;

            count = GetTeamId_WCQ_Euro(&WCQ_European, DisplayOrder[i + Index2]);

            if (WCQ_European.TeamInfo[count].Control == 1) {
                Var2[i] = I_SButIn1;
            } else {
                Var2[i] = I_SButIn;
            }
        }
    }
}

/*
================
RandomiseQualGroupTeams

Sets up the qualifiers anew and draws other groups
================
*/
static short RandomiseQualGroupTeams(HOTSPOT_ITEM *HS_Ptr)
{
    short i;

    FreeMemory_WCQ_Euro(&WCQ_European);

    for (Counter = 0, i = 0; i < 204; i++) {
        if (TeamNameTable[i].WorldGroup == 0 && i != 171) {    // 171 is France
            EuroQualifiers[Counter][0] = i;
            EuroQualifiers[Counter][1] = 0;
            Counter++;
        }
    }

    ScrollBase = 0;
    WCQ_EuroSetUpOptions(&WCQ_European, 32, BallType, KOSpeed, WindOption, 2, Proffesional, Pushing, Backpass, Offside);
    WCQ_EuroSetUp(&WCQ_European, 4, 1);
    for (i = 0; i < 50; i++) {
        WCQ_EnterTeamIntoEuro(&WCQ_European, EuroQualifiers[i][0], EuroQualifiers[i][1]);
    }
    WCQ_SortTeamsEuro(&WCQ_European);

    return MENU_REDRAW;
}

/*
================
Func_ScrollDown

The next two groups
================
*/
static short Func_ScrollDown(HOTSPOT_ITEM *HS_Ptr)
{
    ScrollBase++;

    if (ScrollBase > 4) {
        ScrollBase = 4;
    }

    return MENU_REDRAW;
}

/*
================
Func_ScrollUp

The two groups before
================
*/
static short Func_ScrollUp(HOTSPOT_ITEM *HS_Ptr)
{
    ScrollBase--;

    if (ScrollBase < 0) {
        ScrollBase = 0;
    }

    return MENU_REDRAW;
}

/*
================
Func_LeftSelect

A team of the group on the left was chosen, and a person controls it from now on
================
*/
static short Func_LeftSelect(HOTSPOT_ITEM *HS_Ptr)
{
    short TeamId;

    TeamId = GetTeamId_WCQ_Euro(&WCQ_European, DisplayOrder[HS_Ptr->HS_TabRowNum + Index1]);

    WCQ_ChangeTeamControl(&WCQ_European, TeamId, 0);    // BUG: after this the condition is never true, so the choice can't be taken back
    if (WCQ_European.TeamInfo[TeamId].Control == 1) {
        WCQ_ChangeTeamControl(&WCQ_European, TeamId, 0);
    } else {
        WCQ_ChangeTeamControl(&WCQ_European, TeamId, 1);
    }
    return MENU_REDRAW;
}

/*
================
Func_RightSelect

A team of the group on the right was chosen, and a person controls it from now on
================
*/
static short Func_RightSelect(HOTSPOT_ITEM *HS_Ptr)
{
    short TeamId;

    TeamId = GetTeamId_WCQ_Euro(&WCQ_European, DisplayOrder[HS_Ptr->HS_TabRowNum + Index2]);

    WCQ_ChangeTeamControl(&WCQ_European, TeamId, 0);    // BUG: after this the condition is never true, so the choice can't be taken back
    if (WCQ_European.TeamInfo[TeamId].Control == 1) {
        WCQ_ChangeTeamControl(&WCQ_European, TeamId, 0);
    } else {
        WCQ_ChangeTeamControl(&WCQ_European, TeamId, 1);
    }

    return MENU_REDRAW;
}

/*
================
Func_Forward

Goes on to the first match when at least one team belongs to a person
================
*/
static short Func_Forward(HOTSPOT_ITEM *HS_Ptr)
{
    static MachineHotspotT YesOrNoPrompt[3] = {
        { 248, 296, 140, 30, 656, ALIGN_CENTRE, 0, 0 },
        { 392, 296, 140, 30, 655, ALIGN_CENTRE, 0, 0 },
        { 0, 0, 0, 0, -1, ALIGN_CENTRE, 0, 0 }
    };
    short i;
    bool Flag;

    Flag = FALSE;

    for (i = 0; i < 50; i++) {
        if (WCQ_European.TeamInfo[i].Control == 1) {
            Flag = TRUE;
        }
    }
    if (!Flag) {
        DoMessageBox(GetTextAddr(659), 0);
        return MENU_REDRAW;
    }

    MenuOption = MENU_M_MN25;
    MenuCameFrom = MENU_A_MN20;
    return MENU_EXIT;
}

/*
================
Func_Back

Gives up the qualifiers and goes back to the menu of the competitions
================
*/
static short Func_Back(HOTSPOT_ITEM *HS_Ptr)
{
    FreeMemory_WCQ_Euro(&WCQ_European);
    MenuOption = MENU_A_MN10;
    return MENU_EXIT;
}

/*
================
Func_DrawLines
================
*/
static void Func_DrawLines(short x, short y, short w, short h, short tabrow)
{
    DoColour(2, 0xFFFFFF);

    DoShadedFillWithAlpha(35, 125, 240, 4, 255, 255, 255, 128, 255, 255, 255, 0, 255, 255, 255, 128, 255, 255, 255, 0);

    DoShadedFillWithAlpha(360, 125, 240, 4, 255, 255, 255, 0, 255, 255, 255, 128, 255, 255, 255, 0, 255, 255, 255, 128);
}

/*
================
SetTableRows1

The table on the left has the lines of the group, or one line with the options beside the first group
================
*/
static void SetTableRows1(short x, short y, short w, short h, short tabrow)
{
    if (ScrollBase == 0) {
        SetMenuTableRows(1);
        return;
    }
    SetMenuTableRows(Rows1);
}

/*
================
SetTableRows2

The table on the right has the lines of the group
================
*/
static void SetTableRows2(short x, short y, short w, short h, short tabrow)
{
    SetMenuTableRows(Rows2);
}

static MENU_ITEM OptionScrollPoint[] = {
    { M_ICON_SPTR, { { 0, 12, ALIGN_TOPLEFT, 2 } }, Var1, RandomiseQualGroupTeams },
    { M_TEXT_PTR_CPTR, { { 25, 0, ALIGN_TOPLEFT, 4 } }, PCVar1, NULL },
    { M_ICON_SPTR, { { 0, 57, ALIGN_TOPLEFT, 2 } }, &Var1[1], Func_Options },
    { M_TEXT_PTR_CPTR, { { 25, 45, ALIGN_TOPLEFT, 4 } }, &PCVar1[1], NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static MENU_ITEM Group1ScrollPoint[] = {
    { M_ICON_SPTR, { { 255, 12, ALIGN_TOPRIGHT, 2 } }, Var2, Func_RightSelect },
    { M_TEXT_PTR_CPTR, { { 230, 0, ALIGN_TOPRIGHT, 4 } }, PCVar2, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static MENU_ITEM OneOfTwoGroupScrollPoint[] = {
    { M_ICON_SPTR, { { 0, 12, ALIGN_TOPLEFT, 2 } }, Var1, Func_LeftSelect },
    { M_TEXT_PTR_CPTR, { { 25, 0, ALIGN_TOPLEFT, 4 } }, PCVar1, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static MENU_ITEM TwoOfTwoGroupScrollPoint[] = {
    { M_ICON_SPTR, { { 255, 12, ALIGN_TOPRIGHT, 2 } }, Var2, Func_RightSelect },
    { M_TEXT_PTR_CPTR, { { 230, 0, ALIGN_TOPRIGHT, 4 } }, PCVar2, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

MENU_ITEM Menu_A_MN20[] = {
    { M_INIT, { { 0, 0, 0, 0 } }, Init_A_MN20, NULL },
    { M_BACKGROUND_IMM, { { 0, 0, 0, 0 } }, (void *) B_RingB2, NULL },
    { M_COMPLETE, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 3, NULL },
    { M_TEXT_IMM, { { 35, 13, ALIGN_LEFT, 0 } }, (void *) 543, NULL },
    { M_TEXT_IMM, { { 600, 13, ALIGN_RIGHT, 0 } }, (void *) 1428, NULL },
    { M_TEXT_PTR_CPTR, { { 35, 80, ALIGN_TOPLEFT, 0 } }, PCVar5, NULL },
    { M_TEXT_PTR_CPTR, { { 605, 80, ALIGN_TOPRIGHT, 0 } }, &PCVar5[1], NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 3, NULL },
    { M_SPECIAL, { { 0, 0, 0, 0 } }, SetTableRows1, NULL },
    { M_TABLE_PTR, { { 35, 130, 0, 45 } }, &TablePtr1, NULL },
    { M_SPECIAL, { { 0, 0, 0, 0 } }, SetTableRows2, NULL },
    { M_TABLE_PTR, { { 350, 130, 0, 45 } }, &TablePtr2, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_SPECIAL, { { 0, 0, 0, 0 } }, Func_DrawLines, NULL },
    { M_ICON_IMM, { { 300, 414, ALIGN_TOPRIGHT, 0 } }, (void *) I_R1, NULL },
    { M_ICON_IMM, { { 340, 414, ALIGN_TOPLEFT, 0 } }, (void *) I_R2, NULL },
    { M_ICON_IMM, { { 60, 449, ALIGN_TOP, 0 } }, (void *) I_NTriangle, NULL },
    { M_ICON_IMM, { { 580, 449, ALIGN_TOP, 0 } }, (void *) I_NCircle, NULL },
    { M_END, { { 320, 452, ALIGN_CENTRE, 0 } }, NULL, Func_NoExit }
};
