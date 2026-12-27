// wc_qual.c -- the European qualifiers of the World Cup: nine groups (league.c), five play-offs (cups.c), one list with the fixtures of both,
// and the World Cup that comes from them

#include "common.h"

short AsiaTeams[] = { 6, 34 };
short AfricaTeams[] = { 51, 81, 84, 93, 88 };
short SAmericaTeams[] = { 132, 138, 137, 134, 140 };
short NAmericaTeams[] = { 107, 131, 118 };
short EuropeTeams[] = { 192, 190, 165, 198, 189, 159, 197, 179, 166, 162, 177, 196, 200, 173 };
WCQ_EuroDataT WCQ_European;

/*
================
WCQ_EuroSetUp

Makes the European qualifiers of the World Cup ready: five groups of six teams and four of five, five play-offs with two legs, and the list of all
fixtures
================
*/
void WCQ_EuroSetUp(WCQ_EuroDataT *WCQ_EuroPtr, short PitchType, short Duration)
{
    short i;
    char string[32];
    short QualifierLegs[6] = { 1, 1, 1, 1, 1, 2 };
    short QualifierDrawRule[6] = { 3, 3, 3, 3, 3, 3 };
    short QualifierAwayGoalRule[6] = { 1, 1, 1, 1, 1, 1 };

    if (!WCQ_EuroPtr) {
        ExitPrintf("Invalid Pointer in WCQ_EuroSetUp() " __FILE__);
    }

    ClearWCQEuro(WCQ_EuroPtr);

    if (PitchType < 0 || PitchType > 4) {
        ExitPrintf("Invalid Number In PitchType:%d CompLibWorldCup.c WorldCupSetup", PitchType);
    } else {
        WCQ_EuroPtr->Rules.PitchType = PitchType;
    }

    if (Duration < 0 || Duration > 3) {
        ExitPrintf("Invalid Number In Duration:%d CompLibWorldCup.c WorldCupSetup", Duration);
    } else {
        WCQ_EuroPtr->Rules.Duration = Duration;
    }

    for (i = 0; i < 9; i++) {
        sprintf(string, "%s %d", GetTextAddr(1031), i + 1);
        if (i < 5) {
            LeagueSetup(&WCQ_EuroPtr->WCQ_EuroGroup[i], 6, 2, 3, 0, 1, 2, 3,
                    WCQ_EuroPtr->Rules.PitchType, WCQ_EuroPtr->Rules.Duration, string);
            LeagueSetupOptions(&WCQ_EuroPtr->WCQ_EuroGroup[i], WCQ_EuroPtr->Rules.Ref,
                    WCQ_EuroPtr->Rules.BallStyle, WCQ_EuroPtr->Rules.Speed,
                    WCQ_EuroPtr->Rules.Wind, WCQ_EuroPtr->Rules.TimeOfDay,
                    WCQ_EuroPtr->Rules.ProfFoul, WCQ_EuroPtr->Rules.Pushing,
                    WCQ_EuroPtr->Rules.BackPass, WCQ_EuroPtr->Rules.Offside);
        } else {
            LeagueSetup(&WCQ_EuroPtr->WCQ_EuroGroup[i], 5, 2, 3, 0, 1, 2, 3,
                    WCQ_EuroPtr->Rules.PitchType, WCQ_EuroPtr->Rules.Duration, string);
            LeagueSetupOptions(&WCQ_EuroPtr->WCQ_EuroGroup[i], WCQ_EuroPtr->Rules.Ref,
                    WCQ_EuroPtr->Rules.BallStyle, WCQ_EuroPtr->Rules.Speed,
                    WCQ_EuroPtr->Rules.Wind, WCQ_EuroPtr->Rules.TimeOfDay,
                    WCQ_EuroPtr->Rules.ProfFoul, WCQ_EuroPtr->Rules.Pushing,
                    WCQ_EuroPtr->Rules.BackPass, WCQ_EuroPtr->Rules.Offside);
        }
    }

    sprintf(string, "%s", GetTextAddr(1040));

    for (i = 0; i < 5; i++) {
        CupSetup(&WCQ_EuroPtr->PlayOff[i], 1, QualifierLegs, QualifierDrawRule, QualifierAwayGoalRule, 3,
                WCQ_EuroPtr->Rules.PitchType, WCQ_EuroPtr->Rules.Duration, string);
        CupSetupOptions(&WCQ_EuroPtr->PlayOff[i], WCQ_EuroPtr->Rules.Ref,
                WCQ_EuroPtr->Rules.BallStyle, WCQ_EuroPtr->Rules.Speed,
                WCQ_EuroPtr->Rules.Wind, WCQ_EuroPtr->Rules.TimeOfDay,
                WCQ_EuroPtr->Rules.ProfFoul, WCQ_EuroPtr->Rules.Pushing,
                WCQ_EuroPtr->Rules.BackPass, WCQ_EuroPtr->Rules.Offside);
    }

    WCQ_CreateFixtureListEuro(WCQ_EuroPtr);
}

