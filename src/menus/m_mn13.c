// m_mn13.c -- the menu after a match: result, statistics, scorers and man of the match; it hands the result to the competition

#include "common.h"

extern short PitchType;
static short Func_Replay(HOTSPOT_ITEM *HS_Ptr);
static short Func_Reverse(HOTSPOT_ITEM *HS_Ptr);
static short Func_Done(HOTSPOT_ITEM *HS_Ptr);
static short Func_DoGoalScorerHome(short x, short y, short w, short h, short tabrows);
static short Func_DoGoalScorerAway(short x, short y, short w, short h, short tabrows);

static short ScorerCountHome;
static short ScorerCountAway;
static short MOM_award;

static MENU_ITEM ExhibitionMatch[];
static MENU_ITEM OtherMatch[];
static MENU_ITEM ManOfMatch[];

/*
================
Init_M_MN13

Fills the table of the menu after a match: the numbers of both teams, the scorers with their minutes, and the man of the match. Each scorer has one
line with all of their goals. It is put together from a copy of the goals, from which every goal that is done is taken out. A penalty is the
player's number + 100.
================
*/
void Init_M_MN13(void)
{
    short teamno;
    short i;
    short j;
    short goal;
    short scorer;
    short textpos;
    long stuff;
    short Total;    // our name
    static char String1[32][284];
    static char String2[32][284];
    static char String3[60];
    static char String4[60];
    static char DebugStr[8];
    static char GoalString[2][32][264];
    static GoalT TempGoalRecord;
    static short ScorerList[2][32];
    ExitGameInfoT *ExitGameInfo;
    TeamReturnT *Teams;

    ExitGameInfo = GetExitInfo();

    if (CompetitionFlag == COMPETITION_NONE) {
        EmployButton(BUTTON_CIRCLE, Func_Replay);
        EmployButton(BUTTON_TRIANGLE, Func_Done);
        EmployButton(BUTTON_SQUARE, Func_Reverse);
    } else {
        EmployButton(BUTTON_TRIANGLE, Func_Done);
    }

    TablePtr2 = ManOfMatch;

    if (CompetitionFlag == COMPETITION_NONE) {
        TablePtr1 = ExhibitionMatch;
        ScorerCountHome = 0;
        ScorerCountAway = 0;
    } else {
        TablePtr1 = OtherMatch;
        ScorerCountHome = 0;
        ScorerCountAway = 0;
    }

    for (teamno = 0; teamno < 2; teamno++) {
        Teams = &ExitGameInfo->TeamReturn[teamno];

        Var1[teamno] = Teams->Goals;
        Var2[teamno] = Teams->Attempts;
        Var3[teamno] = Teams->OnTarget;
        Var4[teamno] = Teams->Corners;
        Var5[teamno] = Teams->Fouls;
        Var6[teamno] = Teams->Yellow;
        Var7[teamno] = Teams->Red;
        Var8[teamno] = Teams->Posession;
        Var9[teamno] = Teams->PenGoals;
        Var10[teamno] = Teams->Offside;

        for (i = 0; i < 100; i++) {
            TempGoalRecord.Scorer[i] = Teams->GoalRecord.Scorer[i];
            TempGoalRecord.Minute[i] = Teams->GoalRecord.Minute[i];
        }

        for (i = 0; i < 32; i++) {
            ScorerList[teamno][i] = -1;
        }

        for (j = 0; j < 32; j++) {
            goal = 0;
            scorer = -1;
            textpos = 0;

            for (i = 0; i < 100; i++) {
                if (TempGoalRecord.Scorer[i] >= 0) {
                    if (goal < 16) {
                        if (goal == 0) {
                            scorer = TempGoalRecord.Scorer[i];
                            if (scorer > 100) {    // BUG: player 0 with a penalty is 100 and isn't caught here (LogRecord() has >= 100)
                                scorer -= 100;
                            }

                            ScorerList[teamno][j] = scorer;
                        }

                        if (scorer == TempGoalRecord.Scorer[i] || scorer == TempGoalRecord.Scorer[i] - 100) {
                            if (TempGoalRecord.Scorer[i] > 100) {
                                sprintf(DebugStr, "%d %s", TempGoalRecord.Minute[i], GetTextAddr(148));
                            } else {
                                sprintf(DebugStr, " %d", TempGoalRecord.Minute[i]);
                            }

                            if (textpos != 0) {
                                textpos--;
                                GoalString[teamno][j][textpos] = ',';
                                textpos++;
                            }

                            GoalString[teamno][j][textpos] = DebugStr[0];
                            textpos++;

                            if (DebugStr[0] != 0) {
                                GoalString[teamno][j][textpos] = DebugStr[1];
                                if (DebugStr[1] != 0) {
                                    textpos++;
                                    GoalString[teamno][j][textpos] = DebugStr[2];
                                    if (DebugStr[2] != 0) {
                                        textpos++;
                                        GoalString[teamno][j][textpos] = DebugStr[3];
                                        if (DebugStr[3] != 0) {
                                            textpos++;
                                            GoalString[teamno][j][textpos] = DebugStr[4];
                                            if (DebugStr[4] != 0) {
                                                textpos++;
                                                GoalString[teamno][j][textpos] = DebugStr[5];
                                                if (DebugStr[5] != 0) {
                                                    textpos++;
                                                    GoalString[teamno][j][textpos] = DebugStr[6];
                                                    if (DebugStr[6] != 0) {
                                                        textpos++;
                                                        GoalString[teamno][j][textpos] = DebugStr[7];
                                                        textpos++;
                                                    } else {
                                                        GoalString[teamno][j][textpos] = ' ';
                                                        textpos++;
                                                        GoalString[teamno][j][textpos] = 0;
                                                    }
                                                } else {
                                                    GoalString[teamno][j][textpos] = ' ';
                                                    textpos++;
                                                    GoalString[teamno][j][textpos] = 0;
                                                }
                                            } else {
                                                GoalString[teamno][j][textpos] = ' ';
                                                textpos++;
                                                GoalString[teamno][j][textpos] = 0;
                                            }
                                        } else {
                                            GoalString[teamno][j][textpos] = ' ';
                                            textpos++;
                                            GoalString[teamno][j][textpos] = 0;
                                        }
                                    } else {
                                        GoalString[teamno][j][textpos] = ' ';
                                        textpos++;
                                        GoalString[teamno][j][textpos] = 0;
                                    }
                                } else {
                                    GoalString[teamno][j][textpos] = ' ';
                                    textpos++;
                                    GoalString[teamno][j][textpos] = 0;
                                }
                            }

                            TempGoalRecord.Minute[i] = -1;
                            TempGoalRecord.Scorer[i] = -1;
                            goal++;
                        }
                    }
                }
            }
        }

        for (i = 0; i < 32; i++) {
            if (ScorerList[teamno][i] < 0) {
                if (teamno == 0) {
                    PCVar2[i] = (char *) GetTextAddr(-1);
                } else {
                    PCVar3[i] = (char *) GetTextAddr(-1);
                }
            } else {
                if (teamno == 0) {
                    if (ScorerList[teamno][i] < 16) {
                        sprintf(String1[i], "%s %s", KOTeamBuffer[teamno].Player[ScorerList[teamno][i]].Name, GoalString[teamno][i]);
                    } else {
                        sprintf(String1[i], "(O.G.) %s %s", KOTeamBuffer[teamno ^ 1].Player[ScorerList[teamno][i] - 16].Name, GoalString[teamno][i]);
                    }

                    ScorerCountHome++;
                    PCVar2[i] = String1[i];
                } else {
                    if (ScorerList[teamno][i] >= 16) {
                        sprintf(String2[i], "%s %s", KOTeamBuffer[teamno].Player[ScorerList[teamno][i] - 16].Name, GoalString[teamno][i]);
                    } else {
                        sprintf(String2[i], "(O.G.) %s %s", KOTeamBuffer[teamno ^ 1].Player[ScorerList[teamno][i]].Name, GoalString[teamno][i]);
                    }

                    ScorerCountAway++;
                    PCVar3[i] = String2[i];
                }
            }
        }
    }

    MOM_award = Teams->MOM;

    if (MOM_award < 16) {
        sprintf(String3, "%s %s", KOTeamBuffer[0].Player[MOM_award].Name, "*");
        PCVar4[0] = String3;
        PCVar4[1] = (char *) GetTextAddr(-1);
    } else {
        sprintf(String3, "%s %s", KOTeamBuffer[1].Player[MOM_award - 16].Name, "*");
        PCVar4[0] = (char *) GetTextAddr(-1);
        PCVar4[1] = String3;
    }

    if (Var8[0] == Var8[1]) {
        Var8[0] = 50;
        Var8[1] = 50;
    } else {
        Total = Var8[0];
        Total += Var8[1];

        stuff = Var8[0] * 100;
        stuff /= Total;

        Var8[0] = stuff;

        Var8[1] = 100 - Var8[0];
    }

    PCVar1[0] = KOTeamBuffer[0].Name;
    PCVar1[1] = KOTeamBuffer[1].Name;
}

