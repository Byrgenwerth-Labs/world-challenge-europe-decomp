// league.c -- a league: its rules, its fixtures and its table. The World Cup's groups and the qualifiers are leagues as well

#include "common.h"

static LeagueFixturesT *TempFixtureList;

/*
================
LeagueSetup

Makes a league of up to 18 teams ready for its teams, with a free place for each of them, the list of its fixtures and an empty table. A sort rule
says what decides between teams with as many points: see WhoIsBetterAfterSortRule(). LeagueSetupOptions() has the rest of the rules.
================
*/
void LeagueSetup(LeagueDataT *LeaguePtr, short NoOfTeams, short NoOfLegs, short PointsForWin, short SortRule1, short SortRule2, short SortRule3,
        short Subs, short PitchType, short Duration, char *CompName)
{
    short NoOfFixtures;    // our name

    if (!LeaguePtr) {
        ExitPrintf("Invalid Pointer in LeagueSetUp()" __FILE__);
    }

    // BUG: NoOfLegs counts twice, so the list gets too long. Its end stays empty, and everybody stops at the first empty fixture
    NoOfFixtures = (NoOfTeams - 1) * NoOfTeams / 2 * NoOfLegs * NoOfLegs;
    LeaguePtr->LeagueRules.NoOfFixtures = NoOfFixtures;
    AllocateMemory(&LeaguePtr->LeagueFixtures, NoOfFixtures * sizeof(LeagueFixturesT), MEMORY_MANUAL_NO_MOVE);

    ClearLeagueStructs(LeaguePtr);

    if (NoOfTeams < 1 || NoOfTeams > 18) {
        ExitPrintf("Invalid Number Of Teams %d, CompLib\\League.c LeagueSetup", NoOfTeams);
    } else {
        LeaguePtr->LeagueRules.NoOfTeams = NoOfTeams;
    }

    if (NoOfLegs < 1 || NoOfLegs > 6) {
        ExitPrintf("Invalid Number Of Legs %d, CompLib\\League.c LeagueSetup", NoOfLegs);
    } else {
        LeaguePtr->LeagueRules.NoOfLegs = NoOfLegs;
    }

    if (PointsForWin < 1 || PointsForWin > 3) {
        ExitPrintf("Invalid Number Of Legs %d, CompLib\\League.c LeagueSetup", PointsForWin);
    } else {
        LeaguePtr->LeagueRules.PointsForWin = PointsForWin;
    }

    if (SortRule1 < 0 || SortRule1 > 2) {
        ExitPrintf("Invalid Rule1 %d, CompLib\\League.c LeagueSetup", SortRule1);
    } else {
        LeaguePtr->LeagueRules.SortRule1 = SortRule1;
    }

    if (SortRule2 < 0 || SortRule2 > 2) {
        ExitPrintf("Invalid Rule2 %d, CompLib\\League.c LeagueSetup", SortRule2);
    } else {
        LeaguePtr->LeagueRules.SortRule2 = SortRule2;
    }

    if (SortRule3 < 0 || SortRule3 > 2) {
        ExitPrintf("Invalid Rule3 %d, CompLib\\League.c LeagueSetup", SortRule3);
    } else {
        LeaguePtr->LeagueRules.SortRule3 = SortRule3;
    }

    if (Subs != 3 && Subs != 5) {
        ExitPrintf("Invalid Subs %d, CompLib\\League.c LeagueSetup", Subs);
    } else {
        LeaguePtr->LeagueRules.Subs = Subs;
    }

    if (PitchType < 0 || PitchType > 4) {
        ExitPrintf("Invalid Number In PitchType:%d CompLib\\League.c LeagueSetup", PitchType);
    } else {
        LeaguePtr->LeagueRules.PitchType = PitchType;
    }

    if (Duration < 0 || Duration > 3) {
        ExitPrintf("Invalid Number In Duration:%d CompLib\\League.c LeagueSetup", Duration);
    } else {
        LeaguePtr->LeagueRules.Duration = Duration;
    }

    sprintf(LeaguePtr->LeagueName, "%s", CompName);

    SetupFixtureList(LeaguePtr);
    SetupPositions(LeaguePtr);
}

/*
================
LeagueSetupOptions

How the matches of a league are played. Ref is the referee, or 32 for another one in each match.
================
*/
void LeagueSetupOptions(LeagueDataT *LeaguePtr, short Ref, short Ball, short Speed, short Wind, short TimeOfDay, short ProfFoul, short Pushing,
        short BackPass, short Offside)
{
    if (!LeaguePtr) {
        ExitPrintf("Invalid Pointer in LeagueSetupOptions()" __FILE__);
    }

    if (Ref < 0 || Ref > 32) {
        ExitPrintf("Invalid Referee %d, Complib\\League.c CupSetupOptions", Ref);
    } else {
        LeaguePtr->LeagueRules.Ref = Ref;
    }

    if (Ball < 0 || (Ball > 10 && Ball != 12)) {
        ExitPrintf("Invalid BallType %d, Complib\\League.c LeagueSetupOptions", Ball);
    } else {
        LeaguePtr->LeagueRules.BallStyle = Ball;
    }

    if (Speed < 0 || Speed > 3) {
        ExitPrintf("Invalid GameSpeed %d, Complib\\League.c LeagueSetupOptions", Speed);
    } else {
        LeaguePtr->LeagueRules.Speed = Speed;
    }

    if (Wind < 0 || Wind > 4) {
        ExitPrintf("Invalid Wind %d, Complib\\Leagues.c LeagueSetupOptions", Wind);
    } else {
        LeaguePtr->LeagueRules.Wind = Wind;
    }

    if (TimeOfDay < 0 || TimeOfDay > 3) {
        ExitPrintf("Invalid TimeOfDay %d, Complib\\Leagues.c LeagueSetupOptions", TimeOfDay);
    } else {
        LeaguePtr->LeagueRules.TimeOfDay = 0;
    }

    if (ProfFoul < 0 || ProfFoul > 1) {
        ExitPrintf("Invalid ProfFoul %d, Complib\\Leagues.c LeagueSetupOptions", ProfFoul);
    } else {
        LeaguePtr->LeagueRules.ProfFoul = ProfFoul;
    }

    if (Pushing < 0 || Pushing > 1) {
        ExitPrintf("Invalid Pushing %d, Complib\\Leagues.c LeagueSetupOptions", Pushing);
    } else {
        LeaguePtr->LeagueRules.Pushing = Pushing;
    }

    if (BackPass < 0 || BackPass > 1) {
        ExitPrintf("Invalid Pushing %d, Complib\\Leagues.c LeagueSetupOptions", BackPass);
    } else {
        LeaguePtr->LeagueRules.BackPass = BackPass;
    }

    if (Offside < 0 || Offside > 1) {
        ExitPrintf("Invalid Offside %d, Complib\\Leagues.c LeagueSetupOptions", Offside);
    } else {
        LeaguePtr->LeagueRules.Offside = Offside;
    }
}

/*
================
CutDownTempList

Takes the entry Temp out of the list of the fixtures that have no place yet. Amount is how many are left
================
*/
void CutDownTempList(short Temp, short Amount)
{
    short i;

    TempFixtureList[Temp].HomeTeamId = -1;
    TempFixtureList[Temp].AwayTeamId = -1;

    for (i = Temp; i < Amount; i++) {
        TempFixtureList[i].HomeTeamId = TempFixtureList[i + 1].HomeTeamId;
        TempFixtureList[i].AwayTeamId = TempFixtureList[i + 1].AwayTeamId;
    }
}

