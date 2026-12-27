// cups.c -- a cup with up to six rounds of one or two legs: its rules, the draw and the results
// The World Cup's knock-out matches and the play-offs of its qualifiers are cups as well.

#include "common.h"

short TheHat[64];

/*
================
CupSetup

Makes a cup ready for its teams. StartRoundIndex is its first round, from 0 with 64 teams to 5 for the final; the three tables have one entry for
each of the six rounds. CupSetupOptions() has the rest of the rules, and CreateCupFixtures() draws the first round.
================
*/
void CupSetup(CupDataT *CupPtr, short Rounds, short *NoOfLegs, short *DrawRule, short *AwayGoalRule,
        short SubsRule, short PitchType, short Duration, char *CompName)
{
    short i;
    short TempTeams;
    short Fixtures;    // our name

    if (!CupPtr) {
        ExitPrintf("Invalid Pointer in CupSetUp()" __FILE__);
    }

    for (i = 0, TempTeams = 64; i < 6; i++, TempTeams /= 2) {
        Fixtures = TempTeams / 2;
        CupPtr->CupRounds[i].CupRoundRules.NoOfFixtures = Fixtures * NoOfLegs[i];
        AllocateMemory(&CupPtr->CupRounds[i].CupFixtures, CupPtr->CupRounds[i].CupRoundRules.NoOfFixtures * sizeof(CupFixturesT),
                MEMORY_MANUAL_NO_MOVE);
    }

    ClearCupStructs(CupPtr);

    if (Rounds == 6) {
        CupPtr->CupRules.StartRoundIndex = 0;
        CupPtr->CupRules.NoOfTeams = 64;
    } else if (Rounds == 5) {
        CupPtr->CupRules.StartRoundIndex = 1;
        CupPtr->CupRules.NoOfTeams = 32;
    } else if (Rounds == 4) {
        CupPtr->CupRules.StartRoundIndex = 2;
        CupPtr->CupRules.NoOfTeams = 16;
    } else if (Rounds == 3) {
        CupPtr->CupRules.StartRoundIndex = 3;
        CupPtr->CupRules.NoOfTeams = 8;
    } else if (Rounds == 2) {
        CupPtr->CupRules.StartRoundIndex = 4;
        CupPtr->CupRules.NoOfTeams = 4;
    } else if (Rounds == 1) {
        CupPtr->CupRules.StartRoundIndex = 5;
        CupPtr->CupRules.NoOfTeams = 2;
    } else {
        ExitPrintf("Invalid Round Number %d, CompLib\\Cup.c CupSetup", Rounds);
    }

    if (SubsRule != 3 && SubsRule != 5) {
        ExitPrintf("Invalid Number In SubsRule:%d CompLib\\Cup.c CupSetup", SubsRule);
    } else {
        CupPtr->CupRules.SubsRule = SubsRule;
    }

    if (PitchType < 0 || PitchType > 4) {
        ExitPrintf("Invalid Number In PitchType:%d CompLib\\Cup.c CupSetup", PitchType);
    } else {
        CupPtr->CupRules.PitchType = PitchType;
    }

    if (Duration < 0 || Duration > 3) {
        ExitPrintf("Invalid Number In Duration:%d CompLib\\Cup.c CupSetup", Duration);
    } else {
        CupPtr->CupRules.Duration = Duration;
    }

    for (i = 0; i < 6; i++) {
        if (NoOfLegs[i] < 1 || NoOfLegs[i] > 2) {
            ExitPrintf("Invalid Number Of Legs %d, CompLib\\Cup.c CupSetup", NoOfLegs[i]);
        } else {
            CupPtr->CupRounds[i].CupRoundRules.NoOfLegs = NoOfLegs[i];
        }

        if (DrawRule[i] < 0 || DrawRule[i] > 3) {
            ExitPrintf("Invalid DrawRule %d, CompLib\\Cup.c CupSetup", DrawRule[i]);
        } else {
            CupPtr->CupRounds[i].CupRoundRules.DrawnMatchRule = DrawRule[i];
        }

        CupPtr->CupRounds[i].CupRoundRules.AwayGoalRule = AwayGoalRule[i];
    }

    CreateCupFixtures(CupPtr);

    sprintf(CupPtr->CupName, "%s", CompName);
}

/*
================
CupSetupOptions

How the matches of a cup are played. Ref is the referee, or 32 for another one in each match. The time of the day is checked, but always stored as
0.
================
*/
void CupSetupOptions(CupDataT *CupPtr, short Ref, short Ball, short Speed, short Wind, short TimeOfDay,
        short ProfFoul, short Pushing, short BackPass, short Offside)
{
    if (!CupPtr) {
        ExitPrintf("Invalid Pointer in CupSetUpOptions()" __FILE__);
    }

    if (Ref < 0 || Ref > 32) {
        ExitPrintf("Invalid Referee %d, Complib\\Cups.c CupSetupOptions", Ref);
    } else {
        CupPtr->CupRules.Ref = Ref;
    }

    if (Ball < 0 || (Ball > 10 && Ball != 12)) {
        ExitPrintf("Invalid BallType %d, Complib\\Cups.c CupSetupOptions", Ball);
    } else {
        CupPtr->CupRules.BallStyle = Ball;
    }

    if (Speed < 0 || Speed > 3) {
        ExitPrintf("Invalid GameSpeed %d, Complib\\Cups.c CupSetupOptions", Speed);
    } else {
        CupPtr->CupRules.Speed = Speed;
    }

    if (Wind < 0 || Wind > 4) {
        ExitPrintf("Invalid Wind %d, Complib\\Cups.c CupSetupOptions", Wind);
    } else {
        CupPtr->CupRules.Wind = Wind;
    }

    if (TimeOfDay < 0 || TimeOfDay > 3) {
        ExitPrintf("Invalid TimeOfDay %d, Complib\\Cups.c CupSetupOptions", TimeOfDay);
    } else {
        CupPtr->CupRules.TimeOfDay = 0;
    }

    if (ProfFoul < 0 || ProfFoul > 1) {
        ExitPrintf("Invalid ProfFoul %d, Complib\\Cups.c CupSetupOptions", ProfFoul);
    } else {
        CupPtr->CupRules.ProfFoul = ProfFoul;
    }

    if (Pushing < 0 || Pushing > 1) {
        ExitPrintf("Invalid Pushing %d, Complib\\Cups.c CupSetupOptions", Pushing);
    } else {
        CupPtr->CupRules.Pushing = Pushing;
    }

    if (BackPass < 0 || BackPass > 1) {
        ExitPrintf("Invalid Pushing %d, Complib\\Cups.c CupSetupOptions", BackPass);
    } else {
        CupPtr->CupRules.BackPass = BackPass;
    }

    if (Offside < 0 || Offside > 1) {
        ExitPrintf("Invalid Offside %d, Complib\\Cups.c CupSetupOptions", Offside);
    } else {
        CupPtr->CupRules.Offside = Offside;
    }
}

