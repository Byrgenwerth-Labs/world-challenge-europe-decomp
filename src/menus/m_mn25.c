// m_mn25.c -- the table of a league, or of a group of the World Cup or its qualifiers, with the last and the next match, and the way to that match

#include "common.h"

static short Func_GotoNextHumanGame(HOTSPOT_ITEM *HS_Ptr);
static short Func_Team(HOTSPOT_ITEM *HS_Ptr);
static short Func_PlayNextGame(HOTSPOT_ITEM *HS_Ptr);
static short Func_Quit(HOTSPOT_ITEM *HS_Ptr);
static short Func_GrpUp(HOTSPOT_ITEM *HS_Ptr);
static short Func_GrpDn(HOTSPOT_ITEM *HS_Ptr);
static short Func_Save(HOTSPOT_ITEM *HS_Ptr);
static short Func_ScrollUp(HOTSPOT_ITEM *HS_Ptr);
static short Func_ScrollDown(HOTSPOT_ITEM *HS_Ptr);
static void Func_DrawLines(short x, short y, short w, short h, short tabrow);

LeagueDataT *LeaguePtr;    // the league or the group that the menu shows
static char String1[300];
static char String2[300];
static short ChangeGroup;    // nothing reads it
static short GroupIndex;     // the group that is shown, from 0
static short StartScroll;    // the place in the table that stands in the first line, from 0
static char HomeTeamString[200];
static char AwayTeamString[200];

static MENU_ITEM GroupButtons_Tab[];
static MENU_ITEM LeagueButtons_Tab[];