/*
================
SetupFixtureList

Makes the list of the league's fixtures: everybody plays everybody once in each leg. All pairs come into TempFixtureList[] first and move to the
real list round by round. The first pair that is left opens a round; then each team that isn't in it yet gets the first of its pairs whose other
team isn't in it either.
================
*/
void SetupFixtureList(LeagueDataT *LeaguePtr)
{
    short team;
    short home_team;
    short away_team;
    short team_counter;
    short fixture_counter;
    short counter;
    short leg_counter;
    short AmountInTemp;
    short Team;
    short Temp;
    short Flag;
    short Flag2;
    short Flag3;
    short Opponent;
    short i;
    short j;

    if (!LeaguePtr) {
        ExitPrintf("Invalid Pointer in SetUpFixtureList()" __FILE__);
    }

    AllocateMemory(&TempFixtureList, LeaguePtr->LeagueRules.NoOfFixtures * sizeof(LeagueFixturesT), MEMORY_MANUAL_NO_MOVE);

    for (leg_counter = 0, fixture_counter = 0; leg_counter < LeaguePtr->LeagueRules.NoOfLegs; leg_counter++) {
        // guess: NoOfLegs was tested here, that much is proven. What the two arms did isn't, for nothing reads it: Flag and Flag2 only stand for it
        if (LeaguePtr->LeagueRules.NoOfLegs) {
            Flag = 1;
        } else {
            Flag2 = 1;
        }

        for (team = 0; team < GetNumOfTeams_League(LeaguePtr); team++) {
            for (team_counter = 1; team + team_counter < LeaguePtr->LeagueRules.NoOfTeams; team_counter++) {
                // every second leg is the one before the other way round. A last one that has no second is left to chance
                if (leg_counter % 2 == 0 && LeaguePtr->LeagueRules.NoOfLegs - 1 == leg_counter) {
                    if (rand() % 2 == 0) {
                        home_team = team;
                        away_team = team + team_counter;
                    } else {
                        home_team = team + team_counter;
                        away_team = team;
                    }
                } else if (leg_counter % 2 == 0) {
                    home_team = team;
                    away_team = team + team_counter;
                } else {
                    home_team = team + team_counter;
                    away_team = team;
                }

                if (fixture_counter >= LeaguePtr->LeagueRules.NoOfFixtures || fixture_counter < 0) {
                    ExitPrintf("Invalid Index into TempFixtureList[] %d, Complib\\League.c SetupFixtureList", fixture_counter);
                }

                TempFixtureList[fixture_counter].HomeTeamId = home_team;
                TempFixtureList[fixture_counter].AwayTeamId = away_team;

                fixture_counter++;
            }
        }
    }

    counter = 0;
    // guess: something was divided by the number of the teams here, that much is proven. What it was isn't, for nothing reads the result
    Temp = fixture_counter / LeaguePtr->LeagueRules.NoOfTeams;
    AmountInTemp = fixture_counter;

    do {
        if (counter >= LeaguePtr->LeagueRules.NoOfFixtures || counter < 0) {
            ExitPrintf("Invalid Index into LeaguePtr->LeagueFixtures[] %d, Complib\\League.c SetupFixtureList", fixture_counter);
        }

        LeaguePtr->LeagueFixtures[counter].HomeTeamId = TempFixtureList[0].HomeTeamId;
        LeaguePtr->LeagueFixtures[counter].AwayTeamId = TempFixtureList[0].AwayTeamId;

        counter++;
        Temp = 1;
        AmountInTemp--;
        CutDownTempList(0, AmountInTemp);

        for (Team = 0; Team < LeaguePtr->LeagueRules.NoOfTeams; Team++) {
            Flag = 1;
            for (i = counter - Temp; i < counter; i++) {
                if (Team == LeaguePtr->LeagueFixtures[i].HomeTeamId || Team == LeaguePtr->LeagueFixtures[i].AwayTeamId) {
                    Flag = 0;
                    break;
                }
            }

            if (Flag == 1) {
                Flag2 = 0;
                for (i = 0; i < AmountInTemp; i++) {
                    if (Team == TempFixtureList[i].HomeTeamId || Team == TempFixtureList[i].AwayTeamId) {
                        if (Team == TempFixtureList[i].HomeTeamId) {
                            Opponent = TempFixtureList[i].AwayTeamId;
                        } else {
                            Opponent = TempFixtureList[i].HomeTeamId;
                        }

                        for (j = counter - Temp; j < counter; j++) {
                            if (Opponent != LeaguePtr->LeagueFixtures[j].HomeTeamId && Opponent != LeaguePtr->LeagueFixtures[j].AwayTeamId) {
                                Flag3 = 1;
                            } else {
                                Flag3 = 0;
                                break;
                            }
                        }

                        if (Flag3 == 1) {
                            if (counter >= LeaguePtr->LeagueRules.NoOfFixtures || counter < 0) {
                                ExitPrintf("Invalid Index into LeaguePtr->LeagueFixtures[] %d, Complib\\League.c SetupFixtureList", fixture_counter);
                            }

                            LeaguePtr->LeagueFixtures[counter].HomeTeamId = TempFixtureList[i].HomeTeamId;
                            LeaguePtr->LeagueFixtures[counter].AwayTeamId = TempFixtureList[i].AwayTeamId;

                            counter++;
                            Temp++;
                            AmountInTemp--;
                            CutDownTempList(i, AmountInTemp);
                            break;
                        }
                    }

                    // Flag2 is still 0 here: a fixture that was found has left the loop already
                    if (Flag2 == 1) {
                        break;
                    }
                }
            }
        }
    } while (counter < fixture_counter);

    FreeMemory(&TempFixtureList);
}

/*
================
SetupPositions

Gives the teams the positions 1 to NoOfTeams in the table, in the order in which they stand in TeamInfo[]
================
*/
void SetupPositions(LeagueDataT *LeaguePtr)
{
    short i;

    if (!LeaguePtr) {
        ExitPrintf("Invalid Pointer in SetupPositions()" __FILE__);
    }

    for (i = 0; i < GetNumOfTeams_League(LeaguePtr); i++) {
        if (i < 0 || i > 17) {
            ExitPrintf("Invalid Index into LeaguePtr->TeamInfo[] %d, Complib\\League.c SetupPosition", i);
        }

        LeaguePtr->TeamInfo[i].Pos = i + 1;
    }
}

/*
================
EnterTeamIntoLeague

Puts a team, given by its number in TeamNameTable[], on the first free place. FALSE when the league is full
================
*/
short EnterTeamIntoLeague(LeagueDataT *LeaguePtr, short Team, short Control)
{
    short i;

    if (!LeaguePtr) {
        ExitPrintf("Invalid Pointer in EnterTeamIntoLeague()" __FILE__);
    }

    for (i = 0; i < GetNumOfTeams_League(LeaguePtr); i++) {
        if (LeaguePtr->TeamInfo[i].TeamNo == TEAM_NONE) {
            if (i < 0 || i > 17) {
                ExitPrintf("Invalid Index into LeaguePtr->TeamInfo[] %d, Complib\\League.c EnterTeamIntoLeague", i);
            }

            LeaguePtr->TeamInfo[i].TeamNo = Team;
            LeaguePtr->TeamInfo[i].Control = Control;
            LeaguePtr->TeamInfo[i].Tactic = TeamNameTable[Team].Tactic;
            return TRUE;
        }
    }

    return FALSE;
}

