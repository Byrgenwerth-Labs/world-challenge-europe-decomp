// worldcup.c -- the World Cup: eight groups (league.c), then a cup (cups.c), and one list with the fixtures of both

#include "common.h"

WorldCupDataT WorldCupDesigner;

/*
================
WorldCup_ChangeTeamControl

Sets whether a person (1) or the computer (0) plays a team, here and in its group. TeamId is its entry in TeamInfo[].
================
*/
void WorldCup_ChangeTeamControl(WorldCupDataT *WorldCupPtr, short TeamId, short TeamControl)
{
    LeagueDataT *TempGroupPtr;
    short GroupTeamId;    // our name

    if (!WorldCupPtr) {
        ExitPrintf("Invalid Pointer in WorldCup_ChangeTeamControl() " __FILE__);
    }

    if (TeamControl < 0 || TeamControl > 1) {
        ExitPrintf("Invalid Control passed into WorldCup_ChangeTeamControl() " __FILE__);
    }

    if (TeamId >= 32) {
        ExitPrintf("TeamId invalid WorldCup_ChangeTeamControl() " __FILE__);
    }

    WorldCupPtr->TeamInfo[TeamId].Control = TeamControl;

    TempGroupPtr = GetGroupFromTeamNo_WC(WorldCupPtr->TeamInfo[TeamId].TeamNo);

    GroupTeamId = GetTeamId_League(TempGroupPtr, WorldCupPtr->TeamInfo[TeamId].TeamNo);
    ChangeTeamControl_League(TempGroupPtr, GroupTeamId, TeamControl);
}

/*
================
WorldCupSetUp

Makes the World Cup ready: eight groups of four teams, the knock-out matches from the last 16 on, and the list of all fixtures. With Clear the teams
of the last one are forgotten.
================
*/
void WorldCupSetUp(WorldCupDataT *WorldCupPtr, short PitchType, short Duration, short Clear)
{
    short i;
    char string[32];
    short WorldCupLegs[6] = { 1, 1, 1, 1, 1, 1 };
    short WorldCupDrawRule[6] = { 3, 3, 3, 3, 3, 3 };
    short WorldCupAwayGoalRule[6] = { 0 };

    if (!WorldCupPtr) {
        ExitPrintf("Invalid Pointer in WorldCupSetUp()" __FILE__);
    }

    if (Clear == 1) {
        ClearWorldCup(WorldCupPtr);
    }

    if (PitchType < 0 || PitchType > 4) {
        ExitPrintf("Invalid Number In PitchType:%d CompLibWorldCup.c WorldCupSetup", PitchType);
    } else {
        WorldCupPtr->WorldCupRules.PitchType = PitchType;
    }

    if (Duration < 0 || Duration > 3) {
        ExitPrintf("Invalid Number In Duration:%d CompLibWorldCup.c WorldCupSetup", Duration);
    } else {
        WorldCupPtr->WorldCupRules.Duration = Duration;
    }

    for (i = 0; i < 8; i++) {
        byte *GetTextAddr();    // without its parameters: the number goes to the function as an int

        sprintf(string, "%s", GetTextAddr(i + 1042));
        LeagueSetup(&WorldCupPtr->WorldCupGroup[i], 4, 1, 3, 0, 1, 2, 3,
                WorldCupPtr->WorldCupRules.PitchType, WorldCupPtr->WorldCupRules.Duration, string);
        LeagueSetupOptions(&WorldCupPtr->WorldCupGroup[i], WorldCupPtr->WorldCupRules.Ref,
                WorldCupPtr->WorldCupRules.BallStyle, WorldCupPtr->WorldCupRules.Speed,
                WorldCupPtr->WorldCupRules.Wind, WorldCupPtr->WorldCupRules.TimeOfDay,
                WorldCupPtr->WorldCupRules.ProfFoul, WorldCupPtr->WorldCupRules.Pushing,
                WorldCupPtr->WorldCupRules.BackPass, WorldCupPtr->WorldCupRules.Offside);
    }

    sprintf(string, "%s", GetTextAddr(1029));
    CupSetup(&WorldCupPtr->WorldCupKnockOut, 4, WorldCupLegs, WorldCupDrawRule, WorldCupAwayGoalRule, 3,
            WorldCupPtr->WorldCupRules.PitchType, WorldCupPtr->WorldCupRules.Duration, string);
    CupSetupOptions(&WorldCupPtr->WorldCupKnockOut, WorldCupPtr->WorldCupRules.Ref,
            WorldCupPtr->WorldCupRules.BallStyle, WorldCupPtr->WorldCupRules.Speed,
            WorldCupPtr->WorldCupRules.Wind, WorldCupPtr->WorldCupRules.TimeOfDay,
            WorldCupPtr->WorldCupRules.ProfFoul, WorldCupPtr->WorldCupRules.Pushing,
            WorldCupPtr->WorldCupRules.BackPass, WorldCupPtr->WorldCupRules.Offside);
    ForceWorldCupDraw(&WorldCupPtr->WorldCupKnockOut);
    CreateFixtureListWorldCup(WorldCupPtr);
}