/*
================
Init_M_MN25

Fills the twelve lines of the table and writes down the last result and the next match. In a competition with groups these two may
be of another group than the one that is shown.
================
*/
void Init_M_MN25(void)
{
    short i;
    short TempTeam;
    short HomeTeam;
    short AwayTeam;
    short HomeScore;
    short AwayScore;
    LeagueDataT *TempLeaguePtr;
    short Slot;
    short NextGameLeagueFlag;

    if (IsItNewMenu()) {
        EmployButton(BUTTON_TRIANGLE, Func_Quit);
        EmployButton(BUTTON_R1, Func_ScrollUp);
        EmployButton(BUTTON_R2, Func_ScrollDown);

        StartScroll = 0;
        if (CompetitionFlag == COMPETITION_LEAGUE) {
            LeaguePtr = &LeagueDesigner;
            TablePtr1 = LeagueButtons_Tab;
            Var1[2] = -1;
            Var1[3] = -1;
        } else if (CompetitionFlag == COMPETITION_WORLDCUP) {
            Slot = IsThereAFixture_WorldCup(&WorldCupDesigner);
            if (Slot == 0 && FirstTimeInLeague == 1) {
                GroupIndex = 0;
            }
            if (GroupIndex < 0 || GroupIndex > 7) {
                GroupIndex = 0;
            }
            LeaguePtr = &WorldCupDesigner.WorldCupGroup[GroupIndex];
            TablePtr1 = GroupButtons_Tab;
            Var1[2] = 1031;
            Var1[3] = 1031;
        } else if (CompetitionFlag == COMPETITION_QUALIFIER) {
            Slot = IsThereAFixture_WCQ_Euro(&WCQ_European);
            LeaguePtr = &WCQ_European.WCQ_EuroGroup[GroupIndex];    // BUG: too early, GroupIndex may change below
            if (Slot == 0 && FirstTimeInLeague == 1) {
                GroupIndex = 0;
            }
            if (GroupIndex < 0 || GroupIndex > 8) {
                GroupIndex = 0;
            }
            TablePtr1 = GroupButtons_Tab;
            Var1[2] = 1031;
            Var1[3] = 1031;
        }

        FirstTimeInLeague = 0;
    }

    PCVar6[0] = GetLeagueName(LeaguePtr);

    for (i = 0; i < 12; i++) {
        if (i < GetNumOfTeams_League(LeaguePtr)) {
            TempTeam = GetTeamNoFromPosition_League(LeaguePtr, i + 1 + StartScroll);
            if (TempTeam >= TEAM_DESIGNER) {
                PCVar1[i] = DesignerTeamTable[TempTeam - TEAM_DESIGNER].Name;
            } else {
                PCVar1[i] = TeamNameTable[TempTeam].Name;
            }
            if (GetTeamControl_League(LeaguePtr, TempTeam) == 1) {
                Var2[i] = FCOL_Yellow;
            } else {
                Var2[i] = FCOL_White;
            }

            Var3[i] = GetGamesPlayed_League(LeaguePtr, TempTeam);
            Var4[i] = GetGamesWon_League(LeaguePtr, TempTeam);
            Var5[i] = GetGamesDrawn_League(LeaguePtr, TempTeam);
            Var6[i] = GetGamesLost_League(LeaguePtr, TempTeam);
            Var7[i] = GetGoalsFor_League(LeaguePtr, TempTeam);
            Var8[i] = GetGoalsAgainst_League(LeaguePtr, TempTeam);
            Var9[i] = GetLeaguePoints_League(LeaguePtr, TempTeam);
            Var10[i] = GetGoalDiff_League(LeaguePtr, TempTeam);
            Var12[i] = i + 1 + StartScroll;
        } else {
            PCVar1[i] = GetTextAddr(-1);
            Var2[i] = FCOL_White;
            Var3[i] = -32768;
            Var4[i] = -32768;
            Var5[i] = -32768;
            Var6[i] = -32768;
            Var7[i] = -32768;
            Var8[i] = -32768;
            Var9[i] = -32768;
            Var10[i] = -32768;
            Var12[i] = -32768;
        }
    }

    if (CompetitionFlag == COMPETITION_LEAGUE) {
        Slot = GetLastFixtureSlot_League(LeaguePtr);
    } else if (CompetitionFlag == COMPETITION_WORLDCUP) {
        Slot = IsThereAFixture_WorldCup(&WorldCupDesigner);
        if (Slot > -1) {
            Slot--;
        }
    } else if (CompetitionFlag == COMPETITION_QUALIFIER) {
        Slot = IsThereAFixture_WCQ_Euro(&WCQ_European);
        if (Slot > -1) {
            Slot--;
        }
    }

    if (Slot != -1) {
        TempLeaguePtr = LeaguePtr;
        if (CompetitionFlag == COMPETITION_WORLDCUP) {
            LeaguePtr = GetGroupFromFixture_WorldCup(&WorldCupDesigner, Slot);
        } else if (CompetitionFlag == COMPETITION_QUALIFIER) {
            LeaguePtr = GetGroupFromFixture_WCQ_Euro(&WCQ_European, Slot);
        }

        Slot = GetLastFixtureSlot_League(LeaguePtr);
        if (Slot != -1) {
            HomeTeam = GetHomeTeam_League(LeaguePtr, Slot);
            AwayTeam = GetAwayTeam_League(LeaguePtr, Slot);
            HomeScore = GetFixtureHomeScore_League(LeaguePtr, Slot);
            AwayScore = GetFixtureAwayScore_League(LeaguePtr, Slot);
            if (HomeTeam >= TEAM_DESIGNER) {
                sprintf(HomeTeamString, "%s", DesignerTeamTable[HomeTeam - TEAM_DESIGNER].Name);
            } else {
                sprintf(HomeTeamString, "%s", TeamNameTable[HomeTeam].Name);
            }
            if (AwayTeam >= TEAM_DESIGNER) {
                sprintf(AwayTeamString, "%s", DesignerTeamTable[AwayTeam - TEAM_DESIGNER].Name);
            } else {
                sprintf(AwayTeamString, "%s", TeamNameTable[AwayTeam].Name);
            }
            sprintf(String1, "%s %d-%d %s", HomeTeamString, HomeScore, AwayScore, AwayTeamString);
            PCVar2[0] = String1;
            LeaguePtr = TempLeaguePtr;
        } else {
            PCVar2[0] = GetTextAddr(-1);
        }
    } else {
        PCVar2[0] = GetTextAddr(-1);
    }

    if (CompetitionFlag == COMPETITION_LEAGUE) {
        Slot = GetNextFixtureSlot_League(LeaguePtr);
    } else if (CompetitionFlag == COMPETITION_WORLDCUP) {
        Slot = IsThereAFixture_WorldCup(&WorldCupDesigner);
    } else if (CompetitionFlag == COMPETITION_QUALIFIER) {
        Slot = IsThereAFixture_WCQ_Euro(&WCQ_European);
    }

    if (Slot != -1) {
        TempLeaguePtr = LeaguePtr;
        if (CompetitionFlag == COMPETITION_WORLDCUP) {
            LeaguePtr = GetGroupFromFixture_WorldCup(&WorldCupDesigner, Slot);
        } else if (CompetitionFlag == COMPETITION_QUALIFIER) {
            LeaguePtr = GetGroupFromFixture_WCQ_Euro(&WCQ_European, Slot);
        }

        NextGameLeagueFlag = 1;
        if (CompetitionFlag == COMPETITION_WORLDCUP) {
            if (IsGameKnockOut_WC(&WorldCupDesigner, Slot) == 1) {
                NextGameLeagueFlag = 0;
            }
        } else if (CompetitionFlag == COMPETITION_QUALIFIER) {
            if (IsGameKnockOut_EWCQ(&WCQ_European, Slot) == 1) {
                NextGameLeagueFlag = 0;
            }
        }

        if (NextGameLeagueFlag) {
            Slot = GetNextFixtureSlot_League(LeaguePtr);
            HomeTeam = GetHomeTeam_League(LeaguePtr, Slot);
            AwayTeam = GetAwayTeam_League(LeaguePtr, Slot);
            if (HomeTeam >= TEAM_DESIGNER) {
                sprintf(HomeTeamString, "%s", DesignerTeamTable[HomeTeam - TEAM_DESIGNER].Name);
            } else {
                sprintf(HomeTeamString, "%s", TeamNameTable[HomeTeam].Name);
            }
            if (AwayTeam >= TEAM_DESIGNER) {
                sprintf(AwayTeamString, "%s", DesignerTeamTable[AwayTeam - TEAM_DESIGNER].Name);
            } else {
                sprintf(AwayTeamString, "%s", TeamNameTable[AwayTeam].Name);
            }
            sprintf(String2, "%s %s %s", HomeTeamString, GetTextAddr(152), AwayTeamString);
            PCVar2[1] = String2;
        } else {
            PCVar2[1] = GetTextAddr(-1);
        }
        LeaguePtr = TempLeaguePtr;
    } else {
        PCVar2[1] = GetTextAddr(-1);
    }
}