/*
================
ClearWCQEuro

Frees the places of all 50 teams, and empties the list of the fixtures
================
*/
void ClearWCQEuro(WCQ_EuroDataT *WCQ_EuroPtr)
{
    short i;

    if (!WCQ_EuroPtr) {
        ExitPrintf("Invalid Pointer in ClearWCQEuro() " __FILE__);
    }

    WCQ_EuroPtr->Rules.PitchType = 4;
    WCQ_EuroPtr->Rules.Duration = 1;

    for (i = 0; i < 50; i++) {
        WCQ_EuroPtr->TeamInfo[i].TeamNo = TEAM_NONE;
        WCQ_EuroPtr->TeamInfo[i].Control = 0;
        WCQ_EuroPtr->TeamInfo[i].Marker = 0;
        WCQ_EuroPtr->TeamInfo[i].Tactic = 0;
        memset(WCQ_EuroPtr->TeamInfo[i].Celebration, 0, sizeof(WCQ_EuroPtr->TeamInfo[i].Celebration) - 1);
        memset(WCQ_EuroPtr->TeamInfo[i].Anthem, 0, sizeof(WCQ_EuroPtr->TeamInfo[i].Anthem) - 1);
    }

    for (i = 0; i < 240; i++) {
        WCQ_EuroPtr->Fixtures[i].GroupPtr = NULL;
        WCQ_EuroPtr->Fixtures[i].Played = 0;
    }
}

/*
================
WCQ_CreateFixtureListEuro

Makes the list of all fixtures: one match of each group in turn until all are used up, then the two legs of the five play-offs
================
*/
void WCQ_CreateFixtureListEuro(WCQ_EuroDataT *WCQ_EuroPtr)
{
    short fixture_total;
    short TempGroupFixturesRemain[240];
    short i;
    short j;
    short Counter;
    short Group;

    if (!WCQ_EuroPtr) {
        ExitPrintf("Invalid Pointer in WCQ_CreateFixtureListEuro() " __FILE__);
    }

    fixture_total = 0;

    for (i = 0; i < 9; i++) {
        fixture_total += GetTotalFixtures_League(&WCQ_EuroPtr->WCQ_EuroGroup[i]);
        TempGroupFixturesRemain[i] = GetTotalFixtures_League(&WCQ_EuroPtr->WCQ_EuroGroup[i]);
    }

    Counter = 0;
    Group = 0;
    do {
        if (Group >= 9) {
            Group = 0;
        }

        if (TempGroupFixturesRemain[Group] > 0) {
            WCQ_EuroPtr->Fixtures[Counter].GroupPtr = &WCQ_EuroPtr->WCQ_EuroGroup[Group];
            WCQ_EuroPtr->Fixtures[Counter].Played = 0;
            WCQ_EuroPtr->Fixtures[Counter].PlayOffPtr = NULL;
            TempGroupFixturesRemain[Group]--;
            Counter++;
        }

        Group++;
    } while (Counter < fixture_total);

    for (i = 0, j = 0; i < 10; ) {
        WCQ_EuroPtr->Fixtures[Counter + i].GroupPtr = NULL;
        WCQ_EuroPtr->Fixtures[Counter + i].Played = 0;
        WCQ_EuroPtr->Fixtures[Counter + i].PlayOffPtr = &WCQ_EuroPtr->PlayOff[j];
        i++;
        if (i % 2 == 0) {
            j++;
        }
    }
}

/*
================
ProcessFixtureList_WCQ

Finds out from the groups and the play-offs which fixtures of the list have been played, after a saved competition has been loaded
================
*/
void ProcessFixtureList_WCQ(WCQ_EuroDataT *WCQ_EuroPtr)
{
    short i;
    short FixtureIndex;
    short GroupIndex;
    short SlotCounter[9];
    LeagueDataT *GroupPtrs[9];
    CupDataT *PlayOffPtr;
    short group_fixture_total;

    if (!WCQ_EuroPtr) {
        ExitPrintf("Invalid Pointer in ProcessFixtureList_WCQ() " __FILE__);
    }

    group_fixture_total = 0;
    for (i = 0; i < 9; i++) {
        SlotCounter[i] = 0;
        GroupPtrs[i] = NULL;
        group_fixture_total += GetTotalFixtures_League(&WCQ_EuroPtr->WCQ_EuroGroup[i]);
    }

    for (FixtureIndex = 0; FixtureIndex < group_fixture_total; FixtureIndex++) {
        if (WCQ_EuroPtr->Fixtures[FixtureIndex].GroupPtr) {
            for (GroupIndex = 0; GroupIndex < 9; GroupIndex++) {
                if (GroupPtrs[GroupIndex] == WCQ_EuroPtr->Fixtures[FixtureIndex].GroupPtr || !GroupPtrs[GroupIndex]) {
                    break;
                }
            }

            if (GroupIndex >= 9) {
                ExitPrintf("Invalid GroupIndex ProcessFixtureList_WCQ()" __FILE__);
            }

            if (!GroupPtrs[GroupIndex]) {
                GroupPtrs[GroupIndex] = WCQ_EuroPtr->Fixtures[FixtureIndex].GroupPtr;
            }

            if (GetNextFixtureSlot_League(GroupPtrs[GroupIndex]) > SlotCounter[GroupIndex]
                    || GetNextFixtureSlot_League(GroupPtrs[GroupIndex]) == -1) {
                WCQ_EuroPtr->Fixtures[FixtureIndex].Played = 1;
                SlotCounter[GroupIndex]++;
            }
        }
    }

    for (PlayOffPtr = NULL; FixtureIndex < group_fixture_total + 10; FixtureIndex++) {
        if (PlayOffPtr != WCQ_EuroPtr->Fixtures[FixtureIndex].PlayOffPtr) {
            PlayOffPtr = WCQ_EuroPtr->Fixtures[FixtureIndex].PlayOffPtr;
            if (GetHomeTeamScore_Cup(PlayOffPtr, 5, 0) != -1) {
                WCQ_EuroPtr->Fixtures[FixtureIndex].Played = 1;
            }
        } else {
            if (GetHomeTeamScore_Cup(PlayOffPtr, 5, 1) != -1) {
                WCQ_EuroPtr->Fixtures[FixtureIndex].Played = 1;
            }
        }
    }
}

