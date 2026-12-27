// m_mn28.c -- the last three rounds of a cup, of the World Cup or of the play-offs of its qualifiers as a tree

#include "common.h"

extern short SetExtraTime;
static short MatchDay(short TempSlot, short TempRound);
static short Func_Back(HOTSPOT_ITEM *HS_Ptr);
static short Func_SelectTeam(HOTSPOT_ITEM *HS_Ptr);
static short Func_PlayNextGame(HOTSPOT_ITEM *HS_Ptr);
static short Func_Save(HOTSPOT_ITEM *HS_Ptr);
static short Func_Quit(HOTSPOT_ITEM *HS_Ptr);

static CupDataT *CupPtr;           // the cup that the menu shows
static short Round;
static char String1[20][15];       // the goals of each team in the tree, for PCVar2[]
static char String2[20][150];      // the names, for PCVar1[]
static char TempString[25];

static MENU_ITEM BackButtonTab[];
static MENU_ITEM NoBackButtonTab[];
static MENU_ITEM TwoTeamCupTab[];
static MENU_ITEM FourTeamCupTab[];
static MENU_ITEM EightTeamCupTab[];

/*
================
Init_M_MN28

Draws the tree for two, four or eight teams, with the names and goals. A star behind a name means that the team won on penalties, the
number in brackets is that of the first leg, and the teams that a person plays are yellow.
================
*/
void Init_M_MN28(void)
{
    short index;
    short Slot;

    if (IsItNewMenu()) {
        if (CompetitionFlag == COMPETITION_CUP) {
            CupPtr = &CupDesigner;
        } else if (CompetitionFlag == COMPETITION_WORLDCUP) {
            CupPtr = &WorldCupDesigner.WorldCupKnockOut;
        } else if (CompetitionFlag == COMPETITION_QUALIFIER) {
            Slot = IsThereAFixture_WCQ_Euro(&WCQ_European);
            if (Slot == 0) {
                Slot = 1;
            }
            if (IsGameKnockOut_EWCQ(&WCQ_European, Slot - 1) == 1) {
                CupPtr = GetPlayOffFromSlot(&WCQ_European, Slot - 1);
            } else {
                CupPtr = GetNextPlayoffPtr(&WCQ_European);
            }
            CupRoundViewing = 5;
        }

        PCVar6[0] = GetCupName(CupPtr);

        if (GetNumberOfTeamsInCup(CupPtr) == 2) {
            Var1[0] = B_2WAY;
            TablePtr1 = TwoTeamCupTab;
        } else if (GetNumberOfTeamsInCup(CupPtr) == 4) {
            Var1[0] = B_4WAY;
            TablePtr1 = FourTeamCupTab;
        } else if (GetNumberOfTeamsInCup(CupPtr) > 7) {
            TablePtr1 = EightTeamCupTab;
            Var1[0] = B_8WAY;
        }

        if (GetStartRound_Cup(CupPtr) < 3) {
            TablePtr2 = BackButtonTab;
        } else {
            TablePtr2 = NoBackButtonTab;
        }

        for (index = 0; index < 20; index++) {
            PCVar1[index] = GetTextAddr(-1);
            PCVar2[index] = GetTextAddr(-1);
            PCVar3[index] = GetTextAddr(-1);
            sprintf(String1[index], "");
            sprintf(String2[index], "");
        }

        EmployButton(BUTTON_TRIANGLE, Func_Quit);
    }

    Round = CupRoundViewing;

    // index is the team's place in the tree, two for each match. For the second leg it goes back to the same places.
    for (Slot = 0, index = 0; index < 20; ) {
        if (GetLegOfFixture_Cup(CupPtr, Round, Slot) == 1) {
            if (GetHomeTeam_Cup(CupPtr, Round, Slot) != TEAM_NONE) {
                if (GetHomeTeam_Cup(CupPtr, Round, Slot) >= TEAM_DESIGNER) {
                    if (GetPenaltyFlag(CupPtr, Round, Slot) == 1) {
                        sprintf(String2[index], "%s *",
                                DesignerTeamTable[GetHomeTeam_Cup(CupPtr, Round, Slot) - TEAM_DESIGNER].Name);
                    } else {
                        sprintf(String2[index], "%s",
                                DesignerTeamTable[GetHomeTeam_Cup(CupPtr, Round, Slot) - TEAM_DESIGNER].Name);
                    }
                } else {
                    if (GetPenaltyFlag(CupPtr, Round, Slot) == 1) {
                        sprintf(String2[index], "%s *", TeamNameTable[GetHomeTeam_Cup(CupPtr, Round, Slot)].Name);
                    } else {
                        sprintf(String2[index], "%s", TeamNameTable[GetHomeTeam_Cup(CupPtr, Round, Slot)].Name);
                    }
                }

                PCVar1[index] = String2[index];
                if (GetTeamControl_Cup(CupPtr, GetHomeTeam_Cup(CupPtr, Round, Slot)) == 1) {
                    Var2[index] = FCOL_Yellow;
                } else {
                    Var2[index] = FCOL_White;
                }
            } else {
                PCVar1[index] = GetTextAddr(-1);
                Var2[index] = FCOL_White;
            }
        }

        if (GetLegsForRound_Cup(CupPtr, Round) == 2) {
            if (GetLegOfFixture_Cup(CupPtr, Round, Slot) == 2) {
                if (GetAwayTeamScore_Cup(CupPtr, Round, Slot) == -1) {
                    if (GetAwayTeamLeg1Score_Cup(CupPtr, Round, Slot) == -1) {
                        sprintf(String1[index], "");
                    } else {
                        sprintf(String1[index], "(%d)", GetAwayTeamLeg1Score_Cup(CupPtr, Round, Slot));
                    }
                } else if (GetAwayTeamScore_Cup(CupPtr, Round, Slot) != -1) {
                    if (GetStartRound_Cup(CupPtr) != 5) {
                        sprintf(String1[index], "(%d) %d", GetAwayTeamLeg1Score_Cup(CupPtr, Round, Slot),
                                GetAwayTeamScore_Cup(CupPtr, Round, Slot));
                    } else {
                        sprintf(String1[index], "%d (%d)", GetAwayTeamScore_Cup(CupPtr, Round, Slot),
                                GetAwayTeamLeg1Score_Cup(CupPtr, Round, Slot));
                    }
                }
            }
        } else {
            if (GetHomeTeamScore_Cup(CupPtr, Round, Slot) != -1) {
                sprintf(String1[index], "%d", GetHomeTeamScore_Cup(CupPtr, Round, Slot));
            } else {
                sprintf(String1[index], "");
            }
        }

        PCVar2[index] = String1[index];
        index++;

        if (GetLegOfFixture_Cup(CupPtr, Round, Slot) == 1) {
            if (GetAwayTeam_Cup(CupPtr, Round, Slot) != TEAM_NONE) {
                if (GetAwayTeam_Cup(CupPtr, Round, Slot) >= TEAM_DESIGNER) {
                    if (GetPenaltyFlag(CupPtr, Round, Slot) == 2) {
                        sprintf(String2[index], "%s *",
                                DesignerTeamTable[GetAwayTeam_Cup(CupPtr, Round, Slot) - TEAM_DESIGNER].Name);
                    } else {
                        sprintf(String2[index], "%s",
                                DesignerTeamTable[GetAwayTeam_Cup(CupPtr, Round, Slot) - TEAM_DESIGNER].Name);
                    }
                } else {
                    if (GetPenaltyFlag(CupPtr, Round, Slot) == 2) {
                        sprintf(String2[index], "%s *", TeamNameTable[GetAwayTeam_Cup(CupPtr, Round, Slot)].Name);
                    } else {
                        sprintf(String2[index], "%s", TeamNameTable[GetAwayTeam_Cup(CupPtr, Round, Slot)].Name);
                    }
                }

                PCVar1[index] = String2[index];
                if (GetTeamControl_Cup(CupPtr, GetAwayTeam_Cup(CupPtr, Round, Slot)) == 1) {
                    Var2[index] = FCOL_Yellow;
                } else {
                    Var2[index] = FCOL_White;
                }
            } else {
                PCVar1[index] = GetTextAddr(-1);
                Var2[index] = FCOL_White;
            }
        }

        if (GetLegsForRound_Cup(CupPtr, Round) == 2) {
            if (GetLegOfFixture_Cup(CupPtr, Round, Slot) == 2) {
                if (GetHomeTeamScore_Cup(CupPtr, Round, Slot) == -1) {
                    if (GetHomeTeamLeg1Score_Cup(CupPtr, Round, Slot) != -1) {
                        sprintf(String1[index], "(%d)", GetHomeTeamLeg1Score_Cup(CupPtr, Round, Slot));
                    } else {
                        sprintf(String1[index], "");
                    }
                } else if (GetHomeTeamScore_Cup(CupPtr, Round, Slot) != -1) {
                    sprintf(String1[index], "(%d) %d", GetHomeTeamLeg1Score_Cup(CupPtr, Round, Slot),
                            GetHomeTeamScore_Cup(CupPtr, Round, Slot));
                }
            }
        } else {
            if (GetAwayTeamScore_Cup(CupPtr, Round, Slot) != -1) {
                sprintf(String1[index], "%d", GetAwayTeamScore_Cup(CupPtr, Round, Slot));
            } else {
                sprintf(String1[index], "");
            }
        }

        PCVar2[index] = String1[index];
        sprintf(TempString, "%s      %s      %s", PCVar2[0], GetTextAddr(152), PCVar2[1]);
        PCVar3[0] = TempString;

        index++;
        Slot++;

        if (Round == 3) {
            if (Slot >= GetLegsForRound_Cup(CupPtr, 3) * 4) {
                Round++;
                Slot = 0;
            } else if (Slot >= 4 && index > 7) {
                index -= 8;
            }
        } else if (Round == 4) {
            if (Slot >= GetLegsForRound_Cup(CupPtr, 4) * 2) {
                Round++;
                Slot = 0;
            } else if (Slot > 1) {
                if (GetStartRound_Cup(CupPtr) < 4 && index > 11) {
                    index -= 4;
                } else if (GetStartRound_Cup(CupPtr) >= 4 && index > 3) {
                    index -= 4;
                }
            }
        } else if (Round == 5) {
            if (Slot >= GetLegsForRound_Cup(CupPtr, 5)) {
                break;
            } else if (Slot > 0) {
                if (GetStartRound_Cup(CupPtr) < 4 && index > 13) {
                    index -= 2;
                } else if (GetStartRound_Cup(CupPtr) == 4 && index > 5) {
                    index -= 2;
                } else if (GetStartRound_Cup(CupPtr) >= 5 && index > 1) {
                    index -= 2;
                }
            }
        }
    }
}