/*
================
PlayHumanMatch

Gets a match of a league or a group ready that a person plays, and chooses the menu in front of a match
================
*/
void PlayHumanMatch(LeagueDataT *LeagueMatchPtr, short Slot)
{
    LeagueMakeOptionsValidForGame(LeagueMatchPtr);
    MenuOption = MENU_A_MN4;
    Edit0 = 0;
    Edit1 = 0;
    KOTeam[0] = GetHomeTeam_League(LeagueMatchPtr, Slot);
    KOTeam[1] = GetAwayTeam_League(LeagueMatchPtr, Slot);
    HomeKO = GetTeamId_League(LeagueMatchPtr, KOTeam[0]);
    AwayKO = GetTeamId_League(LeagueMatchPtr, KOTeam[1]);
    Tactic[0] = GetTacticHomeTeam_League(LeagueMatchPtr, Slot);
    Tactic[1] = GetTacticAwayTeam_League(LeagueMatchPtr, Slot);
    CopyTeams(0);
    CopyTeams(1);
    if (GetHomeTeamControl_League(LeagueMatchPtr, Slot) == 1) {
        TeamsCanControl[0] = 1;
    } else {
        TeamsCanControl[0] = 0;
    }
    if (GetAwayTeamControl_League(LeagueMatchPtr, Slot) == 1) {
        TeamsCanControl[1] = 1;
    } else {
        TeamsCanControl[1] = 0;
    }
}

