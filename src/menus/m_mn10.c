// m_mn10.c -- the matches of a cup in the rounds of 32 and of 16 teams, eight on a page

#include "common.h"

void CopyTeams(short team);    // functions.h doesn't declare it, but here its parameter is known
extern short SetExtraTime;
static short Func_Back(HOTSPOT_ITEM *HS_Ptr);
static short Func_Fwd(HOTSPOT_ITEM *HS_Ptr);
static short Func_PlayNextGame(HOTSPOT_ITEM *HS_Ptr);
static short Func_Save(HOTSPOT_ITEM *HS_Ptr);
static short Func_Quit(HOTSPOT_ITEM *HS_Ptr);
static short Func_Scroll_Up(HOTSPOT_ITEM *HS_Ptr);
static short Func_Scroll_Down(HOTSPOT_ITEM *HS_Ptr);

short CupRoundViewing;    // the round that is shown: 1 with 32 teams, 2 with 16; from 3 on it is the tree of m_mn28.c
static CupDataT *CupPtr;
static char ScoreStringH[16][10];
static char ScoreStringA[16][10];
static char ScoreString[16][10];
static char String1[16][150];
static char String2[16][150];
static short ScrollStart;    // the match in the first line, from 0

static MENU_ITEM BackButtonTab[];
static MENU_ITEM NoBackButtonTab[];
static MENU_ITEM Cup32MenuTab[];
static MENU_ITEM Cup16MenuTab[];

