// m_mn27.c -- the menu behind the choice of teams for a league or cup: which of them people control. It also has the continents and their teams

#include "common.h"

extern short PitchType;
extern short DrawRule;
extern short SetExtraTime;
static short Func_Button1(HOTSPOT_ITEM *HS_Ptr);
static short Func_Button2(HOTSPOT_ITEM *HS_Ptr);
static short Func_Button3(HOTSPOT_ITEM *HS_Ptr);
static short Func_Button4(HOTSPOT_ITEM *HS_Ptr);
static short Func_Button5(HOTSPOT_ITEM *HS_Ptr);
static void SetTableRowSpecial2(short x, short y, short w, short h, short tabrow);
static void SetSelRowRight(short x, short y, short w, short h, short tabrow);
static short Func_RemoveTeamLeft(HOTSPOT_ITEM *HS_Ptr);
static short Func_RemoveTeamRight(HOTSPOT_ITEM *HS_Ptr);
static short Func_Europe(HOTSPOT_ITEM *HS_Ptr);
static short Func_Asia(HOTSPOT_ITEM *HS_Ptr);
static short Func_Africa(HOTSPOT_ITEM *HS_Ptr);
static short Func_Americas(HOTSPOT_ITEM *HS_Ptr);
static short Func_Oceania(HOTSPOT_ITEM *HS_Ptr);
static short Func_ScrollUp(HOTSPOT_ITEM *HS_Ptr);
static short Func_ScrollDn(HOTSPOT_ITEM *HS_Ptr);
static void SetTableRowSpecial1(short x, short y, short w, short h, short tabrow);
static short Func_ScrollSelectedUp(HOTSPOT_ITEM *HS_Ptr);
static short Func_ScrollSelectedDn(HOTSPOT_ITEM *HS_Ptr);
static short Func_TeamButton1(HOTSPOT_ITEM *HS_Ptr);
static short Func_Done(HOTSPOT_ITEM *HS_Ptr);
static short Func_Options(HOTSPOT_ITEM *HS_Ptr);
static short Func_Back(HOTSPOT_ITEM *HS_Ptr);
static void SetSelRowLeft(short x, short y, short w, short h, short tabrow);

short TeamCounter;
static short SelectedContinent;
static short TeamArray[6][217];
static short CounterArray[6];
static short StartTeam;
static short Scroll;
static short NumOfButtons;
static short WorldGroup;
static char String1[6][50];
static short Counter;
static short SelectedScroll;
static short SelectCount;
static short RightCount;
static short MoveScroll;
static char String2[40];
static char String3[40];
static short NumTeams;
static short FriendFlag;
static short SelectedRows;
static short totalcount;
short TempTeamList[64][2];
short NumTeamsInComp;

static MENU_ITEM Menu_ScrollTab[];
static MENU_ITEM NoHotspots[];