/*
================
ClearWorldCup

Frees the places of all 32 teams, and empties the list of the fixtures
================
*/
void ClearWorldCup(WorldCupDataT *WorldCupPtr)
{
    short i;

    if (!WorldCupPtr) {
        ExitPrintf("Invalid Pointer in ClearWorldCup()" __FILE__);
    }

    WorldCupPtr->WorldCupRules.PitchType = 1;
    for (i = 0; i < 32; i++) {
        WorldCupPtr->TeamInfo[i].TeamNo = TEAM_NONE;
        WorldCupPtr->TeamInfo[i].Control = 0;
        WorldCupPtr->TeamInfo[i].Marker = 0;
        WorldCupPtr->TeamInfo[i].Tactic = 0;
        memset(WorldCupPtr->TeamInfo[i].Celebration, 0, sizeof(WorldCupPtr->TeamInfo[i].Celebration) - 1);
        memset(WorldCupPtr->TeamInfo[i].Anthem, 0, sizeof(WorldCupPtr->TeamInfo[i].Anthem) - 1);
    }

    for (i = 0; i < 63; i++) {
        WorldCupPtr->WorldCupFixtures[i].GroupPtr = NULL;
        WorldCupPtr->WorldCupFixtures[i].KnockOutPtr = NULL;
    }
}

/*
================
EnterTeamIntoWorldCup

Puts a team, given by its number in TeamNameTable[], on the first free place. FALSE when all 32 are taken.
================
*/
short EnterTeamIntoWorldCup(WorldCupDataT *WorldCupPtr, short Team, short Control)
{
    short i;

    if (!WorldCupPtr) {
        ExitPrintf("Invalid Pointer in EnterTeamIntoWorldCup()" __FILE__);
    }

    for (i = 0; i < 32; i++) {
        if (WorldCupPtr->TeamInfo[i].TeamNo == TEAM_NONE) {
            if (i < 0 || i >= 32) {
                ExitPrintf("Invalid Index into WorldCupPtr->TeamInfo[] %d, ComplibWorldCup.c EnterTeamIntoWorldCup", i);
            }

            WorldCupPtr->TeamInfo[i].TeamNo = Team;
            WorldCupPtr->TeamInfo[i].Control = Control;
            return TRUE;
        }
    }

    return FALSE;
}

/*
================
RemoveTeamFromWorldCup

Frees the place of a team, given by its number in TeamNameTable[], here and in its group
================
*/
void RemoveTeamFromWorldCup(WorldCupDataT *WorldCupPtr, short Team)
{
    short i;
    LeagueDataT *GroupPtr;    // our name

    if (!WorldCupPtr) {
        ExitPrintf("Invalid Pointer in EnterTeamIntoWorldCup()" __FILE__);
    }

    for (i = 0; i < 32; i++) {
        if (WorldCupPtr->TeamInfo[i].TeamNo == Team) {
            WorldCupPtr->TeamInfo[i].TeamNo = TEAM_NONE;
            WorldCupPtr->TeamInfo[i].Control = 0;
            break;
        }
    }

    GroupPtr = GetGroupFromTeamNo_WC(Team);
    RemoveTeamFromLeague(GroupPtr, Team);
}

/*
================
CheckValidWCTeam

Whether a team, given by its number in TeamNameTable[], is in the World Cup
================
*/
short CheckValidWCTeam(WorldCupDataT *WorldCupPtr, short Team)
{
    short i;

    if (!WorldCupPtr) {
        ExitPrintf("Invalid Pointer in CheckValidWCTeam()" __FILE__);
    }

    for (i = 0; i < 32; i++) {
        if (WorldCupPtr->TeamInfo[i].TeamNo == Team) {
            return TRUE;
        }
    }

    return FALSE;
}

