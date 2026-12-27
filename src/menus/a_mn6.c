// a_mn6.c -- the menu of the World Cup: its eight groups, two at a time, the exchange of teams and the choice of those that people control

#include "common.h"

extern short PitchType;
extern short DrawRule;
static short Func_Edit_Left_Group(HOTSPOT_ITEM *HS_Ptr);
static short Func_Edit_Right_Group(HOTSPOT_ITEM *HS_Ptr);
static short Func_GroupCSelectedTeam(HOTSPOT_ITEM *HS_Ptr);
static short Func_GroupDSelectedTeam(HOTSPOT_ITEM *HS_Ptr);
static short Func_GroupESelectedTeam(HOTSPOT_ITEM *HS_Ptr);
static short Func_GroupFSelectedTeam(HOTSPOT_ITEM *HS_Ptr);
static short Func_GroupGSelectedTeam(HOTSPOT_ITEM *HS_Ptr);
static short Func_GroupHSelectedTeam(HOTSPOT_ITEM *HS_Ptr);
static short Func_ChangeTeamGA(HOTSPOT_ITEM *HS_Ptr);
static short Func_ChangeTeamGB(HOTSPOT_ITEM *HS_Ptr);
static short Func_ChangeTeamGC(HOTSPOT_ITEM *HS_Ptr);
static short Func_ChangeTeamGD(HOTSPOT_ITEM *HS_Ptr);
static short Func_ChangeTeamGE(HOTSPOT_ITEM *HS_Ptr);
static short Func_ChangeTeamGF(HOTSPOT_ITEM *HS_Ptr);
static short Func_ChangeTeamGG(HOTSPOT_ITEM *HS_Ptr);
static short Func_ChangeTeamGH(HOTSPOT_ITEM *HS_Ptr);
static short Func_GroupASelectedTeam(HOTSPOT_ITEM *HS_Ptr);
static short Func_GroupBSelectedTeam(HOTSPOT_ITEM *HS_Ptr);
static short Func_Random_Teams(HOTSPOT_ITEM *HS_Ptr);
static short Func_ScrollUp(HOTSPOT_ITEM *HS_Ptr);
static short Func_ScrollDown(HOTSPOT_ITEM *HS_Ptr);
static short Func_MainMenu(HOTSPOT_ITEM *HS_Ptr);
static short Func_Edit_Groups_Options(HOTSPOT_ITEM *HS_Ptr);
static short Func_Done(HOTSPOT_ITEM *HS_Ptr);
static void Func_DrawLines(short x, short y, short w, short h, short tabrow);

short SetupWorldCupNeed = TRUE;
short WorldCupSetupMode = 0;
short WorldCup2002[8][4] = {
    { 179, 137, 167, 133 },
    { 7, 175, 159, 93 },
    { 171, 54, 140, 163 },
    { 169, 196, 138, 50 },
    { 134, 172, 6, 100 },
    { 9, 189, 150, 190 },
    { 158, 33, 177, 51 },
    { 132, 166, 153, 55 }
};
short World_Cup_Mode;    // 0 the groups are shown, 1 a person chooses the teams to control, 2 teams are exchanged
short EditingGroup;
static short PosIndex;
short EuroTeamsList[15][2];
short AfricaTeamsList[5][2];
short SAmericaTeamsList[5][2];
short NAmericaTeamsList[3][2];
short AsiaTeamsList[4][2];
static short Scroll;
short TempWorldCup2002[8][4];
short TempWorldCup1998[8][4];
short EditingTeams[4];

/*
================
Func_Edit_Left_Group

Takes the four teams out of the group on the left and opens the choice of teams to fill it again
================
*/
static short Func_Edit_Left_Group(HOTSPOT_ITEM *HS_Ptr)
{
    short Team;    // our name

    EditingGroup = Scroll;
    MenuOption = MENU_A_MN0;
    WorldCupSetupMode = 1;

    Team = GetTeamNoFromPosition_League(&WorldCupDesigner.WorldCupGroup[EditingGroup], 1);
    RemoveTeamFromWorldCup(&WorldCupDesigner, Team);
    Team = GetTeamNoFromPosition_League(&WorldCupDesigner.WorldCupGroup[EditingGroup], 2);
    RemoveTeamFromWorldCup(&WorldCupDesigner, Team);
    Team = GetTeamNoFromPosition_League(&WorldCupDesigner.WorldCupGroup[EditingGroup], 3);
    RemoveTeamFromWorldCup(&WorldCupDesigner, Team);
    Team = GetTeamNoFromPosition_League(&WorldCupDesigner.WorldCupGroup[EditingGroup], 4);
    RemoveTeamFromWorldCup(&WorldCupDesigner, Team);

    return MENU_EXIT;
}