/*
================
MatchDay

Starts a match of the cup: one with a person's team goes on to the menu in front of a match, one between two computers is only worked out
================
*/
static short MatchDay(short TempSlot, short TempRound)
{
    CupMakeOptionsValidForGame(CupPtr);
    if (GetHomeTeamControl_Cup(CupPtr, TempRound, TempSlot) == 1
            || GetAwayTeamControl_Cup(CupPtr, TempRound, TempSlot) == 1) {
        MenuOption = MENU_A_MN4;
        Edit0 = 0;
        Edit1 = 0;
        KOTeam[0] = GetHomeTeam_Cup(CupPtr, TempRound, TempSlot);
        KOTeam[1] = GetAwayTeam_Cup(CupPtr, TempRound, TempSlot);
        CopyTeams(0);
        CopyTeams(1);
        HomeKO = GetTeamId_Cup(CupPtr, KOTeam[0]);
        AwayKO = GetTeamId_Cup(CupPtr, KOTeam[1]);
        Tactic[0] = GetTacticHomeTeam_Cup(CupPtr, TempRound, TempSlot);
        Tactic[1] = GetTacticAwayTeam_Cup(CupPtr, TempRound, TempSlot);
        if (GetHomeTeamControl_Cup(CupPtr, TempRound, TempSlot) == 1) {
            TeamsCanControl[0] = 1;
        } else {
            TeamsCanControl[0] = 0;
        }
        if (GetAwayTeamControl_Cup(CupPtr, TempRound, TempSlot) == 1) {
            TeamsCanControl[1] = 1;
        } else {
            TeamsCanControl[1] = 0;
        }
        MenuCameFrom = MENU_M_MN28;
        return MENU_EXIT;
    } else {
        if (CompetitionFlag == COMPETITION_CUP) {
            PlayNextMatch_Cup(CupPtr);
        } else if (CompetitionFlag == COMPETITION_QUALIFIER) {
            PlayNextMatch_WCQ_EuroPlayOff(&WCQ_European, IsThereAFixture_WCQ_Euro(&WCQ_European));
        } else {
            PlayNextMatch_Cup(CupPtr);
        }
        return MENU_REDRAW;
    }
}