/*
================
Func_PlayNextGame

Plays the next match: one with a person's team goes on to the menu in front of a match, one between two computers is only worked out.
When all matches are over, the final round or the picture with the winner comes next.
================
*/
static short Func_PlayNextGame(HOTSPOT_ITEM *HS_Ptr)
{
    short Slot;
    short TempSlot;
    LeagueDataT *GroupFixturePtr;

    if (CompetitionFlag == COMPETITION_QUALIFIER) {
        WorldCupQSaved = FALSE;
    } else if (CompetitionFlag == COMPETITION_WORLDCUP) {
        WorldCupSaved = FALSE;
    } else if (CompetitionFlag == COMPETITION_LEAGUE) {
        LeagueSaved = FALSE;
    } else if (CompetitionFlag == COMPETITION_CUP) {
        CupSaved = FALSE;
    }

    if (CompetitionFlag == COMPETITION_LEAGUE) {
        Slot = GetNextFixtureSlot_League(LeaguePtr);
        if (Slot != -1) {
            if (GetHomeTeamControl_League(LeaguePtr, Slot) == 1 || GetAwayTeamControl_League(LeaguePtr, Slot) == 1) {
                PlayHumanMatch(LeaguePtr, Slot);
                MenuCameFrom = MENU_M_MN25;
                return MENU_EXIT;
            } else {
                PlayNextMatch_League(LeaguePtr);
                return MENU_REDRAW;
            }
        } else {
            MenuOption = MENU_S_MN11;
            MenuCameFrom = MENU_M_MN25;
            CompWinner = GetTeamNoFromPosition_League(LeaguePtr, 1);
            return MENU_EXIT;
        }
    }

    if (CompetitionFlag == COMPETITION_WORLDCUP) {
        Slot = IsThereAFixture_WorldCup(&WorldCupDesigner);
        if (Slot != -1) {
            if (GetGroupFromFixture_WorldCup(&WorldCupDesigner, Slot)) {
                GroupFixturePtr = GetGroupFromFixture_WorldCup(&WorldCupDesigner, Slot);
                TempSlot = GetNextFixtureSlot_League(GroupFixturePtr);
                if (GetHomeTeamControl_League(GroupFixturePtr, TempSlot) == 1
                        || GetAwayTeamControl_League(GroupFixturePtr, TempSlot) == 1) {
                    PlayHumanMatch(GroupFixturePtr, TempSlot);
                    MenuCameFrom = MENU_M_MN25;
                    return MENU_EXIT;
                } else {
                    PlayNextMatch_WorldCup(&WorldCupDesigner, Slot);
                    return MENU_REDRAW;
                }
            }
            if (GetCupFromFixture_WorldCup(&WorldCupDesigner, Slot)) {
                ProgressRound_WorldCup(&WorldCupDesigner);
                MenuCameFrom = MENU_M_MN25;
                MenuOption = MENU_M_MN10;
                CupRoundViewing = 2;
                return MENU_EXIT;
            }
        }
    } else if (CompetitionFlag == COMPETITION_QUALIFIER) {
        Slot = IsThereAFixture_WCQ_Euro(&WCQ_European);
        if (Slot != -1) {
            if (GetGroupFromFixture_WCQ_Euro(&WCQ_European, Slot)) {
                GroupFixturePtr = GetGroupFromFixture_WCQ_Euro(&WCQ_European, Slot);
                TempSlot = GetNextFixtureSlot_League(GroupFixturePtr);
                if (GetHomeTeamControl_League(GroupFixturePtr, TempSlot) == 1
                        || GetAwayTeamControl_League(GroupFixturePtr, TempSlot) == 1) {
                    PlayHumanMatch(GroupFixturePtr, TempSlot);
                    MenuCameFrom = MENU_M_MN25;
                    return MENU_EXIT;
                } else {
                    PlayNextMatch_WCQ_Euro(&WCQ_European, Slot);
                    return MENU_REDRAW;
                }
            } else {
                ProgressRound_Euro_WCQualifiers(&WCQ_European);
                MenuCameFrom = MENU_M_MN25;
                MenuOption = MENU_M_MN28;
                return MENU_EXIT;
            }
        }
    }

    return MENU_NOEXIT;
}