/*
================
Func_Replay

Plays the same match again. What was left to chance (toss, referee, pitch) is drawn again.
================
*/
static short Func_Replay(HOTSPOT_ITEM *HS_Ptr)
{
    EnterGameInfoT *Enter;

    Enter = GetEnterInfo();

    if (KOTeam[0] >= TEAM_DESIGNER) {
        LogRecord(0);
    }

    if (KOTeam[1] >= TEAM_DESIGNER) {
        LogRecord(1);
    }

    MenuOption = MENU_A_MN3;
    Toss = rand() % 100;
    Toss &= 1;

    if (RandomRef) {
        CurrentReferee = rand() % 32;
        Enter->PlayOptions.RefereeStats.Patience = RefereeStats[CurrentReferee].Vision;    // BUG: should be Patience
        Enter->PlayOptions.RefereeStats.Vision = RefereeStats[CurrentReferee].Vision;
        Enter->PlayOptions.RefereeStats.Aggression = RefereeStats[CurrentReferee].Aggression;
        Enter->PlayOptions.RefereeStats.Bias = RefereeStats[CurrentReferee].Bias;
    }

    if (PitchOption == 4) {
        PitchType = rand() % 8;

        if (PitchType >= 4) {
            PitchType = 0;
        }

        Enter->PlayOptions.PitchCondition = PitchConditionTable[PitchType];
        Enter->PlayOptions.PitchSurface = PitchSurfaceTable[PitchType];
        Enter->PlayOptions.Slippery = SlipperyTable[PitchType];
    }

    return MENU_EXIT;
}

