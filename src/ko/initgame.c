// initgame.c -- what is set up before a match and before each part of it: the pitch, the players, their orders and the handicaps of the challenges

#include "common.h"

static int FirstInitGameEnvironmentDone;

/*
================
init_game

Prepares what the whole match needs: the menu over the picture, the replays and the pitch
================
*/
short init_game(void)
{
    InitPopUpMenu();

    SetupReplay();

    initialise_pitchcoords();

    FirstInitGameEnvironmentDone = 0;

    return 1;
}

/*
================
uninit_game

Gives back what the match has taken, when it is over or given up
================
*/
void uninit_game(void)
{
    LastDestroyGameEnvironment();
}

/*
================
init_half

Prepares the next part of the match. The first time in a match it also gets the picture, the sounds and the pads ready.
================
*/
short init_half(void)
{
    if (ReplayStyle != 3) {
        ResetReplay();
    }
    initialise_game();

    if (FirstInitGameEnvironmentDone == 0) {
        FirstInitGameEnvironment();
        FirstInitGameEnvironmentDone = 1;

        InterlacedMode();
    }

    return 1;
}

/*
================
uninit_half

Empty
================
*/
void uninit_half(void)
{
}

/*
================
play_a_half

Plays one part of the match: a half, one of extra time, or the penalties. match_portion says which.
================
*/
void play_a_half(void)
{
    if (init_half() != 0) {
        start_game();

        uninit_half();
    }
}

/*
================
initialise_pitchcoords

Works out where the lines, the goals, the boards and the tunnels are. A yard has 16 units. The five-a-side pitch is half as long and half as wide, but
the goals keep their width.
================
*/
void initialise_pitchcoords(void)
{
    YARD_SCALE = 16;
    VELOCITY_SCALE = 1.2f;
    TACTIC_SCALE = 1.45f;
    GOALLINE_TOP = 122;
    TOUCHLINE_LEFT = 156;

    if (!FiveASide) {
        PITCH_LENGTH = 1920;
        PITCH_WIDTH = 1280;
    } else {
        PITCH_LENGTH = 960;
        PITCH_WIDTH = 640;
    }

    GOALLINE_BOTTOM = GOALLINE_TOP + PITCH_LENGTH;
    TOUCHLINE_RIGHT = TOUCHLINE_LEFT + PITCH_WIDTH;
    CENTRELINE_X = TOUCHLINE_LEFT + PITCH_WIDTH / 2;
    CENTRELINE_Y = GOALLINE_TOP + PITCH_LENGTH / 2;

    STADIUM_LEFT = TOUCHLINE_LEFT - (YARD_SCALE * 7 + YARD_SCALE / 2);
    STADIUM_RIGHT = TOUCHLINE_RIGHT + (YARD_SCALE * 7 + YARD_SCALE / 2);
    STADIUM_TOP = GOALLINE_TOP - YARD_SCALE * 8;
    STADIUM_BOTTOM = GOALLINE_BOTTOM + YARD_SCALE * 8;

    BOARD_LEFT = TOUCHLINE_LEFT - 6 - YARD_SCALE * 4;
    BOARD_RIGHT = TOUCHLINE_RIGHT + 6 + YARD_SCALE * 4;
    BOARD_TOP = GOALLINE_TOP - YARD_SCALE * 3;
    BOARD_BOTTOM = GOALLINE_BOTTOM + YARD_SCALE * 3;

    TUNNELY = CENTRELINE_Y;
    TUNNELX = TOUCHLINE_LEFT - YARD_SCALE * 12;
    BOTTOM_TUNNELX = TOUCHLINE_LEFT - YARD_SCALE * 20;

    KICKOFF_DISTANCE = YARD_SCALE * 5;
    SIX_YARD_BOX_TOP = GOALLINE_TOP + YARD_SCALE * 6;
    SIX_YARD_BOX_BOTTOM = GOALLINE_BOTTOM - YARD_SCALE * 6;
    SIX_YARD_BOX_LEFT = CENTRELINE_X - YARD_SCALE * 10;
    SIX_YARD_BOX_RIGHT = CENTRELINE_X + YARD_SCALE * 10;

    PENALTY_SPOT_TOP = GOALLINE_TOP + YARD_SCALE * 12;
    PENALTY_SPOT_BOTTOM = GOALLINE_BOTTOM - YARD_SCALE * 12;
    PENALTY_AREA_TOP = GOALLINE_TOP + YARD_SCALE * 18;
    PENALTY_AREA_BOTTOM = GOALLINE_BOTTOM - YARD_SCALE * 18;
    PENALTY_AREA_LEFT = TOUCHLINE_LEFT + YARD_SCALE * 20;
    PENALTY_AREA_RIGHT = TOUCHLINE_RIGHT - YARD_SCALE * 20;
    OFF_SCREEN = GOALLINE_BOTTOM + 1000;

    GOALPOST_LEFT = CENTRELINE_X - 66;
    GOALPOST_RIGHT = CENTRELINE_X + 66;

    // where each of the six rows and five columns begins that the pitch is divided into
    Y_SEGMENT1 = GOALLINE_TOP;
    Y_SEGMENT2 = GOALLINE_TOP + PITCH_LENGTH / 6;
    Y_SEGMENT3 = GOALLINE_TOP + PITCH_LENGTH / 6 * 2;
    Y_SEGMENT4 = GOALLINE_TOP + PITCH_LENGTH / 6 * 3;
    Y_SEGMENT5 = GOALLINE_TOP + PITCH_LENGTH / 6 * 4;
    Y_SEGMENT6 = GOALLINE_TOP + PITCH_LENGTH / 6 * 5;

    X_SEGMENT1 = TOUCHLINE_LEFT;
    X_SEGMENT2 = TOUCHLINE_LEFT + PITCH_WIDTH / 5;
    X_SEGMENT3 = TOUCHLINE_LEFT + PITCH_WIDTH / 5 * 2;
    X_SEGMENT4 = TOUCHLINE_LEFT + PITCH_WIDTH / 5 * 3;
    X_SEGMENT5 = TOUCHLINE_LEFT + PITCH_WIDTH / 5 * 4;
}