/*
================
ClearTeamsInCup

Frees the places of all teams
================
*/
void ClearTeamsInCup(CupDataT *CupPtr)
{
    short i;

    if (!CupPtr) {
        ExitPrintf("Invalid Pointer in ClearTeamsInCup()" __FILE__);
    }

    for (i = 0; i < 64; i++) {
        CupPtr->TeamInfo[i].TeamNo = TEAM_NONE;
    }
}

/*
================
ClearCupStructs

Frees the places of all teams, forgets all fixtures and results, and marks the rules as not set
================
*/
void ClearCupStructs(CupDataT *CupPtr)
{
    short i;
    short j;

    if (!CupPtr) {
        ExitPrintf("Invalid Pointer in ClearCupStructs()" __FILE__);
    }

    for (i = 0; i < 64; i++) {
        CupPtr->TeamInfo[i].TeamNo = TEAM_NONE;
        CupPtr->TeamInfo[i].Marker = 0;
        CupPtr->TeamInfo[i].Tactic = 0;
        memset(CupPtr->TeamInfo[i].Celebration, 0, sizeof(CupPtr->TeamInfo[i].Celebration) - 1);
        memset(CupPtr->TeamInfo[i].Anthem, 0, sizeof(CupPtr->TeamInfo[i].Anthem) - 1);
    }

    CupPtr->CupRules.NoOfTeams = 0;

    for (j = 0; j < 6; j++) {
        CupPtr->CupRounds[j].CupRoundRules.NoOfLegs = 1;
        CupPtr->CupRounds[j].CupRoundRules.DrawnMatchRule = 3;
        CupPtr->CupRounds[j].CupRoundRules.AwayGoalRule = 0;
        for (i = 0; i < CupPtr->CupRounds[j].CupRoundRules.NoOfFixtures; i++) {
            CupPtr->CupRounds[j].CupFixtures[i].HomeTeamId = -1;
            CupPtr->CupRounds[j].CupFixtures[i].AwayTeamId = -1;
            CupPtr->CupRounds[j].CupFixtures[i].HomeScore = -1;
            CupPtr->CupRounds[j].CupFixtures[i].AwayScore = -1;
            CupPtr->CupRounds[j].CupFixtures[i].Leg = -1;
            CupPtr->CupRounds[j].CupFixtures[i].HomeTeamsLeg1Score = -1;
            CupPtr->CupRounds[j].CupFixtures[i].AwayTeamsLeg1Score = -1;
            CupPtr->CupRounds[j].CupFixtures[i].PenWinner = 0;
        }
    }
}

/*
================
GetTeamId_Cup

The entry in TeamInfo[] of a team, given by its number in TeamNameTable[]; -1 if it isn't in the cup
================
*/
short GetTeamId_Cup(CupDataT *CupPtr, short Team)
{
    short i;

    if (!CupPtr) {
        ExitPrintf("Invalid Pointer in GetTeamId_Cup()" __FILE__);
    }

    for (i = 0; i < CupPtr->CupRules.NoOfTeams; i++) {
        if (CupPtr->TeamInfo[i].TeamNo == Team) {
            return i;
        }
    }

    ExitPrintf("Invalid Team %d, CompLib\\Cup.c GetTeamId_Cup()", Team);
    return -1;
}

/*
================
EnterTeamIntoCup

Puts a team, given by its number in TeamNameTable[], on the first free place. FALSE when the cup is full.
================
*/
short EnterTeamIntoCup(CupDataT *CupPtr, short Team, short Control)
{
    short i;

    if (!CupPtr) {
        ExitPrintf("Invalid Pointer in EnterTeamIntoCup()" __FILE__);
    }

    for (i = 0; i < CupPtr->CupRules.NoOfTeams; i++) {
        if (CupPtr->TeamInfo[i].TeamNo == TEAM_NONE) {
            if (i < 0 || i >= 64) {
                ExitPrintf("Invalid Index into CupPtr->TeamInfo[] %d, Complib\\Cup.c EnterTeamIntoLeague", i);
            }

            CupPtr->TeamInfo[i].TeamNo = Team;
            CupPtr->TeamInfo[i].Control = Control;
            CupPtr->TeamInfo[i].Tactic = TeamNameTable[Team].Tactic;
            return TRUE;
        }
    }

    return FALSE;
}

/*
================
CreateCupFixtures

Draws the first round. With two legs the second one has the same teams the other way round.
================
*/
void CreateCupFixtures(CupDataT *CupPtr)
{
    short i;
    short NumFixturesForRound;
    short StartRound;
    short Team;    // our name

    if (!CupPtr) {
        ExitPrintf("Invalid Pointer in CreateCupFixtures()" __FILE__);
    }

    for (i = 0; i < 64; i++) {
        if (i < CupPtr->CupRules.NoOfTeams) {
            TheHat[i] = i;
        } else {
            TheHat[i] = TEAM_NONE;
        }
    }

    NumFixturesForRound = CupPtr->CupRules.NoOfTeams / 2;
    StartRound = CupPtr->CupRules.StartRoundIndex;

    for (i = 0; i < CupPtr->CupRounds[StartRound].CupRoundRules.NoOfFixtures; i++) {
        if (i < NumFixturesForRound) {
            Team = PickATeamFromTheHat();
            CupPtr->CupRounds[StartRound].CupFixtures[i].HomeTeamId = Team;
            Team = PickATeamFromTheHat();
            CupPtr->CupRounds[StartRound].CupFixtures[i].AwayTeamId = Team;
            CupPtr->CupRounds[StartRound].CupFixtures[i].Leg = 1;
            if (CupPtr->CupRounds[StartRound].CupRoundRules.NoOfLegs == 2) {
                CupPtr->CupRounds[StartRound].CupFixtures[i + NumFixturesForRound].HomeTeamId =
                        CupPtr->CupRounds[StartRound].CupFixtures[i].AwayTeamId;
                CupPtr->CupRounds[StartRound].CupFixtures[i + NumFixturesForRound].AwayTeamId =
                        CupPtr->CupRounds[StartRound].CupFixtures[i].HomeTeamId;
                CupPtr->CupRounds[StartRound].CupFixtures[i + NumFixturesForRound].Leg = 2;
            }
        } else {
            break;
        }
    }
}