/*
================
CreateFixtureListWorldCup

Makes the list of all 63 fixtures: two matches of each group in turn until the 48 of the groups are over, then the knock-out matches
================
*/
void CreateFixtureListWorldCup(WorldCupDataT *WorldCupPtr)
{
    short i;
    short TempGroup;

    if (!WorldCupPtr) {
        ExitPrintf("Invalid Pointer in CreateFixtureListWorldCup()" __FILE__);
    }

    TempGroup = 0;
    // BUG: the last of the 63, the final, is left out. It never gets its KnockOutPtr, and nobody sets its Played back
    for (i = 0; i < 62; i += 2, TempGroup++) {
        if (TempGroup >= 8) {
            TempGroup = 0;
        }

        if (i < 48) {
            WorldCupPtr->WorldCupFixtures[i].GroupPtr = &WorldCupPtr->WorldCupGroup[TempGroup];
            WorldCupPtr->WorldCupFixtures[i + 1].GroupPtr = &WorldCupPtr->WorldCupGroup[TempGroup];
            WorldCupPtr->WorldCupFixtures[i].KnockOutPtr = NULL;
            WorldCupPtr->WorldCupFixtures[i + 1].KnockOutPtr = NULL;
            WorldCupPtr->WorldCupFixtures[i].Played = 0;
            WorldCupPtr->WorldCupFixtures[i + 1].Played = 0;
        } else {
            WorldCupPtr->WorldCupFixtures[i].GroupPtr = NULL;
            WorldCupPtr->WorldCupFixtures[i + 1].GroupPtr = NULL;
            WorldCupPtr->WorldCupFixtures[i].KnockOutPtr = &WorldCupPtr->WorldCupKnockOut;
            WorldCupPtr->WorldCupFixtures[i + 1].KnockOutPtr = &WorldCupPtr->WorldCupKnockOut;
            WorldCupPtr->WorldCupFixtures[i].Played = 0;
            WorldCupPtr->WorldCupFixtures[i + 1].Played = 0;
        }
    }
}

/*
================
ProcessFixtureList_WC

Finds out from the groups and the knock-out matches which fixtures of the list have been played, after a saved World Cup has been loaded
================
*/
void ProcessFixtureList_WC(WorldCupDataT *WorldCupPtr)
{
    short i;
    short FixtureIndex;
    short GroupIndex;
    short SlotCounter[8];
    short Slot;
    short RoundCounter;
    short TempSlot;
    short TempRound;
    LeagueDataT *GroupPtrs[8];

    if (!WorldCupPtr) {
        ExitPrintf("Invalid Pointer in ProcessFixtureList_WC()" __FILE__);
    }

    for (i = 0; i < 8; i++) {
        SlotCounter[i] = 0;
        GroupPtrs[i] = NULL;
    }

    for (FixtureIndex = 0; FixtureIndex < 63; FixtureIndex++) {
        if (WorldCupPtr->WorldCupFixtures[FixtureIndex].GroupPtr) {
            for (GroupIndex = 0; GroupIndex < 8; GroupIndex++) {
                if (GroupPtrs[GroupIndex] == WorldCupPtr->WorldCupFixtures[FixtureIndex].GroupPtr || !GroupPtrs[GroupIndex]) {
                    break;
                }
            }

            if (GroupIndex >= 8) {
                ExitPrintf("Invalid GroupIndex ProcessFixtureList_WC()" __FILE__);
            }

            if (!GroupPtrs[GroupIndex]) {
                GroupPtrs[GroupIndex] = WorldCupPtr->WorldCupFixtures[FixtureIndex].GroupPtr;
            }

            if (GetNextFixtureSlot_League(GroupPtrs[GroupIndex]) > SlotCounter[GroupIndex]
                    || GetNextFixtureSlot_League(GroupPtrs[GroupIndex]) == -1) {
                WorldCupPtr->WorldCupFixtures[FixtureIndex].Played = 1;
                SlotCounter[GroupIndex]++;
            }
        } else {
            break;
        }
    }

    for (Slot = 0, RoundCounter = 2; FixtureIndex < 63; FixtureIndex++) {
        if (WorldCupPtr->WorldCupFixtures[FixtureIndex].KnockOutPtr) {
            GetNextFixtureRoundSlot_Cup(WorldCupPtr->WorldCupFixtures[FixtureIndex].KnockOutPtr, &TempRound, &TempSlot);
            if (TempRound == RoundCounter) {
                if (Slot < TempSlot) {
                    WorldCupPtr->WorldCupFixtures[FixtureIndex].Played = 1;
                    Slot++;
                    if (Slot > GetNoOfTeamsInRound(RoundCounter)) {
                        Slot = 0;
                        RoundCounter++;
                    }
                } else {
                    break;
                }
            } else if (TempRound > RoundCounter) {
                WorldCupPtr->WorldCupFixtures[FixtureIndex].Played = 1;
                Slot++;

                if (Slot > GetNoOfTeamsInRound(RoundCounter)) {
                    Slot = 0;
                    RoundCounter++;
                }
            } else {
                break;
            }
        }
    }
}