/*
================
ClearLeagueStructs

Frees the places of all teams, forgets the results, and marks the rules as not set
================
*/
void ClearLeagueStructs(LeagueDataT *LeaguePtr)
{
    short i;

    if (!LeaguePtr) {
        ExitPrintf("Invalid Pointer in ClearLeagueStructs()" __FILE__);
    }

    for (i = 0; i < 18; i++) {
        LeaguePtr->TeamInfo[i].TeamNo = TEAM_NONE;
        LeaguePtr->TeamInfo[i].Pos = 0;
        LeaguePtr->TeamInfo[i].Pld = 0;
        LeaguePtr->TeamInfo[i].Won = 0;
        LeaguePtr->TeamInfo[i].Drawn = 0;
        LeaguePtr->TeamInfo[i].Lost = 0;
        LeaguePtr->TeamInfo[i].For = 0;
        LeaguePtr->TeamInfo[i].Against = 0;
        LeaguePtr->TeamInfo[i].Points = 0;
        LeaguePtr->TeamInfo[i].Marker = 0;
        LeaguePtr->TeamInfo[i].Tactic = 0;
        memset(LeaguePtr->TeamInfo[i].Celebration, 0, sizeof(LeaguePtr->TeamInfo[i].Celebration) - 1);
        memset(LeaguePtr->TeamInfo[i].Anthem, 0, sizeof(LeaguePtr->TeamInfo[i].Anthem) - 1);
    }

    LeaguePtr->LeagueRules.NoOfTeams = 0;
    LeaguePtr->LeagueRules.NoOfLegs = -1;
    LeaguePtr->LeagueRules.PointsForWin = -1;
    LeaguePtr->LeagueRules.SortRule1 = -1;
    LeaguePtr->LeagueRules.SortRule2 = -1;
    LeaguePtr->LeagueRules.SortRule3 = -1;

    for (i = 0; i < LeaguePtr->LeagueRules.NoOfFixtures; i++) {
        LeaguePtr->LeagueFixtures[i].HomeTeamId = -1;
        LeaguePtr->LeagueFixtures[i].AwayTeamId = -1;
        LeaguePtr->LeagueFixtures[i].HomeScore = -1;
        LeaguePtr->LeagueFixtures[i].AwayScore = -1;
    }
}

/*
================
GetTeamNoFromPosition_League

The number in TeamNameTable[] of the team at a position of the table, counted from 1; TEAM_NONE if there is none
================
*/
short GetTeamNoFromPosition_League(LeagueDataT *LeaguePtr, short Position)
{
    short i;

    if (!LeaguePtr) {
        ExitPrintf("Invalid Pointer in GetTeamNOFromPosition_League()" __FILE__);
    }

    for (i = 0; i < GetNumOfTeams_League(LeaguePtr); i++) {
        if (LeaguePtr->TeamInfo[i].Pos == Position) {
            return LeaguePtr->TeamInfo[i].TeamNo;
        }
    }

    return TEAM_NONE;
}

/*
================
GetTeamPosition_League

The entry in TeamInfo[] of the team at a position of the table, counted from 1; -1 if there is none
================
*/
short GetTeamPosition_League(LeagueDataT *LeaguePtr, short Position)
{
    short i;

    if (!LeaguePtr) {
        ExitPrintf("Invalid Pointer in GetTEamPositionLeague()" __FILE__);
    }

    for (i = 0; i < GetNumOfTeams_League(LeaguePtr); i++) {
        if (LeaguePtr->TeamInfo[i].Pos == Position) {
            return i;
        }
    }

    ExitPrintf("Invalid Position %d, CompLib\\League.c GetTeamPosition_League()", Position);
    return -1;
}

/*
================
GetTeamControl_League

Who plays a team, given by its number in TeamNameTable[]; -1 if it isn't in the league
================
*/
short GetTeamControl_League(LeagueDataT *LeaguePtr, short TempTeam)
{
    short i;

    if (!LeaguePtr) {
        ExitPrintf("Invalid Pointer in GetTeamControl_League()" __FILE__);
    }

    for (i = 0; i < GetNumOfTeams_League(LeaguePtr); i++) {
        if (LeaguePtr->TeamInfo[i].TeamNo == TempTeam) {
            return LeaguePtr->TeamInfo[i].Control;
        }
    }

    ExitPrintf("Invalid Team %d, CompLib\\League.c GetTeamControl_League()", TempTeam);
    return -1;
}

/*
================
GetNumOfTeams_League
================
*/
short GetNumOfTeams_League(LeagueDataT *LeaguePtr)
{
    if (!LeaguePtr) {
        ExitPrintf("Invalid Pointer in GetNumOfteams_League()" __FILE__);
    }

    return LeaguePtr->LeagueRules.NoOfTeams;
}

/*
================
GetGamesPlayed_League

For a team, given by its number in TeamNameTable[]; -1 if it isn't in the league
================
*/
short GetGamesPlayed_League(LeagueDataT *LeaguePtr, short Team)
{
    short i;

    if (!LeaguePtr) {
        ExitPrintf("Invalid Pointer in GetGamesPlayed_League()" __FILE__);
    }

    for (i = 0; i < GetNumOfTeams_League(LeaguePtr); i++) {
        if (LeaguePtr->TeamInfo[i].TeamNo == Team) {
            return LeaguePtr->TeamInfo[i].Pld;
        }
    }

    ExitPrintf("Invalid Team %d, CompLib\\League.c GetGamesPlayed_League()", Team);
    return -1;
}

/*
================
GetGamesWon_League

For a team, given by its number in TeamNameTable[]; -1 if it isn't in the league
================
*/
short GetGamesWon_League(LeagueDataT *LeaguePtr, short Team)
{
    short i;

    if (!LeaguePtr) {
        ExitPrintf("Invalid Pointer in GetGamesWon_League()" __FILE__);
    }

    for (i = 0; i < GetNumOfTeams_League(LeaguePtr); i++) {
        if (LeaguePtr->TeamInfo[i].TeamNo == Team) {
            return LeaguePtr->TeamInfo[i].Won;
        }
    }

    ExitPrintf("Invalid Team %d, CompLib\\League.c GetGamesWon_League()", Team);
    return -1;
}

/*
================
GetGamesDrawn_League

For a team, given by its number in TeamNameTable[]; -1 if it isn't in the league
================
*/
short GetGamesDrawn_League(LeagueDataT *LeaguePtr, short Team)
{
    short i;

    if (!LeaguePtr) {
        ExitPrintf("Invalid Pointer in GetGamesDrawn_League()" __FILE__);
    }

    for (i = 0; i < GetNumOfTeams_League(LeaguePtr); i++) {
        if (LeaguePtr->TeamInfo[i].TeamNo == Team) {
            return LeaguePtr->TeamInfo[i].Drawn;
        }
    }

    ExitPrintf("Invalid Team %d, CompLib\\League.c GetGamesDrawn_League()", Team);
    return -1;
}

/*
================
GetGamesLost_League

For a team, given by its number in TeamNameTable[]; -1 if it isn't in the league
================
*/
short GetGamesLost_League(LeagueDataT *LeaguePtr, short Team)
{
    short i;

    if (!LeaguePtr) {
        ExitPrintf("Invalid Pointer in GetGamesLost_League()" __FILE__);
    }

    for (i = 0; i < GetNumOfTeams_League(LeaguePtr); i++) {
        if (LeaguePtr->TeamInfo[i].TeamNo == Team) {
            return LeaguePtr->TeamInfo[i].Lost;
        }
    }

    ExitPrintf("Invalid Team %d, CompLib\\League.c GetGamesLost_League()", Team);
    return -1;
}

/*
================
GetGoalsFor_League

The goals that a team has scored; -1 if it isn't in the league
================
*/
short GetGoalsFor_League(LeagueDataT *LeaguePtr, short Team)
{
    short i;

    if (!LeaguePtr) {
        ExitPrintf("Invalid Pointer in GetGoalsFor_League()" __FILE__);
    }

    for (i = 0; i < GetNumOfTeams_League(LeaguePtr); i++) {
        if (LeaguePtr->TeamInfo[i].TeamNo == Team) {
            return LeaguePtr->TeamInfo[i].For;
        }
    }

    ExitPrintf("Invalid Team %d, CompLib\\League.c GetGoalsFor_League()", Team);
    return -1;
}