/*
================
Func_PlayNextGame

Starts the next match. After the last one comes the picture with the winner, the next play-off, or from the qualifiers the World Cup
itself.
================
*/
static short Func_PlayNextGame(HOTSPOT_ITEM *HS_Ptr)
{
    short TempSlot;
    short TempRound;

    if (CompetitionFlag == COMPETITION_QUALIFIER) {
        WorldCupQSaved = FALSE;
    } else if (CompetitionFlag == COMPETITION_WORLDCUP) {
        WorldCupSaved = FALSE;
    } else if (CompetitionFlag == COMPETITION_LEAGUE) {
        LeagueSaved = FALSE;
    } else if (CompetitionFlag == COMPETITION_CUP) {
        CupSaved = FALSE;
    }

    if (CompetitionFlag == COMPETITION_CUP) {
        if (GetNextFixtureRoundSlot_Cup(CupPtr, &TempRound, &TempSlot) == 1) {
            return MatchDay(TempSlot, TempRound);
        } else {
            MenuOption = MENU_S_MN11;
            MenuCameFrom = MENU_M_MN28;
            CompWinner = GetCupWinner(CupPtr);
            return MENU_EXIT;
        }
    }

    if (CompetitionFlag == COMPETITION_QUALIFIER) {
        if (IsThereAFixture_WCQ_Euro(&WCQ_European) != -1) {
            if (GetNextFixtureRoundSlot_Cup(CupPtr, &TempRound, &TempSlot) == 1) {
                return MatchDay(TempSlot, TempRound);
            } else {
                CupPtr = GetNextPlayoffPtr(&WCQ_European);
                return MENU_REDRAW;
            }
        } else {
            SetUpTheWorldCupFromQualifiers(&WCQ_European);
            CompetitionFlag = COMPETITION_WORLDCUP;
            MenuCameFrom = MENU_M_MN28;
            MenuOption = MENU_M_MN25;
            return MENU_EXIT;
        }
    } else {
        if (GetNextFixtureRoundSlot_Cup(CupPtr, &TempRound, &TempSlot) == 1) {
            return MatchDay(TempSlot, TempRound);
        } else {
            MenuOption = MENU_S_MN11;
            MenuCameFrom = MENU_M_MN28;
            CompWinner = GetCupWinner(CupPtr);
            return MENU_EXIT;
        }
    }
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

    flag = 0;
    for (i = 0; i < GetNumberOfTeamsInCup(CupPtr); i++) {
        if (CupPtr->TeamInfo[i].Control == 1) {
            sprintf(SaveTeam, "%s", TeamNameTable[CupPtr->TeamInfo[i].TeamNo].Name);
            flag = 1;
            break;
        }
    }

    if (flag == 0) {
        sprintf(SaveTeam, "%s", TeamNameTable[CupPtr->TeamInfo[0].TeamNo].Name);
    }

    S_MN0_LoadSaveFlag = S_MN0_SAVE;
    S_MN0_ReturnMenu = 2;

    if (CompetitionFlag == COMPETITION_WORLDCUP) {
        S_MN0_FileType = FILE_TYPE_WORLD_CUP;
        SaveTheWorldCup();
    } else if (CompetitionFlag == COMPETITION_CUP) {
        S_MN0_FileType = FILE_TYPE_CUP;
        SaveTheCp();
    }

    MenuCameFrom = MENU_M_MN28;
    MenuOption = MENU_S_MN0;
    return MENU_EXIT;
}