/*
================
Func_Quit

Leaves the competition. If it isn't saved, the player is asked first, and it is lost.
================
*/
static short Func_Quit(HOTSPOT_ITEM *HS_Ptr)
{
    static MachineHotspotT YesOrNoPrompt[3] = {
        { 248, 296, 140, 30, 656, ALIGN_CENTRE, 0, 0 },
        { 392, 296, 140, 30, 655, ALIGN_CENTRE, 0, 0 },
        { 0, 0, 0, 0, -1, ALIGN_CENTRE, 0, 0 }
    };
    short flag;

    flag = 0;
    if (CompetitionFlag == COMPETITION_QUALIFIER && WorldCupQSaved == TRUE) {
        flag = 1;
    } else if (CompetitionFlag == COMPETITION_WORLDCUP && WorldCupSaved == TRUE) {
        flag = 1;
    } else if (CompetitionFlag == COMPETITION_LEAGUE && LeagueSaved == TRUE) {
        flag = 1;
    } else if (CompetitionFlag == COMPETITION_CUP && CupSaved == TRUE) {
        flag = 1;
    }

    if (flag == 0) {
        if (DoHotspotBox(GetTextAddr(1107), 0, YesOrNoPrompt) == 1) {
            if (CompetitionFlag == COMPETITION_LEAGUE) {
                FreeMemory_League(&LeagueDesigner);
            } else if (CompetitionFlag == COMPETITION_QUALIFIER) {
                FreeMemory_WCQ_Euro(&WCQ_European);
            } else if (CompetitionFlag == COMPETITION_WORLDCUP) {
                FreeMemory_WorldCup(&WorldCupDesigner);
            }
            FreeMemory_WCQ_Euro(&WCQ_European);
            MenuOption = MENU_A_MN10;
            return MENU_EXIT;
        }
        return MENU_REDRAW;
    }

    MenuOption = MENU_A_MN1;
    return MENU_EXIT;
}

/*
================
Func_GrpUp

The group before; the first one stays
================
*/
static short Func_GrpUp(HOTSPOT_ITEM *HS_Ptr)
{
    GroupIndex--;
    if (GroupIndex < 0) {
        GroupIndex = 0;
    }
    if (CompetitionFlag == COMPETITION_WORLDCUP) {
        LeaguePtr = &WorldCupDesigner.WorldCupGroup[GroupIndex];
    } else if (CompetitionFlag == COMPETITION_QUALIFIER) {
        LeaguePtr = &WCQ_European.WCQ_EuroGroup[GroupIndex];
    }
    ChangeGroup = 1;
    return MENU_REDRAW;
}

/*
================
Func_GrpDn

The next group; the last one stays
================
*/
static short Func_GrpDn(HOTSPOT_ITEM *HS_Ptr)
{
    GroupIndex++;
    if (CompetitionFlag == COMPETITION_WORLDCUP) {
        if (GroupIndex > 7) {
            GroupIndex = 7;
        }
        LeaguePtr = &WorldCupDesigner.WorldCupGroup[GroupIndex];
    } else if (CompetitionFlag == COMPETITION_QUALIFIER) {
        if (GroupIndex > 8) {
            GroupIndex = 8;
        }
        LeaguePtr = &WCQ_European.WCQ_EuroGroup[GroupIndex];
    }
    ChangeGroup = 1;
    return MENU_REDRAW;
}