/*
================
GetGoalsAgainst_League

The goals that a team has let in; -1 if it isn't in the league
================
*/
short GetGoalsAgainst_League(LeagueDataT *LeaguePtr, short Team)
{
    short i;

    if (!LeaguePtr) {
        ExitPrintf("Invalid Pointer in GetGoalsAgainst_League()" __FILE__);
    }

    for (i = 0; i < GetNumOfTeams_League(LeaguePtr); i++) {
        if (LeaguePtr->TeamInfo[i].TeamNo == Team) {
            return LeaguePtr->TeamInfo[i].Against;
        }
    }

    ExitPrintf("Invalid Team %d, CompLib\\League.c GetGoalsAgainst_League()", Team);
    return -1;
}

/*
================
GetLeaguePoints_League

For a team, given by its number in TeamNameTable[]; -1 if it isn't in the league
================
*/
short GetLeaguePoints_League(LeagueDataT *LeaguePtr, short Team)
{
    short i;

    if (!LeaguePtr) {
        ExitPrintf("Invalid Pointer in GetLeaguePoints_League()" __FILE__);
    }

    for (i = 0; i < GetNumOfTeams_League(LeaguePtr); i++) {
        if (LeaguePtr->TeamInfo[i].TeamNo == Team) {
            return LeaguePtr->TeamInfo[i].Points;
        }
    }

    ExitPrintf("Invalid Team %d, CompLib\\League.c GetLeaguePoints_League()", Team);
    return -1;
}

/*
================
GetGoalDiff_League

For a team, given by its number in TeamNameTable[]; -1 if it isn't in the league
================
*/
short GetGoalDiff_League(LeagueDataT *LeaguePtr, short Team)
{
    short i;

    if (!LeaguePtr) {
        ExitPrintf("Invalid Pointer in GetGoalDiff_League()" __FILE__);
    }

    for (i = 0; i < GetNumOfTeams_League(LeaguePtr); i++) {
        if (LeaguePtr->TeamInfo[i].TeamNo == Team) {
            return LeaguePtr->TeamInfo[i].For - LeaguePtr->TeamInfo[i].Against;
        }
    }

    ExitPrintf("Invalid Team %d, CompLib\\League.c GetGoalDiff_League()", Team);
    return -1;
}

/*
================
PlayNextMatch_League

Works out the next match that nobody has played yet, and enters its result
================
*/
void PlayNextMatch_League(LeagueDataT *LeaguePtr)
{
    short home_score;
    short away_score;
    short slot;    // our name
    short home;    // our name
    short away;    // our name

    if (!LeaguePtr) {
        ExitPrintf("Invalid Pointer in PlayNextMatch_League()" __FILE__);
    }

    slot = GetNextFixtureSlot_League(LeaguePtr);
    home = GetHomeTeam_League(LeaguePtr, slot);
    away = GetAwayTeam_League(LeaguePtr, slot);

    PredictMatch(home, away, &home_score, &away_score);
    UpdateLeague(LeaguePtr, home_score, away_score, slot);
}

/*
================
GetHomeTeam_League

The number in TeamNameTable[] of the team that plays at home in a fixture
================
*/
short GetHomeTeam_League(LeagueDataT *LeaguePtr, short slot)
{
    short index;

    if (!LeaguePtr) {
        ExitPrintf("Invalid Pointer in GetHOmeTeam_League()" __FILE__);
    }

    index = LeaguePtr->LeagueFixtures[slot].HomeTeamId;

    if (index >= GetNumOfTeams_League(LeaguePtr) || index >= LeaguePtr->LeagueRules.NoOfFixtures || index < 0) {
        ExitPrintf("invalid index into LeaguePtr->TeamInfo[] %d  CompLib\\League.c GetHomeTeam_League()", index);
    }

    return LeaguePtr->TeamInfo[index].TeamNo;
}

/*
================
GetMarkerHomeTeam_League

The marker of the team that plays at home in a fixture
================
*/
short GetMarkerHomeTeam_League(LeagueDataT *LeaguePtr, short slot)
{
    short index;

    if (!LeaguePtr) {
        ExitPrintf("Invalid Pointer in GetMarkerHOmeTeam_League()" __FILE__);
    }

    if (slot >= LeaguePtr->LeagueRules.NoOfFixtures || slot < 0) {
        ExitPrintf("Invalid Slot in GetMarkerHOmeTeam_League()" __FILE__);
    }

    index = LeaguePtr->LeagueFixtures[slot].HomeTeamId;

    if (index >= GetNumOfTeams_League(LeaguePtr) || index >= LeaguePtr->LeagueRules.NoOfFixtures || index < 0) {
        ExitPrintf("invalid index into LeaguePtr->TeamInfo[] %d  CompLib\\League.c GetMarkerHomeTeam_League()", index);
    }

    return LeaguePtr->TeamInfo[index].Marker;
}

/*
================
GetTacticHomeTeam_League
================
*/
short GetTacticHomeTeam_League(LeagueDataT *LeaguePtr, short slot)
{
    short index;

    if (!LeaguePtr) {
        ExitPrintf("Invalid Pointer in GetTacticHOmeTeam_League()" __FILE__);
    }

    if (slot >= LeaguePtr->LeagueRules.NoOfFixtures || slot < 0) {
        ExitPrintf("Invalid Slot in GetTacticHOmeTeam_League()" __FILE__);
    }

    index = LeaguePtr->LeagueFixtures[slot].HomeTeamId;

    if (index >= GetNumOfTeams_League(LeaguePtr) || index >= LeaguePtr->LeagueRules.NoOfFixtures || index < 0) {
        ExitPrintf("invalid index into LeaguePtr->TeamInfo[] %d  CompLib\\League.c GetTacticHomeTeam_League()", index);
    }

    return LeaguePtr->TeamInfo[index].Tactic;
}

/*
================
GetAwayTeam_League

The number in TeamNameTable[] of the team that plays away in a fixture
================
*/
short GetAwayTeam_League(LeagueDataT *LeaguePtr, short slot)
{
    short index;

    if (!LeaguePtr) {
        ExitPrintf("Invalid Pointer in GetAwayTeam_League()" __FILE__);
    }

    if (slot >= LeaguePtr->LeagueRules.NoOfFixtures || slot < 0) {
        ExitPrintf("Invalid Slot in GetAwayTeam_League()" __FILE__);
    }

    index = LeaguePtr->LeagueFixtures[slot].AwayTeamId;

    if (index >= GetNumOfTeams_League(LeaguePtr) || index >= LeaguePtr->LeagueRules.NoOfFixtures || index < 0) {
        ExitPrintf("invalid index into LeaguePtr->TeamInfo[] %d  CompLib\\League.c GetAwayTeam_League()", index);
    }

    return LeaguePtr->TeamInfo[index].TeamNo;
}

/*
================
GetMarkerAwayTeam_League

The marker of the team that plays away in a fixture
================
*/
short GetMarkerAwayTeam_League(LeagueDataT *LeaguePtr, short slot)
{
    short index;

    if (!LeaguePtr) {
        ExitPrintf("Invalid Pointer in GetMarkerAwayTeam_League()" __FILE__);
    }

    if (slot >= LeaguePtr->LeagueRules.NoOfFixtures || slot < 0) {
        ExitPrintf("Invalid Slot in GetMarkerAwayTeam_League()" __FILE__);
    }

    index = LeaguePtr->LeagueFixtures[slot].AwayTeamId;

    if (index >= GetNumOfTeams_League(LeaguePtr) || index >= LeaguePtr->LeagueRules.NoOfFixtures || index < 0) {
        ExitPrintf("invalid index into LeaguePtr->TeamInfo[] %d  CompLib\\League.c GetMarkerAwayTeam_League()", index);
    }

    return LeaguePtr->TeamInfo[index].Marker;
}