/*
================
WCQ_EnterTeamIntoEuro

Puts a team, given by its number in TeamNameTable[], on the first free place. FALSE when all 50 are taken.
================
*/
short WCQ_EnterTeamIntoEuro(WCQ_EuroDataT *WCQ_EuroPtr, short Team, short Control)
{
    short i;

    if (!WCQ_EuroPtr) {
        ExitPrintf("Invalid Pointer in WCQ_EnterTeamsIntoEuro() " __FILE__);
    }

    for (i = 0; i < 50; i++) {
        if (WCQ_EuroPtr->TeamInfo[i].TeamNo == TEAM_NONE) {
            WCQ_EuroPtr->TeamInfo[i].TeamNo = Team;
            WCQ_EuroPtr->TeamInfo[i].Control = Control;
            return TRUE;
        }
    }

    return FALSE;
}

/*
================
WCQ_SortTeamsEuro

Draws the groups. The 50 teams go into five pots, the best into the first, and each group gets one team by chance from each pot. The last pot has 14
teams, so the first five groups get a second one from it.
================
*/
void WCQ_SortTeamsEuro(WCQ_EuroDataT *WCQ_EuroPtr)
{
    short TempTeamList[50];
    short Pot[5][14];
    short PotIndex;
    short TeamIndex;
    short NextPot;
    short GroupIndex;
    short i;
    short Temp;
    short TeamId;    // our name

    if (!WCQ_EuroPtr) {
        ExitPrintf("Invalid Pointer in WCQ_SortTeamsEuro() " __FILE__);
    }

    for (PotIndex = 0; PotIndex < 5; PotIndex++) {
        for (TeamIndex = 0; TeamIndex < 14; TeamIndex++) {
            Pot[PotIndex][TeamIndex] = -1;
        }
    }

    for (i = 0; i < 50; i++) {
        TempTeamList[i] = WCQ_EuroPtr->TeamInfo[i].TeamNo;
    }

    for (PotIndex = 0; PotIndex < 5; PotIndex++) {
        NextPot = 0;
        for (TeamIndex = 0; NextPot == 0; TeamIndex++) {
            if ((TeamIndex >= 8 && PotIndex < 4) || TeamIndex >= 14) {
                NextPot = 1;
            }

            Temp = 0;
            i = 0;
            do {
                if (TeamNameTable[TempTeamList[i]].Rating > TeamNameTable[TempTeamList[Temp]].Rating) {
                    Temp = i;
                }

                i++;
            } while (TempTeamList[i] != TEAM_NONE && i < 50);

            Pot[PotIndex][TeamIndex] = TempTeamList[Temp];

            for (i = Temp; i < 49; i++) {
                TempTeamList[i] = TempTeamList[i + 1];
            }

            TempTeamList[i] = TEAM_NONE;
        }
    }

    for (GroupIndex = 0; GroupIndex < 9; GroupIndex++) {
        for (PotIndex = 0; PotIndex < 5; PotIndex++) {
            Temp = rand() % (9 - GroupIndex);
            TeamId = GetTeamId_WCQ_Euro(WCQ_EuroPtr, Pot[PotIndex][Temp]);
            EnterTeamIntoLeague(&WCQ_EuroPtr->WCQ_EuroGroup[GroupIndex],
                    WCQ_EuroPtr->TeamInfo[TeamId].TeamNo, WCQ_EuroPtr->TeamInfo[TeamId].Control);
            for (i = Temp; i < 13; i++) {
                Pot[PotIndex][i] = Pot[PotIndex][i + 1];
            }

            Pot[PotIndex][i] = TEAM_NONE;

            if (PotIndex == 4 && GroupIndex < 5) {
                TeamId = GetTeamId_WCQ_Euro(WCQ_EuroPtr, Pot[PotIndex][0]);
                EnterTeamIntoLeague(&WCQ_EuroPtr->WCQ_EuroGroup[GroupIndex],
                        WCQ_EuroPtr->TeamInfo[TeamId].TeamNo, WCQ_EuroPtr->TeamInfo[TeamId].Control);
                for (i = 0; i < 13; i++) {
                    Pot[PotIndex][i] = Pot[PotIndex][i + 1];
                }

                Pot[PotIndex][i] = TEAM_NONE;
            }
        }
    }
}