/*
================
Func_Reverse

Plays the match again with the home side changed
================
*/
static short Func_Reverse(HOTSPOT_ITEM *HS_Ptr)
{
    ReverseGame();
    return MENU_EXIT;
}

/*
================
ReverseGame

Makes the guests the home team and starts the match again: teams, tactics, keepers and controls change places. Toss, referee and pitch are chosen as
for a new match.
================
*/
void ReverseGame(void)
{
    EnterGameInfoT *Enter;
    short temp;    // our name

    Enter = GetEnterInfo();

    if (KOTeam[0] >= TEAM_DESIGNER) {
        LogRecord(0);
    }

    if (KOTeam[1] >= TEAM_DESIGNER) {
        LogRecord(1);
    }

    MenuOption = MENU_A_MN3;

    temp = KOTeam[0];
    KOTeam[0] = KOTeam[1];
    KOTeam[1] = temp;

    temp = Tactic[0];
    Tactic[0] = Tactic[1];
    Tactic[1] = temp;

    temp = KeeperSkill[0];
    KeeperSkill[0] = KeeperSkill[1];
    KeeperSkill[1] = temp;

    temp = HumanControlMethod[0];
    HumanControlMethod[0] = HumanControlMethod[1];
    HumanControlMethod[1] = temp;

    Enter->PlayOptions.HumanControl[0] = HumanControlMethod[0];
    Enter->PlayOptions.HumanControl[1] = HumanControlMethod[1];

    temp = BallControl[0];
    BallControl[0] = BallControl[1];
    BallControl[1] = temp;

    temp = Enter->PlayOptions.BallControl[0];
    Enter->PlayOptions.BallControl[0] = Enter->PlayOptions.BallControl[1];
    Enter->PlayOptions.BallControl[1] = temp;

    KitPush(KOTeam[0], KOTeam[1]);

    Enter->TeamInfo[0].TacticNumber = Tactic[0];
    Enter->TeamInfo[1].TacticNumber = Tactic[1];

    memcpy(&KOBuffer, &KOTeamBuffer[0], sizeof(Dstruct));
    memcpy(&KOTeamBuffer[0], &KOTeamBuffer[1], sizeof(Dstruct));
    memcpy(&KOTeamBuffer[1], &KOBuffer, sizeof(Dstruct));

    TeamPush();

    memcpy(Enter->TeamInfo[0].TacticBuffer, KOTeamBuffer[0].TacticBuffer, sizeof(Enter->TeamInfo[0].TacticBuffer));
    memcpy(Enter->TeamInfo[1].TacticBuffer, KOTeamBuffer[1].TacticBuffer, sizeof(Enter->TeamInfo[1].TacticBuffer));

    if (Tactic[0] == 7) {
        NewTacticCreation(0, 0, 100, 100, 50, 0, -1);
    } else {
        NewTacticCreation(0, Tactic[0], 100, 100, 50, 0, -1);
    }

    if (Tactic[1] == 7) {
        NewTacticCreation(1, 0, 100, 100, 50, 0, -1);
    } else {
        NewTacticCreation(1, Tactic[1], 100, 100, 50, 0, -1);
    }

    Toss = rand() % 100;
    Toss &= 1;

    if (RandomRef) {
        CurrentReferee = rand() % 32;
        Enter->PlayOptions.RefereeStats.Patience = RefereeStats[CurrentReferee].Vision;    // BUG: should be Patience
        Enter->PlayOptions.RefereeStats.Vision = RefereeStats[CurrentReferee].Vision;
        Enter->PlayOptions.RefereeStats.Aggression = RefereeStats[CurrentReferee].Aggression;
        Enter->PlayOptions.RefereeStats.Bias = RefereeStats[CurrentReferee].Bias;
    }

    if (KOTeam[0] >= TEAM_DESIGNER) {
        PitchType = 5;
        Enter->LookOptions.Ball = DesignerTeamTable[KOTeam[0] - TEAM_DESIGNER].StadiumInfo.Ball;
        Enter->LookOptions.Goal = DesignerTeamTable[KOTeam[0] - TEAM_DESIGNER].StadiumInfo.Goal;

        Enter->LookOptions.Pitch = DesignerTeamTable[KOTeam[0] - TEAM_DESIGNER].StadiumInfo.Pitch;

        Enter->PlayOptions.PitchCondition = DesignerTeamTable[KOTeam[0] - TEAM_DESIGNER].StadiumInfo.Bounce * 42 + 340;
        Enter->PlayOptions.PitchCondition /= 1000.0f;
        Enter->PlayOptions.PitchSurface = (10 - DesignerTeamTable[KOTeam[0] - TEAM_DESIGNER].StadiumInfo.Roll) * 3 + 967;
        Enter->PlayOptions.PitchSurface /= 1000.0f;
        Enter->PlayOptions.Slippery = 0;
        Enter->PlayOptions.Crowd = DesignerTeamTable[KOTeam[0] - TEAM_DESIGNER].StadiumInfo.Crowd + 1;
        Enter->PlayOptions.Mix = DesignerTeamTable[KOTeam[0] - TEAM_DESIGNER].StadiumInfo.Mix;
    } else {
        if (PitchOption == 4) {
            PitchType = rand() % 8;

            if (PitchType >= 4) {
                PitchType = 0;
            }

            Enter->PlayOptions.PitchCondition = PitchConditionTable[PitchType];
            Enter->PlayOptions.PitchSurface = PitchSurfaceTable[PitchType];
            Enter->PlayOptions.Slippery = SlipperyTable[PitchType];
        }

        if (BallType == 12) {
            Enter->LookOptions.Ball = rand() % 10;
        }
    }
}

