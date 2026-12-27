// football.c -- team line-ups, substitutions and player appearances during a match

#include "common.h"

short FootballTeam;
short Football_MenuOption;
short Football_SubstitutionsAllowed;
short GameMode;
short Football_AwaitingSubstitution[2];

/*
================
Football_GetPlayersPosition

The place of a player of the team in its line-up, from 0 to 15, with the substitutes last. Reports an error and gives -1 when there is none.
================
*/
short Football_GetPlayersPosition(short Team, short Player)
{
    short found;

    for (found = 0; found < 16; found++) {
        if (position_swap_table[Team][found] == Player + Team * 16) {
            return found;
        }
    }
    ExitPrintf("Football_GetPlayersPosition: invalid watch game no %d\n", Player);
    return -1;
}

/*
================
Football_GetPlayerInPosition

The player at a place of the line-up, counted within the team from 0 to 15
================
*/
short Football_GetPlayerInPosition(short Team, short Position)
{
    return position_swap_table[Team][Position] - Team * 16;
}

/*
================
Football_SubsUsed

The substitutions that the team has made in this match
================
*/
short Football_SubsUsed(short Team)
{
    return no_subs[Team];
}

/*
================
Football_PlayerSurname

The surname of a player of the team
================
*/
char *Football_PlayerSurname(short Team, short Player)
{
    Player += Team * 16;
    return sprite[Player].Surname;
}

/*
================
Football_PlayerHasPlayed

Whether the player has taken part in this match
================
*/
short Football_PlayerHasPlayed(short Team, short Player)
{
    Player += Team * 16;
    return sprite[Player].Performance != 0;
}

/*
================
Football_PlayerHasPlayedInGoal

Whether the player has been in goal in this match
================
*/
short Football_PlayerHasPlayedInGoal(short Team, short Player)
{
    Player += Team * 16;
    return sprite[Player].PlayedInGoal;
}

/*
================
Football_PlayerHasPlayedOutfield

Whether the player has played outside the goal in this match
================
*/
short Football_PlayerHasPlayedOutfield(short Team, short Player)
{
    Player += Team * 16;
    return sprite[Player].PlayedOutfield;
}

/*
================
Football_GetPlayerMatchRecord

Does nothing
================
*/
void Football_GetPlayerMatchRecord(Football_PlayerMatchRecordT *Record, short Team, short Player)
{
}

/*
================
Football_IsPlayerOnPitch

Does nothing, and what it gives back isn't set
================
*/
short Football_IsPlayerOnPitch(short Team, short Player)
{
}

/*
================
Football_IsPlayerOnBench

Does nothing, and what it gives back isn't set
================
*/
short Football_IsPlayerOnBench(short Team, short Player)
{
}

/*
================
Football_IsPlayerInjured

Does nothing, and what it gives back isn't set
================
*/
short Football_IsPlayerInjured(short Team, short Player)
{
}

/*
================
Football_HasPlayerBeenStretcheredOff

Does nothing, and what it gives back isn't set
================
*/
short Football_HasPlayerBeenStretcheredOff(short Team, short Player)
{
}

/*
================
Football_SwapPlayerPositions

Exchanges two players in the team's line-up, the bench included. They are counted from 0 to 31 through both teams, and both have to be in the line-up.
================
*/
void Football_SwapPlayerPositions(short Team, short Player1, short Player2)
{
    short temp1;
    short temp2;
    short temp;    // our name

    for (found = 0; found < 16; found++) {
        if (position_swap_table[Team][found] == Player1) {
            temp1 = found;
        } else if (position_swap_table[Team][found] == Player2) {
            temp2 = found;
        }
    }

    temp = position_swap_table[Team][temp1];
    position_swap_table[Team][temp1] = position_swap_table[Team][temp2];
    position_swap_table[Team][temp2] = temp;

    InitModelTextureNum2VRAMData();
}

