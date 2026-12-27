// a_mn0.c -- the choice of the teams for a friendly match, a league, a cup or a group of the World Cup

#include "common.h"

extern short SetExtraTime;
static short PutTheTeamIn(short SelectedTeam);
static short Func_SelectTeam2(HOTSPOT_ITEM *HS_Ptr);
static short Func_SelectTeam3(HOTSPOT_ITEM *HS_Ptr);
static short Func_Button1(HOTSPOT_ITEM *HS_Ptr);
static short Func_Button2(HOTSPOT_ITEM *HS_Ptr);
static short Func_Button3(HOTSPOT_ITEM *HS_Ptr);
static short Func_Button4(HOTSPOT_ITEM *HS_Ptr);
static short Func_Button5(HOTSPOT_ITEM *HS_Ptr);
static void SetSelRowLeft(short x, short y, short w, short h, short tabrow);
static void SetSelRowRight(short x, short y, short w, short h, short tabrow);
static short Func_RemoveTeamLeft(HOTSPOT_ITEM *HS_Ptr);
static short Func_RemoveTeamRight(HOTSPOT_ITEM *HS_Ptr);
static short Func_DeselectFriendlyTeamA(HOTSPOT_ITEM *HS_Ptr);
static short Func_DeselectFriendlyTeamB(HOTSPOT_ITEM *HS_Ptr);
static short Func_SelectTeam1(HOTSPOT_ITEM *HS_Ptr);
static short Func_Europe(HOTSPOT_ITEM *HS_Ptr);
static short Func_Asia(HOTSPOT_ITEM *HS_Ptr);
static short Func_Africa(HOTSPOT_ITEM *HS_Ptr);
static short Func_Americas(HOTSPOT_ITEM *HS_Ptr);
static short Func_Oceania(HOTSPOT_ITEM *HS_Ptr);
static short Func_Forward(HOTSPOT_ITEM *HS_Ptr);
static short Func_Back(HOTSPOT_ITEM *HS_Ptr);
static short Func_ScrollUp(HOTSPOT_ITEM *HS_Ptr);
static short Func_ScrollDn(HOTSPOT_ITEM *HS_Ptr);
static void SetTableRowSpecial1(short x, short y, short w, short h, short tabrow);
static void SetTableRowSpecial2(short x, short y, short w, short h, short tabrow);
static short Func_ScrollSelectedUp(HOTSPOT_ITEM *HS_Ptr);
static short Func_ScrollSelectedDn(HOTSPOT_ITEM *HS_Ptr);

short SelectedContinent;
static short WorldCupTeams[4];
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

static MENU_ITEM Menu_FriendlyTab1[];
static MENU_ITEM Menu_FriendlyTab2[];
static MENU_ITEM Menu_ScrollTab[];
static MENU_ITEM NoHotspots[];