/*
================
GetTacticAwayTeam_League
================
*/
short GetTacticAwayTeam_League(LeagueDataT *LeaguePtr, short slot)
{
    short index;

    if (!LeaguePtr) {
        ExitPrintf("Invalid Pointer in GetTacticAwayTeam_League()" __FILE__);
    }

    if (slot >= LeaguePtr->LeagueRules.NoOfFixtures || slot < 0) {
        ExitPrintf("Invalid Slot in GetTacticAwayTeam_League()" __FILE__);
    }

    index = LeaguePtr->LeagueFixtures[slot].AwayTeamId;

    if (index >= GetNumOfTeams_League(LeaguePtr) || index >= LeaguePtr->LeagueRules.NoOfFixtures || index < 0) {
        ExitPrintf("invalid index into LeaguePtr->TeamInfo[] %d  CompLib\\League.c GetTacticAwayTeam_League()", index);
    }

    return LeaguePtr->TeamInfo[index].Tactic;
}

/*
================
GetCreatedTeamRating

Computes a strength rating for a user-created team (team number 230 and above) by summing the attributes of its first non-star player
================
*/
short GetCreatedTeamRating(short Team)
{
    short TempTeamRating;
    short i;

    Team -= TEAM_DESIGNER;

    for (i = 0; i < 16; i++) {
        TempTeamRating = 0;
        if (DesignerTeamTable[Team].Player[i].Star == 0) {
            TempTeamRating += DesignerTeamTable[Team].Player[i].Pace;
            TempTeamRating += DesignerTeamTable[Team].Player[i].Stamina;
            TempTeamRating += DesignerTeamTable[Team].Player[i].Resilience;
            TempTeamRating += DesignerTeamTable[Team].Player[i].Power;
            TempTeamRating += DesignerTeamTable[Team].Player[i].Keeping;
            TempTeamRating += DesignerTeamTable[Team].Player[i].Tackling;
            TempTeamRating += DesignerTeamTable[Team].Player[i].Passing;
            TempTeamRating += DesignerTeamTable[Team].Player[i].Shooting;
            break;
        }
    }

    return TempTeamRating;
}

/*
================
PredictMatch

Works out the result of a match that nobody watches from the ratings of the two teams and from chance. 230 and more are the teams that the player
has made.
================
*/
void PredictMatch(short HomeTeam, short AwayTeam, short *HomeScore, short *AwayScore)
{
    short HomeRating;
    short AwayRating;
    short AwayTeamAttackPercent;
    short HomeTeamAttackPercent;
    short HammerTime;
    short ScoringChance;
    short HomeChances;
    short AwayChances;
    short Diff;
    short Temp;
    short i;
    short Chances = 15;    // our name

    if (HomeTeam < 0 || HomeTeam > 249) {
        ExitPrintf("invalid home team no %d,Complib\\League.c PredictMatch", HomeTeam);
    }

    if (AwayTeam < 0 || AwayTeam > 249) {
        ExitPrintf("invalid away team no %d,Complib\\League.c PredictMatch", AwayTeam);
    }

    if (HomeTeam >= TEAM_DESIGNER) {
        HomeRating = GetCreatedTeamRating(HomeTeam);
    } else {
        HomeRating = TeamNameTable[HomeTeam].Rating;
    }

    if (AwayTeam >= TEAM_DESIGNER) {
        AwayRating = GetCreatedTeamRating(AwayTeam);
    } else {
        AwayRating = TeamNameTable[AwayTeam].Rating;
    }

    // by how many percent the home team is better, or with a minus worse
    if (HomeRating > AwayRating) {
        Diff = 100 - AwayRating * 100 / HomeRating;
    } else if (HomeRating < AwayRating) {
        Diff = 100 - HomeRating * 100 / AwayRating;
        Diff = -Diff;
    } else {
        Diff = 0;
    }

    Diff += 10 - rand() % 20;

    ScoringChance = 6;
    HammerTime = 1;
    HomeTeamAttackPercent = Diff + 50;
    if (HomeTeamAttackPercent < 10) {
        HomeTeamAttackPercent = 10;
    }

    if (HomeTeamAttackPercent > 90) {
        HammerTime = HomeTeamAttackPercent - 90;
        HomeTeamAttackPercent = 90;
    }

    if (HammerTime != 1) {
        if (HammerTime < 5) {
            ScoringChance = 5;
            HammerTime = 1;
        } else if (HammerTime < 10) {
            ScoringChance = 4;
            HammerTime = 1;
        } else if (HammerTime < 15) {
            ScoringChance = 3;
            HammerTime = 1;
        } else if (HammerTime < 20) {
            ScoringChance = 4;
            HammerTime = 2;
        } else if (HammerTime < 25) {
            ScoringChance = 3;
            HammerTime = 2;
        } else {
            ScoringChance = 2;
            HammerTime = 2;
        }
    }

    HomeChances = Chances * HammerTime * HomeTeamAttackPercent / 100;

    for (i = 0, Temp = 0; i < HomeChances; i++) {
        if (rand() % ScoringChance == 1) {
            Temp++;
        }
    }

    *HomeScore = Temp;

    HammerTime = 1;
    ScoringChance = 6;
    AwayTeamAttackPercent = 50 - Diff;
    if (AwayTeamAttackPercent < 10) {
        AwayTeamAttackPercent = 10;
    }

    if (AwayTeamAttackPercent > 90) {
        HammerTime = AwayTeamAttackPercent - 90;
        AwayTeamAttackPercent = 90;
    }

    if (HammerTime != 1) {
        if (HammerTime < 5) {
            ScoringChance = 5;
            HammerTime = 1;
        } else if (HammerTime < 10) {
            ScoringChance = 4;
            HammerTime = 1;
        } else if (HammerTime < 15) {
            ScoringChance = 3;
            HammerTime = 1;
        } else if (HammerTime < 20) {
            ScoringChance = 4;
            HammerTime = 2;
        } else if (HammerTime < 25) {
            ScoringChance = 3;
            HammerTime = 2;
        } else {
            ScoringChance = 2;
            HammerTime = 2;
        }
    }

    AwayChances = Chances * HammerTime * AwayTeamAttackPercent / 100;

    for (i = 0, Temp = 0; i < AwayChances; i++) {
        if (rand() % ScoringChance == 1) {
            Temp++;
        }
    }

    *AwayScore = Temp;
}