/*
================
Func_GotoNextHumanGame

Works out all matches up to the next one that a person plays
================
*/
static short Func_GotoNextHumanGame(HOTSPOT_ITEM *HS_Ptr)
{
    if (CompetitionFlag == COMPETITION_LEAGUE) {
        GotoNextHumanFixture_League(LeaguePtr);
    } else if (CompetitionFlag == COMPETITION_WORLDCUP) {
        GotoNextHumanMatch_WC(&WorldCupDesigner);
    } else if (CompetitionFlag == COMPETITION_QUALIFIER) {
        GotoNextHumanMatch_WCQ_Euro(&WCQ_European);
    }
    return MENU_REDRAW;
}

/*
================
Func_Save

Goes to the menu for saving, with the name of a team that a person plays as the name of the file; the first team's if there is none
================
*/
static short Func_Save(HOTSPOT_ITEM *HS_Ptr)
{
    short flag;
    short i;
    short j;
    LeagueDataT *TempLeaguePtr2;

    if (CompetitionFlag == COMPETITION_WORLDCUP) {
        flag = 0;
        for (j = 0; j < 8; j++) {
            TempLeaguePtr2 = &WorldCupDesigner.WorldCupGroup[j];
            for (i = 0; i < GetNumOfTeams_League(TempLeaguePtr2); i++) {
                if (TempLeaguePtr2->TeamInfo[i].Control == 1) {
                    sprintf(SaveTeam, "%s", TeamNameTable[TempLeaguePtr2->TeamInfo[i].TeamNo].Name);
                    flag = 1;
                    break;
                }
            }
        }
    } else if (CompetitionFlag == COMPETITION_WORLDCUP) {
        // BUG: the same test again, so the qualifiers get to the last branch and use the group that is shown.
        // guess: that the loops go through the groups of the qualifiers. Proven is a second branch with a loop, as long as the first one.
        flag = 0;
        for (j = 0; j < 9; j++) {
            TempLeaguePtr2 = &WCQ_European.WCQ_EuroGroup[j];
            for (i = 0; i < GetNumOfTeams_League(TempLeaguePtr2); i++) {
                if (TempLeaguePtr2->TeamInfo[i].Control == 1) {
                    sprintf(SaveTeam, "%s", TeamNameTable[TempLeaguePtr2->TeamInfo[i].TeamNo].Name);
                    flag = 1;
                    break;
                }
            }
        }
    } else {
        flag = 0;
        for (i = 0; i < GetNumOfTeams_League(LeaguePtr); i++) {
            if (LeaguePtr->TeamInfo[i].Control == 1) {
                sprintf(SaveTeam, "%s", TeamNameTable[LeaguePtr->TeamInfo[i].TeamNo].Name);
                flag = 1;
                break;
            }
        }
    }

    if (!flag) {
        sprintf(SaveTeam, "%s", TeamNameTable[LeaguePtr->TeamInfo[0].TeamNo].Name);
    }

    S_MN0_LoadSaveFlag = S_MN0_SAVE;
    S_MN0_ReturnMenu = 0;

    if (CompetitionFlag == COMPETITION_LEAGUE) {
        S_MN0_FileType = FILE_TYPE_LEAGUE;
        SaveTheLge();
    } else if (CompetitionFlag == COMPETITION_WORLDCUP) {
        S_MN0_FileType = FILE_TYPE_WORLD_CUP;
        SaveTheWorldCup();
    } else if (CompetitionFlag == COMPETITION_QUALIFIER) {
        S_MN0_FileType = FILE_TYPE_WCQ;
        SaveTheWCQ();
    }

    MenuCameFrom = MENU_M_MN25;
    MenuOption = MENU_S_MN0;
    return MENU_EXIT;
}