/*
================
GetTeamId_WCQ_Euro

The entry in TeamInfo[] of a team, given by its number in TeamNameTable[]; -1 if it isn't in the qualifiers
================
*/
short GetTeamId_WCQ_Euro(WCQ_EuroDataT *WCQ_EuroPtr, short Team)
{
    short i;

    if (!WCQ_EuroPtr) {
        ExitPrintf("Invalid Pointer in GetTeamId_WCQ_Euro() " __FILE__);
    }

    for (i = 0; i < 50; i++) {
        if (WCQ_EuroPtr->TeamInfo[i].TeamNo == Team) {
            return i;
        }
    }

    ExitPrintf("Invalid Team %d, CompLibWC_Qual.c GetTeamId_WCQ_Euro()", Team);
    return -1;
}

/*
================
GetGroupFromFixture_WCQ_Euro

The group that a fixture belongs to; NULL if it is a play-off or there is no such fixture
================
*/
LeagueDataT *GetGroupFromFixture_WCQ_Euro(WCQ_EuroDataT *WCQ_EuroPtr, short Index)
{
    if (!WCQ_EuroPtr) {
        ExitPrintf("Invalid Pointer in GetGroupFromFixture_WCQ_Euro() " __FILE__);
    }

    if (Index < 240) {
        return WCQ_EuroPtr->Fixtures[Index].GroupPtr;
    }

    ExitPrintf("Invalid Fixture Slot %d,ComplibWorldCup.c GetGroupFromFixture_WorldCup", Index);
    return NULL;
}

/*
================
IsThereAFixture_WCQ_Euro

The first fixture that hasn't been played yet; -1 when the qualifiers are over
================
*/
short IsThereAFixture_WCQ_Euro(WCQ_EuroDataT *WCQ_EuroPtr)
{
    short i;

    if (!WCQ_EuroPtr) {
        ExitPrintf("Invalid Pointer in IsThereAFixture_WCQ_Euro() " __FILE__);
    }

    for (i = 0; i < 240; i++) {
        if (WCQ_EuroPtr->Fixtures[i].Played == 0 && WCQ_EuroPtr->Fixtures[i].GroupPtr) {
            return i;
        }

        if (WCQ_EuroPtr->Fixtures[i].Played == 0 && WCQ_EuroPtr->Fixtures[i].PlayOffPtr) {
            return i;
        }
    }

    return -1;
}

/*
================
PlayNextMatch_WCQ_Euro

Works out a match of a group that nobody plays, and enters its result. slot is its place in the list of all fixtures.
================
*/
void PlayNextMatch_WCQ_Euro(WCQ_EuroDataT *WCQ_EuroPtr, short Index)
{
    if (!WCQ_EuroPtr) {
        ExitPrintf("Invalid Pointer in GetNextMatch_WCQ_Euro() " __FILE__);
    }

    if (WCQ_EuroPtr->Fixtures[Index].GroupPtr) {
        PlayNextMatch_League(WCQ_EuroPtr->Fixtures[Index].GroupPtr);
        WCQ_EuroPtr->Fixtures[Index].Played = 1;
    } else {
        ExitPrintf("Invalid Fixture Slot %d,ComplibWorldCup.c PlayNextMatch_WorldCup", Index);
    }
}

