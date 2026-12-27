// game.c -- the course of a whole match: halves, extra time and penalties

#include "common.h"

short GameSuddenDeath;
short GameExtraTime;
short GamePenalties;
short GameAwayGoals;
short GameOldGoals[2];

/*
================
KO_PlayAMatch

Plays a whole match: both halves, and then extra time, golden goals and penalties when the options ask for them and the teams are level. With two
legs the goals of the first one count as well (GameOldGoals). In a competition the computer's team wins 3:0 when the player gives up during one of
the halves (match_portion is 5). MenuOption says which menu comes next.
================
*/
void KO_PlayAMatch(void)
{
    short i;
    EnterGameInfoT *Info;
    ExitGameInfoT *ExitInfo;
    TeamInfoT *Teams;

    init_game();

    ExitInfo = GetExitInfo();
    Info = GetEnterInfo();
    Teams = Info->TeamInfo;
    kickoff_team = Info->PlayOptions.KickOff;
    which_way = Info->PlayOptions.WhichWay;
    Slippery = Info->PlayOptions.Slippery;

    referee_patience = Info->PlayOptions.RefereeStats.Patience;
    referee_sight = Info->PlayOptions.RefereeStats.Vision;
    referee_venom = Info->PlayOptions.RefereeStats.Aggression;
    referee_bias = Info->PlayOptions.RefereeStats.Bias;

    ExitInfo->GameEvents[0].EventType = GAME_EVENT_NULL;

    ChallengeOption = Info->PlayOptions.ChallengeMode;
    ChallengeNo = Info->PlayOptions.ChallengeRound;
    GameAwayGoals = Info->PlayOptions.AwayGoalsRule;
    GameExtraTime = Info->PlayOptions.ExtraTime;
    ProFoul = Info->PlayOptions.Proffesional;
    offside = Info->PlayOptions.Offsides;
    PushRule = Info->PlayOptions.Pushing;
    BackpassRule = Info->PlayOptions.Backpass;
    MaxSubs = Info->PlayOptions.NumSubstitutionsAllowed;
    GamePenalties = Info->PlayOptions.Penalties;
    GameSuddenDeath = Info->PlayOptions.GoldenGoals;
    SpeedScale = Info->PlayOptions.GameSpeed;
    GameOldGoals[0] = Teams[0].OldGoals;
    GameOldGoals[1] = Teams[1].OldGoals;
    gamegoals[0] = 0;
    gamegoals[1] = 0;
    pen_gamegoals[0] = 0;
    pen_gamegoals[1] = 0;

    EndGame = 0;

    if (PracticeFlag) {
        MenuOption = MENU_M_MN21;
    } else {
        MenuOption = MENU_M_MN13;
    }

    for (i = 0; i < 121; i++) {
        ExitInfo->TimeLine[i] = -1;
    }
    RecordGameEvent = 0;

    if (Info->PlayOptions.PracticeType) {
        match_portion = 0;
        kickoff_team = 1;

        play_a_half();
    } else {
        kickoff_team = Info->PlayOptions.KickOff;
        which_way = Info->PlayOptions.WhichWay;
        match_portion = 0;
        play_a_half();

        if (match_portion == 5) {
            EndGame = 1;
            uninit_game();
            if (PracticeFlag) {
                MenuOption = MENU_M_MN21;
            } else if (CompetitionFlag) {
                if (InputType[0] == 0) {
                    ExitInfo->TeamReturn[0].Goals = gamegoals[0] = 3;
                } else {
                    ExitInfo->TeamReturn[0].Goals = gamegoals[0] = 0;
                }
                if (InputType[1] == 0) {
                    ExitInfo->TeamReturn[1].Goals = gamegoals[1] = 3;
                } else {
                    ExitInfo->TeamReturn[1].Goals = gamegoals[1] = 0;
                }
                MenuOption = MENU_M_MN13;
            } else {
                MenuOption = MENU_M_MN13;
            }
            return;
        }

        kickoff_team = Info->PlayOptions.KickOff ^ 1;
        which_way = Info->PlayOptions.WhichWay ^ 1;
        match_portion = 1;
        play_a_half();

        if (match_portion == 5) {
            EndGame = 1;
            uninit_game();
            if (CompetitionFlag) {
                if (InputType[0] == 0) {
                    ExitInfo->TeamReturn[0].Goals = gamegoals[0] = 3;
                } else {
                    ExitInfo->TeamReturn[0].Goals = gamegoals[0] = 0;
                }
                if (InputType[1] == 0) {
                    ExitInfo->TeamReturn[1].Goals = gamegoals[1] = 3;
                } else {
                    ExitInfo->TeamReturn[1].Goals = gamegoals[1] = 0;
                }
                MenuOption = MENU_M_MN13;
            } else {
                MenuOption = MENU_M_MN13;
            }

            return;
        }

        if (GameExtraTime && GameOldGoals[0] + gamegoals[0] == GameOldGoals[1] + gamegoals[1]) {
            kickoff_team = Info->PlayOptions.KickOff;
            which_way = Info->PlayOptions.WhichWay;
            match_portion = 2;
            play_a_half();

            if (match_portion == 5) {
                EndGame = 1;
                uninit_game();
                return;
            }

            kickoff_team = Info->PlayOptions.KickOff ^ 1;
            which_way = Info->PlayOptions.WhichWay ^ 1;
            match_portion = 3;
            play_a_half();
        } else if (GameSuddenDeath && GameOldGoals[0] + gamegoals[0] == GameOldGoals[1] + gamegoals[1]) {
            kickoff_team = Info->PlayOptions.KickOff;
            which_way = Info->PlayOptions.WhichWay;
            match_portion = 2;
            play_a_half();

            if (GameOldGoals[0] + gamegoals[0] == GameOldGoals[1] + gamegoals[1]) {
                kickoff_team = Info->PlayOptions.KickOff ^ 1;
                which_way = Info->PlayOptions.WhichWay ^ 1;
                match_portion = 3;
                play_a_half();
            }
        }

        if (GamePenalties) {
            if ((GameAwayGoals && GameOldGoals[0] + gamegoals[0] == GameOldGoals[1] + gamegoals[1]
                    && GameOldGoals[0] * 2 + gamegoals[0] == GameOldGoals[1] + gamegoals[1] + gamegoals[1])
                    || (!GameAwayGoals && GameOldGoals[0] + gamegoals[0] == GameOldGoals[1] + gamegoals[1])) {
                which_way = 0;
                match_portion = 4;
                play_a_half();
            }
        }
    }

    if (PracticeFlag) {
        MenuOption = MENU_M_MN21;
    } else {
        MenuOption = MENU_M_MN13;
    }

    EndGame = 1;
    uninit_game();
}