/*
================
Init_M_MN27

Fills the list of the teams of the chosen continent, with a mark at those that take part already, and the list of the chosen teams. When the menu is
new, it sorts all teams by continent; the teams that the player has made are a group of their own.
================
*/
void Init_M_MN27(void)
{
    short i, j;
    short TeamIndex, TeamIndex2;

    if (IsItNewMenu()) {
        EmployButton(BUTTON_TRIANGLE, Func_Back);
        EmployButton(BUTTON_CIRCLE, Func_Done);

        EmployButton(BUTTON_R1, Func_ScrollUp);
        EmployButton(BUTTON_R2, Func_ScrollDn);

        EmployButton(BUTTON_L1, Func_ScrollSelectedUp);
        EmployButton(BUTTON_L2, Func_ScrollSelectedDn);

        FriendFlag = 0;
        KOTeam[0] = TEAM_NONE;
        KOTeam[1] = TEAM_NONE;

        for (i = 0; i < 6; i++) {
            CounterArray[i] = 0;
            for (j = 0; j < 217; j++) {
                TeamArray[i][j] = TEAM_NONE;
            }
        }

        for (i = 0; i < 204; i++) {
            WorldGroup = TeamNameTable[i].WorldGroup;

            if (WorldGroup == 3) {
                WorldGroup = 4;
            }
            TeamArray[WorldGroup][CounterArray[WorldGroup]] = i;
            CounterArray[WorldGroup]++;
        }

        for (i = 0; i < 32; i++) {
            if (i >= 217) {
                printf("To many designer teams for array M_MN27");
            }
            // the skills of the first player are all 0 in a team that was never made
            j = DesignerTeamTable[i].Player[0].Pace
                    + DesignerTeamTable[i].Player[0].Stamina
                    + DesignerTeamTable[i].Player[0].Resilience
                    + DesignerTeamTable[i].Player[0].Power
                    + DesignerTeamTable[i].Player[0].Keeping
                    + DesignerTeamTable[i].Player[0].Tackling
                    + DesignerTeamTable[i].Player[0].Passing
                    + DesignerTeamTable[i].Player[0].Shooting;
            if (j != 0 || strcmp(DesignerTeamTable[i].Name, BlankTeamName) != 0) {
                TeamArray[3][CounterArray[3]] = i;
                CounterArray[3]++;
            }
        }

        StartTeam = 0;
        Scroll = 0;
        SelectedScroll = 0;
        MoveScroll = 0;

        if (CompetitionFlag == COMPETITION_LEAGUE) {
            NumTeams = GetNumOfTeams_League(&LeagueDesigner);
            Var1[2] = I_RBut;
        } else if (CompetitionFlag == COMPETITION_CUP) {
            NumTeams = GetNumberOfTeamsInCup(&CupDesigner);
            Var1[2] = I_RBut;
        } else if (CompetitionFlag == COMPETITION_NONE) {
            NumTeams = 2;
            Var1[2] = I_RBut;
        } else {
            NumTeams = -1;
            Var1[2] = I_BlankIcon;
        }

        if (CompetitionFlag == COMPETITION_CUP) {
            for (i = 0; i < 64; i++) {
                TempTeamList[i][0] = CupTeams[i][0];
                TempTeamList[i][1] = CupTeams[i][1];
            }

            NumTeamsInComp = GetNumberOfTeamsInCup(&CupDesigner);
        } else if (CompetitionFlag == COMPETITION_LEAGUE) {
            for (i = 0; i < 64; i++) {
                if (i < 18) {
                    TempTeamList[i][0] = LeagueTeams[i][0];
                    TempTeamList[i][1] = LeagueTeams[i][1];
                } else {
                    TempTeamList[i][0] = TEAM_NONE;
                    TempTeamList[i][1] = TEAM_NONE;
                }
            }
            NumTeamsInComp = GetNumOfTeams_League(&LeagueDesigner);
        }
    }

    PCVar6[0] = GetTextAddr(-1);
    PCVar6[1] = GetTextAddr(-1);
    PCVar6[2] = GetTextAddr(-1);
    PCVar6[3] = GetTextAddr(-1);
    for (i = 0; i < 32; i++) {
        PCVar5[i] = GetTextAddr(-1);
        Var10[i] = I_SButIn;
        Var11[i] = I_SButIn;
        Var12[i] = I_BlankIcon;
        Var16[i] = I_BlankIcon;
    }

    if (SelectedContinent == 0) {
        Var2[0] = 76;
        Var10[0] = I_SButIn1;
    } else if (SelectedContinent == 1) {
        Var2[0] = 77;
        Var10[1] = I_SButIn1;
    } else if (SelectedContinent == 2) {
        Var2[0] = 78;
        Var10[2] = I_SButIn1;
    } else if (SelectedContinent == 4) {
        Var2[0] = 79;
        Var10[3] = I_SButIn1;
    } else if (SelectedContinent == 5) {
        Var2[0] = 80;
        Var10[4] = I_SButIn1;
    }

    TablePtr2 = NoHotspots;
    TablePtr4 = NoHotspots;
    TablePtr3 = NoHotspots;

    for (i = 0; i < 12; i++) {
        if (TempTeamList[i + SelectedScroll][0] != TEAM_NONE && i < 64) {
            PCVar5[i] = TeamNameTable[TempTeamList[i + SelectedScroll][0]].Name;

            if (TempTeamList[i + SelectedScroll][1] == 1) {
                Var12[i] = I_SButIn1;
            } else if (TempTeamList[i + SelectedScroll][1] == 0) {
                Var12[i] = I_SButIn;
            }
        } else {
            PCVar1[i] = GetTextAddr(-1);
            Var1[i] = 0;
        }
    }

    Var1[0] = B_RingB1;

    if (SelectedContinent != 3) {
        AlphaSortTeams(TeamArray[SelectedContinent], CounterArray[SelectedContinent], 0);
    } else {
        AlphaSortTeams(TeamArray[SelectedContinent], CounterArray[SelectedContinent], 1);
    }

    for (i = 0, Counter = 0; i < 12; i++) {
        if (SelectedContinent != 3) {
            if (TeamArray[SelectedContinent][Counter + StartTeam + Scroll] != TEAM_NONE) {
                PCVar1[i] = TeamNameTable[TeamArray[SelectedContinent][Counter + StartTeam + Scroll]].Name;
                Counter++;
            } else {
                PCVar1[i] = GetTextAddr(-1);
            }
        } else {
            if (Counter + StartTeam + Scroll < CounterArray[SelectedContinent]) {
                PCVar1[i] = DesignerTeamTable[TeamArray[SelectedContinent][Counter + StartTeam + Scroll]].Name;
                Counter++;
            } else {
                PCVar1[i] = GetTextAddr(-1);
            }

            if (Counter + StartTeam + Scroll + 12 < CounterArray[SelectedContinent]) {
                PCVar2[i] = DesignerTeamTable[TeamArray[SelectedContinent][Counter + StartTeam + Scroll + 12]].Name;
                Counter++;
            } else {
                PCVar2[i] = GetTextAddr(-1);
            }
            if (Counter + StartTeam + Scroll + 24 < CounterArray[SelectedContinent]) {
                PCVar4[i] = DesignerTeamTable[TeamArray[SelectedContinent][Counter + StartTeam + Scroll + 24]].Name;
                Counter++;
            } else {
                PCVar4[i] = GetTextAddr(-1);
            }
        }
    }

    if (CounterArray[SelectedContinent] % 12) {
        NumOfButtons = CounterArray[SelectedContinent] / 12 + 1;
    } else {
        NumOfButtons = CounterArray[SelectedContinent] / 12;
    }

    for (i = 0; i < NumOfButtons; i++) {
        if (i >= 6) {
            ExitPrintf("i is to Big for String1[],M_MN27");
        }
        TeamIndex = TeamArray[SelectedContinent][i * 12];
        TeamIndex2 = TeamArray[SelectedContinent][i * 12 + 11];
        if (TeamIndex2 == TEAM_NONE) {
            for (j = 0; j < 12; j++) {
                TeamIndex2 = TeamArray[SelectedContinent][i * 12 + 11 - j];
                if (TeamIndex2 != TEAM_NONE) {
                    break;
                }
            }
        }
        sprintf(String1[i], "%c%c - %c%c", TeamNameTable[TeamIndex].Name[0], TeamNameTable[TeamIndex].Name[1],
                TeamNameTable[TeamIndex2].Name[0], TeamNameTable[TeamIndex2].Name[1]);
        PCVar3[i] = String1[i];
    }

    switch (StartTeam) {
    case 0:
        Var11[0] = I_SButIn1;
        break;
    case 12:
        Var11[1] = I_SButIn1;
        break;
    case 24:
        Var11[2] = I_SButIn1;
        break;
    case 36:
        Var11[3] = I_SButIn1;
        break;
    case 48:
        Var11[4] = I_SButIn1;
        break;
    default:
        for (i = 0; i < 32; i++) {
            Var11[i] = I_SButIn;
        }
        break;
    }

    SelectCount = 0;

    RightCount = 0;
    totalcount = 0;

    if (CompetitionFlag == COMPETITION_LEAGUE) {
        TablePtr3 = Menu_ScrollTab;
        for (i = 0; i < 18; i++) {
            if (LeagueTeams[i][0] != TEAM_NONE) {
                SelectCount++;
            }
        }

        for (i = 0; i < 18; i++) {
            if (LeagueTeams[i][0] != TEAM_NONE) {
                totalcount++;
            }
        }
    } else if (CompetitionFlag == COMPETITION_CUP) {
        TablePtr3 = Menu_ScrollTab;
        for (i = 0; i < 64; i++) {
            if (CupTeams[i][0] != TEAM_NONE) {
                SelectCount++;
            }
        }

        for (i = 0; i < 64; i++) {
            if (CupTeams[i][0] != TEAM_NONE) {
                totalcount++;
            }
        }
    } else {
        totalcount = -1;
    }

    TeamCounter = totalcount;

    if (MoveScroll == 1 && SelectCount > 12 && SelectCount > 24) {
        SelectedScroll = 12;
    } else if (MoveScroll == 1 && SelectCount > 12 && SelectCount > 24) {    // BUG: never true, there are at most 24 here
        SelectedScroll = 24;
    }

    if (SelectedScroll < 0) {
        SelectedScroll = 0;
    }
    MoveScroll = 0;

    for (i = 0; i < 12; i++) {
        if (CompetitionFlag == COMPETITION_LEAGUE) {
            if (TeamArray[SelectedContinent][i + StartTeam + Scroll] != TEAM_NONE) {
                for (j = 0; j < 18; j++) {
                    if (TeamArray[SelectedContinent][i + StartTeam + Scroll] == LeagueTeams[j][0]) {
                        Var16[i] = I_SButIn1;
                        break;
                    } else {
                        Var16[i] = I_SButIn;
                    }
                }
            } else {
                Var16[i] = I_BlankIcon;
            }
        } else if (CompetitionFlag == COMPETITION_CUP) {
            if (TeamArray[SelectedContinent][i + StartTeam + Scroll] != TEAM_NONE) {
                for (j = 0; j < 64; j++) {
                    if (TeamArray[SelectedContinent][i + StartTeam + Scroll] == CupTeams[j][0]) {
                        Var16[i] = I_SButIn1;
                        break;
                    } else {
                        Var16[i] = I_SButIn;
                    }
                }
            } else {
                Var16[i] = I_BlankIcon;
            }
        } else if (CompetitionFlag == COMPETITION_NONE) {
            if (TeamArray[SelectedContinent][i + StartTeam + Scroll] != TEAM_NONE) {
                if (TeamArray[SelectedContinent][i + StartTeam + Scroll] == KOTeam[0]) {
                    Var16[i] = I_SButIn1;
                } else if (TeamArray[SelectedContinent][i + StartTeam + Scroll] == KOTeam[1]) {
                    Var16[i] = I_SButIn1;
                } else {
                    Var16[i] = I_SButIn;
                }
            } else {
                Var16[i] = I_SButIn;
            }
        } else {
            if (TeamArray[SelectedContinent][i + StartTeam + Scroll] != TEAM_NONE) {
                Var16[i] = I_SButIn;
            } else {
                Var16[i] = I_BlankIcon;
            }
        }
    }

    if ((CompetitionFlag == COMPETITION_LEAGUE || CompetitionFlag == COMPETITION_CUP) && totalcount > 0) {
        Var1[1] = 928;
    } else {
        Var1[1] = -1;
    }
}