/*
================
Init_M_MN10

Shows eight matches of the round with their results. A star marks the team that won on penalties, and the teams that a person plays are
yellow. In a round with two legs each team keeps its place, and the goals of the first leg stand in brackets at both ends of the line.
================
*/
void Init_M_MN10(void)
{
    short i;
    short j;
    short Slot;

    if (IsItNewMenu()) {
        ScrollStart = 0;
        if (CompetitionFlag == COMPETITION_WORLDCUP) {
            CupPtr = &WorldCupDesigner.WorldCupKnockOut;
        } else {
            CupPtr = &CupDesigner;
        }
        PCVar6[0] = GetCupName(CupPtr);
        EmployButton(BUTTON_TRIANGLE, Func_Quit);
    }

    if (GetStartRound_Cup(CupPtr) == CupRoundViewing) {
        TablePtr1 = NoBackButtonTab;
    } else {
        TablePtr1 = BackButtonTab;
    }

    if (CupRoundViewing == 1) {
        TablePtr2 = Cup32MenuTab;
    } else {
        TablePtr2 = Cup16MenuTab;
    }

    if (CupRoundViewing > 2) {
        CupRoundViewing = 2;
    }
    if (CupRoundViewing < 1) {
        CupRoundViewing = 1;
    }

    for (i = 0; i < 16; i++) {
        Var1[i] = 0;
        PCVar1[i] = GetTextAddr(-1);
        PCVar2[i] = GetTextAddr(-1);
        PCVar3[i] = GetTextAddr(-1);
        PCVar4[i] = GetTextAddr(-1);
        PCVar5[i] = GetTextAddr(-1);
    }

    if (CupRoundViewing == 1) {
        Var13[0] = 473;
        Var13[1] = 474;
        Var6[0] = ScrollStart / 8 + 1;
        Var5[0] = 1019;
    } else {
        Var13[0] = 0;
        Var13[1] = 0;
        Var6[0] = -32768;
        Var5[0] = 1020;
    }

    Slot = 0;
    for (j = 0; j < GetLegsForRound_Cup(CupPtr, CupRoundViewing); j++) {
        for (i = 0; i < 16 / CupRoundViewing; i++) {
            if (i > 7) {
                break;
            }

            if (GetHomeTeam_Cup(CupPtr, CupRoundViewing, Slot + ScrollStart) != TEAM_NONE) {
                if (j == 0) {
                    if (GetHomeTeam_Cup(CupPtr, CupRoundViewing, Slot + ScrollStart) >= TEAM_DESIGNER) {
                        if (GetPenaltyFlag(CupPtr, CupRoundViewing, Slot + ScrollStart) == 1) {
                            sprintf(String1[i], "* %s",
                                    DesignerTeamTable[GetHomeTeam_Cup(CupPtr, CupRoundViewing,
                                            Slot + ScrollStart) - TEAM_DESIGNER].Name);
                        } else {
                            sprintf(String1[i], "%s",
                                    DesignerTeamTable[GetHomeTeam_Cup(CupPtr, CupRoundViewing,
                                            Slot + ScrollStart) - TEAM_DESIGNER].Name);
                        }
                    } else {
                        if (GetPenaltyFlag(CupPtr, CupRoundViewing, Slot + ScrollStart) == 1) {
                            sprintf(String1[i], "* %s",
                                    TeamNameTable[GetHomeTeam_Cup(CupPtr, CupRoundViewing, Slot + ScrollStart)].Name);
                        } else {
                            sprintf(String1[i], "%s",
                                    TeamNameTable[GetHomeTeam_Cup(CupPtr, CupRoundViewing, Slot + ScrollStart)].Name);
                        }
                    }

                    PCVar1[i] = String1[i];
                    if (GetTeamControl_Cup(CupPtr,
                            GetHomeTeam_Cup(CupPtr, CupRoundViewing, Slot + ScrollStart)) == 1) {
                        Var2[i] = FCOL_Yellow;
                    } else {
                        Var2[i] = FCOL_White;
                    }

                    if (GetAwayTeam_Cup(CupPtr, CupRoundViewing, Slot + ScrollStart) >= TEAM_DESIGNER) {
                        if (GetPenaltyFlag(CupPtr, CupRoundViewing, Slot + ScrollStart) == 2) {
                            sprintf(String2[i], "%s *",
                                    DesignerTeamTable[GetAwayTeam_Cup(CupPtr, CupRoundViewing,
                                            Slot + ScrollStart) - TEAM_DESIGNER].Name);
                        } else {
                            sprintf(String2[i], "%s",
                                    DesignerTeamTable[GetAwayTeam_Cup(CupPtr, CupRoundViewing,
                                            Slot + ScrollStart) - TEAM_DESIGNER].Name);
                        }
                    } else {
                        if (GetPenaltyFlag(CupPtr, CupRoundViewing, Slot + ScrollStart) == 2) {
                            sprintf(String2[i], "%s *",
                                    TeamNameTable[GetAwayTeam_Cup(CupPtr, CupRoundViewing, Slot + ScrollStart)].Name);
                        } else {
                            sprintf(String2[i], "%s",
                                    TeamNameTable[GetAwayTeam_Cup(CupPtr, CupRoundViewing, Slot + ScrollStart)].Name);
                        }
                    }

                    PCVar2[i] = String2[i];
                    if (GetTeamControl_Cup(CupPtr,
                            GetAwayTeam_Cup(CupPtr, CupRoundViewing, Slot + ScrollStart)) == 1) {
                        Var3[i] = FCOL_Yellow;
                    } else {
                        Var3[i] = FCOL_White;
                    }
                } else {
                    // in the second leg the two have changed places, so the visitors stand on the left
                    if (GetAwayTeam_Cup(CupPtr, CupRoundViewing, Slot + ScrollStart) >= TEAM_DESIGNER) {
                        if (GetPenaltyFlag(CupPtr, CupRoundViewing, Slot + ScrollStart) == 1) {
                            sprintf(String1[i], "* %s",
                                    DesignerTeamTable[GetAwayTeam_Cup(CupPtr, CupRoundViewing,
                                            Slot + ScrollStart) - TEAM_DESIGNER].Name);
                        } else {
                            sprintf(String1[i], "%s",
                                    DesignerTeamTable[GetAwayTeam_Cup(CupPtr, CupRoundViewing,
                                            Slot + ScrollStart) - TEAM_DESIGNER].Name);
                        }
                    } else {
                        if (GetPenaltyFlag(CupPtr, CupRoundViewing, Slot + ScrollStart) == 1) {
                            sprintf(String1[i], "* %s",
                                    TeamNameTable[GetAwayTeam_Cup(CupPtr, CupRoundViewing, Slot + ScrollStart)].Name);
                        } else {
                            sprintf(String1[i], "%s",
                                    TeamNameTable[GetAwayTeam_Cup(CupPtr, CupRoundViewing, Slot + ScrollStart)].Name);
                        }
                    }

                    PCVar1[i] = String1[i];

                    // BUG: teams that the player has made get the name of another one: this should be DesignerTeamTable[]
                    if (GetHomeTeam_Cup(CupPtr, CupRoundViewing, Slot + ScrollStart) >= TEAM_DESIGNER) {
                        if (GetPenaltyFlag(CupPtr, CupRoundViewing, Slot + ScrollStart) == 2) {
                            sprintf(String2[i], "%s *",
                                    TeamNameTable[GetHomeTeam_Cup(CupPtr, CupRoundViewing,
                                            Slot + ScrollStart) - TEAM_DESIGNER].Name);
                        } else {
                            sprintf(String2[i], "%s",
                                    TeamNameTable[GetHomeTeam_Cup(CupPtr, CupRoundViewing,
                                            Slot + ScrollStart) - TEAM_DESIGNER].Name);
                        }
                    } else {
                        if (GetPenaltyFlag(CupPtr, CupRoundViewing, Slot + ScrollStart) == 2) {
                            sprintf(String2[i], "%s *",
                                    TeamNameTable[GetHomeTeam_Cup(CupPtr, CupRoundViewing, Slot + ScrollStart)].Name);
                        } else {
                            sprintf(String2[i], "%s",
                                    TeamNameTable[GetHomeTeam_Cup(CupPtr, CupRoundViewing, Slot + ScrollStart)].Name);
                        }
                    }

                    PCVar2[i] = String2[i];
                }

                if (FixtureHasBeenPlayed_Cup(CupPtr, CupRoundViewing, Slot + ScrollStart)) {
                    if (GetLegsForRound_Cup(CupPtr, CupRoundViewing) == 2
                            && GetLegOfFixture_Cup(CupPtr, CupRoundViewing, Slot + ScrollStart) == 1) {
                        sprintf(ScoreStringH[i], "(%d)",
                                GetHomeTeamScore_Cup(CupPtr, CupRoundViewing, Slot + ScrollStart));
                        PCVar3[i] = ScoreStringH[i];
                        sprintf(ScoreStringA[i], "(%d)",
                                GetAwayTeamScore_Cup(CupPtr, CupRoundViewing, Slot + ScrollStart));
                        PCVar4[i] = ScoreStringA[i];
                        PCVar5[i] = GetTextAddr(152);
                    } else {
                        if (GetLegsForRound_Cup(CupPtr, CupRoundViewing) == 1) {
                            PCVar3[i] = GetTextAddr(-1);
                            PCVar4[i] = GetTextAddr(-1);
                        }
                        if (j == 0) {
                            sprintf(ScoreString[i], "%d - %d",
                                    GetHomeTeamScore_Cup(CupPtr, CupRoundViewing, Slot + ScrollStart),
                                    GetAwayTeamScore_Cup(CupPtr, CupRoundViewing, Slot + ScrollStart));
                        } else {
                            sprintf(ScoreString[i], "%d - %d",
                                    GetAwayTeamScore_Cup(CupPtr, CupRoundViewing, Slot + ScrollStart),
                                    GetHomeTeamScore_Cup(CupPtr, CupRoundViewing, Slot + ScrollStart));
                        }
                        PCVar5[i] = ScoreString[i];
                    }
                } else {
                    if (j == 0) {
                        PCVar3[i] = GetTextAddr(-1);
                        PCVar4[i] = GetTextAddr(-1);
                    }
                    PCVar5[i] = GetTextAddr(152);
                }
            } else {
                PCVar1[i] = GetTextAddr(-1);
                PCVar2[i] = GetTextAddr(-1);
            }
            Slot++;
        }
    }
}