/*
================
ProgressRound_Euro_WCQualifiers

When the matches of the groups are over, the second of each group and one team from Asia are drawn for the five play-offs
================
*/
void ProgressRound_Euro_WCQualifiers(WCQ_EuroDataT *WCQ_EuroPtr)
{
    short i;
    short j;
    short index;
    short Counter;
    short Marker[25];
    short Tactics[25];
    short TeamArray[25][2];
    char AnthemArray[25][20];
    char CelebrationArray[25][20];
    short AsiaTeams[4] = { 1, 12, 41, 42 };
    short TeamNo;    // our name
    short Control;    // our name

    if (!WCQ_EuroPtr) {
        ExitPrintf("Invalid Pointer ProgressRound_Euro_WCQualifiers() " __FILE__);
    }

    for (i = 0; i < 9; i++) {
        TeamArray[i][0] = GetTeamNoFromPosition_League(&WCQ_EuroPtr->WCQ_EuroGroup[i], 2);
        TeamArray[i][1] = GetTeamControl_League(&WCQ_EuroPtr->WCQ_EuroGroup[i], TeamArray[i][0]);
        sprintf(AnthemArray[i], "%s", GetAnthem_League(&WCQ_EuroPtr->WCQ_EuroGroup[i], TeamArray[i][0]));
        sprintf(CelebrationArray[i], "%s", GetCelebration_League(&WCQ_EuroPtr->WCQ_EuroGroup[i], TeamArray[i][0]));

        Marker[i] = GetMarkerTeam_League(&WCQ_EuroPtr->WCQ_EuroGroup[i], TeamArray[i][0]);
        Tactics[i] = GetTacticTeam_League(&WCQ_EuroPtr->WCQ_EuroGroup[i], TeamArray[i][0]);
    }

    // a team from Asia is the tenth. It has no marker and no tactic of its own
    TeamArray[i][0] = AsiaTeams[rand() % 4];
    TeamArray[i][1] = 0;
    AnthemArray[i][0] = 0;
    CelebrationArray[i][0] = 0;

    Counter = 10;

    for (i = 0; i < 5; i++) {
        ClearTeamsInCup(&WCQ_EuroPtr->PlayOff[i]);
        for (j = 0; j < 2; j++) {
            if (Counter != 0) {
                index = rand() % Counter;
            } else {
                index = 0;
            }

            TeamNo = TeamArray[index][0];
            Control = TeamArray[index][1];
            EnterTeamIntoCup(&WCQ_EuroPtr->PlayOff[i], TeamNo, Control);
            // BUG: the last team takes the free place without its music, marker and tactic, so it gets those of the team that has just left
            TeamArray[index][0] = TeamArray[Counter - 1][0];
            TeamArray[index][1] = TeamArray[Counter - 1][1];

            GiveCupTeamMusic(&WCQ_EuroPtr->PlayOff[i], TeamNo, AnthemArray[index], CelebrationArray[index]);

            GiveCupTeamExtras(&WCQ_EuroPtr->PlayOff[i], TeamNo, Marker[index], Tactics[index]);

            Counter--;
        }
    }
}

/*
================
GetNextPlayoffPtr

The play-off that comes next, or the last one when all have been played
================
*/
CupDataT *GetNextPlayoffPtr(WCQ_EuroDataT *WCQ_EuroPtr)
{
    short i;

    if (!WCQ_EuroPtr) {
        ExitPrintf("Invalid Pointer in GetNextPlayOffPtr() " __FILE__);
    }

    for (i = 0; i < 240; i++) {
        if (WCQ_EuroPtr->Fixtures[i].Played == 0 && WCQ_EuroPtr->Fixtures[i].PlayOffPtr) {
            return WCQ_EuroPtr->Fixtures[i].PlayOffPtr;
        }
    }

    return WCQ_EuroPtr->Fixtures[i - 1].PlayOffPtr;
}

/*
================
IsGameKnockOut_EWCQ

Whether a fixture is a play-off
================
*/
short IsGameKnockOut_EWCQ(WCQ_EuroDataT *WCQ_EuroPtr, short Slot)
{
    if (!WCQ_EuroPtr) {
        ExitPrintf("Invalid Pointer in IsGameKnockOut_EWC() " __FILE__);
    }

    if (Slot < 0 || Slot >= 240) {
        ExitPrintf("Invalid Fixture Slot %d,ComplibWorldCup.c GetGroupFromFixture_WorldCup", Slot);
    }

    return WCQ_EuroPtr->Fixtures[Slot].GroupPtr == NULL;
}

/*
================
PlayNextMatch_WCQ_EuroPlayOff

Works out a match of a play-off that nobody plays, and enters its result. slot is its place in the list of all fixtures.
================
*/
void PlayNextMatch_WCQ_EuroPlayOff(WCQ_EuroDataT *WCQ_EuroPtr, short Index)
{
    if (!WCQ_EuroPtr) {
        ExitPrintf("Invalid Pointer in GetNextMatch_WCQ_EuroPlayOff() " __FILE__);
    }

    if (WCQ_EuroPtr->Fixtures[Index].PlayOffPtr) {
        PlayNextMatch_Cup(WCQ_EuroPtr->Fixtures[Index].PlayOffPtr);
        WCQ_EuroPtr->Fixtures[Index].Played = 1;
    } else {
        ExitPrintf("Invalid Fixture Slot %d,ComplibWorldCup.c GetNextMatch_WCQ_EuroPlayOff() ", Index);
    }
}