/*
================
Func_Europe

Shows the teams of Europe from the first one on
================
*/
static short Func_Europe(HOTSPOT_ITEM *HS_Ptr)
{
    SelectedContinent = 0;
    Scroll = 0;
    StartTeam = 0;
    return MENU_REDRAW;
}

/*
================
Func_Asia
================
*/
static short Func_Asia(HOTSPOT_ITEM *HS_Ptr)
{
    SelectedContinent = 1;
    Scroll = 0;
    StartTeam = 0;
    return MENU_REDRAW;
}

/*
================
Func_Africa
================
*/
static short Func_Africa(HOTSPOT_ITEM *HS_Ptr)
{
    SelectedContinent = 2;
    Scroll = 0;
    StartTeam = 0;
    return MENU_REDRAW;
}

/*
================
Func_Americas
================
*/
static short Func_Americas(HOTSPOT_ITEM *HS_Ptr)
{
    SelectedContinent = 4;
    Scroll = 0;
    StartTeam = 0;
    return MENU_REDRAW;
}

/*
================
Func_Oceania
================
*/
static short Func_Oceania(HOTSPOT_ITEM *HS_Ptr)
{
    SelectedContinent = 5;
    Scroll = 0;
    StartTeam = 0;
    return MENU_REDRAW;
}