/*
================
Func_Back

Goes back to the rounds before. No table uses this function.
================
*/
static short Func_Back(HOTSPOT_ITEM *HS_Ptr)
{
    CupRoundViewing = 2;
    MenuOption = MENU_M_MN10;
    return MENU_EXIT;
}

/*
================
Func_Quit

Goes back to the main menu. If the competition isn't saved, the player is asked first.
================
*/
static short Func_Quit(HOTSPOT_ITEM *HS_Ptr)
{
    short flag = 0;
    static MachineHotspotT YesOrNoPrompt[3] = {
        { 248, 296, 140, 30, 656, ALIGN_CENTRE, 0, 0 },
        { 392, 296, 140, 30, 655, ALIGN_CENTRE, 0, 0 },
        { 0, 0, 0, 0, -1, ALIGN_CENTRE, 0, 0 }
    };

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
        if (DoHotspotBox(GetTextAddr(1107), 0, YesOrNoPrompt) != 1) {
            return MENU_REDRAW;
        }
    }

    MenuOption = MENU_A_MN1;
    return MENU_EXIT;
}

/*
================
GetTeamFromMouseCoOrds

The number of the team at a place on the screen
================
*/
short GetTeamFromMouseCoOrds(int MouseX, int MouseY)
{
    short Team;

    if (GetNumberOfTeamsInCup(CupPtr) == 2) {
        if (MouseY > 386) {
            Team = GetAwayTeam_Cup(CupPtr, 5, 0);
        } else {
            Team = GetHomeTeam_Cup(CupPtr, 5, 0);
        }
    } else if (GetNumberOfTeamsInCup(CupPtr) == 4) {
        if (MouseX > 415) {
            if (MouseY > 295) {
                Team = GetAwayTeam_Cup(CupPtr, 5, 0);
            } else {
                Team = GetHomeTeam_Cup(CupPtr, 5, 0);
            }
        } else {
            if (MouseY > 201) {    // BUG: the number is too small, so the next two branches are never reached
                Team = GetAwayTeam_Cup(CupPtr, 4, 1);
            } else if (MouseY > 371) {
                Team = GetHomeTeam_Cup(CupPtr, 4, 1);
            } else if (MouseY > 201) {
                Team = GetAwayTeam_Cup(CupPtr, 4, 0);
            } else {
                Team = GetHomeTeam_Cup(CupPtr, 4, 0);
            }
        }
    } else if (GetNumberOfTeamsInCup(CupPtr) > 7) {
        if (MouseX > 523) {
            if (MouseY > 295) {
                Team = GetAwayTeam_Cup(CupPtr, 5, 0);
            } else {
                Team = GetHomeTeam_Cup(CupPtr, 5, 0);
            }
        } else if (MouseX > 299) {
            if (MouseY > 201) {    // BUG: the same as above
                Team = GetAwayTeam_Cup(CupPtr, 4, 1);
            } else if (MouseY > 371) {
                Team = GetHomeTeam_Cup(CupPtr, 4, 1);
            } else if (MouseY > 201) {
                Team = GetAwayTeam_Cup(CupPtr, 4, 0);
            } else {
                Team = GetHomeTeam_Cup(CupPtr, 4, 0);
            }
        } else {
            if (MouseY > 447) {
                Team = GetAwayTeam_Cup(CupPtr, 3, 3);
            } else if (MouseY > 417) {
                Team = GetHomeTeam_Cup(CupPtr, 3, 3);
            } else if (MouseY > 357) {
                Team = GetAwayTeam_Cup(CupPtr, 3, 2);
            } else if (MouseY > 327) {
                Team = GetHomeTeam_Cup(CupPtr, 3, 2);
            } else if (MouseY > 247) {
                Team = GetAwayTeam_Cup(CupPtr, 3, 1);
            } else if (MouseY > 217) {
                Team = GetHomeTeam_Cup(CupPtr, 3, 1);
            } else if (MouseY > 157) {
                Team = GetAwayTeam_Cup(CupPtr, 3, 0);
            } else {
                Team = GetHomeTeam_Cup(CupPtr, 3, 0);
            }
        }
    }

    return Team;
}