/*
================
SetUpTheWorldCupFromQualifiers

Makes the World Cup from the qualifiers: three teams that needn't qualify, the winners of the nine groups and of the five play-offs, and teams of
the other continents that are always the same
================
*/
void SetUpTheWorldCupFromQualifiers(WCQ_EuroDataT *WCQ_EuroPtr)
{
    short Teams[32][2];
    char AnthemArray[32][20];
    char CelebrationArray[32][20];
    short Marker[32];
    short Tactics[32];
    short Counter;
    short i;

    if (!WCQ_EuroPtr) {
        ExitPrintf("Invalid Pointer in SetUpTheWorldCupFromQualifiers() " __FILE__);
    }

    // BUG: these three get no music, no marker and no tactic, although all 32 are handed on below: theirs are whatever lay on the stack
    Counter = 0;
    Teams[Counter][0] = 171;
    Teams[Counter][1] = 0;
    Counter++;
    Teams[Counter][0] = 14;
    Teams[Counter][1] = 0;
    Counter++;
    Teams[Counter][0] = 18;
    Teams[Counter][1] = 0;
    Counter++;

    for (i = 0; i < 9; i++, Counter++) {
        Teams[Counter][0] = GetTeamNoFromPosition_League(&WCQ_EuroPtr->WCQ_EuroGroup[i], 1);
        Teams[Counter][1] = GetTeamControl_League(&WCQ_EuroPtr->WCQ_EuroGroup[i], Teams[Counter][0]);
        sprintf(AnthemArray[Counter], "%s", GetAnthem_League(&WCQ_EuroPtr->WCQ_EuroGroup[i], Teams[Counter][0]));
        sprintf(CelebrationArray[Counter], "%s", GetCelebration_League(&WCQ_EuroPtr->WCQ_EuroGroup[i], Teams[Counter][0]));
        Marker[Counter] = GetMarkerTeam_League(&WCQ_EuroPtr->WCQ_EuroGroup[i], Teams[Counter][0]);
        Tactics[Counter] = GetTacticTeam_League(&WCQ_EuroPtr->WCQ_EuroGroup[i], Teams[Counter][0]);
    }

    for (i = 0; i < 5; i++, Counter++) {
        Teams[Counter][0] = GetCupWinner(&WCQ_EuroPtr->PlayOff[i]);
        Teams[Counter][1] = GetTeamControl_Cup(&WCQ_EuroPtr->PlayOff[i], Teams[Counter][0]);

        sprintf(AnthemArray[Counter], "%s", GetAnthem_Cup(&WCQ_EuroPtr->PlayOff[i], Teams[Counter][0]));
        sprintf(CelebrationArray[Counter], "%s", GetCelebration_Cup(&WCQ_EuroPtr->PlayOff[i], Teams[Counter][0]));
        Marker[Counter] = GetMarkerTeam_Cup(&WCQ_EuroPtr->PlayOff[i], Teams[Counter][0]);
        Tactics[Counter] = GetTacticTeam_Cup(&WCQ_EuroPtr->PlayOff[i], Teams[Counter][0]);
    }

    for (i = 0; i < 5; i++, Counter++) {
        Teams[Counter][0] = AfricaTeams[i];
        Teams[Counter][1] = 0;
        sprintf(AnthemArray[Counter], "");
        sprintf(CelebrationArray[Counter], "");
        Marker[Counter] = 0;
        Tactics[Counter] = TeamNameTable[Teams[Counter][0]].Tactic;
    }

    for (i = 0; i < 2; i++, Counter++) {
        Teams[Counter][0] = AsiaTeams[i];
        Teams[Counter][1] = 0;
        sprintf(AnthemArray[Counter], "");
        sprintf(CelebrationArray[Counter], "");
        Marker[Counter] = 0;
        Tactics[Counter] = TeamNameTable[Teams[Counter][0]].Tactic;
    }

    for (i = 0; i < 5; i++, Counter++) {
        Teams[Counter][0] = SAmericaTeams[i];
        Teams[Counter][1] = 0;
        sprintf(AnthemArray[Counter], "");
        sprintf(CelebrationArray[Counter], "");
        Marker[Counter] = 0;
        Tactics[Counter] = TeamNameTable[Teams[Counter][0]].Tactic;
    }

    for (i = 0; i < 3; i++, Counter++) {
        Teams[Counter][0] = NAmericaTeams[i];
        Teams[Counter][1] = 0;
        sprintf(AnthemArray[Counter], "");
        sprintf(CelebrationArray[Counter], "");
        Marker[Counter] = 0;
        Tactics[Counter] = TeamNameTable[Teams[Counter][0]].Tactic;
    }

    WorldCupSetUp(&WorldCupDesigner, WCQ_European.Rules.PitchType, WCQ_European.Rules.Duration, 1);
    WorldCupSetupOptions(&WorldCupDesigner, WCQ_EuroPtr->Rules.Ref,
            WCQ_EuroPtr->Rules.BallStyle, WCQ_EuroPtr->Rules.Speed,
            WCQ_EuroPtr->Rules.Wind, WCQ_EuroPtr->Rules.TimeOfDay,
            WCQ_EuroPtr->Rules.ProfFoul, WCQ_EuroPtr->Rules.Pushing,
            WCQ_EuroPtr->Rules.BackPass, WCQ_EuroPtr->Rules.Offside);

    for (i = 0; i < Counter; i++) {
        EnterTeamIntoWorldCup(&WorldCupDesigner, Teams[i][0], Teams[i][1]);
        GiveWorldCupTeamMusic(&WorldCupDesigner, Teams[i][0], AnthemArray[i], CelebrationArray[i]);
        GiveWorldCupTeamExtras(&WorldCupDesigner, Teams[i][0], Marker[i], Tactics[i]);
    }

    SortOutWorldCupDraw(&WorldCupDesigner, 1);
}