/*
================
SortOutWorldCupDraw

Puts the 32 teams into the eight groups. With RandomDraw each group gets one of the eight best by chance, one of the next eight and so on; without
it they go into the groups as they stand, four by four.
================
*/
void SortOutWorldCupDraw(WorldCupDataT *WorldCupPtr, short RandomDraw)
{
    short Temp;
    short TempTeamList[32];
    short Pot[4][8];
    short PotIndex;
    short TeamIndex;
    short GroupIndex;
    short i;
    short TeamId;    // our name

    if (!WorldCupPtr) {
        ExitPrintf("Invalid Pointer in SortOutWorldCupDraw()" __FILE__);
    }

    for (i = 0; i < 32; i++) {
        TempTeamList[i] = WorldCupPtr->TeamInfo[i].TeamNo;
    }

    if (RandomDraw != 0) {
        for (PotIndex = 0; PotIndex < 4; PotIndex++) {
            for (TeamIndex = 0; TeamIndex < 8; TeamIndex++) {
                Temp = 0;
                i = 0;
                do {
                    if (TeamNameTable[TempTeamList[i]].Rating > TeamNameTable[TempTeamList[Temp]].Rating) {
                        Temp = i;
                    }

                    i++;
                } while (TempTeamList[i] != TEAM_NONE && i < 32);

                Pot[PotIndex][TeamIndex] = TempTeamList[Temp];

                for (i = Temp; i < 31; i++) {
                    TempTeamList[i] = TempTeamList[i + 1];
                }

                TempTeamList[i] = TEAM_NONE;
            }
        }

        for (GroupIndex = 0; GroupIndex < 8; GroupIndex++) {
            for (PotIndex = 0; PotIndex < 4; PotIndex++) {
                Temp = rand() % (8 - GroupIndex);
                TeamId = GetTeamId_WorldCup(WorldCupPtr, Pot[PotIndex][Temp]);
                EnterTeamIntoLeague(&WorldCupPtr->WorldCupGroup[GroupIndex],
                        WorldCupPtr->TeamInfo[TeamId].TeamNo, WorldCupPtr->TeamInfo[TeamId].Control);
                for (i = Temp; i < 7; i++) {
                    Pot[PotIndex][i] = Pot[PotIndex][i + 1];
                }

                Pot[PotIndex][i] = TEAM_NONE;
            }
        }
    } else {
        GroupIndex = -1;
        for (i = 0; i < 32; i++) {
            if (i % 4 == 0) {
                GroupIndex++;
            }

            TeamId = GetTeamId_WorldCup(WorldCupPtr, TempTeamList[i]);
            EnterTeamIntoLeague(&WorldCupPtr->WorldCupGroup[GroupIndex],
                    WorldCupPtr->TeamInfo[TeamId].TeamNo, WorldCupPtr->TeamInfo[TeamId].Control);
        }
    }
}

/*
================
GetTeamId_WorldCup

The entry in TeamInfo[] of a team, given by its number in TeamNameTable[]; -1 if it isn't in the World Cup
================
*/
short GetTeamId_WorldCup(WorldCupDataT *WorldCupPtr, short Team)
{
    short i;

    if (!WorldCupPtr) {
        ExitPrintf("Invalid Pointer in GetTeamId_WorldCup()" __FILE__);
    }

    for (i = 0; i < 32; i++) {
        if (WorldCupPtr->TeamInfo[i].TeamNo == Team) {
            return i;
        }
    }

    ExitPrintf("Invalid Team %d, CompLibWorldCup.c GetTeamId_WorldCup()", Team);
    return -1;
}