/*
================
Func_ScrollUp

The twelve places before
================
*/
static short Func_ScrollUp(HOTSPOT_ITEM *HS_Ptr)
{
    StartScroll -= 12;
    if (StartScroll < 0) {
        StartScroll = 0;
    }
    return MENU_REDRAW;
}

/*
================
Func_ScrollDown

The next twelve places; at the end the last twelve stay
================
*/
static short Func_ScrollDown(HOTSPOT_ITEM *HS_Ptr)
{
    StartScroll += 12;
    if (StartScroll + 12 > GetNumOfTeams_League(&LeagueDesigner)) {
        StartScroll = GetNumOfTeams_League(&LeagueDesigner) - 12;
    }
    if (StartScroll < 0) {
        StartScroll = 0;
    }
    return MENU_REDRAW;
}

/*
================
Func_Team

Chooses the team in the line that was clicked and goes to the main menu. No table uses this function.
================
*/
static short Func_Team(HOTSPOT_ITEM *HS_Ptr)
{
    EditTeam = HS_Ptr->HS_TabRowNum;
    ViewSquad = GetTeamNoFromPosition_League(LeaguePtr, EditTeam + 1 + StartScroll);
    EditTeam = GetTeamId_League(LeaguePtr, ViewSquad);
    MenuOption = MENU_A_MN1;
    MenuCameFrom = MENU_M_MN25;
    return MENU_EXIT;
}

/*
================
Func_DrawLines

The lines between the columns, and those above and below the table
================
*/
static void Func_DrawLines(short x, short y, short w, short h, short tabrow)
{
    DoColour(2, 0);
    if (CompetitionFlag != COMPETITION_CUP) {
        DoFill(272, 103, 1, 248);
        DoFill(315, 103, 1, 248);
        DoFill(358, 103, 1, 248);
        DoFill(401, 103, 1, 248);
        DoFill(444, 103, 1, 248);
        DoFill(487, 103, 1, 248);
        DoFill(530, 103, 1, 248);
        DoFill(65, 103, 510, 2);
        DoFill(65, 351, 510, 2);
    }
    DoColour(2, 0xB200);
}