/*
================
PickATeamFromTheHat

Takes one of the teams in the hat by chance, and closes the gap that it leaves
================
*/
short PickATeamFromTheHat(void)
{
    short Counter;
    short TeamNo;
    short i;
    short j;
    short Index;    // our name
    short Temp;    // our name

    for (Counter = 0; TheHat[Counter] != TEAM_NONE; Counter++) { }

    if (Counter <= 0) {
        ExitPrintf("NoTeamsToDraw in PickATeamFromTheHat");
    }

    Index = rand() % Counter;
    TeamNo = TheHat[Index];

    TheHat[Index] = TEAM_NONE;

    for (i = 0; i < 63; i++) {
        for (j = 0; j < 63; j++) {
            if (TheHat[j] > TheHat[j + 1]) {
                Temp = TheHat[j];
                TheHat[j] = TheHat[j + 1];
                TheHat[j + 1] = Temp;
            }
        }
    }

    return TeamNo;
}

/*
================
GetNumberOfTeamsInCup

How many teams are in the cup
================
*/
short GetNumberOfTeamsInCup(CupDataT *CupPtr)
{
    if (!CupPtr) {
        ExitPrintf("Invalid Pointer in GetNumberOfTeamsInCup()" __FILE__);
    }

    return CupPtr->CupRules.NoOfTeams;
}

/*
================
GetHomeTeam_Cup

The number in TeamNameTable[] of the team that plays at home in a fixture; TEAM_NONE while it isn't known who that is
================
*/
short GetHomeTeam_Cup(CupDataT *CupPtr, short Round, short Slot)
{
    short id;

    if (!CupPtr) {
        ExitPrintf("Invalid Pointer in GetHomeTeam_Cup()" __FILE__);
    }

    // BUG: a round 6 and a slot of NoOfFixtures are too high already. The functions like this one have the same
    if (Round < 0 || Round > 6) {
        ExitPrintf("Invalid Round %d, Complib\\Cup.c GetHomeTeam_Cup() ", Round);
    }

    if (Slot < 0 || Slot > CupPtr->CupRounds[Round].CupRoundRules.NoOfFixtures) {
        ExitPrintf("Invalid Slot %d, Complib\\Cup.c GetHomeTeam_Cup() ", Slot);
    }

    id = CupPtr->CupRounds[Round].CupFixtures[Slot].HomeTeamId;
    if (id == -1) {
        return TEAM_NONE;
    }

    return CupPtr->TeamInfo[id].TeamNo;
}

/*
================
GetMarkerHomeTeam_Cup

The marker of the team that plays at home in a fixture; 255 while it isn't known who that is
================
*/
short GetMarkerHomeTeam_Cup(CupDataT *CupPtr, short Round, short Slot)
{
    short id;

    if (!CupPtr) {
        ExitPrintf("Invalid Pointer in GetMarkerHomeTeam_Cup()" __FILE__);
    }

    if (Round < 0 || Round > 6) {
        ExitPrintf("Invalid Round %d, Complib\\Cup.c GetmarkerHomeTeam_Cup() ", Round);
    }

    if (Slot < 0 || Slot > CupPtr->CupRounds[Round].CupRoundRules.NoOfFixtures) {
        ExitPrintf("Invalid Slot %d, Complib\\Cup.c GetmarkerHomeTeam_Cup() ", Slot);
    }

    id = CupPtr->CupRounds[Round].CupFixtures[Slot].HomeTeamId;
    if (id == -1) {
        return 255;
    }

    return CupPtr->TeamInfo[id].Marker;
}

/*
================
GetTacticHomeTeam_Cup

The tactic of the team that plays at home in a fixture; 255 while it isn't known who that is
================
*/
short GetTacticHomeTeam_Cup(CupDataT *CupPtr, short Round, short Slot)
{
    short id;

    if (!CupPtr) {
        ExitPrintf("Invalid Pointer in GetTacticHomeTeam_Cup()" __FILE__);
    }

    if (Round < 0 || Round > 6) {
        ExitPrintf("Invalid Round %d, Complib\\Cup.c GettacticHomeTeam_Cup() ", Round);
    }

    if (Slot < 0 || Slot > CupPtr->CupRounds[Round].CupRoundRules.NoOfFixtures) {
        ExitPrintf("Invalid Slot %d, Complib\\Cup.c GettacticHomeTeam_Cup() ", Slot);
    }

    id = CupPtr->CupRounds[Round].CupFixtures[Slot].HomeTeamId;
    if (id == -1) {
        return 255;
    }

    return CupPtr->TeamInfo[id].Tactic;
}

/*
================
GetAwayTeam_Cup

The number in TeamNameTable[] of the team that plays away in a fixture; TEAM_NONE while it isn't known who that is
================
*/
short GetAwayTeam_Cup(CupDataT *CupPtr, short Round, short Slot)
{
    short id;

    if (!CupPtr) {
        ExitPrintf("Invalid Pointer in GetAwayTeam_Cup()" __FILE__);
    }

    if (Round < 0 || Round > 6) {
        ExitPrintf("Invalid Round %d, Complib\\Cup.c GetAwayTeam_Cup() ", Round);
    }

    if (Slot < 0 || Slot > CupPtr->CupRounds[Round].CupRoundRules.NoOfFixtures) {
        ExitPrintf("Invalid Slot %d, Complib\\Cup.c GetAwayTeam_Cup() ", Slot);
    }

    id = CupPtr->CupRounds[Round].CupFixtures[Slot].AwayTeamId;
    if (id == -1) {
        return TEAM_NONE;
    }

    return CupPtr->TeamInfo[id].TeamNo;
}

/*
================
GetMarkerAwayTeam_Cup

The marker of the team that plays away in a fixture; 255 while it isn't known who that is
================
*/
short GetMarkerAwayTeam_Cup(CupDataT *CupPtr, short Round, short Slot)
{
    short id;

    if (!CupPtr) {
        ExitPrintf("Invalid Pointer in GetMarkerAwayTeam_Cup()" __FILE__);
    }

    if (Round < 0 || Round > 6) {
        ExitPrintf("Invalid Round %d, Complib\\Cup.c GetmarkerAwayTeam_Cup() ", Round);
    }

    if (Slot < 0 || Slot > CupPtr->CupRounds[Round].CupRoundRules.NoOfFixtures) {
        ExitPrintf("Invalid Slot %d, Complib\\Cup.c GetmarkerAwayTeam_Cup() ", Slot);
    }

    id = CupPtr->CupRounds[Round].CupFixtures[Slot].AwayTeamId;
    if (id == -1) {
        return 255;
    }

    return CupPtr->TeamInfo[id].Marker;
}

/*
================
GetTacticAwayTeam_Cup

The tactic of the team that plays away in a fixture; 255 while it isn't known who that is
================
*/
short GetTacticAwayTeam_Cup(CupDataT *CupPtr, short Round, short Slot)
{
    short id;

    if (!CupPtr) {
        ExitPrintf("Invalid Pointer in GetTacticAwayTEam_Cup()" __FILE__);
    }

    if (Round < 0 || Round > 6) {
        ExitPrintf("Invalid Round %d, Complib\\Cup.c GettacticAwayTeam_Cup() ", Round);
    }

    if (Slot < 0 || Slot > CupPtr->CupRounds[Round].CupRoundRules.NoOfFixtures) {
        ExitPrintf("Invalid Slot %d, Complib\\Cup.c GettacticAwayTeam_Cup() ", Slot);
    }

    id = CupPtr->CupRounds[Round].CupFixtures[Slot].AwayTeamId;
    if (id == -1) {
        return 255;
    }

    return CupPtr->TeamInfo[id].Tactic;
}