/*
================
IsThereAFixture_WorldCup

The first fixture that hasn't been played yet; -1 when the World Cup is over
================
*/
short IsThereAFixture_WorldCup(WorldCupDataT *WorldCupPtr)
{
    short i;

    if (!WorldCupPtr) {
        ExitPrintf("Invalid Pointer in IsThereFixture_WorldCup()" __FILE__);
    }

    for (i = 0; i < 63; i++) {
        if (WorldCupPtr->WorldCupFixtures[i].Played == 0) {
            return i;
        }
    }

    return -1;
}

/*
================
PlayNextMatch_WorldCup

Works out a match that nobody plays, and enters its result. slot is its place in the list of all fixtures.
================
*/
void PlayNextMatch_WorldCup(WorldCupDataT *WorldCupPtr, short Index)
{
    if (!WorldCupPtr) {
        ExitPrintf("Invalid Pointer in PlayNextMatch_WorldCup()" __FILE__);
    }

    if (WorldCupPtr->WorldCupFixtures[Index].GroupPtr) {
        PlayNextMatch_League(WorldCupPtr->WorldCupFixtures[Index].GroupPtr);
        WorldCupPtr->WorldCupFixtures[Index].Played = 1;
    } else if (WorldCupPtr->WorldCupFixtures[Index].KnockOutPtr) {
        PlayNextMatch_Cup(WorldCupPtr->WorldCupFixtures[Index].KnockOutPtr);
        WorldCupPtr->WorldCupFixtures[Index].Played = 1;
    } else {
        ExitPrintf("Invalid Fixture Slot %d,ComplibWorldCup.c PlayNextMatch_WorldCup", Index);
    }
}

/*
================
GetGroupFromFixture_WorldCup

The group that a fixture belongs to; NULL if it is a knock-out match or there is no such fixture
================
*/
LeagueDataT *GetGroupFromFixture_WorldCup(WorldCupDataT *WorldCupPtr, short Index)
{
    if (!WorldCupPtr) {
        ExitPrintf("Invalid Pointer in GetGroupFromFixture_WorldCup()" __FILE__);
    }

    if (Index < 63) {
        return WorldCupPtr->WorldCupFixtures[Index].GroupPtr;
    }

    ExitPrintf("Invalid Fixture Slot %d,ComplibWorldCup.c GetGroupFromFixture_WorldCup", Index);
    return NULL;
}

/*
================
GetCupFromFixture_WorldCup

The knock-out matches, if a fixture belongs to them; NULL if it is a match of a group or there is no such fixture
================
*/
CupDataT *GetCupFromFixture_WorldCup(WorldCupDataT *WorldCupPtr, short Index)
{
    if (!WorldCupPtr) {
        ExitPrintf("Invalid Pointer in GetCupFromFixture_WorldCup()" __FILE__);
    }

    if (Index < 63) {
        return WorldCupPtr->WorldCupFixtures[Index].KnockOutPtr;
    }

    ExitPrintf("Invalid Fixture Slot %d,ComplibWorldCup.c GetGroupFromFixture_WorldCup", Index);
    return NULL;
}

/*
================
ProgressRound_WorldCup

When the matches of the groups are over, the first two of each go on to the knock-out matches
================
*/
void ProgressRound_WorldCup(WorldCupDataT *WorldCupPtr)
{
    short Slot;
    short i;
    short j;
    char AnthemArray[20];
    char CelebrationArray[20];
    short TeamNo;    // our name
    short Control;    // our name
    short Marker;    // our name
    short Tactic;    // our name

    if (!WorldCupPtr) {
        ExitPrintf("Invalid Pointer in ProgressRound_WorldCup()" __FILE__);
    }

    Slot = IsThereAFixture_WorldCup(WorldCupPtr);

    if (!WorldCupPtr->WorldCupFixtures[Slot - 1].KnockOutPtr) {
        for (i = 0; i < 8; i++) {
            for (j = 0; j < 2; j++) {
                TeamNo = GetTeamNoFromPosition_League(&WorldCupPtr->WorldCupGroup[i], j + 1);
                Control = GetTeamControl_League(&WorldCupPtr->WorldCupGroup[i], TeamNo);
                EnterTeamIntoCup(WorldCupPtr->WorldCupFixtures[Slot].KnockOutPtr, TeamNo, Control);
                // BUG: without the %s both names stay empty, so the teams lose their music for the matches of the cup
                sprintf(AnthemArray, "", GetAnthem_League(&WorldCupPtr->WorldCupGroup[i], TeamNo));
                sprintf(CelebrationArray, "", GetCelebration_League(&WorldCupPtr->WorldCupGroup[i], TeamNo));
                GiveCupTeamMusic(WorldCupPtr->WorldCupFixtures[Slot].KnockOutPtr, TeamNo, AnthemArray, CelebrationArray);

                Marker = GetMarkerTeam_League(&WorldCupPtr->WorldCupGroup[i], TeamNo);
                Tactic = GetTacticTeam_League(&WorldCupPtr->WorldCupGroup[i], TeamNo);
                GiveCupTeamExtras(WorldCupPtr->WorldCupFixtures[Slot].KnockOutPtr, TeamNo, Marker, Tactic);
            }
        }
    }
}