/*
================
Func_Button1

The first twelve teams of the continent
================
*/
static short Func_Button1(HOTSPOT_ITEM *HS_Ptr)
{
    StartTeam = 0;
    Scroll = 0;
    return MENU_REDRAW;
}

/*
================
Func_Button2

The second twelve
================
*/
static short Func_Button2(HOTSPOT_ITEM *HS_Ptr)
{
    StartTeam = 12;
    Scroll = 0;
    return MENU_REDRAW;
}

/*
================
Func_Button3
================
*/
static short Func_Button3(HOTSPOT_ITEM *HS_Ptr)
{
    StartTeam = 24;
    Scroll = 0;
    return MENU_REDRAW;
}

/*
================
Func_Button4
================
*/
static short Func_Button4(HOTSPOT_ITEM *HS_Ptr)
{
    StartTeam = 36;
    Scroll = 0;
    return MENU_REDRAW;
}

/*
================
Func_Button5
================
*/
static short Func_Button5(HOTSPOT_ITEM *HS_Ptr)
{
    StartTeam = 48;
    Scroll = 0;
    return MENU_REDRAW;
}

/*
================
Func_ScrollUp

One team up in the list of the continent
================
*/
static short Func_ScrollUp(HOTSPOT_ITEM *HS_Ptr)
{
    Scroll--;
    if (Scroll < 0) {
        Scroll = 12;
        StartTeam -= 12;

        if (StartTeam < 0) {
            StartTeam = 0;
            Scroll = 0;
        }
    }
    return MENU_REDRAW;
}