/*
================
Func_Done

Leaves the menu. In a competition the result goes to its league or cup and the next menu shows the table or the draw; a drawn cup match can be
played again with the home side changed.
================
*/
static short Func_Done(HOTSPOT_ITEM *HS_Ptr)
{
    short slot;
    short TempRound;
    short slot2;
    EnterGameInfoT *Info;

    Info = GetEnterInfo();

    if (KOTeam[0] >= TEAM_DESIGNER) {
        LogRecord(0);
    }

    if (KOTeam[1] >= TEAM_DESIGNER) {
        LogRecord(1);
    }

    if (CompetitionFlag == COMPETITION_NONE) {
        MenuOption = MENU_A_MN1;
    } else if (CompetitionFlag == COMPETITION_LEAGUE) {
        slot = GetNextFixtureSlot_League(&LeagueDesigner);
        UpdateLeague(&LeagueDesigner, Var1[0], Var1[1], slot);
        MenuOption = MENU_M_MN25;
    } else if (CompetitionFlag == COMPETITION_CUP) {
        if (gamegoals[0] == gamegoals[1] && Info->PlayOptions.Replay == ON) {
            ReverseGame();
        } else {
            GetNextFixtureRoundSlot_Cup(&CupDesigner, &TempRound, &slot);

            if (pen_gamegoals[0] > 0 || pen_gamegoals[1] > 0) {
                if (pen_gamegoals[0] > pen_gamegoals[1]) {
                    SetPenWinner_Cup(&CupDesigner, TempRound, slot, 1);
                } else {
                    SetPenWinner_Cup(&CupDesigner, TempRound, slot, 2);
                }
            }

            UpdateCup(&CupDesigner, Var1[0], Var1[1], TempRound, slot);

            if (GetNoOfTeamsInRound(TempRound) > 8) {
                MenuOption = MENU_M_MN10;
            } else {
                MenuOption = MENU_M_MN28;
            }
        }
    } else if (CompetitionFlag == COMPETITION_WORLDCUP) {
        slot2 = IsThereAFixture_WorldCup(&WorldCupDesigner);
        if (IsGameKnockOut_WC(&WorldCupDesigner, slot2) == 1) {
            GetNextFixtureRoundSlot_Cup(GetCupFromFixture_WorldCup(&WorldCupDesigner, slot2), &TempRound, &slot);
            if (GetNoOfTeamsInRound(TempRound) > 8) {
                MenuOption = MENU_M_MN10;
            } else {
                MenuOption = MENU_M_MN28;
            }

            if (pen_gamegoals[0] > 0 || pen_gamegoals[1] > 0) {
                if (pen_gamegoals[0] > pen_gamegoals[1]) {
                    SetPenWinner_Cup(&WorldCupDesigner.WorldCupKnockOut, TempRound, slot, 1);
                } else {
                    SetPenWinner_Cup(&WorldCupDesigner.WorldCupKnockOut, TempRound, slot, 2);
                }
            }

            UpdateCup(GetCupFromFixture_WorldCup(&WorldCupDesigner, slot2), Var1[0], Var1[1], TempRound, slot);
        } else {
            slot = GetNextFixtureSlot_League(GetGroupFromFixture_WorldCup(&WorldCupDesigner, slot2));
            UpdateLeague(GetGroupFromFixture_WorldCup(&WorldCupDesigner, slot2), Var1[0], Var1[1], slot);
            MenuOption = MENU_M_MN25;
        }

        WorldCupDesigner.WorldCupFixtures[slot2].Played = 1;
    } else if (CompetitionFlag == COMPETITION_QUALIFIER) {
        slot2 = IsThereAFixture_WCQ_Euro(&WCQ_European);
        if (IsGameKnockOut_EWCQ(&WCQ_European, slot2) == 1) {
            GetNextFixtureRoundSlot_Cup(GetNextPlayoffPtr(&WCQ_European), &TempRound, &slot);
            MenuOption = MENU_M_MN28;

            UpdateCup(GetNextPlayoffPtr(&WCQ_European), Var1[0], Var1[1], TempRound, slot);
        } else {
            slot = GetNextFixtureSlot_League(GetGroupFromFixture_WCQ_Euro(&WCQ_European, slot2));
            UpdateLeague(GetGroupFromFixture_WCQ_Euro(&WCQ_European, slot2), Var1[0], Var1[1], slot);
            MenuOption = MENU_M_MN25;
        }

        WCQ_European.Fixtures[slot2].Played = 1;
    } else {
        ExitPrintf("CompetitionFlag has not got case in done " __FILE__);
    }

    return MENU_EXIT;
}