/*
================
GetStartRound_Cup

The first round of the cup, from 0 with 64 teams to 5 for the final
================
*/
short GetStartRound_Cup(CupDataT *CupPtr)
{
    if (!CupPtr) {
        ExitPrintf("Invalid Pointer in GetStartRound_Cup()" __FILE__);
    }

    return CupPtr->CupRules.StartRoundIndex;
}

/*
================
GetLegsForRound_Cup

Whether a round has one or two legs
================
*/
short GetLegsForRound_Cup(CupDataT *CupPtr, short Round)
{
    if (!CupPtr) {
        ExitPrintf("Invalid Pointer in GetLegsForRound_Cup()" __FILE__);
    }

    if (Round >= 6) {
        ExitPrintf("Invalid Round in GetLegsForRound_Cup()" __FILE__);
    }

    return CupPtr->CupRounds[Round].CupRoundRules.NoOfLegs;
}

/*
================
GetNextFixtureRoundSlot_Cup

Finds the first fixture that hasn't been played yet, and writes its round and its place there. FALSE when the cup is over.
================
*/
short GetNextFixtureRoundSlot_Cup(CupDataT *CupPtr, short *Round, short *Slot)
{
    short TempRound;
    short TempSlot;

    if (!CupPtr) {
        ExitPrintf("Invalid Pointer in GetNextFixtureRoundSLot_Cup()" __FILE__);
    }

    TempRound = CupPtr->CupRules.StartRoundIndex;

    for (; TempRound < 6; TempRound++) {
        for (TempSlot = 0; TempSlot < CupPtr->CupRounds[TempRound].CupRoundRules.NoOfFixtures; TempSlot++) {
            if (CupPtr->CupRounds[TempRound].CupFixtures[TempSlot].HomeTeamId != -1) {
                if (CupPtr->CupRounds[TempRound].CupFixtures[TempSlot].HomeScore == -1) {
                    *Round = TempRound;
                    *Slot = TempSlot;
                    return TRUE;
                }
            }
        }
    }

    return FALSE;
}

/*
================
PlayNextMatch_Cup

Works out the next match that nobody has played yet, and enters its result
================
*/
void PlayNextMatch_Cup(CupDataT *CupPtr)
{
    short Round;
    short Slot;
    short away_score;
    short home_score;
    short HomeTeam;    // our name
    short AwayTeam;    // our name

    if (!CupPtr) {
        ExitPrintf("Invalid Pointer in PlayNextMatch_Cup()" __FILE__);
    }

    GetNextFixtureRoundSlot_Cup(CupPtr, &Round, &Slot);
    HomeTeam = GetHomeTeam_Cup(CupPtr, Round, Slot);
    AwayTeam = GetAwayTeam_Cup(CupPtr, Round, Slot);

    PredictMatch(HomeTeam, AwayTeam, &home_score, &away_score);
    UpdateCup(CupPtr, home_score, away_score, Round, Slot);
}