/*
================
Func_ScrollDn

One team down in the list of the continent, as long as there are more
================
*/
static short Func_ScrollDn(HOTSPOT_ITEM *HS_Ptr)
{
    Scroll++;

    if (Scroll > 12) {
        if (CounterArray[SelectedContinent] < Scroll + 12) {
            Scroll--;
        }
    }
    if (Scroll < 0) {
        Scroll = 0;
    }
    return MENU_REDRAW;
}

/*
================
SetTableRowSpecial1

The table of the continent has as many lines as teams were found for it, twelve at most
================
*/
static void SetTableRowSpecial1(short x, short y, short w, short h, short tabrow)
{
    if (Counter > 12) {
        SetMenuTableRows(12);
    } else {
        SetMenuTableRows(Counter);
    }
}

/*
================
SetTableRowSpecial2

The table of the chosen teams has twelve lines at most
================
*/
static void SetTableRowSpecial2(short x, short y, short w, short h, short tabrow)
{
    if (SelectedRows > 12) {
        SetMenuTableRows(12);
    } else {
        SetMenuTableRows(SelectedRows);
    }
}

/*
================
SetSelRowRight

guess: for a second column of the chosen teams. Nothing sets RightCount to anything but 0.
================
*/
static void SetSelRowRight(short x, short y, short w, short h, short tabrow)
{
    if (RightCount < 12) {
        SetMenuTableRows(RightCount);
    } else if (!(totalcount & 1)) {
        SetMenuTableRows(12);
    } else {
        SetMenuTableRows(11);
    }
}