/*
================
Func_DoGoalScorerHome

Draws the lines of the home team's scorers. The result is the number of text lines, because a long one is broken.
================
*/
static short Func_DoGoalScorerHome(short x, short y, short w, short h, short tabrows)
{
    short i;
    long lines;

    lines = 0;

    for (i = 0; i < ScorerCountHome; i++) {
        lines += XDoTextAddr(x, y + lines * h, PCVar2[i], ALIGN_TOPLEFT, w, h);
    }

    return lines;
}

/*
================
Func_DoGoalScorerAway

The same for the guests
================
*/
static short Func_DoGoalScorerAway(short x, short y, short w, short h, short tabrows)
{
    short i;
    long lines;

    lines = 0;

    for (i = 0; i < ScorerCountAway; i++) {
        lines += XDoTextAddr(x, y + lines * h, PCVar3[i], ALIGN_TOPLEFT, w, h);
    }

    return lines;
}

static MENU_ITEM ExhibitionMatch[] = {
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_ICON_IMM, { { 65, 449, ALIGN_TOP, 0 } }, (void *) I_NTriangle, NULL },
    { M_ICON_IMM, { { 205, 449, ALIGN_TOP, 0 } }, (void *) I_NCircle, NULL },
    { M_ICON_IMM, { { 435, 449, ALIGN_TOP, 0 } }, (void *) I_NSquare, NULL },
    { M_TEXT_IMM, { { 90, 463, ALIGN_TOPLEFT, 0 } }, (void *) 75, NULL },
    { M_TEXT_IMM, { { 230, 463, ALIGN_TOPLEFT, 0 } }, (void *) 82, NULL },
    { M_TEXT_IMM, { { 460, 463, ALIGN_TOPLEFT, 0 } }, (void *) 233, NULL },
    { M_END, { { 400, 566, ALIGN_CENTRE, 0 } }, NULL, Func_NoExit }
};