/*
================
Func_PlayNextGame

Turns to the round of the next match, or if it is shown already starts the match: one with a person's team goes on to the menu in front
of a match, one between two computers is only worked out. Nothing happens when all matches are over.
================
*/
static short Func_PlayNextGame(HOTSPOT_ITEM *HS_Ptr)
{
    short TempSlot;
    short TempRound;

    if (GetNextFixtureRoundSlot_Cup(CupPtr, &TempRound, &TempSlot) == TRUE) {
        if (CompetitionFlag == COMPETITION_QUALIFIER) {
            WorldCupQSaved = FALSE;
        } else if (CompetitionFlag == COMPETITION_WORLDCUP) {
            WorldCupSaved = FALSE;
        } else if (CompetitionFlag == COMPETITION_LEAGUE) {
            LeagueSaved = FALSE;
        } else if (CompetitionFlag == COMPETITION_CUP) {
            CupSaved = FALSE;
        }

        if (TempSlot >= 7 && CupRoundViewing == 1) {
            ScrollStart++;
            if (ScrollStart > 8) {
                ScrollStart = 8;
            }
        }

        if (TempRound > 2) {
            CupRoundViewing = 3;
            MenuCameFrom = MENU_M_MN10;
            MenuOption = MENU_M_MN28;
            return MENU_EXIT;
        }
        if (TempRound != CupRoundViewing) {
            CupRoundViewing = TempRound;
            ScrollStart = 0;
        } else {
            if (GetHomeTeamControl_Cup(CupPtr, TempRound, TempSlot) == 1
                    || GetAwayTeamControl_Cup(CupPtr, TempRound, TempSlot) == 1) {
                CupMakeOptionsValidForGame(CupPtr);
                MenuOption = MENU_A_MN4;
                Edit0 = 0;
                Edit1 = 0;
                KOTeam[0] = GetHomeTeam_Cup(CupPtr, TempRound, TempSlot);
                KOTeam[1] = GetAwayTeam_Cup(CupPtr, TempRound, TempSlot);
                Tactic[0] = GetTacticHomeTeam_Cup(CupPtr, TempRound, TempSlot);
                Tactic[1] = GetTacticAwayTeam_Cup(CupPtr, TempRound, TempSlot);
                CopyTeams(0);
                CopyTeams(1);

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

                MenuCameFrom = MENU_M_MN10;
                return MENU_EXIT;
            } else {
                if (CompetitionFlag == COMPETITION_CUP) {
                    PlayNextMatch_Cup(CupPtr);
                } else if (CompetitionFlag == COMPETITION_WORLDCUP) {
                    PlayNextMatch_WorldCup(&WorldCupDesigner, IsThereAFixture_WorldCup(&WorldCupDesigner));
                } else if (CompetitionFlag == COMPETITION_QUALIFIER) {
                    PlayNextMatch_WCQ_Euro(&WCQ_European, IsThereAFixture_WCQ_Euro(&WCQ_European));
                }
            }
        }

        return MENU_REDRAW;
    }
    return MENU_NOEXIT;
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

    if (!flag) {
        sprintf(SaveTeam, "%s", TeamNameTable[CupPtr->TeamInfo[0].TeamNo].Name);
    }

    S_MN0_LoadSaveFlag = S_MN0_SAVE;
    S_MN0_ReturnMenu = 1;

    if (CompetitionFlag == COMPETITION_WORLDCUP) {
        S_MN0_FileType = FILE_TYPE_WORLD_CUP;
        SaveTheWorldCup();
    } else if (CompetitionFlag == COMPETITION_CUP) {
        S_MN0_FileType = FILE_TYPE_CUP;
        SaveTheCp();
    }

    MenuCameFrom = MENU_M_MN10;
    MenuOption = MENU_S_MN0;
    return MENU_EXIT;
}