/*
================
Func_ScrollSelectedUp

One team up in the list of the chosen teams
================
*/
static short Func_ScrollSelectedUp(HOTSPOT_ITEM *HS_Ptr)
{
    SelectedScroll--;

    if (SelectedScroll < 0) {
        SelectedScroll = 0;
    }
    return MENU_REDRAW;
}

/*
================
Func_ScrollSelectedDn

One team down in the list of the chosen teams, as long as there are more
================
*/
static short Func_ScrollSelectedDn(HOTSPOT_ITEM *HS_Ptr)
{
    SelectedScroll++;

    if (SelectCount - 12 < SelectedScroll) {
        SelectedScroll--;
    }
    return MENU_REDRAW;
}

/*
================
Func_RemoveTeamLeft

Takes the team of this line out of the league or cup
================
*/
static short Func_RemoveTeamLeft(HOTSPOT_ITEM *HS_Ptr)
{
    if (CompetitionFlag == COMPETITION_LEAGUE) {
        if (LeagueTeams[HS_Ptr->HS_TabRowNum + SelectedScroll][0] != TEAM_NONE) {
            TakeOutTeamLeague(LeagueTeams[HS_Ptr->HS_TabRowNum + SelectedScroll][0]);
        }
    } else if (CompetitionFlag == COMPETITION_CUP) {
        if (CupTeams[HS_Ptr->HS_TabRowNum + SelectedScroll][0] != TEAM_NONE) {
            TakeOutTeamCup(CupTeams[HS_Ptr->HS_TabRowNum + SelectedScroll][0]);
        }
    } else {
        ExitPrintf("Shouldn't be able to remove a team - not Cup or League M_MN27");
    }
    return MENU_REDRAW;
}

/*
================
Func_RemoveTeamRight

The same for a list with two columns, of which this is the second
================
*/
static short Func_RemoveTeamRight(HOTSPOT_ITEM *HS_Ptr)
{
    if (CompetitionFlag == COMPETITION_LEAGUE) {
        if (LeagueTeams[HS_Ptr->HS_TabRowNum * 2 + 1 + SelectedScroll][0] != TEAM_NONE) {
            TakeOutTeamLeague(LeagueTeams[HS_Ptr->HS_TabRowNum * 2 + 1 + SelectedScroll][0]);
        }
    } else if (CompetitionFlag == COMPETITION_CUP) {
        if (CupTeams[HS_Ptr->HS_TabRowNum * 2 + 1 + SelectedScroll][0] != TEAM_NONE) {
            TakeOutTeamCup(CupTeams[HS_Ptr->HS_TabRowNum * 2 + 1 + SelectedScroll][0]);
        }
    } else {
        ExitPrintf("Shouldn't be able to remove a team - not Cup or League M_MN27");
    }
    return MENU_REDRAW;
}

/*
================
Func_TeamButton1

The team of this line changes between person and computer
================
*/
static short Func_TeamButton1(HOTSPOT_ITEM *HS_Ptr)
{
    if (TempTeamList[HS_Ptr->HS_TabRowNum + SelectedScroll][0] == TEAM_NONE) {
        return MENU_NOEXIT;
    }
    if (TempTeamList[HS_Ptr->HS_TabRowNum + SelectedScroll][1] == 1) {
        TempTeamList[HS_Ptr->HS_TabRowNum + SelectedScroll][1] = 0;
    } else {
        TempTeamList[HS_Ptr->HS_TabRowNum + SelectedScroll][1] = 1;
    }
    return MENU_REDRAW;
}