/*
================
UpdateCup

Enters the result of a match. The winner of the fixture goes on to the next round, or has won the cup. A draw is decided by the rules of the round:
more matches, penalties or chance after one leg; the goals of both legs, goals away and then chance after two.
================
*/
void UpdateCup(CupDataT *CupPtr, short HomeScore, short AwayScore, short Round, short Slot)
{
    short HomeTeam;
    short AwayTeam;
    short Flag;
    short Winner;
    short NumFixturesForRound;
    short Legs;
    short i;
    short IndexH;    // our name
    short IndexA;    // our name

    if (!CupPtr) {
        ExitPrintf("Invalid Pointer in UpdateCup()" __FILE__);
    }

    if (Round < 0 || Round >= 6) {
        ExitPrintf("Invalid Round Number %d, CupLib\\Cups.c UpdateCup", Round);
    }

    if (Slot < 0 || Slot >= CupPtr->CupRounds[Round].CupRoundRules.NoOfFixtures) {
        ExitPrintf("Invalid Slot Number %d, CupLib\\Cups.c UpdateCup", Slot);
    }

    IndexH = CupPtr->CupRounds[Round].CupFixtures[Slot].HomeTeamId;
    IndexA = CupPtr->CupRounds[Round].CupFixtures[Slot].AwayTeamId;

    CupPtr->TeamInfo[IndexH].Tactic = Tactic[0];
    CupPtr->TeamInfo[IndexA].Tactic = Tactic[1];

    Legs = GetLegsForRound_Cup(CupPtr, Round);

    if (Legs == 1) {
        if (HomeScore > AwayScore) {
            Winner = CupPtr->CupRounds[Round].CupFixtures[Slot].HomeTeamId;
        } else if (HomeScore < AwayScore) {
            Winner = CupPtr->CupRounds[Round].CupFixtures[Slot].AwayTeamId;
        } else if (CupPtr->CupRounds[Round].CupRoundRules.DrawnMatchRule == 0 || CupPtr->CupRounds[Round].CupRoundRules.DrawnMatchRule == 1) {
            // the match is played again until somebody wins, at the latest 2:1 after 21 draws
            HomeTeam = GetHomeTeam_Cup(CupPtr, Round, Slot);
            AwayTeam = GetAwayTeam_Cup(CupPtr, Round, Slot);

            Flag = 0;
            i = 0;
            do {
                PredictMatch(HomeTeam, AwayTeam, &HomeScore, &AwayScore);
                if (i > 20) {
                    HomeScore = 2;
                    AwayScore = 1;
                }

                if (HomeScore != AwayScore) {
                    if (HomeScore > AwayScore) {
                        Winner = CupPtr->CupRounds[Round].CupFixtures[Slot].HomeTeamId;
                    } else if (HomeScore < AwayScore) {
                        Winner = CupPtr->CupRounds[Round].CupFixtures[Slot].AwayTeamId;
                    }

                    Flag = 1;
                }

                i++;
            } while (Flag == 0);
        } else if (CupPtr->CupRounds[Round].CupFixtures[Slot].PenWinner == 1) {
            if (GetLegOfFixture_Cup(CupPtr, Round, Slot) == 1) {
                Winner = CupPtr->CupRounds[Round].CupFixtures[Slot].HomeTeamId;
            } else {
                Winner = CupPtr->CupRounds[Round].CupFixtures[Slot].AwayTeamId;
            }
        } else if (CupPtr->CupRounds[Round].CupFixtures[Slot].PenWinner == 2) {
            if (GetLegOfFixture_Cup(CupPtr, Round, Slot) == 1) {
                Winner = CupPtr->CupRounds[Round].CupFixtures[Slot].AwayTeamId;
            } else {
                Winner = CupPtr->CupRounds[Round].CupFixtures[Slot].HomeTeamId;
            }
        } else if ((rand() & 1) == 0) {
            Winner = CupPtr->CupRounds[Round].CupFixtures[Slot].HomeTeamId;
            CupPtr->CupRounds[Round].CupFixtures[Slot].PenWinner = 1;
        } else {
            Winner = CupPtr->CupRounds[Round].CupFixtures[Slot].AwayTeamId;
            CupPtr->CupRounds[Round].CupFixtures[Slot].PenWinner = 2;
        }
    } else if (CupPtr->CupRounds[Round].CupFixtures[Slot].Leg == 1) {
        // the second leg stands half of the round's teams behind the first, with home and away exchanged
        CupPtr->CupRounds[Round].CupFixtures[Slot + GetNoOfTeamsInRound(Round) / 2].HomeTeamsLeg1Score = AwayScore;
        CupPtr->CupRounds[Round].CupFixtures[Slot + GetNoOfTeamsInRound(Round) / 2].AwayTeamsLeg1Score = HomeScore;
    } else if (HomeScore + CupPtr->CupRounds[Round].CupFixtures[Slot].HomeTeamsLeg1Score
            > AwayScore + CupPtr->CupRounds[Round].CupFixtures[Slot].AwayTeamsLeg1Score) {
        Winner = CupPtr->CupRounds[Round].CupFixtures[Slot].HomeTeamId;
    } else if (HomeScore + CupPtr->CupRounds[Round].CupFixtures[Slot].HomeTeamsLeg1Score
            < AwayScore + CupPtr->CupRounds[Round].CupFixtures[Slot].AwayTeamsLeg1Score) {
        Winner = CupPtr->CupRounds[Round].CupFixtures[Slot].AwayTeamId;
    } else if (CupPtr->CupRounds[Round].CupRoundRules.AwayGoalRule == 1) {
        if (CupPtr->CupRounds[Round].CupFixtures[Slot].HomeTeamsLeg1Score > AwayScore) {
            Winner = CupPtr->CupRounds[Round].CupFixtures[Slot].HomeTeamId;
        } else if (CupPtr->CupRounds[Round].CupFixtures[Slot].HomeTeamsLeg1Score < AwayScore) {
            Winner = CupPtr->CupRounds[Round].CupFixtures[Slot].AwayTeamId;
        } else if ((rand() & 1) == 0) {
            Winner = CupPtr->CupRounds[Round].CupFixtures[Slot].HomeTeamId;
            CupPtr->CupRounds[Round].CupFixtures[Slot].PenWinner = 2;
        } else {
            Winner = CupPtr->CupRounds[Round].CupFixtures[Slot].AwayTeamId;
            CupPtr->CupRounds[Round].CupFixtures[Slot].PenWinner = 1;
        }
    } else {
        // BUG: chance decides here (and above) without a look at PenWinner, even when the penalties have just been played (Func_Done() in m_mn13.c)
        if ((rand() & 1) == 0) {
            Winner = CupPtr->CupRounds[Round].CupFixtures[Slot].HomeTeamId;
            CupPtr->CupRounds[Round].CupFixtures[Slot].PenWinner = 2;
        } else {
            Winner = CupPtr->CupRounds[Round].CupFixtures[Slot].AwayTeamId;
            CupPtr->CupRounds[Round].CupFixtures[Slot].PenWinner = 1;
        }
    }

    NumFixturesForRound = GetNoOfTeamsInRound(Round + 1) / 2;

    CupPtr->CupRounds[Round].CupFixtures[Slot].HomeScore = HomeScore;
    CupPtr->CupRounds[Round].CupFixtures[Slot].AwayScore = AwayScore;

    // BUG: after a round of 64 teams (0) nobody goes on
    if (Round != 0 && Round != 5) {
        if (CupPtr->CupRounds[Round].CupFixtures[Slot].Leg == Legs) {
            for (i = 0; i < CupPtr->CupRounds[Round + 1].CupRoundRules.NoOfFixtures; i++) {
                if (CupPtr->CupRounds[Round + 1].CupFixtures[i].HomeTeamId == -1) {
                    CupPtr->CupRounds[Round + 1].CupFixtures[i].HomeTeamId = Winner;
                    CupPtr->CupRounds[Round + 1].CupFixtures[i].Leg = 1;
                    if (CupPtr->CupRounds[Round + 1].CupRoundRules.NoOfLegs == 2) {
                        CupPtr->CupRounds[Round + 1].CupFixtures[i + NumFixturesForRound].AwayTeamId = Winner;
                        CupPtr->CupRounds[Round + 1].CupFixtures[i + NumFixturesForRound].Leg = 2;
                    }
                    break;
                } else if (CupPtr->CupRounds[Round + 1].CupFixtures[i].AwayTeamId == -1) {
                    CupPtr->CupRounds[Round + 1].CupFixtures[i].AwayTeamId = Winner;
                    CupPtr->CupRounds[Round + 1].CupFixtures[i].Leg = 1;
                    if (CupPtr->CupRounds[Round + 1].CupRoundRules.NoOfLegs == 2) {
                        CupPtr->CupRounds[Round + 1].CupFixtures[i + NumFixturesForRound].HomeTeamId = Winner;
                        CupPtr->CupRounds[Round + 1].CupFixtures[i + NumFixturesForRound].Leg = 2;
                    }
                    break;
                }
            }
        }
    }

    if (Round == 5) {
        CupPtr->Winner = Winner;
    }
}

/*
================
GetNoOfTeamsInRound

How many teams play in a round: 64 in round 0, 2 in round 5; 0 for any other number
================
*/
short GetNoOfTeamsInRound(short Rounds)
{
    if (Rounds == 0) {
        return 64;
    }

    if (Rounds == 1) {
        return 32;
    }

    if (Rounds == 2) {
        return 16;
    }

    if (Rounds == 3) {
        return 8;
    }

    if (Rounds == 4) {
        return 4;
    }

    if (Rounds == 5) {
        return 2;
    }

    return 0;
}

/*
================
GetLegOfFixture_Cup

Whether a fixture is the first (1) or the second leg (2)
================
*/
short GetLegOfFixture_Cup(CupDataT *CupPtr, short Round, short Slot)
{
    if (!CupPtr) {
        ExitPrintf("Invalid Pointer in GetLegOfFixtureCup()" __FILE__);
    }

    if (Round < 0 || Round >= 6) {
        ExitPrintf("Invalid Round Number CompLib\\Cup.c GetLegOfFixture_Cup()");
    }

    if (Slot >= CupPtr->CupRounds[Round].CupRoundRules.NoOfFixtures || Slot < 0) {
        ExitPrintf("Invalid Slot Number CompLib\\Cup.c GetLegOfFixture_Cup()");
    }

    return CupPtr->CupRounds[Round].CupFixtures[Slot].Leg;
}