/*
================
Func_Back

The round before; the cup's first one stays
================
*/
static short Func_Back(HOTSPOT_ITEM *HS_Ptr)
{
    CupRoundViewing--;
    if (CupRoundViewing < GetStartRound_Cup(CupPtr)) {
        CupRoundViewing = GetStartRound_Cup(CupPtr);
    }
    return MENU_REDRAW;
}

/*
================
Func_Fwd

The next round; from the last eight teams on it is the tree of m_mn28.c
================
*/
static short Func_Fwd(HOTSPOT_ITEM *HS_Ptr)
{
    CupRoundViewing++;
    if (CupRoundViewing > 5) {
        CupRoundViewing = 5;
    }
    if (CupRoundViewing > 2) {
        MenuCameFrom = MENU_M_MN10;
        MenuOption = MENU_M_MN28;
        return MENU_EXIT;
    }
    return MENU_REDRAW;
}

/*
================
Func_Quit

Goes back to the main menu. If the competition isn't saved, the player is asked first, and it is lost.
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
        if (DoHotspotBox(GetTextAddr(1107), 0, YesOrNoPrompt) == 1) {
            if (CompetitionFlag == COMPETITION_QUALIFIER) {
                FreeMemory_WCQ_Euro(&WCQ_European);
            } else if (CompetitionFlag == COMPETITION_WORLDCUP) {
                FreeMemory_WorldCup(&WorldCupDesigner);
            } else if (CompetitionFlag == COMPETITION_CUP) {
                FreeMemory_Cup(&CupDesigner);
            }

            MenuOption = MENU_A_MN1;
            return MENU_EXIT;
        }
        return MENU_REDRAW;
    }

    MenuOption = MENU_A_MN1;
    return MENU_EXIT;
}

/*
================
Func_Scroll_Up

The eight matches before
================
*/
static short Func_Scroll_Up(HOTSPOT_ITEM *HS_Ptr)
{
    ScrollStart -= 8;
    if (ScrollStart < 0) {
        ScrollStart = 0;
    }
    return MENU_REDRAW;
}