/*
================
Func_Done

Enters the chosen teams into the cup or league and goes on to its menu. At least one team must belong to a person, and there must be as many teams as
the competition has places.
================
*/
static short Func_Done(HOTSPOT_ITEM *HS_Ptr)
{
    static MachineHotspotT YesOrNoPrompt[3] = {    // nothing reads it
        { 248, 296, 140, 30, 656, ALIGN_CENTRE, 0, 0 },
        { 392, 296, 140, 30, 655, ALIGN_CENTRE, 0, 0 },
        { 0, 0, 0, 0, -1, ALIGN_CENTRE, 0, 0 }
    };
    short i;
    bool Flag;

    Flag = FALSE;

    if (CompetitionFlag == COMPETITION_CUP) {
        for (i = 0; i < 64; i++) {
            CupTeams[i][0] = TempTeamList[i][0];
            CupTeams[i][1] = TempTeamList[i][1];

            if (TempTeamList[i][1] == 1) {
                Flag = TRUE;
            }
        }
        if (!Flag) {
            DoMessageBox(GetTextAddr(659), 0);
            return MENU_REDRAW;
        }

        if (TeamCounter == GetNumberOfTeamsInCup(&CupDesigner)) {
            CupRoundViewing = GetStartRound_Cup(&CupDesigner);
            for (i = 0; i < TeamCounter; i++) {
                EnterTeamIntoCup(&CupDesigner, CupTeams[i][0], CupTeams[i][1]);
            }
            if (TeamCounter >= 16) {
                MenuOption = MENU_M_MN10;
            } else {
                MenuOption = MENU_M_MN28;
            }
            return MENU_EXIT;
        }
    } else if (CompetitionFlag == COMPETITION_LEAGUE) {
        for (i = 0; i < 18; i++) {
            LeagueTeams[i][0] = TempTeamList[i][0];
            LeagueTeams[i][1] = TempTeamList[i][1];

            if (TempTeamList[i][1] == 1) {
                Flag = TRUE;
            }
        }
        if (!Flag) {
            DoMessageBox(GetTextAddr(659), 0);
            return MENU_REDRAW;
        }
        if (TeamCounter == GetNumOfTeams_League(&LeagueDesigner)) {
            for (i = 0; i < TeamCounter; i++) {
                EnterTeamIntoLeague(&LeagueDesigner, LeagueTeams[i][0], LeagueTeams[i][1]);
            }
            MenuOption = MENU_M_MN25;
            return MENU_EXIT;
        }
    }

    return MENU_REDRAW;
}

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
Func_Back

Back to the choice of teams, or to the main menu when no competition is played
================
*/
static short Func_Back(HOTSPOT_ITEM *HS_Ptr)
{
    if (CompetitionFlag == COMPETITION_LEAGUE) {
        MenuOption = MENU_A_MN0;
    } else if (CompetitionFlag == COMPETITION_CUP) {
        MenuOption = MENU_A_MN0;
    } else {
        MenuOption = MENU_A_MN1;
    }

    return MENU_EXIT;
}

/*
================
SetSelRowLeft

The table of the chosen teams has twelve lines at most
================
*/
static void SetSelRowLeft(short x, short y, short w, short h, short tabrow)
{
    if (TeamCounter > 12) {
        SetMenuTableRows(12);
    } else {
        SetMenuTableRows(TeamCounter);
    }
}