/*
================
initialise_game

Puts everything in its place for the next part of the match: the players at the tunnel, the ball and the officials. Before the first half it also
takes over the teams, their tactics and the options of the menus, and when a challenge is played, its handicaps.
================
*/
void initialise_game(void)
{
    short count;
    short teamno;
    short temp_seconds;
    short i;
    EnterGameInfoT *Info;
    TeamInfoT *Teams;
    PlrStatsT *Plr;

    Info = GetEnterInfo();
    Teams = Info->TeamInfo;

    for (teamno = 0; teamno < 2; teamno++) {
        for (count = 0; count < 16; count++) {
            if (count == 0) {
                sprite[count + teamno * 16].xpos = TUNNELX;
            } else {
                sprite[count + teamno * 16].xpos = TUNNELX + count * 15;
            }
            if (PracticeFlag == 1 && count > 0 && teamno != 0) {    // a practice against nobody but the goalkeeper: the others stay out of sight
                sprite[count + teamno * 16].xpos = TUNNELX - 1000;
            }

            sprite[count + teamno * 16].ypos = temp_seconds = TUNNELY + teamno * 40 - 20;    // nothing reads temp_seconds
            sprite[count + teamno * 16].xpos_long = sprite[count + teamno * 16].xpos * 65536;
            sprite[count + teamno * 16].ypos_long = (long) sprite[count + teamno * 16].ypos << 16;

            sprite[count + teamno * 16].action = ACTION_PLAYER_TACTICAL;
            sprite[count + teamno * 16].frame = rand() % 9;
            sprite[count + teamno * 16].offside = 0;
            sprite[count + teamno * 16].poss = 0;
            sprite[count + teamno * 16].kicked = 0;
            sprite[count + teamno * 16].ktimer = 0;
            sprite[count + teamno * 16].timer = 0;
            sprite[count + teamno * 16].offside_timer = 0;
            sprite[count + teamno * 16].tackle_timer = 0;
        }
    }

    SituationText = 0;
    SituationMode = 0;
    SituationTimer = 0;

    if (match_portion == 0) {
        players_lost[0] = 0;
        players_lost[1] = 0;
        shot_frame = -1;
        linesman_sight = 100;
        no_subs[0] = 0;
        no_subs[1] = 0;
        initstats();
        in_play_clock = 0;

        Football_AwaitingSubstitution[0] = 0;
        Football_AwaitingSubstitution[1] = 0;

        PracticeFlag = Info->PlayOptions.PracticeType;
        InputType[0] = Info->PlayOptions.HumanControl[0];
        InputType[1] = Info->PlayOptions.HumanControl[1];
        Control[0] = Info->PlayOptions.BallControl[0];
        Control[1] = Info->PlayOptions.BallControl[1];

        if (PracticeFlag) {
            InputType[1] = 0;
        }
        if (InputType[0] == 0) {
            Control[0] = 10;
        }
        if (InputType[1] == 0) {
            Control[1] = 10;
        }
        if (PracticeFlag == 2) {
            match_portion = 4;
        }

        pitch_type = Info->PlayOptions.PitchCondition;

        avail_subs = 5;

        switch (Info->PlayOptions.WindInfo) {
        case 0:
            wind_x = 0;
            wind_y = 0;
            break;

        case 1:
            wind_x = rand() % 200;
            wind_y = rand() % 200;
            break;

        case 2:
            wind_x = rand() % 500;
            wind_y = rand() % 500;
            break;

        case 3:
            wind_x = rand() % 1000;
            wind_y = rand() % 1000;
            break;
        }

        wind_x *= 4;
        wind_y *= 4;

        if ((rand() & 1) == 0) {
            wind_x = -wind_x;
        }
        if ((rand() & 1) == 0) {
            wind_y = -wind_y;
        }

        game_speed_percent = 100;
        air_friction = 991;
        ball_acceleration = 40000;

        ground_friction = Info->PlayOptions.PitchSurface;
        ground_elasticity = Info->PlayOptions.PitchCondition;

        for (count = 15; count >= 0; count--) {
            nearest_order[0][count] = count;
            nearest_order[1][count] = count + 16;
        }

        taker_of_penalties[0] = Teams[0].PenaltyTaker;
        taker_of_penalties[1] = Teams[1].PenaltyTaker + 16;
        taker_of_spfk[0] = Teams[0].FreeKickTaker;
        taker_of_spfk[1] = Teams[1].FreeKickTaker + 16;
        taker_of_corners[0] = Teams[0].CornerTaker;
        taker_of_corners[1] = Teams[1].CornerTaker + 16;

        for (count = 0; count < 100; count++) {
            GoalDetails[0].Minute[count] = -1;
            GoalDetails[0].Scorer[count] = -1;
            GoalDetails[1].Minute[count] = -1;
            GoalDetails[1].Scorer[count] = -1;
        }

        Teams = Info->TeamInfo;
        for (teamno = 0; teamno < 2; teamno++) {
            team_tactic[teamno] = Teams[teamno].TacticNumber;

            memcpy(GameTacticBuffer[teamno], Teams[teamno].TacticBuffer, sizeof(GameTacticBuffer[teamno]));

            Offsides_team[teamno] = 0;
            Corners[teamno] = 0;
            Fouls[teamno] = 0;
            Posession[teamno] = 0;
            Yellow[teamno] = 0;
            Red[teamno] = 0;
            Attempts[teamno] = 0;
            OnTarget[teamno] = 0;

            for (count = 0; count < 16; count++) {
                sprite[count + teamno * 16].MOM = 0;
                sprite[count + teamno * 16].Tiredness = 0;
                sprite[count + teamno * 16].yellow_card_flag = 0;
                sprite[count + teamno * 16].red_card_flag = 0;
                sprite[count + teamno * 16].Injured = 0;
                sprite[count + teamno * 16].warnings = 0;
                sprite[count + teamno * 16].Substituted = 0;
                sprite[count + teamno * 16].swapped = 0;
                sprite[count + teamno * 16].sub = 0;

                if (count < 11) {
                    sprite[count + teamno * 16].Substitute = 0;
                    sprite[count + teamno * 16].disabled = 0;
                    sprite[count + teamno * 16].Performance = 50;
                } else if (count < avail_subs + 11) {
                    sprite[count + teamno * 16].Substitute = 1;
                    sprite[count + teamno * 16].disabled = 1;
                    sprite[count + teamno * 16].Performance = 0;
                    sprite[count + teamno * 16].MotionNum = -1;
                } else {
                    sprite[count + teamno * 16].Substitute = 1;
                    sprite[count + teamno * 16].disabled = 1;
                    sprite[count + teamno * 16].Performance = -1;
                    sprite[count + teamno * 16].MotionNum = -1;
                }

                Plr = &Teams[teamno].PlayerInfo[count].Stats;

                strcpy(sprite[count + teamno * 16].Surname, Teams[teamno].PlayerInfo[count].Name);
                sprite[count + teamno * 16].Keeping = Plr->Keeping;
                sprite[count + teamno * 16].Shooting = Plr->Shooting;
                sprite[count + teamno * 16].Tackling = Plr->Tackling;
                sprite[count + teamno * 16].Passing = Plr->Passing;

                sprite[count + teamno * 16].Pace = StatBoost(Plr->Pace);
                sprite[count + teamno * 16].Stamina = Plr->Stamina;
                sprite[count + teamno * 16].Power = Plr->Power;
                sprite[count + teamno * 16].Resilience = Plr->Resilience;

                sprite[count + teamno * 16].Position = Plr->Position;
                sprite[count + teamno * 16].ShirtNo = Plr->Shirt;
                sprite[count + teamno * 16].Left = Plr->Left;
                sprite[count + teamno * 16].Right = Plr->Right;
                sprite[count + teamno * 16].RecInjury = Plr->RecInjury;
                sprite[count + teamno * 16].RealNo = Plr->RealNo;

                sprite[count + teamno * 16].ATdir = 0;
                sprite[count + teamno * 16].ATtimer = 0;

                sprite[count + teamno * 16].Fatigue = 0;
                sprite[count + teamno * 16].GroundCovered = 0;
                sprite[count + teamno * 16].WorkRate = 0;
                sprite[count + teamno * 16].Involvement = 0;
                sprite[count + teamno * 16].Touches = 0;
                sprite[count + teamno * 16].Assists = 0;
                sprite[count + teamno * 16].KeptPossession = 0;
                sprite[count + teamno * 16].GotTackled = 0;
                sprite[count + teamno * 16].PassesReceived = 0;
                sprite[count + teamno * 16].CrossesReceivedSetPiece = 0;
                sprite[count + teamno * 16].CrossesReceivedOpenPlay = 0;
                sprite[count + teamno * 16].ControlledBall = 0;
                sprite[count + teamno * 16].FailedToControl = 0;
                sprite[count + teamno * 16].Hesitated = 0;
                sprite[count + teamno * 16].ShotsOnTarget = 0;
                sprite[count + teamno * 16].Shots = 0;
                sprite[count + teamno * 16].MissedSitters = 0;
                sprite[count + teamno * 16].MissedPens = 0;
                sprite[count + teamno * 16].GoalsScored = 0;
                sprite[count + teamno * 16].SoloGoalsScored = 0;
                sprite[count + teamno * 16].OwnGoalsScored = 0;
                sprite[count + teamno * 16].CompletedPasses = 0;
                sprite[count + teamno * 16].Passes = 0;
                sprite[count + teamno * 16].Interceptions = 0;
                sprite[count + teamno * 16].RunsMade = 0;
                sprite[count + teamno * 16].ChallengesAvoided = 0;
                sprite[count + teamno * 16].CrossingOpportunities = 0;
                sprite[count + teamno * 16].UsefulCrosses = 0;
                sprite[count + teamno * 16].PoorCrosses = 0;
                sprite[count + teamno * 16].ChallengesMade = 0;
                sprite[count + teamno * 16].TacklesWon = 0;
                sprite[count + teamno * 16].GeneralFouls = 0;
                sprite[count + teamno * 16].MinorFouls = 0;
                sprite[count + teamno * 16].DirtyFouls = 0;
                sprite[count + teamno * 16].CynicalFouls = 0;
                sprite[count + teamno * 16].Handballs = 0;
                sprite[count + teamno * 16].ShotsHeld = 0;
                sprite[count + teamno * 16].ShotsParried = 0;
                sprite[count + teamno * 16].ShotsTipped = 0;
                sprite[count + teamno * 16].ShotsFumbled = 0;
                sprite[count + teamno * 16].PensFaced = 0;
                sprite[count + teamno * 16].PensSaved = 0;
                sprite[count + teamno * 16].GoalsConceded = 0;
                sprite[count + teamno * 16].CrossesTaken = 0;
                sprite[count + teamno * 16].CrossesCleared = 0;
                sprite[count + teamno * 16].Clearances = 0;
                sprite[count + teamno * 16].CrossesFumbled = 0;
                sprite[count + teamno * 16].Mistakes = 0;
                sprite[count + teamno * 16].KnocksTaken = 0;
                sprite[count + teamno * 16].KickedToFuck = 0;
                sprite[count + teamno * 16].TimeOn = 0;
                sprite[count + teamno * 16].TimeOff = 0;
                sprite[count + teamno * 16].PlayedInGoal = 0;
                sprite[count + teamno * 16].PlayedOutfield = 0;
                sprite[count + teamno * 16].KeyActions[0] = 0;
                sprite[count + teamno * 16].KeyActions[1] = 0;
                sprite[count + teamno * 16].KeyActions[2] = 0;
                sprite[count + teamno * 16].KeyActions[3] = 0;
                sprite[count + teamno * 16].KeyActions[4] = 0;
                sprite[count + teamno * 16].KeyActions[5] = 0;

                sprite[count + teamno * 16].DefensiveHeadersWon = 0;
                sprite[count + teamno * 16].AttackingHeadersWon = 0;
                sprite[count + teamno * 16].Offsides = 0;
                sprite[count + teamno * 16].PensTaken = 0;
                sprite[count + teamno * 16].PensScored = 0;
                sprite[count + teamno * 16].FKTaken = 0;
                sprite[count + teamno * 16].FKScored = 0;
                sprite[count + teamno * 16].CornerTaken = 0;
                sprite[count + teamno * 16].CornerScored = 0;
                sprite[count + teamno * 16].LostPossession = 0;

                for (i = 0; i < 16; i++) {
                    sprite[count + teamno * 16].PassesTo[i] = 0;
                    sprite[count + teamno * 16].PassesToComplete[i] = 0;
                }
                sprite[count + teamno * 16].PassesToSpace = 0;
                sprite[count + teamno * 16].PassesToSpaceComplete = 0;
            }
        }
    }

    scroll_target = 35;

    controlled_player[0] = 255;
    controlled_player[1] = 255;

    last_team[0] = position_swap_table[0][0];
    last_team[1] = position_swap_table[1][0];

    shooting_marker[0] = -1;
    shooting_marker[1] = -1;

    pass_style = 0;

    player_that_deadball = -1;
    player_that_passed = -1;
    player_that_crossed = -1;
    PreviousTouch = -1;
    LastGoal = -1;

    sprite[35].frame = 0;
    init_ball();

    sub_player = -1;

    possession_timer[0] = 0;
    possession_timer[1] = 0;
    team_impetus[0] = 0;
    team_impetus[1] = 0;

    SentOff = 0;

    booking_pending = 0;
    team_toggle = 0;
    marker_selected = 0;
    game_timer = 0;
    all_in_position = -1;
    player_that_shot = -1;
    player_that_passed = -1;
    bar_timer = 0;
    net_timer = 0;
    ball_kicked = 0;
    powermax = -1;
    powerval = -1;

    temp_seconds = Info->PlayOptions.DurationMinutes;
    if (match_portion < 2) {
        temp_seconds *= 60;
    } else {
        temp_seconds *= 20;
    }
    reset_clock(temp_seconds);

    ball_with_keeper = 0;
    ball_with_player = 0;
    player_last_kick = 0;
    ball_status = 0;

    team_control[0] = 0;
    team_control[1] = 0;

    sprite[32].Pace = 20;
    sprite[33].Pace = 50;
    sprite[34].Pace = 50;

    if (FiveASide) {
        sprite[1].disabled = 1;
        sprite[2].disabled = 1;
        sprite[5].disabled = 1;
        sprite[6].disabled = 1;
        sprite[8].disabled = 1;
        sprite[10].disabled = 1;
        sprite[17].disabled = 1;
        sprite[18].disabled = 1;
        sprite[21].disabled = 1;
        sprite[22].disabled = 1;
        sprite[24].disabled = 1;
        sprite[26].disabled = 1;
    }

    if (match_portion != 4) {
        team = kickoff_team;
        FindNearestToPoint(CENTRELINE_X, CENTRELINE_Y, -1);
        sprite[36].ypos = OFF_SCREEN;
        old_block[0] = 1;
        old_block[1] = 1;
        new_block[0] = 0;
        new_block[1] = 0;
        possession = 0;

        if (match_portion != 0) {
            NewAction(position_swap_table[0][0], ACTION_KEEPER_WATCHING_GAME);
            NewAction(position_swap_table[1][0], ACTION_KEEPER_WATCHING_GAME);
        }
        sprite[32].action = EXTRA_REFEREE_ON_PATROL;
        sprite[33].action = EXTRA_LINESMAN1_ON_PATROL;
        sprite[34].action = EXTRA_LINESMAN2_ON_PATROL;
        game_status = STATUS_ACTIVATE_HALF;
        game_timer = 200;
        sprite[35].xpos_long = (long) CENTRELINE_X << 16;
        sprite[35].xpos = CENTRELINE_X;
        sprite[35].ypos_long = (long) CENTRELINE_Y << 16;
        sprite[35].ypos = CENTRELINE_Y;
    } else {
        NewAction(position_swap_table[0][0], ACTION_KEEPER_WATCHING_GAME);
        NewAction(position_swap_table[1][0], ACTION_KEEPER_WATCHING_GAME);
        team = kickoff_team;
        game_status = STATUS_ACTIVATE_HALF;
        game_timer = 0;
        penalties_taken = 0;
    }

    // The challenges begin with fewer players, with a score, with a referee who is against the player, or with players who are worse than usual
    if (match_portion == 0 && ChallengeOption) {
        switch (ChallengeNo) {
        case 10:
            i = rand() % 10;
            sprite[i + 1].disabled = 1;
            sprite[i + 1].Performance = 50;

            i = rand() % 10;
            while (sprite[i + 1].disabled) {
                i = rand() % 10;
            }
            sprite[i + 1].disabled = 1;
            sprite[i + 1].Performance = 50;

            players_lost[0] = 2;
            break;

        case 20:
            gamegoals[1] = 1;
            for (i = 0; i < 16; i++) {
                sprite[i].yellow_card_flag = 1;
            }
            referee_sight = 100;
            referee_bias = 2;
            referee_venom = 50;
            break;

        case 30:
            for (i = 0; i < 16; i++) {
                sprite[i].Keeping /= 4;
            }
            break;

        case 40:
            for (i = 0; i < 16; i++) {
                sprite[i].Pace /= 3;
                sprite[i].Power /= 3;
                sprite[i].Stamina /= 4;
                sprite[i].Resilience /= 4;
            }
            break;

        case 50:
            i = rand() % 10;
            sprite[i + 1].disabled = 1;
            sprite[i + 1].Performance = 50;

            i = rand() % 10;
            while (sprite[i + 1].disabled) {
                i = rand() % 10;
            }
            sprite[i + 1].disabled = 1;
            sprite[i + 1].Performance = 50;

            i = rand() % 10;
            while (sprite[i + 1].disabled) {
                i = rand() % 10;
            }
            sprite[i + 1].disabled = 1;
            sprite[i + 1].Performance = 50;

            i = rand() % 10;
            while (sprite[i + 1].disabled) {
                i = rand() % 10;
            }
            sprite[i + 1].disabled = 1;
            sprite[i + 1].Performance = 50;

            players_lost[0] = 4;

            gamegoals[0] = 2;

            referee_sight = 100;
            referee_bias = 0;

            referee_venom = 90;
            referee_patience = 0;
            break;

        case 60:
            gamegoals[1] = 3;
            break;

        case 70:
            i = rand() % 10;
            sprite[i + 17].disabled = 1;
            sprite[i + 17].Performance = 50;

            i = rand() % 10;
            while (sprite[i + 17].disabled) {
                i = rand() % 10;
            }
            sprite[i + 17].disabled = 1;
            sprite[i + 17].Performance = 50;

            i = rand() % 10;
            while (sprite[i + 17].disabled) {
                i = rand() % 10;
            }
            sprite[i + 17].disabled = 1;
            sprite[i + 17].Performance = 50;

            gamegoals[1] = 5;
            players_lost[1] = 3;
            break;

        case 80:
            for (i = 16; i < 32; i++) {
                sprite[i].Pace = 99;
                sprite[i].Stamina = 99;
                sprite[i].Power = 99;
            }
            break;

        case 90:
            for (i = 16; i < 32; i++) {
                sprite[i].Keeping = 100;
            }
            break;

        case 100:
            i = rand() % 10;
            sprite[i + 1].disabled = 1;
            sprite[i + 1].Performance = 50;

            i = rand() % 10;
            while (sprite[i + 1].disabled) {
                i = rand() % 10;
            }
            sprite[i + 1].disabled = 1;
            sprite[i + 1].Performance = 50;

            i = rand() % 10;
            while (sprite[i + 1].disabled) {
                i = rand() % 10;
            }
            sprite[i + 1].disabled = 1;
            sprite[i + 1].Performance = 50;

            i = rand() % 10;
            while (sprite[i + 1].disabled) {
                i = rand() % 10;
            }
            sprite[i + 1].disabled = 1;
            sprite[i + 1].Performance = 50;

            i = rand() % 10;
            while (sprite[i + 1].disabled) {
                i = rand() % 10;
            }
            sprite[i + 1].disabled = 1;
            sprite[i + 1].Performance = 50;

            players_lost[0] = 5;

            gamegoals[0] = 4;

            referee_sight = 100;

            referee_venom = 50;
            referee_bias = 0;
            break;

        case 110:
            i = rand() % 10;
            sprite[i + 1].disabled = 1;
            sprite[i + 1].Performance = 50;

            i = rand() % 10;
            while (sprite[i + 1].disabled) {
                i = rand() % 10;
            }
            sprite[i + 1].disabled = 1;
            sprite[i + 1].Performance = 50;

            match_portion = 2;
            GameSuddenDeath = 1;

            players_lost[0] = 2;
            break;

        case 120:
            for (i = 16; i < 32; i++) {
                sprite[i].Tackling = 100;
            }
            referee_patience = 100;
            referee_sight = 0;
            referee_bias = 0;
            referee_venom = 0;
            PushRule = 0;
            Proffesional = 0;
            gamegoals[1] = 1;
            break;

        case 130:
            for (i = 0; i < 16; i++) {
                sprite[i].Keeping /= 5;
            }
            gamegoals[1] = 1;
            break;

        case 140:
            for (i = 16; i < 32; i++) {
                sprite[i].Passing = 99;
            }

            i = rand() % 10;
            sprite[i + 1].disabled = 1;
            sprite[i + 1].Performance = 50;

            i = rand() % 10;
            while (sprite[i + 1].disabled) {
                i = rand() % 10;
            }
            sprite[i + 1].disabled = 1;
            sprite[i + 1].Performance = 50;

            i = rand() % 10;
            while (sprite[i + 1].disabled) {
                i = rand() % 10;
            }
            sprite[i + 1].disabled = 1;
            sprite[i + 1].Performance = 50;

            i = rand() % 10;
            while (sprite[i + 1].disabled) {
                i = rand() % 10;
            }
            sprite[i + 1].disabled = 1;
            sprite[i + 1].Performance = 50;

            i = rand() % 10;
            while (sprite[i + 1].disabled) {
                i = rand() % 10;
            }
            sprite[i + 1].disabled = 1;
            sprite[i + 1].Performance = 50;

            players_lost[0] = 5;

            i = rand() % 10;
            sprite[i + 17].disabled = 1;
            sprite[i + 17].Performance = 50;

            i = rand() % 10;
            while (sprite[i + 17].disabled) {
                i = rand() % 10;
            }
            sprite[i + 17].disabled = 1;
            sprite[i + 17].Performance = 50;

            i = rand() % 10;
            while (sprite[i + 17].disabled) {
                i = rand() % 10;
            }
            sprite[i + 17].disabled = 1;
            sprite[i + 17].Performance = 50;

            i = rand() % 10;
            while (sprite[i + 17].disabled) {
                i = rand() % 10;
            }
            sprite[i + 17].disabled = 1;
            sprite[i + 17].Performance = 50;

            i = rand() % 10;
            while (sprite[i + 17].disabled) {
                i = rand() % 10;
            }
            sprite[i + 17].disabled = 1;
            sprite[i + 17].Performance = 50;

            players_lost[1] = 5;
            break;

        case 150:
            gamegoals[1] = 2;
            match_portion = 1;
            break;

        case 160:
            gamegoals[0] = 1;
            i = rand() % 10;
            sprite[i + 1].disabled = 1;
            sprite[i + 1].Performance = 50;

            i = rand() % 10;
            while (sprite[i + 1].disabled) {
                i = rand() % 10;
            }
            sprite[i + 1].disabled = 1;
            sprite[i + 1].Performance = 50;
            break;

        case 170:
            gamegoals[0] = 1;
            i = rand() % 10;
            sprite[i + 1].disabled = 1;
            sprite[i + 1].Performance = 50;

            i = rand() % 10;
            while (sprite[i + 1].disabled) {
                i = rand() % 10;
            }
            sprite[i + 1].disabled = 1;
            sprite[i + 1].Performance = 50;

            i = rand() % 10;
            while (sprite[i + 1].disabled) {
                i = rand() % 10;
            }
            sprite[i + 1].disabled = 1;
            sprite[i + 1].Performance = 50;

            for (i = 0; i < 16; i++) {
                sprite[i].Keeping /= 2;
            }

            match_portion = 1;
            break;

        case 180:
            i = rand() % 10;
            sprite[i + 17].disabled = 1;
            sprite[i + 17].Performance = 50;

            i = rand() % 10;
            while (sprite[i + 17].disabled) {
                i = rand() % 10;
            }
            sprite[i + 17].disabled = 1;
            sprite[i + 17].Performance = 50;

            i = rand() % 10;
            while (sprite[i + 17].disabled) {
                i = rand() % 10;
            }
            sprite[i + 17].disabled = 1;
            sprite[i + 17].Performance = 50;

            i = rand() % 10;
            while (sprite[i + 17].disabled) {
                i = rand() % 10;
            }
            sprite[i + 17].disabled = 1;
            sprite[i + 17].Performance = 50;

            gamegoals[1] = 3;
            players_lost[1] = 4;
            break;

        case 190:
            i = rand() % 10;
            sprite[i + 1].disabled = 1;
            sprite[i + 1].Performance = 50;

            i = rand() % 10;
            while (sprite[i + 1].disabled) {
                i = rand() % 10;
            }
            sprite[i + 1].disabled = 1;
            sprite[i + 1].Performance = 50;

            i = rand() % 10;
            while (sprite[i + 1].disabled) {
                i = rand() % 10;
            }
            sprite[i + 1].disabled = 1;
            sprite[i + 1].Performance = 50;

            i = rand() % 10;
            while (sprite[i + 1].disabled) {
                i = rand() % 10;
            }
            sprite[i + 1].disabled = 1;
            sprite[i + 1].Performance = 50;

            i = rand() % 10;
            while (sprite[i + 1].disabled) {
                i = rand() % 10;
            }
            sprite[i + 1].disabled = 1;
            sprite[i + 1].Performance = 50;

            i = rand() % 10;
            while (sprite[i + 1].disabled) {
                i = rand() % 10;
            }
            sprite[i + 1].disabled = 1;
            sprite[i + 1].Performance = 50;

            players_lost[0] = 6;

            i = rand() % 10;
            sprite[i + 17].disabled = 1;
            sprite[i + 17].Performance = 50;

            i = rand() % 10;
            while (sprite[i + 17].disabled) {
                i = rand() % 10;
            }
            sprite[i + 17].disabled = 1;
            sprite[i + 17].Performance = 50;

            i = rand() % 10;
            while (sprite[i + 17].disabled) {
                i = rand() % 10;
            }
            sprite[i + 17].disabled = 1;
            sprite[i + 17].Performance = 50;

            i = rand() % 10;
            while (sprite[i + 17].disabled) {
                i = rand() % 10;
            }
            sprite[i + 17].disabled = 1;
            sprite[i + 17].Performance = 50;

            i = rand() % 10;
            while (sprite[i + 17].disabled) {
                i = rand() % 10;
            }
            sprite[i + 17].disabled = 1;
            sprite[i + 17].Performance = 50;

            i = rand() % 10;
            while (sprite[i + 17].disabled) {
                i = rand() % 10;
            }
            sprite[i + 17].disabled = 1;
            sprite[i + 17].Performance = 50;

            players_lost[1] = 6;

            referee_patience = 100;
            referee_sight = 0;
            referee_bias = 0;
            referee_venom = 0;
            PushRule = 0;
            Proffesional = 0;
            break;

        case 200:
            for (i = 0; i < 16; i++) {
                sprite[i].Resilience /= 5;
            }

            referee_patience = 1;
            referee_sight = 100;
            referee_bias = 2;
            referee_venom = 50;
            break;
        }
    }

    IGDisplay = 0;
    indirect = -1;
    celebrating = 0;
    sub[0] = 0;
    sub[1] = 0;
    exit_game = 0;
}