/*
================
Func_Scroll_Down

The other eight matches of the round of 32 teams
================
*/
static short Func_Scroll_Down(HOTSPOT_ITEM *HS_Ptr)
{
    ScrollStart += 8;
    if (ScrollStart > 8) {
        ScrollStart = 8;
    }
    return MENU_REDRAW;
}

static MENU_ITEM ScrollArrows[] = {
    { M_ICON_IMM, { { 605, 225, ALIGN_TOPLEFT, 0 } }, (void *) I_SArrowUp, Func_Scroll_Up },
    { M_ICON_IMM, { { 605, 255, ALIGN_TOPLEFT, 0 } }, (void *) I_SArrowD, Func_Scroll_Down },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static MENU_ITEM NoScrollArrows[] = { { 55, { { 0, 0, 0, 0 } }, NULL, NULL } };

static MENU_ITEM BackButtonTab[] = {
    { M_ICON_IMM, { { 170, 413, ALIGN_TOPLEFT, 0 } }, (void *) I_SButIn, Func_PlayNextGame },
    { M_ICON_IMM, { { 490, 413, ALIGN_TOPLEFT, 0 } }, (void *) I_SButIn, Func_Save },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_TEXT_IMM, { { 160, 419, ALIGN_TOPRIGHT, 0 } }, (void *) 1008, NULL },
    { M_TEXT_IMM, { { 480, 419, ALIGN_TOPRIGHT, 0 } }, (void *) 17, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_ICON_IMM, { { 60, 449, ALIGN_TOP, 0 } }, (void *) I_NTriangle, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static MENU_ITEM NoBackButtonTab[] = {
    { M_ICON_IMM, { { 170, 413, ALIGN_TOPLEFT, 0 } }, (void *) I_SButIn, Func_PlayNextGame },
    { M_ICON_IMM, { { 490, 413, ALIGN_TOPLEFT, 0 } }, (void *) I_SButIn, Func_Save },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_TEXT_IMM, { { 160, 419, ALIGN_TOPRIGHT, 0 } }, (void *) 1008, NULL },
    { M_TEXT_IMM, { { 480, 419, ALIGN_TOPRIGHT, 0 } }, (void *) 17, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_ICON_IMM, { { 60, 449, ALIGN_TOP, 0 } }, (void *) I_NTriangle, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static MENU_ITEM Cup32MenuTab[] = {
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, Var2, NULL },
    { M_TEXT_PTR_CPTR, { { 274, 10, ALIGN_RIGHT, 4 } }, PCVar1, NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, Var3, NULL },
    { M_TEXT_PTR_CPTR, { { 366, 10, ALIGN_LEFT, 4 } }, PCVar2, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_TEXT_PTR_CPTR, { { 64, 10, ALIGN_LEFT, 4 } }, PCVar3, NULL },
    { M_TEXT_PTR_CPTR, { { 576, 10, ALIGN_RIGHT, 4 } }, PCVar4, NULL },
    { M_TEXT_PTR_CPTR, { { 320, 10, ALIGN_CENTRE, 4 } }, PCVar5, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static MENU_ITEM Cup16MenuTab[] = {
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, Var2, NULL },
    { M_TEXT_PTR_CPTR, { { 274, 10, ALIGN_RIGHT, 4 } }, PCVar1, NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, Var3, NULL },
    { M_TEXT_PTR_CPTR, { { 366, 10, ALIGN_LEFT, 4 } }, PCVar2, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_TEXT_PTR_CPTR, { { 64, 10, ALIGN_LEFT, 4 } }, PCVar3, NULL },
    { M_TEXT_PTR_CPTR, { { 576, 10, ALIGN_RIGHT, 4 } }, PCVar4, NULL },
    { M_TEXT_PTR_CPTR, { { 320, 10, ALIGN_CENTRE, 4 } }, PCVar5, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

MENU_ITEM Menu_M_MN10[] = {
    { M_INIT, { { 0, 0, 0, 0 } }, Init_M_MN10, NULL },
    { M_BACKGROUND_IMM, { { 0, 0, 0, 0 } }, (void *) B_1Panel, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 3, NULL },
    { M_TEXT_PTR_CPTR, { { 320, 13, ALIGN_CENTRE, 0 } }, PCVar6, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_COMPLETE, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_TABLE_PTR, { { 0, 115, 8, 30 } }, &TablePtr2, NULL },
    { M_TABLE_PTR, { { 0, 0, 1, 0 } }, &TablePtr1, NULL },
    { M_END, { { 400, 566, ALIGN_CENTRE, 0 } }, NULL, Func_NoExit }
};