/*
================
GetGroupFromTeamNo_WCQEuro

The group in WCQ_European of a team, given by its number in TeamNameTable[]; NULL if it is in none
================
*/
LeagueDataT *GetGroupFromTeamNo_WCQEuro(short Team)
{
    short i;
    short j;
    short TeamNo;    // our name

    for (i = 0; i < 9; i++) {
        for (j = 0; j < 6; j++) {
            if (i < 5 || j < 5) {
                TeamNo = GetTeamNoFromPosition_League(&WCQ_European.WCQ_EuroGroup[i], j + 1);
                if (TeamNo == Team) {
                    return &WCQ_European.WCQ_EuroGroup[i];
                }
            }
        }
    }

    ExitPrintf("Invalid Team in GetGroupFromTeamNo_WC() " __FILE__);
    return NULL;
}

/*
================
GetPlayOffFromTeam

The play-off in WCQ_European of a team, given by its number in TeamNameTable[]; NULL if it is in none
================
*/
CupDataT *GetPlayOffFromTeam(WCQ_EuroDataT *WCQ_Ptr, short ViewSquad)
{
    short i;

    for (i = 0; i < 5; i++) {
        if (GetAwayTeam_Cup(&WCQ_Ptr->PlayOff[i], 5, 0) == ViewSquad || GetHomeTeam_Cup(&WCQ_Ptr->PlayOff[i], 5, 0) == ViewSquad) {
            return &WCQ_Ptr->PlayOff[i];
        }
    }

    ExitPrintf("Invalid Team in GetplayOffFromTeamNo_WC() " __FILE__);
    return NULL;
}

/*
================
WCQ_EuroSetUpOptions

How the matches of the qualifiers are played. Ref is the referee, or 32 for another one in each match.
================
*/
void WCQ_EuroSetUpOptions(WCQ_EuroDataT *WCQ_EuroPtr, short Ref, short Ball, short Speed, short Wind,
        short TimeOfDay, short ProfFoul, short Pushing, short BackPass, short Offside)
{
    if (!WCQ_EuroPtr) {
        ExitPrintf("Invalid Pointer in WCQ_EuroSetUpOptions()" __FILE__);
    }

    if (Ref < 0 || Ref > 32) {
        ExitPrintf("Invalid Referee %d, Complib\\Cups.c WCQ_EuroSetupOptions", Ref);
    } else {
        WCQ_EuroPtr->Rules.Ref = Ref;
    }

    if (Ball < 0 || (Ball > 10 && Ball != 12)) {
        ExitPrintf("Invalid BallType %d, Complib\\Cups.c WCQ_EuroSetupOptions", Ball);
    } else {
        WCQ_EuroPtr->Rules.BallStyle = Ball;
    }

    if (Speed < 0 || Speed > 3) {
        ExitPrintf("Invalid GameSpeed %d, Complib\\Cups.c WCQ_EuroSetupOptions", Speed);
    } else {
        WCQ_EuroPtr->Rules.Speed = Speed;
    }

    if (Wind < 0 || Wind > 4) {
        ExitPrintf("Invalid Wind %d, Complib\\Cups.c WCQ_EuroSetupOptions", Wind);
    } else {
        WCQ_EuroPtr->Rules.Wind = Wind;
    }

    if (TimeOfDay < 0 || TimeOfDay > 3) {
        ExitPrintf("Invalid TimeOfDay %d, Complib\\Cups.c WCQ_EuroSetupOptions", TimeOfDay);
    } else {
        WCQ_EuroPtr->Rules.TimeOfDay = 0;
    }

    if (ProfFoul < 0 || ProfFoul > 1) {
        ExitPrintf("Invalid ProfFoul %d, Complib\\Cups.c WCQ_EuroSetupOptions", ProfFoul);
    } else {
        WCQ_EuroPtr->Rules.ProfFoul = ProfFoul;
    }

    if (Pushing < 0 || Pushing > 1) {
        ExitPrintf("Invalid Pushing %d, Complib\\Cups.c WCQ_EuroSetupOptions", Pushing);
    } else {
        WCQ_EuroPtr->Rules.Pushing = Pushing;
    }

    if (BackPass < 0 || BackPass > 1) {
        ExitPrintf("Invalid Pushing %d, Complib\\Cups.c WCQ_EuroSetupOptions", BackPass);
    } else {
        WCQ_EuroPtr->Rules.BackPass = BackPass;
    }

    if (Offside < 0 || Offside > 1) {
        ExitPrintf("Invalid Offside %d, Complib\\Cups.c WCQ_EuroSetupOptions", Offside);
    } else {
        WCQ_EuroPtr->Rules.Offside = Offside;
    }
}