/*
================
GetAwayTeamScore_Cup

The goals of the team away in a fixture; -1 while it hasn't been played
================
*/
short GetAwayTeamScore_Cup(CupDataT *CupPtr, short Round, short Slot)
{
    if (!CupPtr) {
        ExitPrintf("Invalid Pointer in GetAwayTeamScore_Cup()" __FILE__);
    }

    if (Round < 0 || Round >= 6) {
        ExitPrintf("Invalid Round Number CompLib\\Cup.c GetLegOfFixture_Cup()");
    }

    if (Slot >= CupPtr->CupRounds[Round].CupRoundRules.NoOfFixtures || Slot < 0) {
        ExitPrintf("Invalid Slot Number CompLib\\Cup.c GetLegOfFixture_Cup()");
    }

    return CupPtr->CupRounds[Round].CupFixtures[Slot].AwayScore;
}

/*
================
GetHomeTeamScore_Cup

The goals of the team at home in a fixture; -1 while it hasn't been played
================
*/
short GetHomeTeamScore_Cup(CupDataT *CupPtr, short Round, short Slot)
{
    if (!CupPtr) {
        ExitPrintf("Invalid Pointer in GetHomeTeamScore_Cup()" __FILE__);
    }

    if (Round < 0 || Round >= 6) {
        ExitPrintf("Invalid Round Number CompLib\\Cup.c GetLegOfFixture_Cup()");
    }

    if (Slot >= CupPtr->CupRounds[Round].CupRoundRules.NoOfFixtures || Slot < 0) {
        ExitPrintf("Invalid Slot Number CompLib\\Cup.c GetLegOfFixture_Cup()");
    }

    return CupPtr->CupRounds[Round].CupFixtures[Slot].HomeScore;
}

/*
================
FixtureHasBeenPlayed_Cup
================
*/
short FixtureHasBeenPlayed_Cup(CupDataT *CupPtr, short Round, short Slot)
{
    if (!CupPtr) {
        ExitPrintf("Invalid Pointer in FixtureHasBeenPlayed_Cup()" __FILE__);
    }

    if (Round < 0 || Round >= 6) {
        ExitPrintf("Invalid Round Number CompLib\\Cup.c GetLegOfFixture_Cup()");
    }

    if (Slot >= CupPtr->CupRounds[Round].CupRoundRules.NoOfFixtures || Slot < 0) {
        ExitPrintf("Invalid Slot Number CompLib\\Cup.c GetLegOfFixture_Cup()");
    }

    return CupPtr->CupRounds[Round].CupFixtures[Slot].AwayScore != -1;
}

/*
================
GetPenaltyFlag

Who has won the penalties of a fixture: 1 or 2, or 0 when there were none. For the first of two legs it looks at the second.
================
*/
short GetPenaltyFlag(CupDataT *CupPtr, short Round, short Slot)
{
    short SecondLegSlot;    // our name

    if (!CupPtr) {
        ExitPrintf("Invalid Pointer in GetPenaltyFlag()" __FILE__);
    }

    if (Round < 0 || Round >= 6) {
        ExitPrintf("Invalid Round Number CompLib\\Cup.c GetPenaltyFlag()");
    }

    if (Slot >= CupPtr->CupRounds[Round].CupRoundRules.NoOfFixtures || Slot < 0) {
        ExitPrintf("Invalid Slot Number CompLib\\Cup.c GetPenaltyFlag()");
    }

    if (GetLegsForRound_Cup(CupPtr, Round) == 2 && CupPtr->CupRounds[Round].CupFixtures[Slot].Leg == 1) {
        SecondLegSlot = GetSecondLegSlot(CupPtr, Round, Slot);
        if (SecondLegSlot == -1) {
            ExitPrintf("No Second Leg for fixture CompLib\\Cup.c GetPenaltyFlag()");
        } else {
            return CupPtr->CupRounds[Round].CupFixtures[SecondLegSlot].PenWinner;
        }
    }

    return CupPtr->CupRounds[Round].CupFixtures[Slot].PenWinner;
}

/*
================
GetAwayTeamLeg1Score_Cup

The goals that the team away had in the first leg; -1 if there was none
================
*/
short GetAwayTeamLeg1Score_Cup(CupDataT *CupPtr, short Round, short Slot)
{
    if (!CupPtr) {
        ExitPrintf("Invalid Pointer in GetAwayTeamLeg1Score_Cup()" __FILE__);
    }

    if (Round < 0 || Round >= 6) {
        ExitPrintf("Invalid Round Number CompLib\\Cup.c GetLegOfFixture_Cup()");
    }

    if (Slot >= CupPtr->CupRounds[Round].CupRoundRules.NoOfFixtures || Slot < 0) {
        ExitPrintf("Invalid Slot Number CompLib\\Cup.c GetLegOfFixture_Cup()");
    }

    return CupPtr->CupRounds[Round].CupFixtures[Slot].AwayTeamsLeg1Score;
}

/*
================
GetHomeTeamLeg1Score_Cup

The goals that the team at home had in the first leg; -1 if there was none
================
*/
short GetHomeTeamLeg1Score_Cup(CupDataT *CupPtr, short Round, short Slot)
{
    if (!CupPtr) {
        ExitPrintf("Invalid Pointer in GetHOmeTeamLeg1Score_Cup()" __FILE__);
    }

    if (Round < 0 || Round >= 6) {
        ExitPrintf("Invalid Round Number CompLib\\Cup.c GetLegOfFixture_Cup()");
    }

    if (Slot >= CupPtr->CupRounds[Round].CupRoundRules.NoOfFixtures || Slot < 0) {
        ExitPrintf("Invalid Slot Number CompLib\\Cup.c GetLegOfFixture_Cup()");
    }

    return CupPtr->CupRounds[Round].CupFixtures[Slot].HomeTeamsLeg1Score;
}

/*
================
GetHomeTeamControl_Cup

Whether a person (1) or the computer (0) plays the team at home in a fixture; 255 while it isn't known who that is
================
*/
short GetHomeTeamControl_Cup(CupDataT *CupPtr, short Round, short Slot)
{
    short id;

    if (!CupPtr) {
        ExitPrintf("Invalid Pointer in GetHomeTeamControl_Cup()" __FILE__);
    }

    if (Round < 0 || Round > 6) {
        ExitPrintf("Invalid Round %d, Complib\\Cup.c GetHomeTeamControl_Cup() ", Round);
    }

    if (Slot < 0 || Slot > CupPtr->CupRounds[Round].CupRoundRules.NoOfFixtures) {
        ExitPrintf("Invalid Slot %d, Complib\\Cup.c GetHomeTeamControl_Cup() ", Slot);
    }

    id = CupPtr->CupRounds[Round].CupFixtures[Slot].HomeTeamId;
    if (id == -1) {
        return 255;
    }

    return CupPtr->TeamInfo[id].Control;
}