/*
================
UpdateLeague

Enters the result of the fixture slot into the list and into the table
================
*/
void UpdateLeague(LeagueDataT *LeaguePtr, short HomeScore, short AwayScore, short slot)
{
    short indexH;
    short indexA;

    if (!LeaguePtr) {
        ExitPrintf("Invalid Pointer in UpdateLeague()" __FILE__);
    }

    if (slot < 0 || slot >= LeaguePtr->LeagueRules.NoOfFixtures) {
        ExitPrintf("Invalid SLot in UpdateLeague()", __FILE__);
    }

    indexH = LeaguePtr->LeagueFixtures[slot].HomeTeamId;
    indexA = LeaguePtr->LeagueFixtures[slot].AwayTeamId;

    if (indexH >= GetNumOfTeams_League(LeaguePtr) || indexH >= LeaguePtr->LeagueRules.NoOfFixtures || indexH < 0) {
        ExitPrintf("invalid indexH into LeaguePtr->TeamInfo[] %d  CompLib\\League.c UpdateLeague()", indexH);
    }

    if (indexA >= GetNumOfTeams_League(LeaguePtr) || indexA >= LeaguePtr->LeagueRules.NoOfFixtures || indexA < 0) {
        ExitPrintf("invalid indexA into LeaguePtr->TeamInfo[] %d  CompLib\\League.c UpdateLeague()", indexA);
    }

    if (HomeScore > AwayScore) {
        LeaguePtr->TeamInfo[indexH].Won++;
        LeaguePtr->TeamInfo[indexA].Lost++;
        LeaguePtr->TeamInfo[indexH].Points += LeaguePtr->LeagueRules.PointsForWin;
    } else if (HomeScore < AwayScore) {
        LeaguePtr->TeamInfo[indexA].Won++;
        LeaguePtr->TeamInfo[indexH].Lost++;
        LeaguePtr->TeamInfo[indexA].Points += LeaguePtr->LeagueRules.PointsForWin;
    } else {
        LeaguePtr->TeamInfo[indexA].Drawn++;
        LeaguePtr->TeamInfo[indexH].Drawn++;
        LeaguePtr->TeamInfo[indexA].Points++;
        LeaguePtr->TeamInfo[indexH].Points++;
    }

    LeaguePtr->TeamInfo[indexH].Tactic = Tactic[0];
    LeaguePtr->TeamInfo[indexA].Tactic = Tactic[1];

    LeaguePtr->TeamInfo[indexH].Pld++;
    LeaguePtr->TeamInfo[indexA].Pld++;

    LeaguePtr->TeamInfo[indexH].For += HomeScore;
    LeaguePtr->TeamInfo[indexH].Against += AwayScore;
    LeaguePtr->TeamInfo[indexA].For += AwayScore;
    LeaguePtr->TeamInfo[indexA].Against += HomeScore;

    LeaguePtr->LeagueFixtures[slot].HomeScore = HomeScore;
    LeaguePtr->LeagueFixtures[slot].AwayScore = AwayScore;

    SortLeague(LeaguePtr);
}

/*
================
SortLeague

Puts the positions of the teams right. A team that stands below one with fewer points takes that one's place, and all from there to its old place go
down by one. Between teams with as many points the three sort rules of the league decide, and chance when they don't help.
================
*/
void SortLeague(LeagueDataT *LeaguePtr)
{
    short TeamAPts;
    short TeamBPts;
    short SortRule = 0;    // guess: that one of these variables has a start value which nothing reads. Which one isn't known
    short Temp;
    short i;
    short j;
    short k;

    if (!LeaguePtr) {
        ExitPrintf("Invalid Pointer in Sort_League()" __FILE__);
    }

    for (i = 0; i < LeaguePtr->LeagueRules.NoOfTeams; i++) {
        TeamAPts = LeaguePtr->TeamInfo[i].Points;

        for (j = 0; j < LeaguePtr->LeagueRules.NoOfTeams; j++) {
            TeamBPts = LeaguePtr->TeamInfo[j].Points;
            if (TeamAPts > TeamBPts) {
                if (LeaguePtr->TeamInfo[j].Pos < LeaguePtr->TeamInfo[i].Pos) {
                    Temp = LeaguePtr->TeamInfo[j].Pos;
                    for (k = 0; k < LeaguePtr->LeagueRules.NoOfTeams; k++) {
                        if (LeaguePtr->TeamInfo[k].Pos >= Temp && LeaguePtr->TeamInfo[k].Pos < LeaguePtr->TeamInfo[i].Pos) {
                            LeaguePtr->TeamInfo[k].Pos++;
                        }
                    }

                    LeaguePtr->TeamInfo[i].Pos = Temp;
                }
            } else if (TeamAPts == TeamBPts) {
                if (LeaguePtr->TeamInfo[i].Pos > LeaguePtr->TeamInfo[j].Pos) {
                    SortRule = WhoIsBetterAfterSortRule(LeaguePtr, LeaguePtr->LeagueRules.SortRule1, i, j);
                    if (SortRule == 2) {
                        SortRule = WhoIsBetterAfterSortRule(LeaguePtr, LeaguePtr->LeagueRules.SortRule2, i, j);
                        if (SortRule == 2) {
                            SortRule = WhoIsBetterAfterSortRule(LeaguePtr, LeaguePtr->LeagueRules.SortRule3, i, j);
                            if (SortRule == 2) {
                                SortRule = rand() % 2;
                            }
                        }
                    }

                    if (SortRule == 0) {
                        Temp = LeaguePtr->TeamInfo[j].Pos;
                        for (k = 0; k < LeaguePtr->LeagueRules.NoOfTeams; k++) {
                            if (LeaguePtr->TeamInfo[k].Pos >= Temp && LeaguePtr->TeamInfo[k].Pos < LeaguePtr->TeamInfo[i].Pos) {
                                LeaguePtr->TeamInfo[k].Pos++;
                            }
                        }

                        LeaguePtr->TeamInfo[i].Pos = Temp;
                    }
                }
            }
        }
    }
}

/*
================
GetTeamId_League

The entry in TeamInfo[] of a team, given by its number in TeamNameTable[]; -1 if it isn't in the league
================
*/
short GetTeamId_League(LeagueDataT *LeaguePtr, short Team)
{
    short i;

    if (!LeaguePtr) {
        ExitPrintf("Invalid Pointer in GetTeamId_League()" __FILE__);
    }

    for (i = 0; i < GetNumOfTeams_League(LeaguePtr); i++) {
        if (LeaguePtr->TeamInfo[i].TeamNo == Team) {
            return i;
        }
    }

    ExitPrintf("Invalid Team %d, CompLib\\League.c GetTeamId_League()", Team);
    return -1;
}