/*
================
Func_SelectTeam

Chooses the team under the pointer and goes to the main menu. No table uses this function.
================
*/
static short Func_SelectTeam(HOTSPOT_ITEM *HS_Ptr)
{
    short MouseX, MouseY;
    long MouseButtons;

    DoMouse(&MouseX, &MouseY, &MouseButtons);
    ViewSquad = GetTeamFromMouseCoOrds(MouseX, MouseY);
    if (ViewSquad == TEAM_NONE) {
        return MENU_NOEXIT;
    } else {
        EditTeam = GetTeamId_Cup(CupPtr, ViewSquad);
        MenuOption = MENU_A_MN1;
        MenuCameFrom = MENU_M_MN28;
        return MENU_EXIT;
    }
}

static MENU_ITEM BackButtonTab[] = {
    { M_ICON_IMM, { { 60, 449, ALIGN_TOP, 0 } }, (void *) I_NTriangle, NULL },
    { M_ICON_IMM, { { 170, 413, ALIGN_TOPLEFT, 0 } }, (void *) I_SButIn, Func_PlayNextGame },
    { M_ICON_IMM, { { 490, 413, ALIGN_TOPLEFT, 0 } }, (void *) I_SButIn, Func_Save },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_TEXT_IMM, { { 160, 419, ALIGN_TOPRIGHT, 0 } }, (void *) 1008, NULL },
    { M_TEXT_IMM, { { 480, 419, ALIGN_TOPRIGHT, 0 } }, (void *) 17, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static MENU_ITEM NoBackButtonTab[] = {
    { M_ICON_IMM, { { 170, 413, ALIGN_TOPLEFT, 0 } }, (void *) I_SButIn, Func_PlayNextGame },
    { M_ICON_IMM, { { 490, 413, ALIGN_TOPLEFT, 0 } }, (void *) I_SButIn, Func_Save },
    { M_ICON_IMM, { { 60, 449, ALIGN_TOP, 0 } }, (void *) I_NTriangle, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_TEXT_IMM, { { 160, 419, ALIGN_TOPRIGHT, 0 } }, (void *) 1008, NULL },
    { M_TEXT_IMM, { { 480, 419, ALIGN_TOPRIGHT, 0 } }, (void *) 17, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static MENU_ITEM TwoTeamCupTab[] = {
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 3, NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, Var2, NULL },
    { M_TEXT_PTR_CPTR, { { 320, 150, ALIGN_CENTRE, 0 } }, PCVar1, NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, &Var2[1], NULL },
    { M_TEXT_PTR_CPTR, { { 320, 340, ALIGN_CENTRE, 0 } }, &PCVar1[1], NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_TEXT_PTR_CPTR, { { 320, 240, ALIGN_CENTRE, 0 } }, PCVar3, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static MENU_ITEM FourTeamCupTab[] = {
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, Var2, NULL },
    { M_TEXT_PTR_CPTR, { { 156, 132, ALIGN_TOPLEFT, 0 } }, PCVar1, NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, &Var2[1], NULL },
    { M_TEXT_PTR_CPTR, { { 156, 158, ALIGN_TOPLEFT, 0 } }, &PCVar1[1], NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, &Var2[2], NULL },
    { M_TEXT_PTR_CPTR, { { 156, 304, ALIGN_TOPLEFT, 0 } }, &PCVar1[2], NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, &Var2[3], NULL },
    { M_TEXT_PTR_CPTR, { { 156, 330, ALIGN_TOPLEFT, 0 } }, &PCVar1[3], NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_TEXT_PTR_CPTR, { { 299, 132, ALIGN_TOPRIGHT, 0 } }, PCVar2, NULL },
    { M_TEXT_PTR_CPTR, { { 299, 158, ALIGN_TOPRIGHT, 0 } }, &PCVar2[1], NULL },
    { M_TEXT_PTR_CPTR, { { 299, 304, ALIGN_TOPRIGHT, 0 } }, &PCVar2[2], NULL },
    { M_TEXT_PTR_CPTR, { { 299, 330, ALIGN_TOPRIGHT, 0 } }, &PCVar2[3], NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, &Var2[4], NULL },
    { M_TEXT_PTR_CPTR, { { 338, 212, ALIGN_TOPLEFT, 0 } }, &PCVar1[4], NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, &Var2[5], NULL },
    { M_TEXT_PTR_CPTR, { { 338, 238, ALIGN_TOPLEFT, 0 } }, &PCVar1[5], NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_TEXT_PTR_CPTR, { { 481, 212, ALIGN_TOPRIGHT, 0 } }, &PCVar2[4], NULL },
    { M_TEXT_PTR_CPTR, { { 481, 238, ALIGN_TOPRIGHT, 0 } }, &PCVar2[5], NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static MENU_ITEM EightTeamCupTab[] = {
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, Var2, NULL },
    { M_TEXT_PTR_CPTR, { { 70, 96, ALIGN_TOPLEFT, 0 } }, PCVar1, NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, &Var2[1], NULL },
    { M_TEXT_PTR_CPTR, { { 70, 122, ALIGN_TOPLEFT, 0 } }, &PCVar1[1], NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, &Var2[2], NULL },
    { M_TEXT_PTR_CPTR, { { 70, 173, ALIGN_TOPLEFT, 0 } }, &PCVar1[2], NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, &Var2[3], NULL },
    { M_TEXT_PTR_CPTR, { { 70, 199, ALIGN_TOPLEFT, 0 } }, &PCVar1[3], NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, &Var2[4], NULL },
    { M_TEXT_PTR_CPTR, { { 70, 266, ALIGN_TOPLEFT, 0 } }, &PCVar1[4], NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, &Var2[5], NULL },
    { M_TEXT_PTR_CPTR, { { 70, 292, ALIGN_TOPLEFT, 0 } }, &PCVar1[5], NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, &Var2[6], NULL },
    { M_TEXT_PTR_CPTR, { { 70, 343, ALIGN_TOPLEFT, 0 } }, &PCVar1[6], NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, &Var2[7], NULL },
    { M_TEXT_PTR_CPTR, { { 70, 369, ALIGN_TOPLEFT, 0 } }, &PCVar1[7], NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_TEXT_PTR_CPTR, { { 213, 96, ALIGN_TOPRIGHT, 0 } }, PCVar2, NULL },
    { M_TEXT_PTR_CPTR, { { 213, 122, ALIGN_TOPRIGHT, 0 } }, &PCVar2[1], NULL },
    { M_TEXT_PTR_CPTR, { { 213, 173, ALIGN_TOPRIGHT, 0 } }, &PCVar2[2], NULL },
    { M_TEXT_PTR_CPTR, { { 213, 199, ALIGN_TOPRIGHT, 0 } }, &PCVar2[3], NULL },
    { M_TEXT_PTR_CPTR, { { 213, 266, ALIGN_TOPRIGHT, 0 } }, &PCVar2[4], NULL },
    { M_TEXT_PTR_CPTR, { { 213, 292, ALIGN_TOPRIGHT, 0 } }, &PCVar2[5], NULL },
    { M_TEXT_PTR_CPTR, { { 213, 343, ALIGN_TOPRIGHT, 0 } }, &PCVar2[6], NULL },
    { M_TEXT_PTR_CPTR, { { 213, 369, ALIGN_TOPRIGHT, 0 } }, &PCVar2[7], NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, &Var2[8], NULL },
    { M_TEXT_PTR_CPTR, { { 246, 133, ALIGN_TOPLEFT, 0 } }, &PCVar1[8], NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, &Var2[9], NULL },
    { M_TEXT_PTR_CPTR, { { 246, 159, ALIGN_TOPLEFT, 0 } }, &PCVar1[9], NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, &Var2[10], NULL },
    { M_TEXT_PTR_CPTR, { { 246, 305, ALIGN_TOPLEFT, 0 } }, &PCVar1[10], NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, &Var2[11], NULL },
    { M_TEXT_PTR_CPTR, { { 246, 331, ALIGN_TOPLEFT, 0 } }, &PCVar1[11], NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_TEXT_PTR_CPTR, { { 389, 133, ALIGN_TOPRIGHT, 0 } }, &PCVar2[8], NULL },
    { M_TEXT_PTR_CPTR, { { 389, 159, ALIGN_TOPRIGHT, 0 } }, &PCVar2[9], NULL },
    { M_TEXT_PTR_CPTR, { { 389, 305, ALIGN_TOPRIGHT, 0 } }, &PCVar2[10], NULL },
    { M_TEXT_PTR_CPTR, { { 389, 331, ALIGN_TOPRIGHT, 0 } }, &PCVar2[11], NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, &Var2[12], NULL },
    { M_TEXT_PTR_CPTR, { { 427, 214, ALIGN_TOPLEFT, 0 } }, &PCVar1[12], NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, &Var2[13], NULL },
    { M_TEXT_PTR_CPTR, { { 427, 240, ALIGN_TOPLEFT, 0 } }, &PCVar1[13], NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_TEXT_PTR_CPTR, { { 570, 214, ALIGN_TOPRIGHT, 0 } }, &PCVar2[12], NULL },
    { M_TEXT_PTR_CPTR, { { 570, 240, ALIGN_TOPRIGHT, 0 } }, &PCVar2[13], NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

MENU_ITEM Menu_M_MN28[] = {
    { M_INIT, { { 0, 0, 0, 0 } }, Init_M_MN28, NULL },
    { M_BACKGROUND_SPTR, { { 0, 0, 0, 0 } }, Var1, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 3, NULL },
    { M_TEXT_PTR_CPTR, { { 320, 13, ALIGN_CENTRE, 0 } }, PCVar6, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_COMPLETE, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_TABLE_PTR, { { 0, 0, 1, 0 } }, &TablePtr1, NULL },
    { M_TABLE_PTR, { { 0, 0, 1, 0 } }, &TablePtr2, NULL },
    { M_END, { { 400, 566, ALIGN_CENTRE, 0 } }, NULL, Func_NoExit }
};