static MENU_ITEM Menu_FriendlyTab1[] = {
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_TEXT_IMM, { { 124, 240, ALIGN_CENTRE, 0 } }, (void *) 152, NULL },
    { M_TEXT_PTR_CPTR, { { 124, 200, ALIGN_CENTRE, 4 } }, &PCVar6[2], NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static MENU_ITEM Menu_FriendlyTab2[] = {
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_TEXT_IMM, { { 124, 240, ALIGN_CENTRE, 0 } }, (void *) 152, NULL },
    { M_TEXT_PTR_CPTR, { { 124, 280, ALIGN_CENTRE, 4 } }, &PCVar6[3], NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static MENU_ITEM Menu_ScrollTab[] = {
    { M_ICON_IMM, { { 76, 414, ALIGN_TOPLEFT, 0 } }, (void *) I_L1, NULL },
    { M_ICON_IMM, { { 186, 414, ALIGN_TOPRIGHT, 0 } }, (void *) I_L2, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static MENU_ITEM NoHotspots[] = { { M_END, { { 0, 0, 0, 0 } }, NULL, NULL } };

static MENU_ITEM Menu_Tab1[] = {
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 2 } }, (void *) FCOL_White, NULL },
    { M_TEXT_PTR_CPTR, { { 428, 0, ALIGN_LEFT, 4 } }, PCVar1, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static MENU_ITEM Menu_Tab4[] = {
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_TEXT_PTR_CPTR, { { 34, 0, ALIGN_TOPLEFT, 4 } }, PCVar5, NULL },
    { M_ICON_SPTR, { { 170, 0, ALIGN_TOPLEFT, 2 } }, Var12, Func_TeamButton1 },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

MENU_ITEM Menu_M_MN27[] = {
    { M_INIT, { { 0, 0, 0, 0 } }, Init_M_MN27, NULL },
    { M_BACKGROUND_SPTR, { { 0, 0, 0, 0 } }, Var1, NULL },
    { M_COMPLETE, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 3, NULL },
    { M_TEXT_IMM, { { 320, 13, ALIGN_CENTRE, 0 } }, (void *) 929, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 3, NULL },
    { M_TEXT_IMM, { { 230, 139, ALIGN_LEFT, 0 } }, (void *) 76, NULL },
    { M_TEXT_IMM, { { 230, 189, ALIGN_LEFT, 0 } }, (void *) 77, NULL },
    { M_TEXT_IMM, { { 230, 239, ALIGN_LEFT, 0 } }, (void *) 78, NULL },
    { M_TEXT_IMM, { { 230, 289, ALIGN_LEFT, 0 } }, (void *) 79, NULL },
    { M_TEXT_IMM, { { 230, 339, ALIGN_LEFT, 0 } }, (void *) 80, NULL },
    { M_ICON_SPTR, { { 388, 142, ALIGN_LEFT, 0 } }, Var10, Func_Europe },
    { M_ICON_SPTR, { { 388, 192, ALIGN_LEFT, 0 } }, &Var10[1], Func_Asia },
    { M_ICON_SPTR, { { 388, 242, ALIGN_LEFT, 0 } }, &Var10[2], Func_Africa },
    { M_ICON_SPTR, { { 388, 292, ALIGN_LEFT, 0 } }, &Var10[3], Func_Americas },
    { M_ICON_SPTR, { { 388, 342, ALIGN_LEFT, 0 } }, &Var10[4], Func_Oceania },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_SPECIAL, { { 0, 0, 0, 0 } }, SetTableRowSpecial1, NULL },
    { M_TABLE, { { 0, 97, 0, 26 } }, Menu_Tab1, NULL },
    { M_SPECIAL, { { 0, 0, 0, 0 } }, SetSelRowLeft, NULL },
    { M_TABLE, { { 0, 97, 0, 26 } }, Menu_Tab4, NULL },
    { M_TABLE_PTR, { { 0, 0, 1, 0 } }, &TablePtr2, NULL },
    { M_TABLE_PTR, { { 0, 0, 1, 0 } }, &TablePtr4, NULL },
    { M_TABLE_PTR, { { 0, 0, 1, 0 } }, &TablePtr3, NULL },
    { M_ICON_IMM, { { 454, 414, ALIGN_TOPLEFT, 0 } }, (void *) I_R1, NULL },
    { M_ICON_IMM, { { 564, 414, ALIGN_TOPRIGHT, 0 } }, (void *) I_R2, NULL },
    { M_ICON_IMM, { { 60, 449, ALIGN_TOP, 0 } }, (void *) I_NTriangle, NULL },
    { M_ICON_IMM, { { 580, 449, ALIGN_TOP, 0 } }, (void *) I_NCircle, NULL },
    { M_ICON_IMM, { { 350, 414, ALIGN_TOPLEFT, 0 } }, (void *) I_SButIn, Func_Options },
    { M_TEXT_IMM, { { 340, 418, ALIGN_TOPRIGHT, 0 } }, (void *) 350, NULL },
    { M_END, { { 320, 462, ALIGN_CENTRE, 0 } }, NULL, Func_NoExit }
};