/*
================
Football_EffectSubstitution

Takes a player off and puts the substitute in the same place. With a negative PlayerOn nobody comes on, but the substitution counts all the same.
================
*/
void Football_EffectSubstitution(short Team, short PlayerOn, short PlayerOff)
{
    Football_AwaitingSubstitution[Team] = 0;

    DoneSub = 1;
    sprite[PlayerOff].Substituted++;
    sprite[PlayerOff].disabled = 1;

    InfoBar(11, PlayerOn, PlayerOff);

    if (PlayerOn >= 0) {
        Football_SwapPlayerPositions(Team, PlayerOn, PlayerOff);
        sprite[PlayerOn].Substitute = 0;
        sprite[PlayerOn].disabled = 0;
        sprite[PlayerOn].Performance = 50;

        sprite[PlayerOn].action = sprite[PlayerOff].action;
        sprite[PlayerOn].saction = sprite[PlayerOff].saction;
        sprite[PlayerOn].xpos_long = sprite[PlayerOff].xpos_long;
        sprite[PlayerOn].ypos_long = sprite[PlayerOff].ypos_long;
        sprite[PlayerOn].xpos = sprite[PlayerOff].xpos;
        sprite[PlayerOn].ypos = sprite[PlayerOff].ypos;
        sprite[PlayerOn].targetx = sprite[PlayerOff].targetx;
        sprite[PlayerOn].targety = sprite[PlayerOff].targety;
        sprite[PlayerOn].ActionX = sprite[PlayerOff].ActionX;
        sprite[PlayerOn].ActionY = sprite[PlayerOff].ActionY;
    }
    no_subs[Team]++;

    IngameSFX(19, -1);
    InitModelTextureNum2VRAMData();
}

/*
================
Football_ReSetupTacticData

Puts the team's first tactic back in use for the eleven players on the pitch
================
*/
void Football_ReSetupTacticData(short Team)
{
    EnterGameInfoT *Info;    // our name

    Info = GetEnterInfo();

    memcpy(InGameTactics[Team], Info->TeamInfo[Team].TeamTactics[0], sizeof(InGameTactics[Team]));
}

/*
================
Football_SetupTacticData

Puts the team's chosen tactic in use for the eleven players on the pitch. The team's own tactics have the numbers from 40 on.
================
*/
void Football_SetupTacticData(short Team)
{
    EnterGameInfoT *Info;    // our name

    Info = GetEnterInfo();

    memcpy(InGameTactics[Team], Info->TeamInfo[Team].TeamTactics[Info->TeamInfo[Team].TacticNumber - 40],
            sizeof(InGameTactics[Team]));
}

/*
================
Football_GetTacticData

The tactics in use for the eleven players of the team
================
*/
PlayerTacticsT *Football_GetTacticData(short Team)
{
    return InGameTactics[Team];
}

/*
================
Football_InitHalf

No substitution is waiting at the start of a half
================
*/
void Football_InitHalf(void)
{
    Football_AwaitingSubstitution[1] = Football_AwaitingSubstitution[0] = 0;
}

/*
================
Football_IsPlayerCaptain

Whether the player, from 0 to 15 within the team, is its captain
================
*/
short Football_IsPlayerCaptain(short team, short player)
{
    player += team * 16;
    return captain[team] == player;
}

/*
================
Football_IsPlayerPenaltyTaker

Whether the player, from 0 to 15 within the team, takes its penalties
================
*/
short Football_IsPlayerPenaltyTaker(short team, short player)
{
    player += team * 16;
    return taker_of_penalties[team] == player;
}

/*
================
Football_IsPlayerDirectFreeKickTaker

Does nothing, and what it gives back isn't set
================
*/
short Football_IsPlayerDirectFreeKickTaker(short team, short player)
{
}

/*
================
Football_IsPlayerFreeKickTaker

Does nothing, and what it gives back isn't set
================
*/
short Football_IsPlayerFreeKickTaker(short team, short player)
{
}

/*
================
Football_IsPlayerCornerTaker

Does nothing, and what it gives back isn't set
================
*/
short Football_IsPlayerCornerTaker(short team, short player)
{
}

/*
================
Football_SelectSuitableCaptain

Does nothing, and what it gives back isn't set
================
*/
short Football_SelectSuitableCaptain(short team)
{
}

/*
================
Football_SelectSuitablePenaltyTaker

Does nothing, and what it gives back isn't set
================
*/
short Football_SelectSuitablePenaltyTaker(short team)
{
}

/*
================
Football_SelectSuitableDirectFreeKickTaker

Does nothing, and what it gives back isn't set
================
*/
short Football_SelectSuitableDirectFreeKickTaker(short team)
{
}