/*
================
Func_Edit_Right_Group

Takes the four teams out of the group on the right and opens the choice of teams to fill it again
================
*/
static short Func_Edit_Right_Group(HOTSPOT_ITEM *HS_Ptr)
{
    short Team;    // our name

    EditingGroup = Scroll + 1;
    MenuOption = MENU_A_MN0;
    WorldCupSetupMode = 1;

    Team = GetTeamNoFromPosition_League(&WorldCupDesigner.WorldCupGroup[EditingGroup], 1);
    RemoveTeamFromWorldCup(&WorldCupDesigner, Team);
    Team = GetTeamNoFromPosition_League(&WorldCupDesigner.WorldCupGroup[EditingGroup], 2);
    RemoveTeamFromWorldCup(&WorldCupDesigner, Team);
    Team = GetTeamNoFromPosition_League(&WorldCupDesigner.WorldCupGroup[EditingGroup], 3);
    RemoveTeamFromWorldCup(&WorldCupDesigner, Team);
    Team = GetTeamNoFromPosition_League(&WorldCupDesigner.WorldCupGroup[EditingGroup], 4);
    RemoveTeamFromWorldCup(&WorldCupDesigner, Team);
    return MENU_EXIT;
}

/*
================
Func_GroupASelectedTeam

A team of the group on the left was chosen. Either it changes between person and computer, or it leaves the group and another one is chosen for it.
================
*/
static short Func_GroupASelectedTeam(HOTSPOT_ITEM *HS_Ptr)
{
    short MouseX, MouseY;
    long Btns;
    short Team;    // our name

    DoMouse(&MouseX, &MouseY, &Btns);
    Btns = DoAllMouseButtons();

    if (World_Cup_Mode == 1) {
        SelectWorldControls(Scroll, HS_Ptr->HS_TabRowNum);
        return MENU_REDRAW;
    }
    if (World_Cup_Mode == 2) {
        EditingGroup = Scroll;
        WorldCupSetupMode = 1;
        Team = GetTeamNoFromPosition_League(&WorldCupDesigner.WorldCupGroup[Scroll], HS_Ptr->HS_TabRowNum + 1);
        RemoveTeamFromWorldCup(&WorldCupDesigner, Team);
        MenuOption = MENU_A_MN0;
        return MENU_EXIT;
    }

    return MENU_NOEXIT;
}

/*
================
Func_GroupBSelectedTeam

The same for the group on the right
================
*/
static short Func_GroupBSelectedTeam(HOTSPOT_ITEM *HS_Ptr)
{
    short MouseX, MouseY;
    long Btns;
    short Team;    // our name

    DoMouse(&MouseX, &MouseY, &Btns);
    Btns = DoAllMouseButtons();

    if (World_Cup_Mode == 1) {
        SelectWorldControls(Scroll + 1, HS_Ptr->HS_TabRowNum);    // called in front of its definition, so its parameters aren't known here
        return MENU_REDRAW;
    }
    if (World_Cup_Mode == 2) {
        EditingGroup = Scroll + 1;
        WorldCupSetupMode = 1;
        Team = GetTeamNoFromPosition_League(&WorldCupDesigner.WorldCupGroup[Scroll + 1], HS_Ptr->HS_TabRowNum + 1);
        RemoveTeamFromWorldCup(&WorldCupDesigner, Team);
        MenuOption = MENU_A_MN0;
        return MENU_EXIT;
    }

    return MENU_NOEXIT;
}

static MENU_ITEM Menu_Tab_EditMode[] = { { M_END, { { 0, 0, 0, 0 } }, NULL, NULL } };