/*
================
initstats

Makes both teams ready for the match: who stands in which place, the players' orders and the tactics
================
*/
void initstats(void)
{
    short temp;

    GetEnterInfo();

    for (temp = 0; temp < 16; temp++) {
        position_swap_table[0][temp] = temp;
        position_swap_table[1][temp] = temp + 16;
    }

    Football_ReSetupTacticData(0);

    memcpy(OrigTact, InGameTactics[0], sizeof(OrigTact));
    SetUpPlayerFlags(0);
    ConvertTacticFromManagerToKickoff(0);

    Football_ReSetupTacticData(1);

    memcpy(OrigTact, InGameTactics[1], sizeof(OrigTact));
    SetUpPlayerFlags(1);
    ConvertTacticFromManagerToKickoff(1);
}

/*
================
SetUpPlayerFlags

Gives the players of a team the orders of its tactic: when to shoot, to play long balls and to cross, whom to pass to, and whom to mark
================
*/
void SetUpPlayerFlags(short Team)
{
    short temp;

    for (temp = 0; temp < 16; temp++) {    // BUG: InGameTactics has 11 players for each team. The others get what stands behind them.
        if (InGameTactics[Team][temp].ShootOnSight) {
            sprite[position_swap_table[Team][temp]].ShootOnSight = InGameTactics[Team][temp].ShootOnSight;
        } else {
            sprite[position_swap_table[Team][temp]].ShootOnSight = 0;
        }

        if (InGameTactics[Team][temp].LongBall) {
            sprite[position_swap_table[Team][temp]].LongBall = 1;
        } else {
            sprite[position_swap_table[Team][temp]].LongBall = 0;
        }

        if (InGameTactics[Team][temp].Cross) {
            sprite[position_swap_table[Team][temp]].EarlyCross = InGameTactics[Team][temp].Cross;
        } else {
            sprite[position_swap_table[Team][temp]].EarlyCross = 0;
        }

        if (InGameTactics[Team][temp].PlayerToFeed > 0) {
            sprite[position_swap_table[Team][temp]].Feed = position_swap_table[Team][InGameTactics[Team][temp].PlayerToFeed];
        } else {
            sprite[position_swap_table[Team][temp]].Feed = 0;
        }

        if (sprite[position_swap_table[Team][temp]].Feed > 16) {
            sprite[position_swap_table[Team][temp]].Feed -= 16;
        }

        sprite[position_swap_table[Team][temp]].FeedAreaX = InGameTactics[Team][temp].FeedAreaX;
        sprite[position_swap_table[Team][temp]].FeedAreaY = InGameTactics[Team][temp].FeedAreaY;

        sprite[position_swap_table[Team][temp]].ManToMan = -1;

        if (InGameTactics[Team][temp].ManToMan) {
            sprite[position_swap_table[Team][temp]].ManToMan = InGameTactics[Team][temp].ManToMan;
        } else {
            sprite[position_swap_table[Team][temp]].ManToMan = -1;
        }
    }
}

/*
================
StatBoost

A player's skill as the match uses it: from 50 on it is raised to a value between 75 and 100
================
*/
short StatBoost(short Stat)
{
    if (Stat < 50) {
        return Stat;
    }

    Stat /= 2;
    Stat += 50;
    if (Stat > 100) {
        Stat = 100;
    }

    return Stat;
}

/*
================
DoReplayInWatchMode

Empty
================
*/
void DoReplayInWatchMode(void)
{
}