/*
================
Football_SelectSuitableKickTaker

Does nothing, and what it gives back isn't set
================
*/
short Football_SelectSuitableKickTaker(short team)
{
}

/*
================
Football_AssignCaptain

Does nothing
================
*/
void Football_AssignCaptain(short team, short player)
{
}

/*
================
Football_AssignPenaltyTaker

Does nothing
================
*/
void Football_AssignPenaltyTaker(short team, short player)
{
}

/*
================
Football_AssignDirectFreeKickTaker

Does nothing
================
*/
void Football_AssignDirectFreeKickTaker(short team, short player)
{
}

/*
================
Football_AssignFreeKickTaker

Does nothing
================
*/
void Football_AssignFreeKickTaker(short team, short player)
{
}

/*
================
Football_AssignCornerTaker

Does nothing
================
*/
void Football_AssignCornerTaker(short team, short player)
{
}

/*
================
CalcGamePerformance

Does nothing, and what it gives back isn't set
================
*/
short CalcGamePerformance(short full_time_flag, short player)
{
}

/*
================
Football_GetScore

Does nothing
================
*/
void Football_GetScore(short *home_goals, short *away_goals, short *home_agg, short *away_agg)
{
}

/*
================
Football_GetPlayerMatchRecordText

The label of one of a player's figures for the match; the figure goes to RecordNum.
================
*/
char *Football_GetPlayerMatchRecordText(short RecordIndex, short Team, short Player, long *RecordNum)
{
    Football_PlayerMatchRecordT Record;

    Football_GetPlayerMatchRecord(&Record, Team, Player);    // BUG: it is empty, so Record keeps what was on the stack

    return GetTextAddr(Football_GetPlayerMatchRecordText2(RecordIndex, &Record, RecordNum));
}