/*
================
WhoIsBetterAfterSortRule

Compares two teams, given by their entries in TeamInfo[], by one of the sort rules: 0 is the difference of the goals, 1 the goals scored, 2 their
matches against each other, which isn't finished. The result is 0 when the first is better, 1 when the second is, 2 when the rule doesn't tell.
================
*/
short WhoIsBetterAfterSortRule(LeagueDataT *LeaguePtr, short SortRule, short TeamAId, short TeamBId)
{
    PerfDataT PerfData[2];
    short i;
    short goal_diffA;
    short goal_diffB;
    short home_score;
    short away_score;
    short return_value;

    if (!LeaguePtr) {
        ExitPrintf("Invalid Pointer in WhoIsBetterAfterSortRule_League()" __FILE__);
    }

    if (SortRule < 0 || SortRule > 2) {
        ExitPrintf("Invalid SortRule in WhoIsBetterAfterSortRule_League()" __FILE__);
    }

    if (TeamAId < 0 || TeamAId > 17) {
        ExitPrintf("Invalid TeamAId in WhoIsBetterAfterSortRule_League()" __FILE__);
    }

    if (TeamBId < 0 || TeamBId > 17) {
        ExitPrintf("Invalid TeamBId in WhoIsBetterAfterSortRule_League()" __FILE__);
    }

    for (i = 0; i < 2; i++) {
        PerfData[i].Pts = 0;
        PerfData[i].F = 0;
        PerfData[i].A = 0;
    }

    switch (SortRule) {
    case 0:
        goal_diffA = LeaguePtr->TeamInfo[TeamAId].For - LeaguePtr->TeamInfo[TeamAId].Against;
        goal_diffB = LeaguePtr->TeamInfo[TeamBId].For - LeaguePtr->TeamInfo[TeamBId].Against;

        if (goal_diffA > goal_diffB) {
            return_value = 0;
        } else if (goal_diffA < goal_diffB) {
            return_value = 1;
        } else {
            return_value = 2;
        }
        break;

    case 1:
        if (LeaguePtr->TeamInfo[TeamAId].For > LeaguePtr->TeamInfo[TeamBId].For) {
            return_value = 0;
        } else if (LeaguePtr->TeamInfo[TeamAId].For < LeaguePtr->TeamInfo[TeamBId].For) {
            return_value = 1;
        } else {
            return_value = 2;
        }
        break;

    case 2:
        // BUG: PerfData[] is worked out and never compared, and return_value isn't set, so the result is what happened to be in its register
        for (i = 0; i < LeaguePtr->LeagueRules.NoOfFixtures && LeaguePtr->LeagueFixtures[i].HomeTeamId != -1; i++) {
            if ((LeaguePtr->LeagueFixtures[i].HomeTeamId == TeamAId && LeaguePtr->LeagueFixtures[i].AwayTeamId == TeamBId)
                    || (LeaguePtr->LeagueFixtures[i].AwayTeamId == TeamAId && LeaguePtr->LeagueFixtures[i].HomeTeamId == TeamBId)) {
                home_score = GetFixtureHomeScore_League(LeaguePtr, i);
                away_score = GetFixtureAwayScore_League(LeaguePtr, i);
                if (LeaguePtr->LeagueFixtures[i].HomeTeamId == TeamAId) {
                    if (home_score > away_score) {
                        PerfData[0].Pts += LeaguePtr->LeagueRules.PointsForWin;
                    } else if (home_score < away_score) {
                        PerfData[1].Pts += LeaguePtr->LeagueRules.PointsForWin;
                    }

                    PerfData[0].F = home_score;
                    PerfData[0].A = away_score;
                    PerfData[1].F = away_score;
                    PerfData[1].A = home_score;
                } else {
                    if (home_score > away_score) {
                        PerfData[1].Pts += LeaguePtr->LeagueRules.PointsForWin;
                    } else if (home_score < away_score) {
                        PerfData[0].Pts += LeaguePtr->LeagueRules.PointsForWin;
                    }

                    PerfData[1].F = home_score;
                    PerfData[1].A = away_score;
                    PerfData[0].F = away_score;
                    PerfData[0].A = home_score;
                }
            }
        }
        break;

    default:
        ExitPrintf("Invalid SortRule %d, CompLib\\League.c WhoIsBetterAfterSortRule()", SortRule);
        break;
    }

    return return_value;
}

/*
================
GetFixtureHomeScore_League

The goals of the team at home in a fixture; -1 while it hasn't been played
================
*/
short GetFixtureHomeScore_League(LeagueDataT *LeaguePtr, short slot)
{
    if (!LeaguePtr) {
        ExitPrintf("Invalid Pointer in GetFixtureHomeScore_League()" __FILE__);
    }

    if (slot >= LeaguePtr->LeagueRules.NoOfFixtures) {
        ExitPrintf("Invalid Index %d into LeaguePtr->LeagueFixtures[], CompLib\\League.c GetFixtureHomeScore_League()", slot);
    }

    return LeaguePtr->LeagueFixtures[slot].HomeScore;
}

/*
================
GetFixtureAwayScore_League

The goals of the team away in a fixture; -1 while it hasn't been played
================
*/
short GetFixtureAwayScore_League(LeagueDataT *LeaguePtr, short slot)
{
    if (!LeaguePtr) {
        ExitPrintf("Invalid Pointer in GetFixtureAwayScore_League()" __FILE__);
    }

    if (slot >= LeaguePtr->LeagueRules.NoOfFixtures) {
        ExitPrintf("Invalid Index %d into LeaguePtr->LeagueFixtures[], CompLib\\League.c GetFixtureAwayScore_League()", slot);
    }

    return LeaguePtr->LeagueFixtures[slot].AwayScore;
}

/*
================
GetNextFixtureSlot_League

The first fixture that hasn't been played yet; -1 when all have
================
*/
short GetNextFixtureSlot_League(LeagueDataT *LeaguePtr)
{
    short i;

    if (!LeaguePtr) {
        ExitPrintf("Invalid Pointer LeaguePtr, CompLib\\League.c GetFixtureSlot_League()");
    }

    printf("\n Fixtures %d \n", LeaguePtr->LeagueRules.NoOfFixtures);

    for (i = 0; i < LeaguePtr->LeagueRules.NoOfFixtures; i++) {
        if (LeaguePtr->LeagueFixtures[i].HomeTeamId == -1) {
            return -1;
        }

        if (LeaguePtr->LeagueFixtures[i].HomeScore == -1) {
            return i;
        }
    }

    return -1;
}

/*
================
GetLastFixtureSlot_League

The last fixture that has been played; -1 when none has
================
*/
short GetLastFixtureSlot_League(LeagueDataT *LeaguePtr)
{
    short i;
    short NextSlot;    // our name

    if (!LeaguePtr) {
        ExitPrintf("Invalid Pointer in GetLastFixtureSLot_League()" __FILE__);
    }

    NextSlot = GetNextFixtureSlot_League(LeaguePtr);

    if (NextSlot != -1) {
        return NextSlot - 1;
    }

    for (i = 0; i < LeaguePtr->LeagueRules.NoOfFixtures; i++) {
        if (LeaguePtr->LeagueFixtures[i].HomeTeamId == -1) {
            break;
        }
    }

    return i - 1;
}

/*
================
GetTotalFixtures_League

How many matches the league has, all legs together
================
*/
short GetTotalFixtures_League(LeagueDataT *LeaguePtr)
{
    short NoOfTeams;    // our name
    short NoOfLegs;    // our name
    short TotalFixtures;    // our name

    if (!LeaguePtr) {
        ExitPrintf("Invalid Pointer in GetTotalFixtures_League()" __FILE__);
    }

    NoOfTeams = LeaguePtr->LeagueRules.NoOfTeams;
    NoOfLegs = LeaguePtr->LeagueRules.NoOfLegs;

    TotalFixtures = (NoOfTeams - 1) * NoOfTeams / 2 * NoOfLegs;

    return TotalFixtures;
}

/*
================
GetHomeTeamControl_League

Whether a person (1) or the computer (0) plays the team at home in a fixture
================
*/
short GetHomeTeamControl_League(LeagueDataT *LeaguePtr, short slot)
{
    short index;

    if (!LeaguePtr) {
        ExitPrintf("Invalid Pointer in GetHomeTeamControl_League()" __FILE__);
    }

    index = LeaguePtr->LeagueFixtures[slot].HomeTeamId;

    if (index >= GetNumOfTeams_League(LeaguePtr) || index >= LeaguePtr->LeagueRules.NoOfFixtures || index < 0) {
        ExitPrintf("invalid index into LeaguePtr->TeamInfo[] %d  CompLib\\League.c GetHomeTeam_League()", index);
    }

    return LeaguePtr->TeamInfo[index].Control;
}

/*
================
GetAwayTeamControl_League

Whether a person (1) or the computer (0) plays the team away in a fixture
================
*/
short GetAwayTeamControl_League(LeagueDataT *LeaguePtr, short slot)
{
    short index;

    if (!LeaguePtr) {
        ExitPrintf("Invalid Pointer in GetAwayTeamControl_League()" __FILE__);
    }

    index = LeaguePtr->LeagueFixtures[slot].AwayTeamId;

    if (index >= GetNumOfTeams_League(LeaguePtr) || index >= LeaguePtr->LeagueRules.NoOfFixtures || index < 0) {
        ExitPrintf("invalid index into LeaguePtr->TeamInfo[] %d  CompLib\\League.c GetAwayTeam_League()", index);
    }

    return LeaguePtr->TeamInfo[index].Control;
}

/*
================
GetLeagueName
================
*/
char *GetLeagueName(LeagueDataT *LeaguePtr)
{
    if (!LeaguePtr) {
        ExitPrintf("Invalid Pointer in GetLeagueName()" __FILE__);
    }

    return LeaguePtr->LeagueName;
}