static MENU_ITEM Menu_Tab_Select_Controls[] = {
    { M_ICON_SPTR, { { 35, 177, ALIGN_TOPLEFT, 2 } }, Var1, Func_GroupASelectedTeam },
    { M_ICON_SPTR, { { 605, 177, ALIGN_TOPRIGHT, 2 } }, &Var1[4], Func_GroupBSelectedTeam },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

/*
================
ResetRandomUpGroupTeams

Empty
================
*/
void ResetRandomUpGroupTeams(void)
{
}

/*
================
RandomUpGroupTeams

Empty
================
*/
void RandomUpGroupTeams(void)
{
}

/*
================
A_MN6_SortOutWorldCupDraw

guess: the start of a draw that was given up. It makes a list of the 32 teams and does nothing with it; SortOutWorldCupDraw() does the work.
================
*/
void A_MN6_SortOutWorldCupDraw(WorldCupDataT *WorldCupPtr)
{
    short TempTeamList[32];
    short Pot[8][4];    // unused
    short i;

    if (!WorldCupPtr) {
        ExitPrintf("Invalid Pointer in SortOutWorldCupDraw()" __FILE__);
    }
    for (i = 0; i < 32; i++) {
        TempTeamList[i] = WorldCupPtr->TeamInfo[i].TeamNo;
    }
}

/*
================
A_MN6_SetupWorldCup

Sets up a World Cup with the groups of 2002, all of whose teams the computer controls
================
*/
void A_MN6_SetupWorldCup(void)
{
    short i;
    short j;

    WorldCupSetupOptions(&WorldCupDesigner, 32, 1, 0, 0, 2, 1, 1, 1, 1);
    WorldCupSetUp(&WorldCupDesigner, 4, 1, 1);

    for (i = 0; i < 8; i++) {
        for (j = 0; j < 4; j++) {
            EnterTeamIntoWorldCup(&WorldCupDesigner, WorldCup2002[i][j], 0);
        }
    }
    SortOutWorldCupDraw(&WorldCupDesigner, 0);
}

/*
================
Func_Random_Teams

Sets up the World Cup anew with 32 teams by chance and draws the groups
================
*/
static short Func_Random_Teams(HOTSPOT_ITEM *HS_Ptr)
{
    short i;
    short TempTeam;

    World_Cup_Mode = 0;

    FreeMemory_WorldCup(&WorldCupDesigner);

    WorldCupSetupOptions(&WorldCupDesigner, 32, 1, 0, 0, 2, 1, 1, 1, 1);
    if (WorldCupSetupMode == 0) {
        WorldCupSetUp(&WorldCupDesigner, 4, 1, 1);
        for (i = 0; i < 32; i++) {
            TempTeam = rand() % 204;
            while (CheckValidWCTeam(&WorldCupDesigner, TempTeam)) {
                TempTeam = rand() % 204;
            }
            EnterTeamIntoWorldCup(&WorldCupDesigner, TempTeam, 0);
        }
        SortOutWorldCupDraw(&WorldCupDesigner, 1);
    }

    return MENU_REDRAW;
}

static MENU_ITEM Random_Table[] = {
    { M_ICON_IMM, { { 35, 355, ALIGN_TOPLEFT, 0 } }, (void *) I_SButIn, Func_Random_Teams },
    { M_TEXT_IMM, { { 60, 361, ALIGN_TOPLEFT, 0 } }, (void *) 1429, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static MENU_ITEM Blank_Table[] = { { M_END, { { 0, 0, 0, 0 } }, NULL, NULL } };

/*
================
Init_A_MN6

Fills the names of the teams from the group Scroll on, and offers the buttons that the mode allows
================
*/
void Init_A_MN6(void)
{
    LeagueDataT *TempPtr;
    short Teams;
    short counter;
    short GroupIndex;
    short i;

    if (IsItNewMenu()) {
        Scroll = 0;
        EmployButton(BUTTON_TRIANGLE, Func_MainMenu);
        EmployButton(BUTTON_CIRCLE, Func_Done);
        EmployButton(BUTTON_R1, Func_ScrollUp);
        EmployButton(BUTTON_R2, Func_ScrollDown);
    }

    if (World_Cup_Mode == 0) {
        Var4[0] = 2489;
        Var4[1] = 2490;
    } else if (World_Cup_Mode == 1) {
        Var4[0] = 1428;
        Var4[1] = 350;
    } else if (World_Cup_Mode == 2) {
        Var4[0] = 2490;
        Var4[1] = 350;
    } else {
        Var4[0] = -1;
        Var4[1] = -1;
    }

    if (SetupWorldCupNeed == TRUE) {
        A_MN6_SetupWorldCup();
        SetupWorldCupNeed = FALSE;
    }

    counter = 0;
    for (GroupIndex = Scroll; GroupIndex < 8; GroupIndex++) {
        TempPtr = &WorldCupDesigner.WorldCupGroup[GroupIndex];
        Teams = GetNumOfTeams_League(TempPtr);
        for (PosIndex = 0; PosIndex < Teams; PosIndex++) {
            PCVar1[counter] = TeamNameTable[GetTeamNoFromPosition_League(TempPtr, PosIndex + 1)].Name;
            if (TempPtr->TeamInfo[counter % 4].Control == 1) {
                Var1[counter] = I_SButIn1;
            } else {
                Var1[counter] = I_SButIn;
            }
            counter++;
        }
    }

    for (i = 0; i < 8; i++) {
        Var3[i] = 1042 + Scroll + i;
    }
    for (i = 0; i < 2; i++) {
        Var2[i] = 0;
    }

    if (WorldCupSetupMode == 0) {
        Var2[0] = 1;
    }

    if (World_Cup_Mode == 2) {
        TablePtr1 = Menu_Tab_EditMode;
        TablePtr2 = Menu_Tab_Select_Controls;
        TablePtr3 = Blank_Table;
    } else if (World_Cup_Mode == 1) {
        TablePtr1 = Blank_Table;
        TablePtr2 = Menu_Tab_Select_Controls;
        TablePtr3 = Blank_Table;
    } else {
        TablePtr1 = Blank_Table;
        TablePtr2 = Blank_Table;
        TablePtr3 = Random_Table;
    }
}

/*
================
Func_ScrollUp
================
*/
static short Func_ScrollUp(HOTSPOT_ITEM *HS_Ptr)
{
    Scroll -= 2;
    if (Scroll < 0) {
        Scroll = 0;
    }
    return MENU_REDRAW;
}

/*
================
Func_ScrollDown
================
*/
static short Func_ScrollDown(HOTSPOT_ITEM *HS_Ptr)
{
    Scroll += 2;
    if (Scroll > 6) {
        Scroll = 6;
    }
    if (Scroll < 0) {
        Scroll = 0;
    }
    return MENU_REDRAW;
}

/*
================
Func_MainMenu

Asks first, then gives up the World Cup and goes back to the menu of the competitions
================
*/
static short Func_MainMenu(HOTSPOT_ITEM *HS_Ptr)
{
    static MachineHotspotT YesOrNoPrompt[3] = {
        { 248, 296, 140, 30, 656, ALIGN_CENTRE, 0, 0 },
        { 392, 296, 140, 30, 655, ALIGN_CENTRE, 0, 0 },
        { 0, 0, 0, 0, -1, ALIGN_CENTRE, 0, 0 }
    };

    if (DoHotspotBox(GetTextAddr(657), 0, YesOrNoPrompt) == 1) {
        FreeMemory_WorldCup(&WorldCupDesigner);
        MenuOption = MENU_A_MN10;
        return MENU_EXIT;
    }

    return MENU_REDRAW;
}

/*
================
SelectWorldControls

The team in the line index of the group changes between person and computer
================
*/
static void SelectWorldControls(short group, short index)
{
    short TeamId;
    LeagueDataT *GroupPtr;    // our name
    short Team;    // our name

    GroupPtr = &WorldCupDesigner.WorldCupGroup[group];
    Team = GetTeamNoFromPosition_League(GroupPtr, index + 1);

    TeamId = GetTeamId_WorldCup(&WorldCupDesigner, Team);

    if (WorldCupDesigner.TeamInfo[TeamId].Control == 1) {
        WorldCup_ChangeTeamControl(&WorldCupDesigner, TeamId, 0);
    } else {
        WorldCup_ChangeTeamControl(&WorldCupDesigner, TeamId, 1);
    }
}

/*
================
Func_GroupCSelectedTeam

One button changes a team of the third group from the top between person and computer, the other one exchanges it. No table uses this function or its
five relatives.
================
*/
static short Func_GroupCSelectedTeam(HOTSPOT_ITEM *HS_Ptr)
{
    short MouseX, MouseY;
    long Btns;
    short Team;    // our name

    DoMouse(&MouseX, &MouseY, &Btns);
    Btns = DoAllMouseButtons();

    if (Btns & BUTTON_CROSS) {
        SelectWorldControls(Scroll + 2, HS_Ptr->HS_TabRowNum);
        return MENU_REDRAW;
    }
    if (Btns & BUTTON_SQUARE) {
        WorldCupSetupMode = 1;
        Team = GetTeamNoFromPosition_League(&WorldCupDesigner.WorldCupGroup[Scroll + 2], HS_Ptr->HS_TabRowNum + 1);
        RemoveTeamFromWorldCup(&WorldCupDesigner, Team);
        MenuOption = MENU_A_MN0;
        return MENU_EXIT;
    }    // BUG: no return when none of the two buttons was pressed
}

/*
================
Func_GroupDSelectedTeam

See Func_GroupCSelectedTeam()
================
*/
static short Func_GroupDSelectedTeam(HOTSPOT_ITEM *HS_Ptr)
{
    short MouseX, MouseY;
    long Btns;
    short Team;    // our name

    DoMouse(&MouseX, &MouseY, &Btns);
    Btns = DoAllMouseButtons();

    if (Btns & BUTTON_CROSS) {
        SelectWorldControls(Scroll + 3, HS_Ptr->HS_TabRowNum);
        return MENU_REDRAW;
    }
    if (Btns & BUTTON_SQUARE) {
        WorldCupSetupMode = 1;
        Team = GetTeamNoFromPosition_League(&WorldCupDesigner.WorldCupGroup[Scroll + 3], HS_Ptr->HS_TabRowNum + 1);
        RemoveTeamFromWorldCup(&WorldCupDesigner, Team);
        MenuOption = MENU_A_MN0;
        return MENU_EXIT;
    }    // BUG: no return when none of the two buttons was pressed
}

/*
================
Func_GroupESelectedTeam

See Func_GroupCSelectedTeam()
================
*/
static short Func_GroupESelectedTeam(HOTSPOT_ITEM *HS_Ptr)
{
    short MouseX, MouseY;
    long Btns;
    short Team;    // our name

    DoMouse(&MouseX, &MouseY, &Btns);
    Btns = DoAllMouseButtons();

    if (Btns & BUTTON_CROSS) {
        SelectWorldControls(Scroll + 4, HS_Ptr->HS_TabRowNum);
        return MENU_REDRAW;
    }
    if (Btns & BUTTON_SQUARE) {
        WorldCupSetupMode = 1;
        Team = GetTeamNoFromPosition_League(&WorldCupDesigner.WorldCupGroup[Scroll + 4], HS_Ptr->HS_TabRowNum + 1);
        RemoveTeamFromWorldCup(&WorldCupDesigner, Team);
        MenuOption = MENU_A_MN0;
        return MENU_EXIT;
    }    // BUG: no return when none of the two buttons was pressed
}

/*
================
Func_GroupFSelectedTeam

See Func_GroupCSelectedTeam()
================
*/
static short Func_GroupFSelectedTeam(HOTSPOT_ITEM *HS_Ptr)
{
    short MouseX, MouseY;
    long Btns;
    short Team;    // our name

    DoMouse(&MouseX, &MouseY, &Btns);
    Btns = DoAllMouseButtons();

    if (Btns & BUTTON_CROSS) {
        SelectWorldControls(Scroll + 5, HS_Ptr->HS_TabRowNum);
        return MENU_REDRAW;
    }
    if (Btns & BUTTON_SQUARE) {
        WorldCupSetupMode = 1;
        Team = GetTeamNoFromPosition_League(&WorldCupDesigner.WorldCupGroup[Scroll + 5], HS_Ptr->HS_TabRowNum + 1);
        RemoveTeamFromWorldCup(&WorldCupDesigner, Team);
        MenuOption = MENU_A_MN0;
        return MENU_EXIT;
    }    // BUG: no return when none of the two buttons was pressed
}

/*
================
Func_GroupGSelectedTeam

See Func_GroupCSelectedTeam()
================
*/
static short Func_GroupGSelectedTeam(HOTSPOT_ITEM *HS_Ptr)
{
    short MouseX, MouseY;
    long Btns;
    short Team;    // our name

    DoMouse(&MouseX, &MouseY, &Btns);
    Btns = DoAllMouseButtons();

    if (Btns & BUTTON_CROSS) {
        SelectWorldControls(Scroll + 6, HS_Ptr->HS_TabRowNum);
        return MENU_REDRAW;
    }
    if (Btns & BUTTON_SQUARE) {
        WorldCupSetupMode = 1;
        Team = GetTeamNoFromPosition_League(&WorldCupDesigner.WorldCupGroup[Scroll + 6], HS_Ptr->HS_TabRowNum + 1);
        RemoveTeamFromWorldCup(&WorldCupDesigner, Team);
        MenuOption = MENU_A_MN0;
        return MENU_EXIT;
    }    // BUG: no return when none of the two buttons was pressed
}

/*
================
Func_GroupHSelectedTeam

See Func_GroupCSelectedTeam()
================
*/
static short Func_GroupHSelectedTeam(HOTSPOT_ITEM *HS_Ptr)
{
    short MouseX, MouseY;
    long Btns;
    short Team;    // our name

    DoMouse(&MouseX, &MouseY, &Btns);
    Btns = DoAllMouseButtons();

    if (Btns & BUTTON_CROSS) {
        SelectWorldControls(Scroll + 7, HS_Ptr->HS_TabRowNum);
        return MENU_REDRAW;
    }
    if (Btns & BUTTON_SQUARE) {
        WorldCupSetupMode = 1;
        Team = GetTeamNoFromPosition_League(&WorldCupDesigner.WorldCupGroup[Scroll + 7], HS_Ptr->HS_TabRowNum + 1);
        RemoveTeamFromWorldCup(&WorldCupDesigner, Team);
        MenuOption = MENU_A_MN0;
        return MENU_EXIT;
    }    // BUG: no return when none of the two buttons was pressed
}

/*
================
Func_Edit_Groups_Options

Begins the exchange of teams, or opens the options of the match when that is over
================
*/
static short Func_Edit_Groups_Options(HOTSPOT_ITEM *HS_Ptr)
{
    if (World_Cup_Mode != 0) {
        EditingGroup = 0;
        MenuOption = MENU_M_MN20;
        return MENU_EXIT;
    }
    World_Cup_Mode = 2;
    return MENU_REDRAW;
}

/*
================
Func_Done

Goes from the exchange of teams to the choice of who controls them, and from there to the first match. At least one team must belong to a person.
================
*/
static short Func_Done(HOTSPOT_ITEM *HS_Ptr)
{
    static MachineHotspotT YesOrNoPrompt[3] = {
        { 248, 296, 140, 30, 656, ALIGN_CENTRE, 0, 0 },
        { 392, 296, 140, 30, 655, ALIGN_CENTRE, 0, 0 },
        { 0, 0, 0, 0, -1, ALIGN_CENTRE, 0, 0 }
    };
    LeagueDataT *tempptr;
    short teams;
    short i;
    short j;
    bool Flag;
    short Team;    // our name
    short TeamId;    // our name

    Flag = FALSE;

    if (World_Cup_Mode == 2) {
        if (DoHotspotBox(GetTextAddr(658), 0, YesOrNoPrompt) != 1) {
            return MENU_REDRAW;
        }
    }

    if (World_Cup_Mode != 1) {
        World_Cup_Mode = 1;
        return MENU_REDRAW;
    }

    for (i = 0; i < 8; i++) {
        tempptr = &WorldCupDesigner.WorldCupGroup[i];
        teams = GetNumOfTeams_League(tempptr);
        for (j = 0; j < teams; j++) {
            Team = GetTeamNoFromPosition_League(tempptr, j + 1);
            TeamId = GetTeamId_League(tempptr, Team);
            if (tempptr->TeamInfo[TeamId].Control == 1) {
                Flag = TRUE;
            }
        }
    }

    if (!Flag) {
        DoMessageBox(GetTextAddr(659), 0);
        return MENU_REDRAW;
    }

    MenuOption = MENU_M_MN25;
    CompetitionFlag = COMPETITION_WORLDCUP;
    return MENU_EXIT;
}

/*
================
Func_ChangeTeamGA

Takes a team out of group A and opens the choice of another one
================
*/
static short Func_ChangeTeamGA(HOTSPOT_ITEM *HS_Ptr)
{
    short Team;    // our name

    WorldCupSetupMode = 1;
    Team = GetTeamNoFromPosition_League(&WorldCupDesigner.WorldCupGroup[0], HS_Ptr->HS_TabRowNum + 1);
    RemoveTeamFromWorldCup(&WorldCupDesigner, Team);
    MenuOption = MENU_A_MN0;
    return MENU_EXIT;
}

/*
================
Func_ChangeTeamGB

Takes a team out of group B and opens the choice of another one
================
*/
static short Func_ChangeTeamGB(HOTSPOT_ITEM *HS_Ptr)
{
    short Team;    // our name

    WorldCupSetupMode = 1;
    Team = GetTeamNoFromPosition_League(&WorldCupDesigner.WorldCupGroup[1], HS_Ptr->HS_TabRowNum + 1);
    RemoveTeamFromWorldCup(&WorldCupDesigner, Team);
    MenuOption = MENU_A_MN0;
    return MENU_EXIT;
}

/*
================
Func_ChangeTeamGC

Takes a team out of group C and opens the choice of another one
================
*/
static short Func_ChangeTeamGC(HOTSPOT_ITEM *HS_Ptr)
{
    short Team;    // our name

    WorldCupSetupMode = 1;
    Team = GetTeamNoFromPosition_League(&WorldCupDesigner.WorldCupGroup[2], HS_Ptr->HS_TabRowNum + 1);
    RemoveTeamFromWorldCup(&WorldCupDesigner, Team);
    MenuOption = MENU_A_MN0;
    return MENU_EXIT;
}

/*
================
Func_ChangeTeamGD

Takes a team out of group D and opens the choice of another one
================
*/
static short Func_ChangeTeamGD(HOTSPOT_ITEM *HS_Ptr)
{
    short Team;    // our name

    WorldCupSetupMode = 1;
    Team = GetTeamNoFromPosition_League(&WorldCupDesigner.WorldCupGroup[3], HS_Ptr->HS_TabRowNum + 1);
    RemoveTeamFromWorldCup(&WorldCupDesigner, Team);
    MenuOption = MENU_A_MN0;
    return MENU_EXIT;
}

/*
================
Func_ChangeTeamGE

Takes a team out of group E and opens the choice of another one
================
*/
static short Func_ChangeTeamGE(HOTSPOT_ITEM *HS_Ptr)
{
    short Team;    // our name

    WorldCupSetupMode = 1;
    Team = GetTeamNoFromPosition_League(&WorldCupDesigner.WorldCupGroup[4], HS_Ptr->HS_TabRowNum + 1);
    RemoveTeamFromWorldCup(&WorldCupDesigner, Team);
    MenuOption = MENU_A_MN0;
    return MENU_EXIT;
}

/*
================
Func_ChangeTeamGF

Takes a team out of group F and opens the choice of another one
================
*/
static short Func_ChangeTeamGF(HOTSPOT_ITEM *HS_Ptr)
{
    short Team;    // our name

    WorldCupSetupMode = 1;
    Team = GetTeamNoFromPosition_League(&WorldCupDesigner.WorldCupGroup[5], HS_Ptr->HS_TabRowNum + 1);
    RemoveTeamFromWorldCup(&WorldCupDesigner, Team);
    MenuOption = MENU_A_MN0;
    return MENU_EXIT;
}

/*
================
Func_ChangeTeamGG

Takes a team out of group G and opens the choice of another one
================
*/
static short Func_ChangeTeamGG(HOTSPOT_ITEM *HS_Ptr)
{
    short Team;    // our name

    WorldCupSetupMode = 1;
    Team = GetTeamNoFromPosition_League(&WorldCupDesigner.WorldCupGroup[6], HS_Ptr->HS_TabRowNum + 1);
    RemoveTeamFromWorldCup(&WorldCupDesigner, Team);
    MenuOption = MENU_A_MN0;
    return MENU_EXIT;
}

/*
================
Func_ChangeTeamGH

Takes a team out of group H and opens the choice of another one
================
*/
static short Func_ChangeTeamGH(HOTSPOT_ITEM *HS_Ptr)
{
    short Team;    // our name

    WorldCupSetupMode = 1;
    Team = GetTeamNoFromPosition_League(&WorldCupDesigner.WorldCupGroup[7], HS_Ptr->HS_TabRowNum + 1);
    RemoveTeamFromWorldCup(&WorldCupDesigner, Team);
    MenuOption = MENU_A_MN0;
    return MENU_EXIT;
}

/*
================
IsTeamInTempWorldCup

Whether the team is in one of the lists of the five continents
================
*/
short IsTeamInTempWorldCup(short Team)
{
    short i;

    for (i = 0; i < 15; i++) {
        if (EuroTeamsList[i][0] == Team) {
            return TRUE;
        }
    }
    for (i = 0; i < 5; i++) {
        if (AfricaTeamsList[i][0] == Team) {
            return TRUE;
        }
    }
    for (i = 0; i < 5; i++) {
        if (SAmericaTeamsList[i][0] == Team) {
            return TRUE;
        }
    }
    for (i = 0; i < 3; i++) {
        if (NAmericaTeamsList[i][0] == Team) {
            return TRUE;
        }
    }
    for (i = 0; i < 4; i++) {
        if (AsiaTeamsList[i][0] == Team) {
            return TRUE;
        }
    }

    return FALSE;
}

/*
================
Func_DrawLines
================
*/
static void Func_DrawLines(short x, short y, short w, short h, short tabrow)
{
    DoColour(2, 0xFFFFFF);

    DoShadedFillWithAlpha(35, 125, 240, 4, 255, 255, 255, 128, 255, 255, 255, 0,
            255, 255, 255, 128, 255, 255, 255, 0);
    DoShadedFillWithAlpha(360, 125, 240, 4, 255, 255, 255, 0, 255, 255, 255, 128,
            255, 255, 255, 0, 255, 255, 255, 128);
}

static MENU_ITEM Menu_Tab1[] = {
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 3, NULL },
    { M_TEXT_PTR_CPTR, { { 25, 0, ALIGN_TOPLEFT, 4 } }, PCVar1, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static MENU_ITEM Menu_Tab2[] = {
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 3, NULL },
    { M_TEXT_PTR_CPTR, { { 230, 0, ALIGN_TOPRIGHT, 4 } }, &PCVar1[4], NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

MENU_ITEM Menu_A_MN6[] = {
    { M_INIT, { { 0, 0, 0, 0 } }, Init_A_MN6, NULL },
    { M_BACKGROUND_IMM, { { 0, 0, 0, 0 } }, (void *) B_RingB2, NULL },
    { M_COMPLETE, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 3, NULL },
    { M_TEXT_IMM, { { 35, 19, ALIGN_LEFT, 0 } }, (void *) 1029, NULL },
    { M_TEXT_SPTR, { { 600, 19, ALIGN_RIGHT, 0 } }, Var4, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_TABLE, { { 35, 165, 4, 45 } }, Menu_Tab1, NULL },
    { M_TEXT_SPTR, { { 35, 85, ALIGN_TOPLEFT, 0 } }, Var3, NULL },
    { M_TABLE, { { 350, 165, 4, 45 } }, Menu_Tab2, NULL },
    { M_TEXT_SPTR, { { 605, 85, ALIGN_TOPRIGHT, 0 } }, &Var3[1], NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_ICON_IMM, { { 60, 449, ALIGN_TOP, 0 } }, (void *) I_NTriangle, NULL },
    { M_ICON_IMM, { { 580, 449, ALIGN_TOP, 0 } }, (void *) I_NCircle, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_ICON_IMM, { { 605, 355, ALIGN_TOPRIGHT, 0 } }, (void *) I_SButIn, Func_Edit_Groups_Options },
    { M_TEXT_SPTR, { { 580, 361, ALIGN_TOPRIGHT, 0 } }, &Var4[1], NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_SPECIAL, { { 0, 0, 0, 0 } }, Func_DrawLines, NULL },
    { M_ICON_IMM, { { 300, 414, ALIGN_TOPRIGHT, 0 } }, (void *) I_R1, NULL },
    { M_ICON_IMM, { { 340, 414, ALIGN_TOPLEFT, 0 } }, (void *) I_R2, NULL },
    { M_TABLE_PTR, { { 0, 0, 1, 1 } }, &TablePtr1, NULL },
    { M_TABLE_PTR, { { 0, 0, 4, 45 } }, &TablePtr2, NULL },
    { M_TABLE_PTR, { { 0, 0, 1, 1 } }, &TablePtr3, NULL },
    { M_END, { { 400, 566, ALIGN_CENTRE, 0 } }, NULL, Func_NoExit }
};