static MENU_ITEM GroupButtons_Tab[] = {
    { M_ICON_IMM, { { 100, 413, ALIGN_TOPLEFT, 0 } }, (void *) I_SButIn, Func_GrpUp },
    { M_ICON_IMM, { { 220, 413, ALIGN_TOPLEFT, 0 } }, (void *) I_SButIn, Func_PlayNextGame },
    { M_ICON_IMM, { { 340, 413, ALIGN_TOPLEFT, 0 } }, (void *) I_SButIn, Func_Save },
    { M_ICON_IMM, { { 460, 413, ALIGN_TOPLEFT, 0 } }, (void *) I_SButIn, Func_GrpDn },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_TEXT_IMM, { { 130, 419, ALIGN_TOPLEFT, 0 } }, (void *) 2496, NULL },
    { M_TEXT_IMM, { { 250, 419, ALIGN_TOPLEFT, 0 } }, (void *) 1008, NULL },
    { M_TEXT_IMM, { { 370, 419, ALIGN_TOPLEFT, 0 } }, (void *) 17, NULL },
    { M_TEXT_IMM, { { 490, 419, ALIGN_TOPLEFT, 0 } }, (void *) 2495, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static MENU_ITEM LeagueButtons_Tab[] = {
    { M_ICON_IMM, { { 180, 413, ALIGN_TOPLEFT, 0 } }, (void *) I_SButIn, Func_PlayNextGame },
    { M_ICON_IMM, { { 500, 413, ALIGN_TOPLEFT, 0 } }, (void *) I_SButIn, Func_Save },
    { M_TEXT_IMM, { { 170, 419, ALIGN_TOPRIGHT, 0 } }, (void *) 1008, NULL },
    { M_TEXT_IMM, { { 490, 419, ALIGN_TOPRIGHT, 0 } }, (void *) 17, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static MENU_ITEM Menu_Tab1[] = {
    { M_NUMBER_SPTR, { { 68, 30, ALIGN_CENTRE, 2 } }, Var12, NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, Var2, NULL },
    { M_TEXT_PTR_CPTR, { { 83, 30, ALIGN_LEFT, 4 } }, PCVar1, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_NUMBER_SPTR, { { 251, 30, ALIGN_CENTRE, 2 } }, Var3, NULL },
    { M_NUMBER_SPTR, { { 294, 30, ALIGN_CENTRE, 2 } }, Var4, NULL },
    { M_NUMBER_SPTR, { { 337, 30, ALIGN_CENTRE, 2 } }, Var5, NULL },
    { M_NUMBER_SPTR, { { 380, 30, ALIGN_CENTRE, 2 } }, Var6, NULL },
    { M_NUMBER_SPTR, { { 423, 30, ALIGN_CENTRE, 2 } }, Var7, NULL },
    { M_NUMBER_SPTR, { { 466, 30, ALIGN_CENTRE, 2 } }, Var8, NULL },
    { M_NUMBER_SPTR, { { 509, 30, ALIGN_CENTRE, 2 } }, Var9, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_NUMBER_SPTR, { { 552, 30, ALIGN_CENTRE, 2 } }, Var10, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

MENU_ITEM Menu_M_MN25[] = {
    { M_INIT, { { 0, 0, 0, 0 } }, Init_M_MN25, NULL },
    { M_BACKGROUND_IMM, { { 0, 0, 0, 0 } }, (void *) B_1Panel, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_COMPLETE, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_ICON_IMM, { { 85, 360, ALIGN_TOPLEFT, 0 } }, (void *) I_R1, NULL },
    { M_ICON_IMM, { { 555, 360, ALIGN_TOPRIGHT, 0 } }, (void *) I_R2, NULL },
    { M_TABLE_PTR, { { 0, 0, 1, 0 } }, &TablePtr1, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_TEXT_IMM, { { 251, 90, ALIGN_CENTRE, 0 } }, (void *) 365, NULL },
    { M_TEXT_IMM, { { 294, 90, ALIGN_CENTRE, 0 } }, (void *) 112, NULL },
    { M_TEXT_IMM, { { 337, 90, ALIGN_CENTRE, 0 } }, (void *) 367, NULL },
    { M_TEXT_IMM, { { 380, 90, ALIGN_CENTRE, 0 } }, (void *) 114, NULL },
    { M_TEXT_IMM, { { 423, 90, ALIGN_CENTRE, 0 } }, (void *) 115, NULL },
    { M_TEXT_IMM, { { 466, 90, ALIGN_CENTRE, 0 } }, (void *) 1038, NULL },
    { M_TEXT_IMM, { { 509, 90, ALIGN_CENTRE, 0 } }, (void *) 371, NULL },
    { M_TEXT_IMM, { { 552, 90, ALIGN_CENTRE, 0 } }, (void *) 372, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_SPECIAL, { { 0, 0, 0, 0 } }, Func_DrawLines, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 3, NULL },
    { M_TEXT_PTR_CPTR, { { 320, 17, ALIGN_CENTRE, 0 } }, PCVar6, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_TABLE, { { 0, 88, 12, 20 } }, Menu_Tab1, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_TEXT_PTR_CPTR, { { 320, 393, ALIGN_CENTRE, 0 } }, PCVar2, NULL },
    { M_TEXT_PTR_CPTR, { { 320, 371, ALIGN_CENTRE, 0 } }, &PCVar2[1], NULL },
    { M_ICON_IMM, { { 60, 449, ALIGN_TOP, 0 } }, (void *) I_NTriangle, NULL },
    { M_END, { { 400, 566, ALIGN_CENTRE, 0 } }, NULL, Func_NoExit }
};