static MENU_ITEM OtherMatch[] = {
    { M_ICON_IMM, { { 60, 449, ALIGN_TOP, 0 } }, (void *) I_NTriangle, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_END, { { 400, 566, ALIGN_CENTRE, 0 } }, NULL, Func_NoExit }
};

static MENU_ITEM ManOfMatch[] = {
    { M_TEXT_IMM, { { 320, 395, ALIGN_CENTRE, 0 } }, (void *) 147, NULL },
    { M_TEXT_PTR_CPTR, { { 143, 395, ALIGN_CENTRE, 0 } }, PCVar4, NULL },
    { M_TEXT_PTR_CPTR, { { 503, 395, ALIGN_CENTRE, 0 } }, &PCVar4[1], NULL },
    { M_END, { { 400, 566, ALIGN_CENTRE, 0 } }, NULL, Func_NoExit }
};

MENU_ITEM Menu_M_MN13[] = {
    { M_INIT, { { 0, 0, 0, 0 } }, Init_M_MN13, NULL },
    { M_BACKGROUND_IMM, { { 0, 0, 0, 0 } }, (void *) B_After_Match, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 3, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 3, NULL },
    { M_TEXT_IMM, { { 320, 13, ALIGN_CENTRE, 0 } }, (void *) 152, NULL },
    { M_TEXT_PTR_CPTR, { { 290, 13, ALIGN_RIGHT, 0 } }, PCVar1, NULL },
    { M_TEXT_PTR_CPTR, { { 350, 13, ALIGN_LEFT, 0 } }, &PCVar1[1], NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_COMPLETE, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_Yellow, NULL },
    { M_TEXT_IMM, { { 320, 103, ALIGN_CENTRE, 0 } }, (void *) 60, NULL },
    { M_TEXT_IMM, { { 320, 136, ALIGN_CENTRE, 0 } }, (void *) 61, NULL },
    { M_TEXT_IMM, { { 320, 169, ALIGN_CENTRE, 0 } }, (void *) 62, NULL },
    { M_TEXT_IMM, { { 320, 202, ALIGN_CENTRE, 0 } }, (void *) 63, NULL },
    { M_TEXT_IMM, { { 320, 235, ALIGN_CENTRE, 0 } }, (void *) 64, NULL },
    { M_TEXT_IMM, { { 320, 268, ALIGN_CENTRE, 0 } }, (void *) 65, NULL },
    { M_TEXT_IMM, { { 320, 301, ALIGN_CENTRE, 0 } }, (void *) 66, NULL },
    { M_TEXT_IMM, { { 320, 334, ALIGN_CENTRE, 0 } }, (void *) 74, NULL },
    { M_TEXT_IMM, { { 320, 367, ALIGN_CENTRE, 0 } }, (void *) 67, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_NUMBER_SPTR, { { 225, 103, ALIGN_LEFT, 2 } }, Var1, NULL },
    { M_NUMBER_SPTR, { { 225, 136, ALIGN_LEFT, 2 } }, Var2, NULL },
    { M_NUMBER_SPTR, { { 225, 169, ALIGN_LEFT, 2 } }, Var3, NULL },
    { M_NUMBER_SPTR, { { 225, 202, ALIGN_LEFT, 2 } }, Var4, NULL },
    { M_NUMBER_SPTR, { { 225, 235, ALIGN_LEFT, 2 } }, Var5, NULL },
    { M_NUMBER_SPTR, { { 225, 268, ALIGN_LEFT, 2 } }, Var6, NULL },
    { M_NUMBER_SPTR, { { 225, 301, ALIGN_LEFT, 2 } }, Var7, NULL },
    { M_NUMBER_SPTR, { { 225, 334, ALIGN_LEFT, 2 } }, Var10, NULL },
    { M_NUMBER_SPTR, { { 225, 367, ALIGN_LEFT, 2 } }, Var8, NULL },
    { M_NUMBER_SPTR, { { 415, 103, ALIGN_RIGHT, 2 } }, &Var1[1], NULL },
    { M_NUMBER_SPTR, { { 415, 136, ALIGN_RIGHT, 2 } }, &Var2[1], NULL },
    { M_NUMBER_SPTR, { { 415, 169, ALIGN_RIGHT, 2 } }, &Var3[1], NULL },
    { M_NUMBER_SPTR, { { 415, 202, ALIGN_RIGHT, 2 } }, &Var4[1], NULL },
    { M_NUMBER_SPTR, { { 415, 235, ALIGN_RIGHT, 2 } }, &Var5[1], NULL },
    { M_NUMBER_SPTR, { { 415, 268, ALIGN_RIGHT, 2 } }, &Var6[1], NULL },
    { M_NUMBER_SPTR, { { 415, 301, ALIGN_RIGHT, 2 } }, &Var7[1], NULL },
    { M_NUMBER_SPTR, { { 415, 334, ALIGN_RIGHT, 2 } }, &Var10[1], NULL },
    { M_NUMBER_SPTR, { { 415, 367, ALIGN_RIGHT, 2 } }, &Var8[1], NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_SPECIAL, { { 65, 80, 156, 22 } }, Func_DoGoalScorerHome, NULL },
    { M_SPECIAL, { { 423, 80, 160, 22 } }, Func_DoGoalScorerAway, NULL },
    { M_TABLE_PTR, { { 0, 0, 1, 0 } }, &TablePtr1, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_TABLE_PTR, { { 0, 0, 1, 0 } }, &TablePtr2, NULL },
    { M_END, { { 400, 566, ALIGN_CENTRE, 0 } }, NULL, Func_NoExit }
};