/*
================
LeagueMakeOptionsValidForGame

Copies the rules of the league to the options that the next match uses. A league has no extra time.
================
*/
void LeagueMakeOptionsValidForGame(LeagueDataT *LeaguePtr)
{
    GetEnterInfo();

    if (!LeaguePtr) {
        ExitPrintf("Invalid Pointer in LeagueMakeOptionsValidForGame()" __FILE__);
    }

    if (LeaguePtr->LeagueRules.Ref == 32) {
        RandomRef = 1;
    } else {
        RandomRef = 0;
        Referee = LeaguePtr->LeagueRules.Ref;
    }

    BallType = LeaguePtr->LeagueRules.BallStyle;

    WindOption = LeaguePtr->LeagueRules.Wind;

    Proffesional = LeaguePtr->LeagueRules.ProfFoul;
    Pushing = LeaguePtr->LeagueRules.Pushing;
    Backpass = LeaguePtr->LeagueRules.BackPass;
    Offside = LeaguePtr->LeagueRules.Offside;
    SubsAllowed = LeaguePtr->LeagueRules.Subs;
    PitchOption = LeaguePtr->LeagueRules.PitchType;
    HalfLength = LeaguePtr->LeagueRules.Duration;
    ExtraTime = 0;
}

/*
================
GetAnthem_League

The name of a team's anthem, for a team given by its number in TeamNameTable[]
================
*/
char *GetAnthem_League(LeagueDataT *LeaguePtr, short Team)
{
    short index;    // our name

    index = GetTeamId_League(LeaguePtr, Team);
    return LeaguePtr->TeamInfo[index].Anthem;
}

/*
================
GetCelebration_League

The name of the music that a team celebrates with, for a team given by its number in TeamNameTable[]
================
*/
char *GetCelebration_League(LeagueDataT *LeaguePtr, short Team)
{
    short index;    // our name

    index = GetTeamId_League(LeaguePtr, Team);
    return LeaguePtr->TeamInfo[index].Celebration;
}

/*
================
GetMarkerTeam_League

The marker of a team, for a team given by its number in TeamNameTable[]
================
*/
short GetMarkerTeam_League(LeagueDataT *LeaguePtr, short Team)
{
    short index;

    if (!LeaguePtr) {
        ExitPrintf("Invalid Pointer in GetMarkerTeam_League()" __FILE__);
    }

    index = GetTeamId_League(LeaguePtr, Team);

    if (index >= GetNumOfTeams_League(LeaguePtr) || index >= LeaguePtr->LeagueRules.NoOfFixtures || index < 0) {
        ExitPrintf("invalid index into LeaguePtr->TeamInfo[] %d  CompLib\\League.c GetMarkerTeam_League()", index);
    }

    return LeaguePtr->TeamInfo[index].Marker;
}

/*
================
GetTacticTeam_League

For a team given by its number in TeamNameTable[]
================
*/
short GetTacticTeam_League(LeagueDataT *LeaguePtr, short Team)
{
    short index;

    if (!LeaguePtr) {
        ExitPrintf("Invalid Pointer in GetTacticHOmeTeam_League()" __FILE__);
    }

    index = GetTeamId_League(LeaguePtr, Team);

    if (index >= GetNumOfTeams_League(LeaguePtr) || index >= LeaguePtr->LeagueRules.NoOfFixtures || index < 0) {
        ExitPrintf("invalid index into LeaguePtr->TeamInfo[] %d  CompLib\\League.c GetTacticHomeTeam_League()", index);
    }

    return LeaguePtr->TeamInfo[index].Tactic;
}

/*
================
GiveLeagueTeamMusic

Stores the names of a team's anthem and of the music that it celebrates with
================
*/
void GiveLeagueTeamMusic(LeagueDataT *LeaguePtr, short Team, char *Anthem, char *Celebration)
{
    short index;    // our name

    index = GetTeamId_League(LeaguePtr, Team);

    sprintf(LeaguePtr->TeamInfo[index].Anthem, "%s", Anthem);
    sprintf(LeaguePtr->TeamInfo[index].Celebration, "%s", Celebration);
}

/*
================
GiveLeagueTeamExtras

Stores the marker and the tactic of a team
================
*/
void GiveLeagueTeamExtras(LeagueDataT *LeaguePtr, short Team, short Marker, short Tactic)
{
    short index;    // our name

    index = GetTeamId_League(LeaguePtr, Team);

    LeaguePtr->TeamInfo[index].Marker = Marker;
    LeaguePtr->TeamInfo[index].Tactic = Tactic;
}

/*
================
ChangeTeamControl_League

Sets whether a person (1) or the computer (0) plays a team. TeamId is its entry in TeamInfo[].
================
*/
void ChangeTeamControl_League(LeagueDataT *LeaguePtr, short TeamId, short Control)
{
    if (!LeaguePtr) {
        ExitPrintf("Invalid Pointer in WCQ_ChangeTeamControl() " __FILE__);
    }

    if (Control < 0 || Control > 1) {
        ExitPrintf("Invalid Control passed into WCQ_ChangeTeamControl() " __FILE__);
    }

    if (TeamId >= GetNumOfTeams_League(LeaguePtr)) {
        ExitPrintf("TeamId invalid WCQ_ChangeTeamControl() " __FILE__);
    }

    LeaguePtr->TeamInfo[TeamId].Control = Control;
}

/*
================
RemoveTeamFromLeague

Frees the place of a team, given by its number in TeamNameTable[]
================
*/
void RemoveTeamFromLeague(LeagueDataT *LeaguePtr, short Team)
{
    short i;

    for (i = 0; i < LeaguePtr->LeagueRules.NoOfTeams; i++) {
        if (LeaguePtr->TeamInfo[i].TeamNo == Team) {
            LeaguePtr->TeamInfo[i].TeamNo = TEAM_NONE;
            LeaguePtr->TeamInfo[i].Control = 0;
        }
    }
}

/*
================
FreeMemory_League

Frees the list of the fixtures
================
*/
void FreeMemory_League(LeagueDataT *LeaguePtr)
{
    if (LeaguePtr->LeagueFixtures) {
        FreeMemory(&LeaguePtr->LeagueFixtures);
    }
}

/*
================
GotoNextHumanFixture_League

Works out the matches of the computer's teams until one comes that a person plays, or until all are played
================
*/
void GotoNextHumanFixture_League(LeagueDataT *LeaguePtr)
{
    short slot;    // our name
    short home;    // our name
    short away;    // our name

    do {
        slot = GetNextFixtureSlot_League(LeaguePtr);
        if (slot == -1) {
            break;
        }

        home = GetHomeTeam_League(LeaguePtr, slot);
        away = GetAwayTeam_League(LeaguePtr, slot);
        if (GetTeamControl_League(LeaguePtr, home) == 1 || GetTeamControl_League(LeaguePtr, away) == 1) {
            break;
        }

        PlayNextMatch_League(LeaguePtr);
    } while (slot < LeaguePtr->LeagueRules.NoOfFixtures);
}

/*
================
LeagueSetupAfterOptions

Changes how long the matches last, after the options have been chosen
================
*/
void LeagueSetupAfterOptions(LeagueDataT *LeaguePtr, short Duration)
{
    if (!LeaguePtr) {
        ExitPrintf("Invalid Pointer in LeagueSetUpAfterOptions()" __FILE__);
    }

    if (Duration < 0 || Duration > 3) {
        ExitPrintf("Invalid Number In Duration:%d CompLib\\League.c LeagueSetup", Duration);
    } else {
        LeaguePtr->LeagueRules.Duration = Duration;
    }
}