/*
================
WorldCupSetupOptions

How the matches of the World Cup are played. Ref is the referee, or 32 for another one in each match.
================
*/
void WorldCupSetupOptions(WorldCupDataT *WorldCupPtr, short Ref, short Ball, short Speed, short Wind,
        short TimeOfDay, short ProfFoul, short Pushing, short BackPass, short Offside)
{
    if (!WorldCupPtr) {
        ExitPrintf("Invalid Pointer in WorldCupSetupOptions()" __FILE__);
    }

    if (Ref < 0 || Ref > 32) {
        ExitPrintf("Invalid Referee %d, Complib\\WorldCup.c CupSetupOptions", Ref);
    } else {
        WorldCupPtr->WorldCupRules.Ref = Ref;
    }

    if (Ball < 0 || Ball > 10) {
        ExitPrintf("Invalid BallType %d, Complib\\WorldCup.c WorldCupSetupOptions", Ball);
    } else {
        WorldCupPtr->WorldCupRules.BallStyle = Ball;
    }

    if (Speed < 0 || Speed > 3) {
        ExitPrintf("Invalid GameSpeed %d, Complib\\WorldCup.c WorldCupSetupOptions", Speed);
    } else {
        WorldCupPtr->WorldCupRules.Speed = Speed;
    }

    if (Wind < 0 || Wind > 4) {
        ExitPrintf("Invalid Wind %d, Complib\\WorldCups.c WorldCupSetupOptions", Wind);
    } else {
        WorldCupPtr->WorldCupRules.Wind = Wind;
    }

    if (TimeOfDay < 0 || TimeOfDay > 3) {
        ExitPrintf("Invalid TimeOfDay %d, Complib\\WorldCups.c WorldCupSetupOptions", TimeOfDay);
    } else {
        WorldCupPtr->WorldCupRules.TimeOfDay = 0;
    }

    if (ProfFoul < 0 || ProfFoul > 1) {
        ExitPrintf("Invalid ProfFoul %d, Complib\\WorldCups.c WorldCupSetupOptions", ProfFoul);
    } else {
        WorldCupPtr->WorldCupRules.ProfFoul = ProfFoul;
    }

    if (Pushing < 0 || Pushing > 1) {
        ExitPrintf("Invalid Pushing %d, Complib\\WorldCups.c WorldCupSetupOptions", Pushing);
    } else {
        WorldCupPtr->WorldCupRules.Pushing = Pushing;
    }

    if (BackPass < 0 || BackPass > 1) {
        ExitPrintf("Invalid Pushing %d, Complib\\WorldCups.c WorldCupSetupOptions", BackPass);
    } else {
        WorldCupPtr->WorldCupRules.BackPass = BackPass;
    }

    if (Offside < 0 || Offside > 1) {
        ExitPrintf("Invalid Offside %d, Complib\\WorldCups.c WorldCupSetupOptions", Offside);
    } else {
        WorldCupPtr->WorldCupRules.Offside = Offside;
    }
}

/*
================
IsGameKnockOut_WC

Whether a fixture is a knock-out match
================
*/
short IsGameKnockOut_WC(WorldCupDataT *WorldCupPtr, short Slot)
{
    if (!WorldCupPtr) {
        ExitPrintf("Invalid Pointer in IsGameKnockOut_WC()" __FILE__);
    }

    if (Slot >= 63) {
        ExitPrintf("Invalid Fixture Slot %d,ComplibWorldCup.c GetGroupFromFixture_WorldCup", Slot);
    }

    return WorldCupPtr->WorldCupFixtures[Slot].GroupPtr == NULL;
}