/*
================
Football_GetPlayerMatchRecordText2

The number of the text for one of the figures of a match record, 0 to 68; the figure goes to ReturnNum. Gives -1 for any other number.
================
*/
long Football_GetPlayerMatchRecordText2(short RecordIndex, Football_PlayerMatchRecordT *Record, long *ReturnNum)
{
    switch (RecordIndex) {
    case 0:
        *ReturnNum = Record->PlayerNo;
        return 1985;

    case 1:
        *ReturnNum = Record->Fatigue;
        return 246;

    case 2:
        *ReturnNum = Record->GroundCovered;
        return 1983;

    case 68:
        *ReturnNum = Record->Injured;
        return 1486;

    case 3:
        *ReturnNum = Record->WorkRate;
        return 958;

    case 4:
        *ReturnNum = Record->Involvement;
        return 959;

    case 5:
        *ReturnNum = Record->Performance;
        return 243;

    case 6:
        *ReturnNum = Record->Touches;
        return 1984;

    case 7:
        *ReturnNum = Record->Assists;
        return 956;

    case 8:
        *ReturnNum = Record->KeyActions[KEY_PASS];
        return 944;

    case 9:
        *ReturnNum = Record->KeyActions[KEY_RUN];
        return 946;

    case 10:
        *ReturnNum = Record->KeyActions[KEY_CROSS];
        return 953;

    case 11:
        *ReturnNum = Record->KeyActions[KEY_TACKLE];
        return 940;

    case 12:
        *ReturnNum = Record->KeyActions[KEY_INTERCEPTION];
        return 942;

    case 13:
        *ReturnNum = Record->KeyActions[KEY_CLEARANCE];
        return 943;

    case 14:
        *ReturnNum = Record->KeptPossession;
        return 948;

    case 15:
        *ReturnNum = Record->GotTackled;
        return 1986;

    case 16:
        *ReturnNum = Record->PassesReceived;
        return 937;

    case 17:
        *ReturnNum = Record->CrossesReceivedSetPiece;
        return 1429;

    case 18:
        *ReturnNum = Record->CrossesReceivedOpenPlay;
        return 1428;

    case 19:
        *ReturnNum = Record->ControlledBall;
        return 1987;

    case 20:
        *ReturnNum = Record->FailedToControl;
        return 1988;

    case 21:
        *ReturnNum = Record->Hesitated;
        return 1989;

    case 22:
        *ReturnNum = Record->ShotsOnTarget;
        return 922;

    case 23:
        *ReturnNum = Record->ShotsOffTarget;
        return 923;

    case 24:
        *ReturnNum = Record->MissedSitters;
        return 1990;

    case 25:
        *ReturnNum = Record->MissedPens;
        return 631;

    case 26:
        *ReturnNum = Record->Goals;
        return 64;

    case 27:
        *ReturnNum = Record->SoloGoals;
        return 1991;

    case 28:
        *ReturnNum = Record->OwnGoals;
        return 914;

    case 29:
        *ReturnNum = Record->CompletedPasses;
        return 945;

    case 30:
        *ReturnNum = Record->PoorPasses;
        return 969;

    case 31:
        *ReturnNum = Record->Interceptions;
        return 935;

    case 32:
        *ReturnNum = Record->RunsMade;
        return 1992;

    case 33:
        *ReturnNum = Record->ChallengesAvoided;
        return 947;

    case 34:
        *ReturnNum = Record->CrossingOpportunities;
        return 1993;

    case 35:
        *ReturnNum = Record->PoorCrosses;
        return 966;

    case 36:
        *ReturnNum = Record->ChallengesMade;
        return 1994;

    case 37:
        *ReturnNum = Record->TacklesWon;
        return 941;

    case 38:
        *ReturnNum = Record->GeneralFouls;
        return 1995;

    case 39:
        *ReturnNum = Record->MinorFouls;
        return 1982;

    case 40:
        *ReturnNum = Record->DirtyFouls;
        return 1981;

    case 41:
        *ReturnNum = Record->CynicalFouls;
        return 1980;

    case 42:
        *ReturnNum = Record->Handballs;
        return 1653;

    case 43:
        *ReturnNum = Record->ShotsHeld;
        return 1407;

    case 44:
        *ReturnNum = Record->ShotsParried;
        return 1979;

    case 45:
        *ReturnNum = Record->ShotsTipped;
        return 1978;

    case 46:
        *ReturnNum = Record->ShotsFumbled;
        return 1977;

    case 47:
        *ReturnNum = Record->PensFaced;
        return 1976;

    case 48:
        *ReturnNum = Record->PensSaved;
        return 1400;

    case 49:
        *ReturnNum = Record->GoalsConceded;
        return 1405;

    case 50:
        *ReturnNum = Record->CrossesTaken;
        return 1975;

    case 51:
        *ReturnNum = Record->CrossesCleared;
        return 1975;

    case 52:
        *ReturnNum = Record->Clearances;
        return 936;

    case 53:
        *ReturnNum = Record->CrossesFumbled;
        return 1408;

    case 54:
        *ReturnNum = Record->Mistakes;
        return 957;

    case 55:
        *ReturnNum = Record->KnocksTaken;
        return 1973;

    case 56:
        *ReturnNum = Record->KickedToFuck;
        return 1972;

    case 57:
        *ReturnNum = Record->Condition;
        return 72;

    case 58:
        *ReturnNum = Record->TimeOn;
        return 1970;

    case 59:
        *ReturnNum = Record->TimeOff;
        return 1971;

    case 60:
        *ReturnNum = Record->TimeBooked;
        return 1969;

    case 61:
        *ReturnNum = Record->OnPitch;
        return 963;

    case 62:
        *ReturnNum = Record->Injury;
        return 1486;

    case 63:
        *ReturnNum = Record->PlayedInGoal;
        return 1968;

    case 64:
        *ReturnNum = Record->PlayedOutfield;
        return 1967;

    case 65:
        *ReturnNum = Record->ShootoutPen;
        return 1966;

    case 66:
        *ReturnNum = Record->PenNumber;
        return 1538;

    case 67:
        *ReturnNum = Record->Cards;
        return 1391;

    default:
        ExitPrintf("Football_GetPlayerMatchRecordText2() record not found");
        return -1;
    }
}

/*
================
ReturnPlayerType

The kind of player for a position: goalkeeper, defence, midfield or forward; -1 above 13
================
*/
long ReturnPlayerType(long type)
{
    if (type == 0) {
        return PTYPE_KPR;
    }
    if (type < 5) {
        return PTYPE_DEF;
    }
    if (type < 10) {
        return PTYPE_MID;
    }
    if (type < 13) {
        return PTYPE_FWD;
    }
    if (type == 13) {
        return PTYPE_MID;
    }
    return -1;
}