/*
================
GetAwayTeamControl_Cup

Whether a person (1) or the computer (0) plays the team away in a fixture; 255 while it isn't known who that is
================
*/
short GetAwayTeamControl_Cup(CupDataT *CupPtr, short Round, short Slot)
{
    short id;

    if (!CupPtr) {
        ExitPrintf("Invalid Pointer in GetAwayTeamControl_Cup()" __FILE__);
    }

    if (Round < 0 || Round > 6) {
        ExitPrintf("Invalid Round %d, Complib\\Cup.c GetAwayTeamControl_Cup() ", Round);
    }

    if (Slot < 0 || Slot > CupPtr->CupRounds[Round].CupRoundRules.NoOfFixtures) {
        ExitPrintf("Invalid Slot %d, Complib\\Cup.c GetAwayTeaControl_Cup() ", Slot);
    }

    id = CupPtr->CupRounds[Round].CupFixtures[Slot].AwayTeamId;
    if (id == -1) {
        return 255;
    }

    return CupPtr->TeamInfo[id].Control;
}

/*
================
GetCupName
================
*/
char *GetCupName(CupDataT *CupPtr)
{
    if (!CupPtr) {
        ExitPrintf("Invalid Pointer in GetCupName()" __FILE__);
    }

    return CupPtr->CupName;
}

/*
================
CupMakeOptionsValidForGame

Copies the rules of the cup to the options that the next match uses: what happens after a draw, and the goals of the first leg where they count
================
*/
void CupMakeOptionsValidForGame(CupDataT *CupPtr)
{
    short Slot;
    short Round;
    EnterGameInfoT *Info;

    Info = GetEnterInfo();

    if (!CupPtr) {
        ExitPrintf("Invalid Pointer in CupMakeOptionsValidForGame()" __FILE__);
    }

    if (CupPtr->CupRules.Ref == 32) {
        RandomRef = 1;
    } else {
        RandomRef = 0;
        Referee = CupPtr->CupRules.Ref;
    }

    BallType = CupPtr->CupRules.BallStyle;

    WindOption = CupPtr->CupRules.Wind;

    Proffesional = CupPtr->CupRules.ProfFoul;
    Pushing = CupPtr->CupRules.Pushing;
    Backpass = CupPtr->CupRules.BackPass;
    Offside = CupPtr->CupRules.Offside;
    SubsAllowed = CupPtr->CupRules.SubsRule;
    PitchOption = CupPtr->CupRules.PitchType;
    HalfLength = CupPtr->CupRules.Duration;

    GetNextFixtureRoundSlot_Cup(CupPtr, &Round, &Slot);
    if (CupPtr->CupRounds[Round].CupRoundRules.AwayGoalRule == 1) {
        if (GetLegOfFixture_Cup(CupPtr, Round, Slot) == 2) {
            Info->PlayOptions.AwayGoalsRule = ON;
            Info->TeamInfo[0].OldGoals = GetHomeTeamLeg1Score_Cup(CupPtr, Round, Slot);
            Info->TeamInfo[1].OldGoals = GetAwayTeamLeg1Score_Cup(CupPtr, Round, Slot);
        }
    }

    if ((GetLegOfFixture_Cup(CupPtr, Round, Slot) == 1 && GetLegsForRound_Cup(CupPtr, Round) == 1)
            || (GetLegOfFixture_Cup(CupPtr, Round, Slot) == 2 && GetLegsForRound_Cup(CupPtr, Round) == 2)) {
        if (CupPtr->CupRounds[Round].CupRoundRules.DrawnMatchRule == 0) {
            Info->PlayOptions.ExtraTime = OFF;
            Info->PlayOptions.Penalties = OFF;
            Info->PlayOptions.GoldenGoals = OFF;
            Info->PlayOptions.Replay = ON;
        } else if (CupPtr->CupRounds[Round].CupRoundRules.DrawnMatchRule == 1) {
            Info->PlayOptions.ExtraTime = ON;
            Info->PlayOptions.Penalties = OFF;
            Info->PlayOptions.GoldenGoals = OFF;
            Info->PlayOptions.Replay = ON;
        } else if (CupPtr->CupRounds[Round].CupRoundRules.DrawnMatchRule == 2) {
            Info->PlayOptions.ExtraTime = ON;
            Info->PlayOptions.Penalties = ON;
            Info->PlayOptions.GoldenGoals = ON;
            Info->PlayOptions.Replay = OFF;
        } else if (CupPtr->CupRounds[Round].CupRoundRules.DrawnMatchRule == 3) {
            Info->PlayOptions.ExtraTime = ON;
            Info->PlayOptions.Penalties = ON;
            Info->PlayOptions.GoldenGoals = OFF;
            Info->PlayOptions.Replay = OFF;
        }
    } else {
        Info->PlayOptions.ExtraTime = OFF;
        Info->PlayOptions.Penalties = OFF;
        Info->PlayOptions.GoldenGoals = OFF;
        Info->PlayOptions.Replay = OFF;
    }
}

/*
================
ForceWorldCupDraw

Fills the first round of the World Cup's knock-out matches the way it has to be: the winner of a group meets the second of another
================
*/
void ForceWorldCupDraw(CupDataT *CupPtr)
{
    short Round;    // our name

    Round = CupPtr->CupRules.StartRoundIndex;

    CupPtr->CupRounds[Round].CupFixtures[0].HomeTeamId = 0;
    CupPtr->CupRounds[Round].CupFixtures[0].AwayTeamId = 3;
    CupPtr->CupRounds[Round].CupFixtures[1].HomeTeamId = 5;
    CupPtr->CupRounds[Round].CupFixtures[1].AwayTeamId = 6;
    CupPtr->CupRounds[Round].CupFixtures[2].HomeTeamId = 8;
    CupPtr->CupRounds[Round].CupFixtures[2].AwayTeamId = 11;
    CupPtr->CupRounds[Round].CupFixtures[3].HomeTeamId = 14;
    CupPtr->CupRounds[Round].CupFixtures[3].AwayTeamId = 13;
    CupPtr->CupRounds[Round].CupFixtures[4].HomeTeamId = 1;
    CupPtr->CupRounds[Round].CupFixtures[4].AwayTeamId = 2;
    CupPtr->CupRounds[Round].CupFixtures[5].HomeTeamId = 4;
    CupPtr->CupRounds[Round].CupFixtures[5].AwayTeamId = 7;
    CupPtr->CupRounds[Round].CupFixtures[6].HomeTeamId = 9;
    CupPtr->CupRounds[Round].CupFixtures[6].AwayTeamId = 10;
    CupPtr->CupRounds[Round].CupFixtures[7].HomeTeamId = 15;
    CupPtr->CupRounds[Round].CupFixtures[7].AwayTeamId = 12;
}