/*
================
GetPlayOffFromSlot

The play-off that a fixture belongs to
================
*/
CupDataT *GetPlayOffFromSlot(WCQ_EuroDataT *WCQ_EuroPtr, short Slot)
{
    if (Slot < 0 || Slot >= 240) {
        ExitPrintf("Invalid Offside %d, GetPlayOffFromSlot_Euro()", __FILE__);    // BUG: means the slot, and prints the file's name as a number
    }

    if (!WCQ_EuroPtr->Fixtures[Slot].PlayOffPtr) {
        ExitPrintf("Slot not a PlayOff Game,GetPlayOffFromSlot_Euro() " __FILE__);
    }

    return WCQ_EuroPtr->Fixtures[Slot].PlayOffPtr;
}

/*
================
WCQ_ChangeTeamControl

Sets whether a person (1) or the computer (0) plays a team, here and in its group. TeamId is its entry in TeamInfo[].
================
*/
void WCQ_ChangeTeamControl(WCQ_EuroDataT *WCQ_EuroPtr, short TeamId, short TeamControl)
{
    LeagueDataT *TempGroupPtr;
    short GroupTeamId;    // our name

    if (!WCQ_EuroPtr) {
        ExitPrintf("Invalid Pointer in WCQ_ChangeTeamControl() " __FILE__);
    }

    if (TeamControl < 0 || TeamControl > 1) {
        ExitPrintf("Invalid Control passed into WCQ_ChangeTeamControl() " __FILE__);
    }

    if (TeamId >= 50) {
        ExitPrintf("TeamId invalid WCQ_ChangeTeamControl() " __FILE__);
    }

    WCQ_EuroPtr->TeamInfo[TeamId].Control = TeamControl;

    TempGroupPtr = GetGroupFromTeamNo_WCQEuro(WCQ_EuroPtr->TeamInfo[TeamId].TeamNo);

    GroupTeamId = GetTeamId_League(TempGroupPtr, WCQ_EuroPtr->TeamInfo[TeamId].TeamNo);
    ChangeTeamControl_League(TempGroupPtr, GroupTeamId, TeamControl);
}

/*
================
FreeMemory_WCQ_Euro

Frees the fixtures of the nine groups and of the five play-offs
================
*/
void FreeMemory_WCQ_Euro(WCQ_EuroDataT *WCQ_European)
{
    short i;

    for (i = 0; i < 9; i++) {
        FreeMemory_League(&WCQ_European->WCQ_EuroGroup[i]);
    }

    for (i = 0; i < 5; i++) {
        FreeMemory_Cup(&WCQ_European->PlayOff[i]);
    }
}

/*
================
GotoNextHumanMatch_WCQ_Euro

Works out the matches of the computer's teams until one comes that a person plays, or until the matches of the groups are over
================
*/
void GotoNextHumanMatch_WCQ_Euro(WCQ_EuroDataT *WCQ_European)
{
    short slot;
    LeagueDataT *GroupFixturePtr;
    short LeagueSlot;    // our name

    slot = IsThereAFixture_WCQ_Euro(WCQ_European);
    if (IsGameKnockOut_EWCQ(WCQ_European, slot) == 0) {
        do {
            slot = IsThereAFixture_WCQ_Euro(WCQ_European);
            if (slot == -1) {
                return;
            }

            GroupFixturePtr = GetGroupFromFixture_WCQ_Euro(WCQ_European, slot);
            LeagueSlot = GetNextFixtureSlot_League(GroupFixturePtr);
            if (GetHomeTeamControl_League(GroupFixturePtr, LeagueSlot) == 1 || GetAwayTeamControl_League(GroupFixturePtr, LeagueSlot) == 1) {
                return;
            }

            PlayNextMatch_WCQ_Euro(WCQ_European, slot);
        } while (IsGameKnockOut_EWCQ(WCQ_European, slot) == 0);
    }
}

/*
================
WCQ_EuroSetUpAfterOptions

Changes how long the matches last, after the options have been chosen
================
*/
void WCQ_EuroSetUpAfterOptions(WCQ_EuroDataT *WCQ_EuroPtr, short Duration)
{
    short i;

    if (!WCQ_EuroPtr) {
        ExitPrintf("Invalid Pointer in WCQ_EuroSetUpAfterOptions() " __FILE__);
    }

    if (Duration < 0 || Duration > 3) {
        ExitPrintf("Invalid Number In Duration:%d CompLibWorldCup.c WorldCupSetupAfterOptions", Duration);
        return;
    }

    for (i = 0; i < 9; i++) {
        LeagueSetupAfterOptions(&WCQ_EuroPtr->WCQ_EuroGroup[i], Duration);
    }

    for (i = 0; i < 5; i++) {
        CupSetupAfterOptions(&WCQ_EuroPtr->PlayOff[i], Duration);
    }
}