/*
================
Init_A_MN0

Fills the list of the teams of the chosen continent, with a mark at those that take part already, the list of the chosen teams, and how many of them
there are and are missing. For the World Cup the four teams of the group EditingGroup are chosen, for a friendly match two.
================
*/
void Init_A_MN0(void)
{
    short i, j;
    short TeamIndex, TeamIndex2;
    short textcount;
    short wctemp;

    if (IsItNewMenu()) {
        EmployButton(BUTTON_TRIANGLE, Func_Back);
        EmployButton(BUTTON_CIRCLE, Func_Forward);

        EmployButton(BUTTON_R1, Func_ScrollUp);
        EmployButton(BUTTON_R2, Func_ScrollDn);

        EmployButton(BUTTON_L1, Func_ScrollSelectedUp);
        EmployButton(BUTTON_L2, Func_ScrollSelectedDn);

        FriendFlag = 0;
        KOTeam[0] = TEAM_NONE;
        KOTeam[1] = TEAM_NONE;

        for (i = 0; i < 4; i++) {
            WorldCupTeams[i] = GetTeamNoFromPosition_League(&WorldCupDesigner.WorldCupGroup[EditingGroup], i + 1);
        }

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
                printf("To many designer teams for array A_MN0");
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
            Var21[0] = 1052;
            Var21[1] = -1;
        } else if (CompetitionFlag == COMPETITION_CUP) {
            NumTeams = GetNumberOfTeamsInCup(&CupDesigner);
            Var1[2] = I_RBut;
            Var21[0] = 1053;
            Var21[1] = -1;
        } else if (CompetitionFlag == COMPETITION_NONE) {
            NumTeams = 2;
            Var1[2] = I_RBut;
            Var21[0] = 1204;
            Var21[1] = -1;
        } else if (CompetitionFlag == COMPETITION_WORLDCUP) {
            NumTeams = -1;
            Var1[2] = I_BlankIcon;
            Var21[0] = 1029;
            Var21[1] = EditingGroup + 1042;
        } else {
            NumTeams = -1;
            Var1[2] = I_BlankIcon;
            Var21[0] = -1;
            Var21[1] = -1;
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
            ExitPrintf("i is to Big for String1[],A_MN0");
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

        if (SelectCount > 12) {
            TablePtr3 = Menu_ScrollTab;
        } else {
            TablePtr3 = NoHotspots;
        }
    } else if (CompetitionFlag == COMPETITION_WORLDCUP) {
        for (i = 0; i < 64; i++) {
            if (CupTeams[i][0] != TEAM_NONE) {
                totalcount++;
            }
        }
    } else if (CompetitionFlag == COMPETITION_CUP) {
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
        if (SelectCount > 12) {
            TablePtr3 = Menu_ScrollTab;
        } else {
            TablePtr3 = NoHotspots;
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

    if (CompetitionFlag == COMPETITION_LEAGUE) {
        SelectedRows = 0;
        textcount = 0;
        for (i = 0; i < 12; i++) {
            if (LeagueTeams[i + SelectedScroll][0] != TEAM_NONE) {
                PCVar5[textcount] = TeamNameTable[LeagueTeams[i + SelectedScroll][0]].Name;
                Var12[textcount] = I_SButIn;
                SelectedRows++;
            } else {
                PCVar5[textcount] = GetTextAddr(-1);
                Var12[textcount] = I_BlankIcon;
            }

            textcount++;
        }

        sprintf(String2, "%d", totalcount);
        PCVar6[0] = String2;

        sprintf(String3, "%d", NumTeams - totalcount);
        PCVar6[1] = String3;
    } else if (CompetitionFlag == COMPETITION_WORLDCUP) {
        SelectedRows = 0;
        textcount = 0;
        for (i = 0; i < 12; i++) {
            PCVar5[i] = GetTextAddr(-1);
            Var12[i] = I_BlankIcon;
        }

        for (i = 0; i < 4; i++) {
            if (WorldCupTeams[i] != TEAM_NONE) {
                PCVar5[textcount] = TeamNameTable[WorldCupTeams[i]].Name;
                Var12[textcount] = I_SButIn;
                SelectedRows++;
            } else {
                PCVar5[textcount] = GetTextAddr(-1);
                Var12[textcount] = I_BlankIcon;
                SelectedRows++;
            }

            textcount++;
        }

        wctemp = 0;
        for (i = 0; i < 4; i++) {
            if (WorldCupTeams[i] != TEAM_NONE) {
                wctemp++;
            }
        }
        sprintf(String2, "%d", wctemp);
        PCVar6[0] = String2;

        sprintf(String3, "%d", 4 - wctemp);
        PCVar6[1] = String3;
    } else if (CompetitionFlag == COMPETITION_CUP) {
        SelectedRows = 0;
        textcount = 0;
        for (i = 0; i < 12; i++) {
            if (CupTeams[i + SelectedScroll][0] != TEAM_NONE) {
                PCVar5[textcount] = TeamNameTable[CupTeams[i + SelectedScroll][0]].Name;
                Var12[textcount] = I_SButIn;
                SelectedRows++;
            } else {
                PCVar5[textcount] = GetTextAddr(-1);
                Var12[textcount] = I_BlankIcon;
            }

            textcount++;
        }

        sprintf(String2, "%d", totalcount);
        PCVar6[0] = String2;

        sprintf(String3, "%d", NumTeams - totalcount);
        PCVar6[1] = String3;
    } else if (CompetitionFlag == COMPETITION_NONE) {
        if (KOTeam[0] == TEAM_NONE) {
            PCVar6[2] = GetTextAddr(-1);
            Var13[0] = I_BlankIcon;
        } else {
            TablePtr2 = Menu_FriendlyTab1;
            PCVar6[2] = TeamNameTable[KOTeam[0]].Name;
            Var13[0] = I_SButIn1;
        }

        if (KOTeam[1] == TEAM_NONE) {
            PCVar6[3] = GetTextAddr(-1);
            Var13[1] = I_BlankIcon;
        } else {
            TablePtr4 = Menu_FriendlyTab2;
            PCVar6[3] = TeamNameTable[KOTeam[1]].Name;
            Var13[1] = I_SButIn1;
        }

        if (KOTeam[0] != TEAM_NONE && KOTeam[1] != TEAM_NONE) {
            sprintf(String2, "%d", 2);
            PCVar6[0] = String2;
            sprintf(String3, "%d", 0);
            PCVar6[1] = String3;
        } else if (KOTeam[0] != TEAM_NONE || KOTeam[1] != TEAM_NONE) {
            sprintf(String2, "%d", 1);
            PCVar6[0] = String2;
            sprintf(String3, "%d", 1);
            PCVar6[1] = String3;
        } else {
            sprintf(String2, "%d", 0);
            PCVar6[0] = String2;
            sprintf(String3, "%d", 2);
            PCVar6[1] = String3;
        }
    } else {
        PCVar6[2] = GetTextAddr(-1);
        PCVar6[3] = GetTextAddr(-1);
        Var13[0] = I_BlankIcon;
        Var13[1] = I_BlankIcon;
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
PutTheTeamIn

A team was chosen in the list: it comes into the friendly match, league, cup or World Cup, or leaves it when it was in already. A team of the World
Cup can't be taken out here.
================
*/
static short PutTheTeamIn(short SelectedTeam)
{
    short temp;

    switch (CompetitionFlag) {
    case COMPETITION_NONE:
        if (KOTeam[0] == SelectedTeam) {
            KOTeam[0] = TEAM_NONE;
        } else if (KOTeam[1] == SelectedTeam) {
            KOTeam[1] = TEAM_NONE;
        } else if (KOTeam[0] == TEAM_NONE) {
            KOTeam[0] = SelectedTeam;
        } else if (KOTeam[1] == TEAM_NONE) {
            KOTeam[1] = SelectedTeam;
        }
        break;
    case COMPETITION_LEAGUE:
        PutInTakeOutLeague(SelectedTeam);
        break;
    case COMPETITION_CUP:
        PutInTakeOutCup(SelectedTeam);
        break;
    case COMPETITION_WORLDCUP:
        temp = PutInTakeOutWorldCup(SelectedTeam);    // the original had no prototype of it in sight
        if (temp == -1) {
            DoMessageBox(GetTextAddr(2488), 0);
            MenuOption = MENU_A_MN6;
            return MENU_REDRAW;
        }
        if (temp != 1) {
            DoMessageBox(GetTextAddr(1454), 0);
        }
        break;
    default:
        ExitPrintf("Invalid Competion A_MN0");
        break;
    }
    return MENU_REDRAW;
}

/*
================
Func_SelectTeam1

The team in this line of the list was chosen
================
*/
static short Func_SelectTeam1(HOTSPOT_ITEM *HS_Ptr)
{
    short SelectedTeam;

    SelectedTeam = Scroll + (HS_Ptr->HS_TabRowNum + StartTeam);
    SelectedTeam = TeamArray[SelectedContinent][SelectedTeam];

    if (SelectedContinent == 3) {
        SelectedTeam += TEAM_DESIGNER;
    }
    return PutTheTeamIn(SelectedTeam);
}

/*
================
Func_SelectTeam2

The same for the second column of the list
================
*/
static short Func_SelectTeam2(HOTSPOT_ITEM *HS_Ptr)
{
    short SelectedTeam;

    SelectedTeam = HS_Ptr->HS_TabRowNum + Scroll + 12 + StartTeam;
    SelectedTeam = TeamArray[SelectedContinent][SelectedTeam];

    if (SelectedContinent == 3) {
        SelectedTeam += TEAM_DESIGNER;
    }
    return PutTheTeamIn(SelectedTeam);
}

/*
================
Func_SelectTeam3

The same for the third column of the list
================
*/
static short Func_SelectTeam3(HOTSPOT_ITEM *HS_Ptr)
{
    short SelectedTeam;

    SelectedTeam = HS_Ptr->HS_TabRowNum + Scroll + 24 + StartTeam;
    SelectedTeam = TeamArray[SelectedContinent][SelectedTeam];

    if (SelectedContinent == 3) {
        SelectedTeam += TEAM_DESIGNER;
    }
    return PutTheTeamIn(SelectedTeam);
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
Func_Forward

Goes on to the next menu when all teams are chosen
================
*/
static short Func_Forward(HOTSPOT_ITEM *HS_Ptr)
{
    short i;

    switch (CompetitionFlag) {
    case COMPETITION_NONE:
        if (KOTeam[0] != TEAM_NONE && KOTeam[1] != TEAM_NONE) {
            Edit0 = 0;
            Edit1 = 0;
            CopyTeams(0);
            CopyTeams(1);
            TeamsCanControl[0] = 1;
            TeamsCanControl[1] = 1;
            MenuOption = MENU_A_MN4;
            MenuCameFrom = MENU_A_MN0;
            return MENU_EXIT;
        }
        return MENU_REDRAW;
    case COMPETITION_LEAGUE:
        if (TeamCounter == GetNumOfTeams_League(&LeagueDesigner)) {
            MenuOption = MENU_M_MN27;
            return MENU_EXIT;
        }
        break;
    case COMPETITION_CUP:
        if (TeamCounter == GetNumberOfTeamsInCup(&CupDesigner)) {
            MenuOption = MENU_M_MN27;
            return MENU_EXIT;
        }
        break;
    case COMPETITION_WORLDCUP:
        for (i = 0; i < 32; i++) {
            if (WorldCupDesigner.TeamInfo[i].TeamNo == TEAM_NONE) {
                DoMessageBox(GetTextAddr(2487), 0);
                return MENU_REDRAW;
            }
        }

        MenuOption = MENU_A_MN6;
        return MENU_EXIT;
    }

    return MENU_NOEXIT;
}

/*
================
Func_Back

Back to the menu with the settings of the league, cup or World Cup, or to the main menu
================
*/
static short Func_Back(HOTSPOT_ITEM *HS_Ptr)
{
    switch (CompetitionFlag) {
    case COMPETITION_NONE:
        MenuOption = MENU_A_MN1;
        return MENU_EXIT;
    case COMPETITION_LEAGUE:
        MenuOption = MENU_A_MN12;
        return MENU_EXIT;
    case COMPETITION_CUP:
        MenuOption = MENU_A_MN15;
        return MENU_EXIT;
    case COMPETITION_WORLDCUP:
        MenuOption = MENU_A_MN10;
        return MENU_EXIT;
    }
    return MENU_EXIT;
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

Twelve teams up in the list of the continent
================
*/
static short Func_ScrollUp(HOTSPOT_ITEM *HS_Ptr)
{
    Scroll -= 12;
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

Twelve teams down in the list of the continent, or as many as there are
================
*/
static short Func_ScrollDn(HOTSPOT_ITEM *HS_Ptr)
{
    Scroll += 12;

    if (Scroll + 12 > CounterArray[SelectedContinent]) {
        printf("the thing hit this point %d,%d\n", Scroll, CounterArray[SelectedContinent]);    // the original had no prototype of printf() in sight
        Scroll = CounterArray[SelectedContinent] - 12;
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
SetSelRowLeft
================
*/
static void SetSelRowLeft(short x, short y, short w, short h, short tabrow)
{
    if (SelectCount < 12) {
        SetMenuTableRows(SelectCount);
    } else {
        SetMenuTableRows(12);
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
TakeOutTeamLeague

Takes the team out of LeagueTeams and closes the gap. Returns 1 when it was there.
================
*/
short TakeOutTeamLeague(short Team)
{
    short i;
    short TakenThemOut;

    TakenThemOut = 0;

    for (i = 0; i < 18; i++) {
        if (LeagueTeams[i][0] == Team) {
            LeagueTeams[i][0] = TEAM_NONE;
            LeagueTeams[i][1] = 0;
            TakenThemOut = 1;
            break;
        }
    }

    if (TakenThemOut) {
        for (; i < 17; i++) {
            LeagueTeams[i][0] = LeagueTeams[i + 1][0];
            LeagueTeams[i][1] = LeagueTeams[i + 1][1];
        }

        LeagueTeams[17][0] = TEAM_NONE;
        LeagueTeams[17][1] = 0;
        return 1;
    }

    return 0;
}

/*
================
PutInTakeOutLeague

Puts the team into LeagueTeams and sorts the list by name, or takes it out when it is there already. Returns 0 when there is no room.
================
*/
short PutInTakeOutLeague(short Team)
{
    short i;
    short j;
    short temp;    // our name
    char name[2][50];

    for (i = 0; i < 18; i++) {
        if (i < GetNumOfTeams_League(&LeagueDesigner)) {
            if (LeagueTeams[i][0] == Team) {
                TakeOutTeamLeague(Team);
                return 1;
            }

            if (LeagueTeams[i][0] == TEAM_NONE) {
                MoveScroll = 1;
                LeagueTeams[i][0] = Team;
                for (i = 0; i < SelectedRows; i++) {
                    for (j = i + 1; j < SelectedRows + 1; j++) {
                        sprintf(name[0], "%s", TeamNameTable[LeagueTeams[i][0]].Name);
                        sprintf(name[1], "%s", TeamNameTable[LeagueTeams[j][0]].Name);
                        if (strcmp(name[0], name[1]) > 0) {
                            temp = LeagueTeams[i][0];
                            LeagueTeams[i][0] = LeagueTeams[j][0];
                            LeagueTeams[j][0] = temp;
                        }
                    }
                }

                return 1;
            }
        } else {
            break;
        }
    }
    return 0;
}

/*
================
TakeOutTeamCup

Takes the team out of CupTeams and closes the gap. Returns 1 when it was there.
================
*/
short TakeOutTeamCup(short Team)
{
    short i;
    short TakenThemOut;

    TakenThemOut = 0;

    for (i = 0; i < 64; i++) {
        if (CupTeams[i][0] == Team) {
            CupTeams[i][0] = TEAM_NONE;
            CupTeams[i][1] = 0;
            TakenThemOut = 1;
            break;
        }
    }

    if (TakenThemOut) {
        for (; i < 63; i++) {
            CupTeams[i][0] = CupTeams[i + 1][0];
            CupTeams[i][1] = CupTeams[i + 1][1];
        }

        CupTeams[i][0] = TEAM_NONE;
        CupTeams[i][1] = 0;

        return 1;
    }

    return 0;
}

/*
================
PutInTakeOutCup

Puts the team into CupTeams and sorts the list by name, or takes it out when it is there already. Returns 0 when there is no room.
================
*/
short PutInTakeOutCup(short Team)
{
    short i;
    short j;
    short temp;    // our name
    char name[2][50];

    for (i = 0; i < 64; i++) {
        if (i < GetNumberOfTeamsInCup(&CupDesigner)) {
            if (CupTeams[i][0] == Team) {
                TakeOutTeamCup(Team);
                return 1;
            }

            if (CupTeams[i][0] == TEAM_NONE) {
                MoveScroll = 1;
                CupTeams[i][0] = Team;
                for (i = 0; i < SelectedRows; i++) {
                    for (j = i + 1; j < SelectedRows + 1; j++) {
                        sprintf(name[0], "%s", TeamNameTable[CupTeams[i][0]].Name);
                        sprintf(name[1], "%s", TeamNameTable[CupTeams[j][0]].Name);
                        if (strcmp(name[0], name[1]) > 0) {
                            temp = CupTeams[i][0];
                            CupTeams[i][0] = CupTeams[j][0];
                            CupTeams[j][0] = temp;
                        }
                    }
                }
                return 1;
            }
        } else {
            break;
        }
    }
    return 0;
}

/*
================
PutInTakeOutWorldCup

Enters the team into the World Cup and into the first group with a free place. Returns 0 when it takes part already, and -1 when all 32 teams are
there.
================
*/
short PutInTakeOutWorldCup(short team)
{
    short i;
    LeagueDataT *Group;    // our name

    for (i = 0; i < 32; i++) {
        if (WorldCupDesigner.TeamInfo[i].TeamNo == team) {
            return 0;
        }
    }
    for (i = 0; i < 32; i++) {
        if (WorldCupDesigner.TeamInfo[i].TeamNo == TEAM_NONE) {
            break;
        }
    }
    if (i == 32) {
        return -1;
    }

    EnterTeamIntoWorldCup(&WorldCupDesigner, team, 0);
    Group = GetGroupFromTeamNo_WC(TEAM_NONE);
    EnterTeamIntoLeague(Group, team, 0);

    for (i = 0; i < 4; i++) {
        if (WorldCupTeams[i] == TEAM_NONE) {
            WorldCupTeams[i] = team;
            break;
        }
    }

    return 1;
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
        ExitPrintf("Shouldn't be able to remove a team - not Cup or League A_MN0");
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
        ExitPrintf("Shouldn't be able to remove a team - not Cup or League A_MN0");
    }
    return MENU_REDRAW;
}

/*
================
Func_DeselectFriendlyTeamA

Takes the first team out of the friendly match
================
*/
static short Func_DeselectFriendlyTeamA(HOTSPOT_ITEM *HS_Ptr)
{
    PutTheTeamIn(KOTeam[0]);
    return MENU_REDRAW;
}

/*
================
Func_DeselectFriendlyTeamB

Takes the second team out of the friendly match
================
*/
static short Func_DeselectFriendlyTeamB(HOTSPOT_ITEM *HS_Ptr)
{
    PutTheTeamIn(KOTeam[1]);
    return MENU_REDRAW;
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
    { M_ICON_SPTR, { { 588, 0, ALIGN_LEFT, 2 } }, Var16, Func_SelectTeam1 },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static MENU_ITEM Menu_Tab4[] = {
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_TEXT_PTR_CPTR, { { 34, 0, ALIGN_TOPLEFT, 4 } }, PCVar5, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

MENU_ITEM Menu_A_MN0[] = {
    { M_INIT, { { 0, 0, 0, 0 } }, Init_A_MN0, NULL },
    { M_BACKGROUND_SPTR, { { 0, 0, 0, 0 } }, Var1, NULL },
    { M_COMPLETE, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 3, NULL },
    { M_TEXT_SPTR, { { 35, 13, ALIGN_LEFT, 0 } }, Var21, NULL },
    { M_TEXT_SPTR, { { 35, 384, ALIGN_LEFT, 0 } }, &Var21[1], NULL },
    { M_TEXT_IMM, { { 600, 13, ALIGN_RIGHT, 0 } }, (void *) 990, NULL },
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
    { M_SPECIAL, { { 0, 0, 0, 0 } }, SetTableRowSpecial2, NULL },
    { M_TABLE, { { 0, 97, 0, 26 } }, Menu_Tab4, NULL },
    { M_ICON_IMM, { { 320, 89, ALIGN_TOP, 0 } }, (void *) I_Ball1, NULL },
    { M_ICON_IMM, { { 320, 369, ALIGN_TOP, 0 } }, (void *) I_Ball2, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_Black, NULL },
    { M_TEXT_PTR_CPTR, { { 320, 99, ALIGN_TOP, 4 } }, PCVar6, NULL },
    { M_TEXT_PTR_CPTR, { { 320, 379, ALIGN_TOP, 4 } }, &PCVar6[1], NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_TABLE_PTR, { { 0, 0, 1, 0 } }, &TablePtr2, NULL },
    { M_TABLE_PTR, { { 0, 0, 1, 0 } }, &TablePtr4, NULL },
    { M_TABLE_PTR, { { 0, 0, 1, 0 } }, &TablePtr3, NULL },
    { M_ICON_IMM, { { 454, 414, ALIGN_TOPLEFT, 0 } }, (void *) I_R1, NULL },
    { M_ICON_IMM, { { 564, 414, ALIGN_TOPRIGHT, 0 } }, (void *) I_R2, NULL },
    { M_ICON_IMM, { { 60, 449, ALIGN_TOP, 0 } }, (void *) I_NTriangle, NULL },
    { M_ICON_IMM, { { 580, 449, ALIGN_TOP, 0 } }, (void *) I_NCircle, NULL },
    { M_END, { { 320, 462, ALIGN_CENTRE, 0 } }, NULL, Func_NoExit }
};