/*
================
GetCupWinner

The number in TeamNameTable[] of the team that has won the cup
================
*/
short GetCupWinner(CupDataT *CupPtr)
{
    if (!CupPtr) {
        ExitPrintf("Invalid Pointer in GetCupWinner()" __FILE__);
    }

    return CupPtr->TeamInfo[CupPtr->Winner].TeamNo;
}

/*
================
GiveCupTeamMusic

Stores the names of a team's anthem and of the music that it celebrates with
================
*/
void GiveCupTeamMusic(CupDataT *CupPtr, short Team, char *Anthem, char *Celebration)
{
    short id;    // our name

    id = GetTeamId_Cup(CupPtr, Team);

    sprintf(CupPtr->TeamInfo[id].Anthem, "%s", Anthem);
    sprintf(CupPtr->TeamInfo[id].Celebration, "%s", Celebration);
}

/*
================
GiveCupTeamExtras

Stores the marker and the tactic of a team
================
*/
void GiveCupTeamExtras(CupDataT *CupPtr, short Team, short Marker, short Tactic)
{
    short id;    // our name

    id = GetTeamId_Cup(CupPtr, Team);

    CupPtr->TeamInfo[id].Marker = Marker;
    CupPtr->TeamInfo[id].Tactic = Tactic;
}

/*
================
GetAnthem_Cup

The name of a team's anthem, for a team given by its number in TeamNameTable[]
================
*/
char *GetAnthem_Cup(CupDataT *CupPtr, short Team)
{
    short id;    // our name

    id = GetTeamId_Cup(CupPtr, Team);
    return CupPtr->TeamInfo[id].Anthem;
}

/*
================
GetCelebration_Cup

The name of the music that a team celebrates with, for a team given by its number in TeamNameTable[]
================
*/
char *GetCelebration_Cup(CupDataT *CupPtr, short Team)
{
    short id;    // our name

    id = GetTeamId_Cup(CupPtr, Team);
    return CupPtr->TeamInfo[id].Celebration;
}

/*
================
GetMarkerTeam_Cup

The marker of a team, for a team given by its number in TeamNameTable[]
================
*/
short GetMarkerTeam_Cup(CupDataT *CupPtr, short Team)
{
    short index;

    if (!CupPtr) {
        ExitPrintf("Invalid Pointer in GetMarkerTeam_Cup()" __FILE__);
    }

    index = GetTeamId_Cup(CupPtr, Team);

    if (index < 0 || index >= 64) {
        ExitPrintf("invalid index into CupPtr->TeamInfo[] %d  CompLib\\Cup.c GetMarkerTeam_Cup()", index);
    }

    return CupPtr->TeamInfo[index].Marker;
}

/*
================
GetTacticTeam_Cup

For a team given by its number in TeamNameTable[]
================
*/
short GetTacticTeam_Cup(CupDataT *CupPtr, short Team)
{
    short index;

    if (!CupPtr) {
        ExitPrintf("Invalid Pointer in GetTacticHOmeTeam_Cup()" __FILE__);
    }

    index = GetTeamId_Cup(CupPtr, Team);

    if (index < 0 || index >= 64) {
        ExitPrintf("invalid index into CupPtr->TeamInfo[] %d  CompLib\\Cup.c GetTacticHomeTeam_League()", index);
    }

    return CupPtr->TeamInfo[index].Tactic;
}

/*
================
GetTeamControl_Cup

Whether a person (1) or the computer (0) plays a team, given by its number in TeamNameTable[]; -1 if it isn't in the cup
================
*/
short GetTeamControl_Cup(CupDataT *CupPtr, short TempTeam)
{
    short i;

    if (!CupPtr) {
        ExitPrintf("Invalid Pointer in GetTeamControl_Cup()" __FILE__);
    }

    for (i = 0; i < GetNumberOfTeamsInCup(CupPtr); i++) {
        if (CupPtr->TeamInfo[i].TeamNo == TempTeam) {
            return CupPtr->TeamInfo[i].Control;
        }
    }

    ExitPrintf("Invalid Team %d, CompLib\\League.c GetTeamControl_League()", TempTeam);
    return -1;
}

/*
================
GetSecondLegSlot

Finds the second leg of a fixture, the one with the same teams the other way round, from CurrentSlot on; -1 if there is none
================
*/
short GetSecondLegSlot(CupDataT *CupPtr, short Round, short CurrentSlot)
{
    short i;

    for (i = CurrentSlot; i < CupPtr->CupRounds[Round].CupRoundRules.NoOfFixtures; i++) {
        if (GetHomeTeam_Cup(CupPtr, Round, CurrentSlot) == GetAwayTeam_Cup(CupPtr, Round, i)
                && GetAwayTeam_Cup(CupPtr, Round, CurrentSlot) == GetHomeTeam_Cup(CupPtr, Round, i)) {
            return i;
        }
    }

    return -1;
}

/*
================
SetPenWinner_Cup

Stores who has won the penalties of a fixture: 1 or 2
================
*/
void SetPenWinner_Cup(CupDataT *CupPtr, short Round, short Slot, short Winner)
{
    if (!CupPtr) {
        ExitPrintf("Invalid Pointer in SetPenWinner_Cup()" __FILE__);
    }

    if (Round < 0 || Round >= 6) {
        ExitPrintf("Invalid Round Number CompLib\\Cup.c SetPenWinner_Cup()");
    }

    if (Slot >= CupPtr->CupRounds[Round].CupRoundRules.NoOfFixtures || Slot < 0) {
        ExitPrintf("Invalid Slot Number CompLib\\Cup.c SetPenWinner_Cup()");
    }

    CupPtr->CupRounds[Round].CupFixtures[Slot].PenWinner = Winner;
}

/*
================
FreeMemory_Cup

Frees the fixtures of all six rounds
================
*/
void FreeMemory_Cup(CupDataT *CupPtr)
{
    short i;

    for (i = 0; i < 6; i++) {
        if (CupPtr->CupRounds[i].CupFixtures) {
            FreeMemory(&CupPtr->CupRounds[i].CupFixtures);
        }
    }
}

/*
================
CupSetupAfterOptions

Changes how long the matches last, after the options have been chosen
================
*/
void CupSetupAfterOptions(CupDataT *CupPtr, short Duration)
{
    if (!CupPtr) {
        ExitPrintf("Invalid Pointer in CupSetUp()" __FILE__);
    }

    if (Duration < 0 || Duration > 3) {
        ExitPrintf("Invalid Number In Duration:%d CompLib\\Cup.c CupSetup", Duration);
    } else {
        CupPtr->CupRules.Duration = Duration;
    }
}