/*
================
GetGroupFromTeamNo_WC

The group in WorldCupDesigner of a team, given by its number in TeamNameTable[]; NULL if it is in none
================
*/
LeagueDataT *GetGroupFromTeamNo_WC(short Team)
{
    short i;
    short j;
    short TeamNo;    // our name

    for (i = 0; i < 8; i++) {
        for (j = 0; j < 4; j++) {
            TeamNo = GetTeamNoFromPosition_League(&WorldCupDesigner.WorldCupGroup[i], j + 1);
            if (TeamNo == Team) {
                return &WorldCupDesigner.WorldCupGroup[i];
            }
        }
    }

    ExitPrintf("Invalid Team in GetGroupFromTeamNo_WC() " __FILE__);
    return NULL;
}

/*
================
GiveWorldCupTeamMusic

Stores the names of a team's anthem and of the music that it celebrates with
================
*/
void GiveWorldCupTeamMusic(WorldCupDataT *WorldCupPtr, short Team, char *Anthem, char *Celebration)
{
    short TeamId;    // our name

    TeamId = GetTeamId_WorldCup(WorldCupPtr, Team);

    sprintf(WorldCupPtr->TeamInfo[TeamId].Anthem, "%s", Anthem);
    sprintf(WorldCupPtr->TeamInfo[TeamId].Celebration, "%s", Celebration);
}

/*
================
GiveWorldCupTeamExtras

Stores the marker and the tactic of a team
================
*/
void GiveWorldCupTeamExtras(WorldCupDataT *WorldCupPtr, short Team, short Marker, short Tactic)
{
    short TeamId;    // our name

    TeamId = GetTeamId_WorldCup(WorldCupPtr, Team);

    WorldCupPtr->TeamInfo[TeamId].Marker = Marker;
    WorldCupPtr->TeamInfo[TeamId].Tactic = Tactic;
}

/*
================
FreeMemory_WorldCup

Frees the fixtures of the eight groups and of the knock-out matches
================
*/
void FreeMemory_WorldCup(WorldCupDataT *WorldCupPtr)
{
    short i;

    for (i = 0; i < 8; i++) {
        FreeMemory_League(&WorldCupPtr->WorldCupGroup[i]);
    }

    FreeMemory_Cup(&WorldCupPtr->WorldCupKnockOut);
}

/*
================
GotoNextHumanMatch_WC

Works out the matches of the computer's teams until one comes that a person plays, or until the matches of the groups are over
================
*/
void GotoNextHumanMatch_WC(WorldCupDataT *WorldCupPtr)
{
    LeagueDataT *GroupFixturePtr;
    short Slot;
    short LeagueSlot;    // our name

    Slot = IsThereAFixture_WorldCup(WorldCupPtr);
    if (IsGameKnockOut_WC(WorldCupPtr, Slot) == 0) {
        do {
            Slot = IsThereAFixture_WorldCup(WorldCupPtr);
            if (Slot == -1) {
                return;
            }

            GroupFixturePtr = GetGroupFromFixture_WorldCup(WorldCupPtr, Slot);
            LeagueSlot = GetNextFixtureSlot_League(GroupFixturePtr);
            if (GetHomeTeamControl_League(GroupFixturePtr, LeagueSlot) == 1 || GetAwayTeamControl_League(GroupFixturePtr, LeagueSlot) == 1) {
                return;
            }

            PlayNextMatch_WorldCup(WorldCupPtr, Slot);
        } while (IsGameKnockOut_WC(WorldCupPtr, Slot) == 0);
    }
}

/*
================
WorldCupSetUpAfterOptions

Changes how long the matches last, after the options have been chosen
================
*/
void WorldCupSetUpAfterOptions(WorldCupDataT *WorldCupPtr, short Duration)
{
    short i;

    if (!WorldCupPtr) {
        ExitPrintf("Invalid Pointer in WorldCupSetUpAfterOptions()" __FILE__);
    }

    if (Duration < 0 || Duration > 3) {
        ExitPrintf("Invalid Number In Duration:%d CompLibWorldCup.c WorldCupSetupAfterOptions", Duration);
        return;
    }

    for (i = 0; i < 8; i++) {
        LeagueSetupAfterOptions(&WorldCupPtr->WorldCupGroup[i], Duration);
    }

    CupSetupAfterOptions(&WorldCupPtr->WorldCupKnockOut, Duration);
}
