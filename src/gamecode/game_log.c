// game_log.c -- the course of a match: one function for each state of the game, the substitutions, and the loop around everything

#include "common.h"

short StopStevesLogic = 0;
ReplayT RealWorldFrame;

/*
================
StevesLogic

One step of the match: what the players mean to do, the ball, the course of the game, and then every person on the pitch.
A goalkeeper who has left the pitch is replaced by the last player who is still there.
================
*/
void StevesLogic(void)
{
    short i;

    GetEnterInfo();

    find_tactic_blocks();
    get_tactic_targets();
    update_attack_tactics();

    NearestOrdering();
    exec_ball();
    intelligence_toggle();

    game_actions();
    player_info();
    player_actions();
    extra_actions();

    Global_clock();

    CrowdSFX();

    if (sprite[position_swap_table[0][0]].disabled) {
        for (i = 10; i > 0; i--) {
            if (sprite[position_swap_table[0][i]].disabled == 0) {
                Football_SwapPlayerPositions(0, position_swap_table[0][0], position_swap_table[0][i]);
                NewAction(position_swap_table[0][0], ACTION_KEEPER_WATCHING_GAME);
                break;
            }
        }
    }

    if (sprite[position_swap_table[1][0]].disabled) {
        for (i = 10; i > 0; i--) {
            if (sprite[position_swap_table[1][i]].disabled == 0) {
                Football_SwapPlayerPositions(1, position_swap_table[1][0], position_swap_table[1][i]);
                NewAction(position_swap_table[1][0], ACTION_KEEPER_WATCHING_GAME);
                break;
            }
        }
    }

    SetReplay();

    ProcessGameLogic();
}

/*
================
start_game

Plays the match, from the moment when everything is loaded until exit_game is set and no replay runs any more.
A practice has 300 steps behind it before its first picture is shown.
================
*/
void start_game(void)
{
    long ClokTik;
    long i;
    static short temp = 0;

    SetCameraMode(0);

    GetExitInfo();

    ManagerTactics();

    ClokTik = InterruptCounter;    // nothing reads it

    teampanel_mode = -1;
    teampanel_team = -1;
    teampanel_player = 0;

    DoneSub = 0;
    ExitDisplay = 0;
    IGDisplay = 0;

    AmbulanceFlag = 0;
    SituationText = 0;
    SituationTimer = 0;
    SituationMode = 0;
    Excitement = 1000;

    StopStevesLogic = 0;

    if (PracticeFlag == 0) {
        IngameSFX(30, -1);
    } else {
        for (i = 0; i < 300; i++) {
            StevesLogic();
        }
    }

    SubMode = 0;

    while (exit_game == 0 || ReplayOn) {
        if (((sub_buttons[0] & 4) || (sub_buttons[1] & 4)) && temp == 0) {
            IngameSFX(33, -1);
            StopStevesLogic ^= 1;
            temp = 10;
        }

        IGDisplay = StopStevesLogic;

        if (temp) {
            temp--;
        }

        if (StartReplay) {
            StartReplay = 0;
            StoreFrame(&RealWorldFrame);
            ReplayOn = 1;
            ReplayType = 4;
            ReplayHighLight = 4;
        }

        if (ReplayOn) {
            Replay3D();
        } else {
            if (StopStevesLogic == 0) {
                StevesLogic();
            }
        }

        if (StopReplay) {
            GetFrame(&RealWorldFrame);
            ReplayOn = 0;
            StopReplay = 0;

            switch (ReplayStyle) {
            case 1:
                break;

            case 3:
                exit_game = 1;
                break;

            case 2:
                GamePausedFlag = 1;
                break;
            }
            ReplayStyle = 0;
        }

        UpdateMatchDisplay();
    }

    ShockValue[0].Timer[0] = 0;
    ShockValue[0].Value[0] = 0;
    ShockValue[0].Timer[1] = 0;
    ShockValue[0].Value[1] = 0;
    ShockValue[1].Timer[0] = 0;
    ShockValue[1].Value[0] = 0;
    ShockValue[1].Timer[1] = 0;
    ShockValue[1].Value[1] = 0;

    Start_Game_CloseDown();
}

// What the game does in each state, by game_status
status_func status_table[] = {
    game_in_progress, wait_for_foul, wait_for_offside, wait_for_throw, wait_for_goalkick, wait_for_corner,
    activate_throw_in, activate_goalkick, activate_corner, wait_for_goal, activate_goal, wait_for_kickoff,
    wait_for_kick_from_hands, activate_kick_from_hands, all_leave_pitch, activate_substitution_on,
    activate_substitution_off, activate_freekick, activate_spfk, activate_penalty, activate_shootout,
    activate_spfk, activate_referee, wait_for_backpass, activate_backpass, activate_half, activate_substitution,
    activate_half, after_goal, waiting_for_kickoff
};

/*
================
game_actions

One step in the course of the game, by game_status. Then the buttons of both pads that ask for a substitution or change to the team's next tactic;
they count once until they are let go.
================
*/
void game_actions(void)
{
    static short held = 0;

    (*status_table[game_status])();

    if (held && ((sub_buttons[0] && InputType[0]) || (sub_buttons[1] && InputType[1]))) {
        held = 1;
    } else if ((sub_buttons[0] & 1) && InputType[0] && held == 0 && PracticeFlag == 0) {
        IngameSFX(33, -1);
        Football_AwaitingSubstitution[0] ^= 1;
        held++;
    } else if ((sub_buttons[1] & 1) && InputType[1] && held == 0 && PracticeFlag == 0) {
        IngameSFX(33, -1);
        Football_AwaitingSubstitution[1] ^= 1;
        held++;
    } else if ((sub_buttons[0] & 2) && InputType[0] && held == 0) {
        IngameSFX(33, -1);
        team_tactic[0]++;
        if (team_tactic[0] > 5) {
            team_tactic[0] = 0;
        }
        NewTacticCreation(0, team_tactic[0], 100, 100, 50, 0, -1);
        memcpy(OrigTact, InGameTactics[0], sizeof(OrigTact));
        ConvertTacticFromManagerToKickoff(0);
        InfoBar(17, 0, 0);
        held++;
    } else if ((sub_buttons[1] & 2) && InputType[1] && held == 0) {
        IngameSFX(33, -1);
        team_tactic[1]++;
        if (team_tactic[1] > 5) {
            team_tactic[1] = 0;
        }
        NewTacticCreation(1, team_tactic[1], 100, 100, 50, 0, -1);
        memcpy(OrigTact, InGameTactics[1], sizeof(OrigTact));
        ConvertTacticFromManagerToKickoff(1);
        InfoBar(17, 0, 1);
        held++;
    } else {
        held = 0;
    }
}

/*
================
SetUpFreekickSituation

A free kick for the first team at the edge of the other team's penalty area, for the practice.
The one who was fouled is any of its players who is on the pitch.
================
*/
void SetUpFreekickSituation(void)
{
    if (which_way == 0) {
        yball = PENALTY_AREA_BOTTOM - (rand() % (YARD_SCALE * 7) + 64);
    } else {
        yball = PENALTY_AREA_TOP + 64 + rand() % (YARD_SCALE * 7);
    }
    if (rand() & 1) {
        xball = CENTRELINE_X - rand() % (YARD_SCALE * 18);
    } else {
        xball = CENTRELINE_X + rand() % (YARD_SCALE * 18);
    }

    ClrActionMen();
    ball_with_keeper = 0;
    ball_with_player = 0;
    SituationText = 30;
    SituationMode = 1;
    IngameSFX(12, -1);
    game_status = STATUS_WAIT_FOR_FOUL;
    freekick_x = xball;
    freekick_y = yball;

    victim_player = position_swap_table[0][rand() % 11];
    while (sprite[victim_player].disabled) {
        victim_player = position_swap_table[0][rand() % 11];
    }
    sprite[victim_player].Injured = 0;
    fouling_player = 16;
    fouling_team = 1;

    celebrating = 0;
    clear_sprite_actions();
    ball_status = 0;
    referee_action = 0;
    game_timer = 30;
}

/*
================
SetUpCornerSituation

Sets up a corner-kick practice situation to one side of the attacking goal
================
*/
void SetUpCornerSituation(void)
{
    if (which_way == 0) {
        yball2 = GOALLINE_BOTTOM + 10;
    } else {
        yball2 = GOALLINE_TOP - 10;
    }
    if (rand() & 1) {
        xball2 = GOALPOST_LEFT - (rand() % (YARD_SCALE * 18) + 20);
    } else {
        xball2 = GOALPOST_RIGHT + (rand() % (YARD_SCALE * 18) + 20);
    }

    ClrActionMen();
    ball_with_keeper = 0;
    ball_with_player = 0;
    SituationText = 30;
    SituationMode = 3;
    IngameSFX(16, -1);
    player_last_touch = 16;
    ball_status = 0;
    clear_sprite_actions();
    celebrating = 0;
    corner_setup();
    game_timer = 30;
}

/*
================
nostatus

Does nothing
================
*/
void nostatus(void)
{
}

/*
================
game_in_progress

Keeps the camera following the ball during open play
================
*/
void game_in_progress(void)
{
    scroll_target = 35;
}

/*
================
wait_for_throw

The ball is over a touchline. After 75 steps, and when no player has to be changed, somebody of the other team goes to take the throw.
================
*/
void wait_for_throw(void)
{
    short thrower;

    game_timer++;

    if (game_timer > 75) {
        if (substitution_check() == 0) {
            if (throw_in_touch > 15) {
                team = 0;
            } else {
                team = 1;
            }
            possession = team;
            zero_the_ball();
            zball = 0;

            marker_selected = -1;
            game_status = STATUS_ACTIVATE_THROW_IN;
            game_timer = 0;
            clear_offside_flags();

            set_sprite_actions(ACTION_PLAYER_TACTICAL);

            sprite[position_swap_table[0][0]].action = ACTION_KEEPER_WATCHING_GAME;
            sprite[position_swap_table[1][0]].action = ACTION_KEEPER_WATCHING_GAME;

            if (which_way == team) {
                if (throw_in_y > CENTRELINE_Y) {
                    thrower = FindNearestToPoint(throw_in_x, throw_in_y - YARD_SCALE * 20, -1);
                } else {
                    thrower = FindNearestToPoint(throw_in_x, throw_in_y + YARD_SCALE * 20, -1);
                }
            } else {
                if (throw_in_y < CENTRELINE_Y) {
                    thrower = FindNearestToPoint(throw_in_x, throw_in_y - YARD_SCALE * 20, -1);
                } else {
                    thrower = FindNearestToPoint(throw_in_x, throw_in_y + YARD_SCALE * 20, -1);
                }
            }

            sprite[thrower].action = ACTION_PLAYER_COLLECTING_THROW;

            possession = thrower / 16;

            scroll_target = 35;
        }
    }
}

/*
================
wait_for_goalkick

The ball is over a goal line, last touched by the attacking team. After 29 steps, and when no player has to be changed,
the goalkeeper goes to put it on the corner of the goal area that is nearer.
================
*/
void wait_for_goalkick(void)
{
    short kicker;

    old_block[0] = rand() % 60;
    old_block[1] = rand() % 60;

    if (goalkick_y > CENTRELINE_Y) {
        if (which_way) {
            team = 0;
        } else {
            team = 1;
        }
    } else {
        if (which_way == 0) {
            team = 0;
        } else {
            team = 1;
        }
    }

    game_timer++;

    if (game_timer > 29) {
        if (substitution_check() == 0) {
            zero_the_ball();
            zball = 0;

            sprite[32].action = EXTRA_REFEREE_IS_WHISTLING;
            sprite[32].saction = 1;
            sprite[32].Info = 1;

            marker_selected = -1;
            InfoBar(10, 0, 0);
            game_status = STATUS_ACTIVATE_GOALKICK;
            game_timer = 0;
            clear_offside_flags();

            if (goalkick_y > CENTRELINE_Y) {
                goalkick_y = SIX_YARD_BOX_BOTTOM;
                goalkick_marker = SIX_YARD_BOX_BOTTOM - YARD_SCALE * 70;
                if (which_way) {
                    kicker = position_swap_table[0][0];
                } else {
                    kicker = position_swap_table[1][0];
                }
            } else {
                goalkick_y = SIX_YARD_BOX_TOP;
                goalkick_marker = SIX_YARD_BOX_TOP + YARD_SCALE * 70;
                if (which_way == 0) {
                    kicker = position_swap_table[0][0];
                } else {
                    kicker = position_swap_table[1][0];
                }
            }

            sprite[kicker].action = ACTION_KEEPER_COLLECTING_GOALKICK;
            sprite[kicker].kicked = 0;

            if (goalkick_x < CENTRELINE_X) {
                goalkick_x = SIX_YARD_BOX_LEFT;
            } else {
                goalkick_x = SIX_YARD_BOX_RIGHT;
            }
        }
    }
}

/*
================
wait_for_corner

The ball is over a goal line, last touched by the team whose goal is there. After 29 steps, and when no player has to be changed,
the other team's player for corners goes to take it, or the nearest one when that player has left the pitch.
================
*/
void wait_for_corner(void)
{
    short kicker;

    game_timer++;
    if (game_timer > 29) {
        if (substitution_check() == 0) {
            InfoBar(0, 0, 0);
            zero_the_ball();
            zball = 0;

            sprite[32].action = EXTRA_REFEREE_IS_WHISTLING;
            sprite[32].saction = 1;
            sprite[32].Info = 1;
            game_status = STATUS_ACTIVATE_CORNER;
            game_timer = 0;
            clear_offside_flags();

            if (corner_y > CENTRELINE_Y) {
                corner_y = GOALLINE_BOTTOM - 4;
                possession = which_way;
                team = which_way;
                if (sprite[taker_of_corners[which_way]].disabled) {
                    kicker = FindNearestToPoint(sprite[35].xpos, sprite[35].ypos, -1);
                } else {
                    kicker = taker_of_corners[which_way];
                }
                controlled_player[which_way] = kicker;
                Corners[which_way]++;
            } else {
                corner_y = GOALLINE_TOP + 4;
                possession = which_way ^ 1;
                team = which_way ^ 1;
                if (sprite[taker_of_corners[which_way ^ 1]].disabled) {
                    kicker = FindNearestToPoint(sprite[35].xpos, sprite[35].ypos, -1);
                } else {
                    kicker = taker_of_corners[which_way ^ 1];
                }
                controlled_player[which_way ^ 1] = kicker;
                Corners[which_way ^ 1]++;
            }

            sprite[kicker].action = ACTION_PLAYER_COLLECTING_CORNER;
            sprite[kicker].kicked = 0;

            if (which_way == team) {
                pass_to = FindNearestToPoint(corner_x, corner_y - YARD_SCALE * 45, kicker);
            } else {
                pass_to = FindNearestToPoint(corner_x, corner_y + YARD_SCALE * 45, kicker);
            }
            NewAction(pass_to, ACTION_PLAYER_AWAITING_CORNER);
            SetCornerDefence(3);

            if (corner_x < CENTRELINE_X) {
                corner_x = TOUCHLINE_LEFT + 4;
            } else {
                corner_x = TOUCHLINE_RIGHT - 4;
            }
            NoPlay();
            possession = kicker / 16;
            scroll_target = 35;
        }
    }
}

/*
================
activate_throw_in

Marks the ball as out of play while a throw-in is being taken
================
*/
void activate_throw_in(void)
{
    ball_status = 0;
}

/*
================
activate_goalkick

Marks the ball as out of play while a goal kick is being taken
================
*/
void activate_goalkick(void)
{
    ball_status = 0;
}

/*
================
activate_corner

A corner is about to be taken. Either person changes the number of players in the penalty area, by the button together with right for one more
and left for one less: first the defending team, then the attacking one. It counts when the button is let go.
================
*/
void activate_corner(void)
{
    short where;
    short defsize;
    short attsize;
    short i;
    short player;
    short dir;
    short button;
    static int okaynew = 0;
    static int okaynew2 = 0;

    old_block[0] = rand() % 60;
    old_block[1] = rand() % 60;

    SetCameraMode(5);
    ball_status = 0;

    if (which_way == (possession ^ 1)) {
        where = GOALLINE_BOTTOM;
    } else {
        where = GOALLINE_TOP;
    }
    predicted_xpos = CENTRELINE_X;
    predicted_ypos = where;    // BUG: the wrong goal, everywhere else the team that which_way names attacks GOALLINE_BOTTOM

    if (InputType[possession ^ 1]) {
        defsize = 0;
        for (i = 1; i < 11; i++) {
            player = position_swap_table[possession ^ 1][i];
            if (sprite[player].action == ACTION_PLAYER_CORNER_DEFEND) {
                defsize++;
            }
        }

        dir = FakeJoystick(possession ^ 1);
        button = CheckFireButton(possession ^ 1);
        if (dir == 64 && button && defsize < 10) {
            okaynew = 1;
        } else if (dir == 64 && button == 0 && okaynew == 1) {
            SetCornerDefence(defsize + 1);    // called without a prototype, here and in wait_for_corner()
            okaynew = 0;
        }
        if (dir == 192 && button && defsize > 1) {
            okaynew = -1;
        } else if (dir == 192 && button == 0 && okaynew == -1) {
            SetCornerDefence(defsize - 1);
            okaynew = 0;
        }
        if (dir == -1) {
            okaynew = 0;
        }
    }

    if (InputType[possession]) {
        attsize = 0;
        for (i = 1; i < 11; i++) {
            player = position_swap_table[possession][i];
            if (sprite[player].action == ACTION_PLAYER_CORNER_ATTACK) {
                attsize++;
            }
        }

        dir = FakeJoystick(possession);
        button = CheckFireButton(possession);
        if (dir == 64 && button && attsize < 10) {
            okaynew2 = 1;
        } else if (dir == 64 && button == 0 && okaynew2 == 1) {
            SetCornerAttack(attsize + okaynew2);
            okaynew2 = 0;
        }
        if (dir == 192 && button && attsize > 1) {
            okaynew2 = -1;
        } else if (dir == 192 && button == 0 && okaynew2 == -1) {
            SetCornerAttack(attsize + okaynew2);
            okaynew2 = 0;
        }
        if (dir == -1) {
            okaynew2 = 0;
        }
    }
}

// The places for a corner, from the middle of the goal line: away from the side where the corner is taken, and into the pitch
short CornerDefenceTable[10][2] = {
    { -56, 0 }, { 56, 0 }, { -320, 48 }, { 0, 24 }, { -48, 64 }, { 48, 64 }, { -60, 92 }, { 60, 92 }, { 0, 128 }, { -88, 48 }
};

/*
================
SetCornerDefence

Puts Size players of the defending team into their places for a corner, by CornerDefenceTable. The nearest free one takes each place that is empty,
and those in the places from Size on go back to the tactic.
================
*/
void SetCornerDefence(short Size)
{
    short i;
    short j;
    short player;
    short found;
    short where;
    short temp;
    short temp2;

    team = possession ^ 1;

    if (which_way == possession) {
        where = GOALLINE_BOTTOM;
    } else {
        where = GOALLINE_TOP;
    }

    for (i = 1; i < 11; i++) {
        player = position_swap_table[team][i];
        if (sprite[player].action == ACTION_PLAYER_CORNER_DEFEND && sprite[player].Info >= Size) {
            NewAction(player, ACTION_PLAYER_TACTICAL);
        }
    }

    for (j = 0; j < Size; j++) {
        found = 0;
        for (i = 1; i < 11; i++) {
            player = position_swap_table[team][i];
            if (sprite[player].action == ACTION_PLAYER_CORNER_DEFEND && sprite[player].Info == j) {
                found++;
            }
        }
        if (found == 0) {
            player = FindNearestToPoint(CENTRELINE_X, where, -1);
            if (player == 0) {
                return;
            }
            NewAction(player, ACTION_PLAYER_CORNER_DEFEND);

            sprite[player].Info = j;

            if (where == GOALLINE_TOP) {
                temp2 = GOALLINE_TOP + CornerDefenceTable[j][1];

                if (corner_x < CENTRELINE_X) {
                    temp = CENTRELINE_X + CornerDefenceTable[j][0];
                } else {
                    temp = CENTRELINE_X - CornerDefenceTable[j][0];
                }
            } else {
                temp2 = GOALLINE_BOTTOM - CornerDefenceTable[j][1];

                if (corner_x < CENTRELINE_X) {
                    temp = CENTRELINE_X + CornerDefenceTable[j][0];
                } else {
                    temp = CENTRELINE_X - CornerDefenceTable[j][0];
                }
            }
            sprite[player].ActionX = temp;
            sprite[player].ActionY = temp2;
        }
    }
}

/*
================
SetCornerAttack

The same for the attacking team, whose players stand 16 away from those places, further from the goal line and nearer to the corner
================
*/
void SetCornerAttack(short Size)
{
    short i;
    short j;
    short player;
    short found;
    short where;
    short temp;
    short temp2;

    team = possession;

    if (which_way == team) {
        where = GOALLINE_BOTTOM;
    } else {
        where = GOALLINE_TOP;
    }

    for (i = 1; i < 11; i++) {
        player = position_swap_table[team][i];
        if (sprite[player].action == ACTION_PLAYER_CORNER_ATTACK && sprite[player].Info >= Size) {
            NewAction(player, ACTION_PLAYER_TACTICAL);
        }
    }

    for (j = 0; j < Size; j++) {
        found = 0;
        for (i = 1; i < 11; i++) {
            player = position_swap_table[team][i];
            if (sprite[player].action == ACTION_PLAYER_CORNER_ATTACK && sprite[player].Info == j) {
                found++;
            }
        }
        if (found == 0) {
            player = FindNearestToPoint(CENTRELINE_X, where, -1);
            if (player == 0) {
                return;
            }
            NewAction(player, ACTION_PLAYER_CORNER_ATTACK);

            sprite[player].Info = j;

            if (where == GOALLINE_TOP) {
                temp2 = GOALLINE_TOP + CornerDefenceTable[j][1] + 16;

                if (corner_x < CENTRELINE_X) {
                    temp = CENTRELINE_X + CornerDefenceTable[j][0] - 16;
                } else {
                    temp = CENTRELINE_X - CornerDefenceTable[j][0] + 16;
                }
            } else {
                temp2 = GOALLINE_BOTTOM - CornerDefenceTable[j][1] - 16;

                if (corner_x < CENTRELINE_X) {
                    temp = CENTRELINE_X + CornerDefenceTable[j][0] - 16;
                } else {
                    temp = CENTRELINE_X - CornerDefenceTable[j][0] + 16;
                }
            }
            sprite[player].ActionX = temp;
            sprite[player].ActionY = temp2;
        }
    }
}

/*
================
wait_for_goal

The ball is in the net. After 55 steps the goal is counted, with its minute and its scorer (+ 100 for a penalty).
The scorer gets 10 points for the man of the match and the goalkeeper who was beaten loses 10; for an own goal the scorer loses them.
After the shootout has begun nothing of this happens.
================
*/
void wait_for_goal(void)
{
    short time;
    static short Period_Length[] = { 45, 45, 15, 15 };
    static short Period_Start[] = { 0, 45, 90, 105 };

    game_timer++;
    if (game_timer > 55) {
        time = clock_counter * Period_Length[match_portion] * 60 / clock_max;
        time += Period_Start[match_portion] * 60;

        if (match_portion != 4) {
            game_status = STATUS_ACTIVATE_GOAL;
            game_timer = 0;
            if (yball < CENTRELINE_Y) {
                GoalDetails[which_way ^ 1].Minute[gamegoals[which_way ^ 1]] = time / 60;
                if (penalty_timer) {
                    GoalDetails[which_way ^ 1].Scorer[gamegoals[which_way ^ 1]] = goal_scorer + 100;
                } else {
                    GoalDetails[which_way ^ 1].Scorer[gamegoals[which_way ^ 1]] = goal_scorer;
                }
                gamegoals[which_way ^ 1]++;
                next_kickoff = which_way;
                if (shot_timer) {
                    OnTarget[which_way ^ 1]++;
                }
            } else {
                GoalDetails[which_way].Minute[gamegoals[which_way]] = time / 60;
                if (penalty_timer) {
                    GoalDetails[which_way].Scorer[gamegoals[which_way]] = goal_scorer + 100;
                } else {
                    GoalDetails[which_way].Scorer[gamegoals[which_way]] = goal_scorer;
                }
                gamegoals[which_way]++;
                next_kickoff = which_way ^ 1;
                if (shot_timer) {
                    OnTarget[which_way]++;
                }
            }

            if (goal_scorer / 16 != next_kickoff) {
                sprite[goal_scorer].MOM += 10;
                sprite[position_swap_table[goal_scorer / 16 ^ 1][0]].MOM -= 10;
                if (PracticeFlag == 0) {
                    InfoBar(8, goal_scorer, time / 60);
                }
                celebrating = 1;
            } else {
                if (PracticeFlag == 0) {
                    InfoBar(9, goal_scorer, time / 60);
                }
                sprite[goal_scorer].MOM -= 10;
            }
        } else {
            game_status = STATUS_ACTIVATE_SHOOTOUT;
            game_timer = 0;
        }
    }
}

/*
================
after_goal

The scorer celebrates, once: as the person with the pad wants while the button is held, or by themselves. How it looks and how many others come
depends on the score: a lot for a draw or the lead, less for another goal of the team in front, and nobody comes when the team is still behind.
================
*/
void after_goal(void)
{
    short i;
    short player;
    short button;    // our name

    if (celebrating == 1) {
        if (sprite[goal_scorer].action < ACTION_PLAYER_FOOT_ON_BALL || sprite[goal_scorer].action >= ACTION_KEEPER_WATCHING_GAME) {
            button = CheckFireButton(goal_scorer / 16);
            if (InputType[goal_scorer / 16] && button) {
                NewAction(goal_scorer, ACTION_PLAYER_CELEBRATION_FREESTYLE);
                celebrating = 2;
                scroll_target = goal_scorer;

                for (i = 1; i < 11; i++) {
                    player = position_swap_table[goal_scorer / 16][i];
                    if (player != goal_scorer) {
                        NewAction(player, ACTION_PLAYER_RUN_TO_SCORER);
                    }
                }
            } else if ((gamegoals[goal_scorer / 16] == gamegoals[goal_scorer / 16 ^ 1] ||
                    gamegoals[goal_scorer / 16] - 1 == gamegoals[goal_scorer / 16 ^ 1]) && penalty_timer == 0) {
                NewAction(goal_scorer, ACTION_PLAYER_CELEBRATION);
                sprite[goal_scorer].Info = rand() % 16 + 1;
                celebrating = 2;
                scroll_target = goal_scorer;

                for (i = 0; i < 11; i++) {
                    player = position_swap_table[goal_scorer / 16][i];
                    if (player != goal_scorer) {
                        if (sprite[player].bdist < 1000) {
                            NewAction(player, ACTION_PLAYER_RUN_TO_SCORER);
                        }
                    }
                }
            } else if (gamegoals[goal_scorer / 16 ^ 1] < gamegoals[goal_scorer / 16] && penalty_timer == 0) {
                NewAction(goal_scorer, ACTION_PLAYER_CELEBRATION);
                sprite[goal_scorer].Info = rand() % 4 + 1;
                celebrating = 2;
                scroll_target = goal_scorer;

                for (i = 0; i < 11; i++) {
                    player = position_swap_table[goal_scorer / 16][i];
                    if (player != goal_scorer) {
                        if (sprite[player].bdist < 500) {
                            NewAction(player, ACTION_PLAYER_RUN_TO_SCORER);
                        }
                    }
                }
            } else {
                NewAction(goal_scorer, ACTION_PLAYER_CELEBRATION);
                sprite[goal_scorer].Info = 1;
                celebrating = 2;
                scroll_target = goal_scorer;
            }
        }
    }
}

/*
================
activate_goal

After a goal: the celebration, and then one of three things. The match ends when this goal decides it, the referee comes for a foul that
is still to be punished, or the other team gets ready for the kick-off.
================
*/
void activate_goal(void)
{
    if (PracticeFlag) {
        celebrating = 0;
    }

    if (celebrating) {
        after_goal();
        injury_time++;
    } else if (GameSuddenDeath && (match_portion > 1 || ChallengeNo == 110)) {
        EndOfHalf();    // called without a prototype
        if (gamegoals[0] > gamegoals[1]) {
            IngameSFX(26, 0);
            IngameSFX(32, 1);
        } else {
            IngameSFX(26, 1);
            IngameSFX(32, 0);
        }
        match_portion = 5;
        booking_pending = 0;
    } else if (booking_pending == 1 && sprite[fouling_player].disabled == 0) {
        InfoBar(4, 0, 0);
        booking_pending = 0;
        referee_action = EXTRA_REFEREE_IS_YELLOW;
        game_timer++;
        back_status = STATUS_ACTIVATE_GOAL;
        game_status = STATUS_ACTIVATE_REFEREE;
        sprite[32].action = EXTRA_REFEREE_IS_WHISTLING;
        if (referee_action == 0) {
            sprite[32].saction = 1;
        } else {
            sprite[32].saction = referee_action;
        }
        sprite[32].Info = 2;
    } else {
        sprite[35].ypos = CENTRELINE_Y;
        sprite[35].xpos = CENTRELINE_X;

        if (PracticeFlag) {
            next_kickoff = 0;
        }

        clear_offside_flags();

        AddToExcitement(800);
        IngameSFX(35, -1);
        goaltannoytimer = 200;
        scroll_target = 35;
        game_status = STATUS_WAIT_FOR_KICKOFF;
        game_timer = 0;
        find_tactic_blocks();
        get_tactic_targets();

        team = next_kickoff;
        kickoff_taker = FindNearestToPoint(CENTRELINE_X, CENTRELINE_Y, -1);
        NewAction(kickoff_taker, ACTION_PLAYER_COLLECTING_KICKOFF);
        kickoff_receiver = FindNearestToPoint(CENTRELINE_X, CENTRELINE_Y, kickoff_taker);
        NewAction(kickoff_receiver, ACTION_PLAYER_KICKOFF_RECEIVE);
        possession = next_kickoff;
    }
}

/*
================
waiting_for_kickoff

Focuses the camera on the kickoff taker and keeps the opposing team out of the centre circle
================
*/
void waiting_for_kickoff(void)
{
    scroll_target = kickoff_taker;
    CheckKOEncroachment(kickoff_taker / 16);    // called without a prototype, here and in wait_for_kickoff()
}

/*
================
wait_for_kickoff

Waits for the players to take their kickoff positions while keeping opponents out of the centre circle. Once ready, checks for pending
substitutions, replaces a disabled taker or receiver, and hands over to the kickoff taker.
================
*/
void wait_for_kickoff(void)
{
    old_block[0] = rand() % 60;
    old_block[1] = rand() % 60;

    if (all_in_position == 0) {
        game_timer++;
    } else {
        game_timer = 0;
    }

    CheckKOEncroachment(kickoff_taker / 16);
    ClearCelebration();

    if (game_timer > 50) {
        if (substitution_check() != 0) {
            return;
        }
        if (sprite[kickoff_taker].disabled != 0) {
            team = kickoff_taker / 16;
            kickoff_taker = FindNearestToPoint(CENTRELINE_X, CENTRELINE_Y, -1);
            NewAction(kickoff_taker, ACTION_PLAYER_COLLECTING_KICKOFF);
        }

        if (sprite[kickoff_receiver].disabled != 0) {
            team = kickoff_receiver / 16;
            kickoff_receiver = FindNearestToPoint(CENTRELINE_X, CENTRELINE_Y, kickoff_taker);
            NewAction(kickoff_receiver, ACTION_PLAYER_KICKOFF_RECEIVE);
        }

        NewAction(kickoff_taker, ACTION_PLAYER_KICKOFF_WAIT);
        game_status = STATUS_WAITING_FOR_KICKOFF;

        scroll_target = kickoff_taker;
        game_timer = 0;
    }

    sprite[35].ypos = CENTRELINE_Y;
    sprite[35].xpos = CENTRELINE_X;
    zero_the_ball();
    zball = 0;
}

/*
================
wait_for_kick_from_hands

The goalkeeper has caught the ball. Once a person controls that team, or after 30 steps, the goalkeeper gets ready to kick it from
their hands; if they carried it outside the penalty area, it becomes a free kick against them.
================
*/
void wait_for_kick_from_hands(void)
{
    short kicker;

    if (goalkick_y > CENTRELINE_Y) {
        if (which_way) {
            team = 0;
        } else {
            team = 1;
        }
    } else if (which_way == 0) {
        team = 0;
    } else {
        team = 1;
    }

    game_timer++;

    if (InputType[team]) {
        game_timer = 30;
    }

    if (game_timer >= 30) {
        kicker = position_swap_table[team][0];

        if ((sprite[kicker].ypos < PENALTY_AREA_BOTTOM && sprite[kicker].ypos > PENALTY_AREA_TOP)
                || sprite[kicker].xpos > PENALTY_AREA_RIGHT
                || sprite[kicker].xpos < PENALTY_AREA_LEFT) {
            InfoBar(13, 0, 0);

            freekick_x = sprite[kicker].xpos;
            freekick_y = sprite[kicker].ypos;

            if (PracticeFlag) {
                kicker = 16;
            }

            victim_player = last_team[(kicker / 16) ^ 1];
            game_status = STATUS_WAIT_FOR_FOUL;
            game_timer = 0;
            fouling_team = team;
            fouling_player = kicker;
        } else {
            zero_the_ball();
            zball = 0;
            clear_offside_flags();
            game_status = STATUS_ACTIVATE_KICK_FROM_HANDS;
            clear_offside_flags();
            game_timer = 0;
            kicker = position_swap_table[team][0];
            team = kicker / 16;
            NewAction(kicker, ACTION_KEEPER_KICK_FROM_HANDS);
            scroll_target = 35;
        }
    }
}

/*
================
activate_kick_from_hands

Monitors the goalkeeper while holding the ball and awards a free kick to the other team if they carry it outside the penalty area
================
*/
void activate_kick_from_hands(void)
{
    old_block[0] = rand() % 60;
    old_block[1] = rand() % 60;

    if (ball_with_keeper != 0) {
        if ((sprite[ball_with_keeper - 1].ypos < PENALTY_AREA_BOTTOM && sprite[ball_with_keeper - 1].ypos > PENALTY_AREA_TOP) ||
                sprite[ball_with_keeper - 1].xpos > PENALTY_AREA_RIGHT || sprite[ball_with_keeper - 1].xpos < PENALTY_AREA_LEFT) {
            InfoBar(13, 0, 0);

            freekick_x = sprite[ball_with_keeper - 1].xpos;
            freekick_y = sprite[ball_with_keeper - 1].ypos;

            if (PracticeFlag != 0) {
                ball_with_keeper = 17;
            }
            victim_player = last_team[((ball_with_keeper - 1) / 16) ^ 1];
            game_status = STATUS_WAIT_FOR_FOUL;
            game_timer = 0;
            fouling_team = (ball_with_keeper - 1) / 16;
            fouling_player = ball_with_keeper - 1;
            NewAction(ball_with_keeper - 1, ACTION_KEEPER_WATCHING_GAME);
            ball_with_keeper = 0;
        }
    }
}

/*
================
all_leave_pitch

Follows the ball as the players leave the pitch and ends the match after 300 frames
================
*/
void all_leave_pitch(void)
{
    ball_with_keeper = 0;
    ball_with_player = 0;
    scroll_target = 35;

    game_timer++;
    if (game_timer >= 300) {
        exit_game = 1;
    }
}

/*
================
activate_substitution_on

The choice of the player who comes on. The computer takes the one who fits, or else the last one on the bench who can still play.
A person moves through the bench with up and down and confirms with the button.
================
*/
void activate_substitution_on(void)
{
    short temp;
    short i;
    short dir;
    short button;
    static short last = -1;
    static short lastbutton = 0;

    dir = joystickold[sub_team];
    button = CheckFireButton(sub_team);

    if (no_subs[sub_team] >= MaxSubs) {
        sub_player_on = -1;
        sub_player = -1;
        game_status = STATUS_ACTIVATE_SUBSTITUTION;
        return;
    }

    if (InputType[sub_team] == 0) {
        temp = sub_team * 16;
        temp += 11;

        if (sub_player < 0) {
            sub_player = FindSubDude(temp, sub_player_off);
            if (sub_player < 0) {
                for (i = temp; i < temp + 5; i++) {
                    if (sprite[position_swap_table[sub_team][i - sub_team * 16]].Performance == 0) {
                        sub_player = i;
                        teampanel_player = i;
                    }
                }
            }
            sub_player_on = sub_player;
            sub_player = -1;
            game_status = STATUS_ACTIVATE_SUBSTITUTION;
        }

        return;
    }

    if (dir == 64) {    // BUG: joystickold only has 0 to 7 and -1, so right and left never lead back to the choice of the one who comes off
        if (last == dir) {
            return;
        }
        if (sub_player_off >= 0) {
            if (sprite[sub_player_off].Injured == 2) {
                return;
            }
        }
        last = dir;
        SubMode = 2;
        game_status = STATUS_ACTIVATE_SUBSTITUTION_OFF;
        sub_player = -1;
        sub_player_off = -1;
        return;
    }

    if (dir == 192) {
        if (last == dir) {
            return;
        }
        if (sub_player_off >= 0) {
            if (sprite[sub_player_off].Injured == 2) {
                return;
            }
        }
        last = dir;
        SubMode = 4;
        game_status = STATUS_ACTIVATE_SUBSTITUTION_OFF;
        sub_player = -1;
        sub_player_off = -1;
        return;
    }

    if (dir == -1) {
        last = dir;
    }

    temp = sub_team * 16;
    temp += 11;

    if (dir == 4 && last != dir) {
        last = dir;

        if (sub_player < 0) {
            sub_player = temp - 1;
        }
        sub_player++;
        if (sub_player > temp + 4) {
            sub_player = -1;
        }

        if (sub_player >= 0) {
            while (sprite[sub_player].Performance) {
                sub_player++;
                if (sub_player > temp + 4) {
                    sub_player = temp;
                }
            }
        }
    } else if (dir == 0 && last != dir) {
        if (sub_player < 0) {
            sub_player = temp + 5;
        }
        last = dir;
        sub_player--;
        if (sub_player < temp) {
            sub_player = -1;
        }

        if (sub_player >= 0) {
            while (sprite[sub_player].Performance) {
                sub_player--;
                if (sub_player < temp) {
                    sub_player = temp + 4;
                }
            }
        }
    } else if (dir != 4 && dir != 0) {
        last = -1;
    }

    if (sub_player >= 0) {
        teampanel_player = position_swap_table[sub_team][sub_player - sub_team * 16];
    } else {
        teampanel_player = -1;
    }

    if (lastbutton && button == 0 && sub_player >= 0) {
        sub_player_on = sub_player;
        sub_player = -1;
        game_status = STATUS_ACTIVATE_SUBSTITUTION;
        teampanel_mode = 4;
        teampanel_team = sub_team;

        SubMode = 4;
    } else if (lastbutton && button == 0) {
        teampanel_mode = 1;
        game_status = STATUS_ACTIVATE_SUBSTITUTION_OFF;
        teampanel_player = 0;
        SubMode = 4;
    }

    if (button == 0 || button == 1) {
        lastbutton = button;
    }
}

/*
================
activate_substitution_off

What a person chooses while the game stands still. The panel of the team (teampanel_mode 1) comes first: 0 back to the game, 1 a substitution,
2 the tactic, 3 the change of two places. SubMode then says what the pad moves through: 1 the player who comes off, 2 the tactics,
3 the first and 5 the second of two players who change their places, and 4 is a panel that only the button closes.
In all of them up and down move by one and the button confirms, once for each press. A team without a person goes on at once.
================
*/
void activate_substitution_off(void)
{
    short temp;
    short i;
    short dir;
    short button;
    static short last = -1;
    static short lastbutton = 0;
    static short blah = 0;

    dir = joystickold[sub_team];
    button = CheckFireButton(sub_team);

    if (InputType[sub_team] == 0) {
        sub_player_off = sub_player;
        game_status = STATUS_ACTIVATE_SUBSTITUTION;
        return;
    }

    temp = sub_team * 16;

    if (teampanel_mode == 1) {
        int sub_allowed;

        sub_allowed = Football_SubsUsed(teampanel_team) < SubsAllowed;

        if (sub_player < 0) {
            sub_player = 1;
        }
        if (sub_player == 1 && !sub_allowed) {
            sub_player = 2;
        }

        if (dir == 0 && last != dir) {
            last = dir;
            sub_player--;
            if (sub_player < 0) {
                sub_player = 3;
            }
            if (sub_player == 1 && !sub_allowed) {
                sub_player = 0;
            }
        } else if (dir == 4 && last != dir) {
            last = dir;
            sub_player++;
            if (sub_player > 3) {
                sub_player = 0;
            }
            if (sub_player == 1 && !sub_allowed) {
                sub_player = 2;
            }
        } else if (dir != 4 && dir != 0) {
            last = -1;
        }

        if (lastbutton && button == 0 && sub_player >= 0) {
            switch (sub_player) {
            case 1:
                teampanel_mode = 2;
                teampanel_player = -1;
                teampanel_player2 = -1;
                break;

            case 2:
                teampanel_mode = 5;
                teampanel_player = team_tactic[sub_team];
                teampanel_player2 = -1;
                break;

            case 3:
                teampanel_mode = 6;
                teampanel_player = -1;
                teampanel_player2 = -1;
                break;
            }
            if (sub_player == 0) {
                teampanel_mode = -1;
                teampanel_player = -1;
                SubMode = 0;
                sub_player = -1;
                game_status = back_status;

                scroll_target = 35;
                Football_AwaitingSubstitution[sub_team] = 0;
            } else {
                teampanel_player = -1;
                SubMode = sub_player;
            }
            sub_player = -1;
        }
        if (button == 0 || button == 1) {
            lastbutton = button;
        }

        teampanel_player = sub_player;
        return;
    }

    if (SubMode == 1) {
        if (dir == 4 && last != dir) {
            last = dir;
            sub_player++;
            if (sub_player > temp + 10) {
                sub_player = -1;
            }

            if (sub_player >= 0) {
                blah = position_swap_table[sub_team][sub_player - sub_team * 16];

                while (sprite[blah].disabled) {
                    sub_player++;
                    if (sub_player > temp + 15) {
                        sub_player = temp;
                    }
                    blah = position_swap_table[sub_team][sub_player - sub_team * 16];
                }
                scroll_target = blah;
            }
        } else if (dir == 0 && last != dir) {
            if (sub_player < 0) {
                sub_player = temp + 11;
            }
            last = dir;
            sub_player--;
            if (sub_player < temp) {
                sub_player = -1;
            }

            if (sub_player >= 0) {
                blah = position_swap_table[sub_team][sub_player - sub_team * 16];

                while (sprite[blah].disabled) {
                    sub_player--;
                    if (sub_player < temp) {
                        sub_player = temp + 15;
                    }
                    blah = position_swap_table[sub_team][sub_player - sub_team * 16];
                }
                scroll_target = blah;
            }
        } else if (dir != 4 && dir != 0) {
            last = -1;
        }

        if (sub_player >= 0) {
            teampanel_player = position_swap_table[sub_team][sub_player - sub_team * 16];
        } else {
            teampanel_player = -1;
        }

        if (lastbutton && button == 0) {
            if (sub_player >= 0) {
                sub_player_off = sub_player;

                game_status = STATUS_ACTIVATE_SUBSTITUTION_ON;
                teampanel_mode = 3;
                teampanel_player2 = teampanel_player;
                sub_player = -1;

                teampanel_player = -1;
            } else {
                teampanel_mode = 1;

                SubMode = 4;
                teampanel_player = 0;
            }
        }
    } else if (SubMode == 3) {
        if (dir == 4 && last != dir) {
            last = dir;
            swap_player1++;
            if (swap_player1 > temp + 10) {
                swap_player1 = -1;
            }

            if (swap_player1 >= 0) {
                blah = position_swap_table[sub_team][swap_player1 - sub_team * 16];

                while (IsHeInTeam(blah)) {
                    swap_player1++;
                    if (swap_player1 > temp + 15) {
                        swap_player1 = temp;
                    }
                    blah = position_swap_table[sub_team][swap_player1 - sub_team * 16];
                }
                if (sprite[blah].disabled == 0) {
                    scroll_target = blah;
                }
            }
        } else if (dir == 0 && last != dir) {
            if (swap_player1 < 0) {
                swap_player1 = temp + 11;
            }
            last = dir;
            swap_player1--;
            if (swap_player1 < temp) {
                swap_player1 = -1;
            }

            if (swap_player1 >= 0) {
                blah = position_swap_table[sub_team][swap_player1 - sub_team * 16];

                while (IsHeInTeam(blah)) {
                    swap_player1--;
                    if (swap_player1 < temp) {
                        swap_player1 = temp + 15;
                    }
                    blah = position_swap_table[sub_team][swap_player1 - sub_team * 16];
                }
                if (sprite[blah].disabled == 0) {
                    scroll_target = blah;
                }
            }
        } else if (dir != 4 && dir != 0) {
            last = -1;
        }

        if (swap_player1 >= 0) {
            teampanel_player = position_swap_table[sub_team][swap_player1 - sub_team * 16];
        } else {
            teampanel_player = -1;
        }

        if (lastbutton && button == 0 && swap_player1 < 0) {
            teampanel_mode = 1;
            teampanel_player = 0;
            teampanel_player2 = -1;
            SubMode = 4;
            swap_player1 = -1;
            swap_player2 = -1;
        } else if (lastbutton && button == 0 && swap_player1 >= 0) {
            SubMode = 5;
        }
    } else if (SubMode == 5) {
        if (dir == 4 && last != dir) {
            last = dir;
            swap_player2++;
            if (swap_player2 > temp + 10) {
                swap_player2 = -1;
            }

            if (swap_player2 >= 0) {
                blah = position_swap_table[sub_team][swap_player2 - sub_team * 16];

                while (IsHeInTeam(blah) || swap_player2 == swap_player1) {
                    swap_player2++;
                    if (swap_player2 > temp + 10) {
                        swap_player2 = -1;
                        break;
                    }

                    if (swap_player2 >= 0) {
                        blah = position_swap_table[sub_team][swap_player2 - sub_team * 16];
                    }
                }
                if (sprite[blah].disabled == 0) {
                    scroll_target = blah;
                }
            }
        } else if (dir == 0 && last != dir) {
            if (swap_player2 < 0) {
                swap_player2 = temp + 11;
            }
            last = dir;
            swap_player2--;
            if (swap_player2 < temp) {
                swap_player2 = -1;
            }

            if (swap_player2 >= 0) {
                blah = position_swap_table[sub_team][swap_player2 - sub_team * 16];

                while (IsHeInTeam(blah) || swap_player2 == swap_player1) {
                    swap_player2--;

                    if (swap_player2 < temp) {
                        swap_player2 = -1;
                        break;
                    }
                    blah = position_swap_table[sub_team][swap_player2 - sub_team * 16];
                }

                if (sprite[blah].disabled == 0) {
                    scroll_target = blah;
                }
            }
        } else if (dir != 4 && dir != 0) {
            last = -1;
        }

        if (swap_player2 >= 0) {
            teampanel_player2 = position_swap_table[sub_team][swap_player2 - sub_team * 16];
        } else {
            teampanel_player2 = -1;
        }

        if (lastbutton && button == 0 && swap_player2 < 0 && SubMode == 5) {
            teampanel_mode = 1;
            teampanel_player = 0;
            teampanel_player2 = 0;
            swap_player1 = -1;
            swap_player2 = -1;
            SubMode = 4;
        } else if (lastbutton && button == 0 && swap_player2 >= 0 && swap_player2 != swap_player1) {
            Football_SwapPlayerPositions(sub_team, position_swap_table[sub_team][swap_player1 - sub_team * 16],
                    position_swap_table[sub_team][swap_player2 - sub_team * 16]);

            for (i = 1; i < 11; i++) {
                if (sprite[position_swap_table[sub_team][i]].action == ACTION_KEEPER_WATCHING_GAME) {
                    NewAction(position_swap_table[sub_team][i], ACTION_PLAYER_TACTICAL);
                    sprite[position_swap_table[sub_team][i]].targetx = sprite[position_swap_table[sub_team][0]].targetx;
                    sprite[position_swap_table[sub_team][i]].targety = sprite[position_swap_table[sub_team][0]].targety;
                }
            }

            teampanel_mode = 1;
            teampanel_player = 0;
            teampanel_player2 = 0;
            swap_player1 = -1;
            swap_player2 = -1;
            SubMode = 4;
        }
    } else if (SubMode == 2) {
        if (dir == 4 && last != dir) {
            last = dir;
            teampanel_player++;

            if (teampanel_player > 5) {
                teampanel_player = -1;
            }
            if (teampanel_player >= 0) {
                if (teampanel_player > 5) {
                    teampanel_player = 0;
                }
            }
        } else if (dir == 0 && last != dir) {
            if (teampanel_player < 0) {
                teampanel_player = 6;
            }
            last = dir;
            teampanel_player--;

            if (teampanel_player < 0) {
                teampanel_player = -1;
            }
        } else if (dir != 4 && dir != 0) {
            last = -1;
        }

        if (lastbutton && button == 0) {
            if (teampanel_player < 0) {
                teampanel_mode = 1;
                teampanel_player = 0;
            } else {
                // BUG: the tactic from before, the new one is only taken over below
                NewTacticCreation(sub_team, team_tactic[sub_team], 100, 100, 50, 0, -1);
                memcpy(OrigTact, InGameTactics[sub_team], sizeof(OrigTact));
                ConvertTacticFromManagerToKickoff(sub_team);
                InfoBar(17, 0, sub_team);
                team_tactic[sub_team] = teampanel_player;
                teampanel_mode = 1;
                teampanel_player = 0;
            }
        }
    } else if (SubMode == 4) {
        if (lastbutton && button == 0) {
            teampanel_mode = -1;
            teampanel_player = -1;
            SubMode = 0;
            sub_player = -1;
            game_status = back_status;
            Football_AwaitingSubstitution[sub_team] = 0;
            scroll_target = 35;
        }
    }

    if (button == 0 || button == 1) {
        lastbutton = button;
    }
}

/*
================
IsHeInTeam

Returns 0 if the given player is currently among the eleven on the pitch for the substituting team, or 1 otherwise
================
*/
short IsHeInTeam(short player)
{
    short i;

    for (i = 0; i < 11; i++) {
        if (position_swap_table[sub_team][i] == player) {
            return 0;
        }
    }
    return 1;
}

/*
================
activate_substitution

Counts injury time during a substitution and sends the outgoing player off toward the tunnel while tracking them with the camera
================
*/
void activate_substitution(void)
{
    injury_time++;

    if (DoneSub == 0) {
        if (sprite[position_swap_table[sub_team][sub_player_off - sub_team * 16]].xpos > TUNNELX &&
                sprite[position_swap_table[sub_team][sub_player_off - sub_team * 16]].action != ACTION_PLAYER_SUBBED_OFF &&
                sprite[position_swap_table[sub_team][sub_player_off - sub_team * 16]].disabled == 0) {
            AddToExcitement(100);
            IngameSFX(37, sub_player_off / 16);
            NewAction(position_swap_table[sub_team][sub_player_off - sub_team * 16], ACTION_PLAYER_SUBBED_OFF);
            scroll_target = position_swap_table[sub_team][sub_player_off - sub_team * 16];
        }
    }
}

/*
================
substitution_check

Whether the game stops here for a substitution: 1 if somebody has asked for one or an injured player has to leave, and then the choice begins.
A team without a person changes its most tired player by chance, from the second half on, when somebody on the bench fits. Otherwise 0.
================
*/
short substitution_check(void)
{
    short who;
    short i;
    short j;
    short best;
    short temp;

    temp = GetEnterInfo()->PlayOptions.DurationMinutes * 2;

    if (Football_AwaitingSubstitution[0]) {
        swap_player1 = -1;
        sub_player = -1;
        sub_team = 0;
        back_status = game_status;
        game_status = STATUS_ACTIVATE_SUBSTITUTION_OFF;

        if (InputType[sub_team]) {
            teampanel_mode = 1;
        }
        teampanel_team = sub_team;

        SubMode = 0;
        teampanel_player = 0;

        for (i = 0; i < 11; i++) {
            who = position_swap_table[0][i];
            if (sprite[who].Injured && sprite[who].disabled == 0) {
                SubMode = 1;
                sub_player_off = i;
                teampanel_player2 = who;
                game_status = STATUS_ACTIVATE_SUBSTITUTION_ON;
                if (InputType[sub_team]) {
                    teampanel_mode = 3;
                }
                SubMode = 1;
                if (sprite[who].Injured == 1) {
                    sprite[who].Injured = 0;
                }
            }
        }
        return 1;
    }

    if (Football_AwaitingSubstitution[1]) {
        swap_player1 = -1;
        sub_player = -1;
        sub_team = 1;
        back_status = game_status;
        game_status = STATUS_ACTIVATE_SUBSTITUTION_OFF;

        if (InputType[sub_team]) {
            teampanel_mode = 1;
        }
        teampanel_team = sub_team;

        SubMode = 0;
        teampanel_player = 0;

        for (i = 0; i < 11; i++) {
            who = position_swap_table[1][i];
            if (sprite[who].Injured && sprite[who].disabled == 0) {
                SubMode = 1;
                sub_player_off = i + 16;
                teampanel_player2 = who - 16;
                game_status = STATUS_ACTIVATE_SUBSTITUTION_ON;
                if (InputType[sub_team]) {
                    teampanel_mode = 3;
                }
                SubMode = 1;
                if (sprite[who].Injured == 1) {
                    sprite[who].Injured = 0;
                }
            }
        }
        return 1;
    }

    for (i = 0; i < 2; i++) {
        if (rand() % temp == 0 && match_portion) {
            if (InputType[i] == 0 && no_subs[i] < MaxSubs) {
                best = 0;
                for (j = 10; j > 0; j--) {
                    if (sprite[position_swap_table[i][j]].Tiredness > best) {
                        best = sprite[position_swap_table[i][j]].Tiredness;
                        who = i * 16 + j;
                    }
                }

                if (best == 0) {
                    break;
                }

                sub_player = FindSubDude(i * 16 + 11, who);

                if (sub_player >= 0) {
                    swap_player1 = -1;
                    sub_player_off = who;
                    sub_player_on = sub_player;
                    sub_player = -1;
                    sub_team = i;
                    back_status = game_status;
                    game_status = STATUS_ACTIVATE_SUBSTITUTION;
                    return 1;
                }
            }
        }
    }

    SubMode = 0;
    return 0;
}

/*
================
wait_for_offside

An offside has been flagged. After a short delay, and when no player has to be changed, the nearest player of the other team takes
the free kick from where the offside happened.
================
*/
void wait_for_offside(void)
{
    short where;
    short taker;    // our name

    game_timer++;

    if (game_timer > 75 || (rand() % 75 == 0 && game_timer > 25)) {
        InfoBar(2, fouling_player, 0);
        IngameSFX(17, -1);

        if (substitution_check() == 0) {
            NoPlay();
            team = offside_team ^ 1;

            possession = team;
            zero_the_ball();
            zball = 0;

            set_sprite_actions(ACTION_PLAYER_TACTICAL);

            if (which_way == team) {
                where = GOALLINE_BOTTOM;
            } else {
                where = GOALLINE_TOP;
            }

            freekick_x = offside_x;
            freekick_y = offside_y;

            FindDirection256(offside_x, offside_y, CENTRELINE_X, where);
            FindDistance(offside_x, offside_y, CENTRELINE_X, where);
            game_status = STATUS_ACTIVATE_FREEKICK;

            taker = FindNearestToPoint(offside_x, offside_y, -1);
            NewAction(taker, ACTION_PLAYER_COLLECTING_BALL);

            pass_to = FindNearestToPoint(offside_x, offside_y, taker);
            NewAction(pass_to, ACTION_PLAYER_AWAITING_FREEKICK);

            game_timer = 0;
            clear_offside_flags();

            ball_with_keeper = 0;
            ball_with_player = 0;

            sprite[position_swap_table[0][0]].action = ACTION_KEEPER_WATCHING_GAME;
            sprite[position_swap_table[1][0]].action = ACTION_KEEPER_WATCHING_GAME;

            possession = taker / 16;
            scroll_target = 35;
            sprite[taker].xpos = offside_x;
            sprite[taker].xpos_long = offside_x << 16;
            sprite[taker].ypos = offside_y;
            sprite[taker].ypos_long = offside_y << 16;
        }
    }
}

/*
================
wait_for_foul

After a foul: the player who was fouled gets up, the referee does what has to be done, and an injury has its effect. Three of four players
who are hurt can go on with less speed, power and stamina, and the fourth has to leave the pitch.
Then it is a penalty, or a free kick, with a wall if the goal is near enough and the angle allows a shot. A backpass to the goalkeeper gets
a wall of ten.
================
*/
void wait_for_foul(void)
{
    short taker;
    short where;
    short i;
    short player;    // our name
    short dir;       // our name

    game_timer++;

    if (game_timer > 30) {
        if (sprite[victim_player].action >= ACTION_PLAYER_FOOT_ON_BALL && sprite[victim_player].action < ACTION_KEEPER_SAVE_RECOVERY &&
                sprite[victim_player].disabled == 0) {
            ClrActionMen();
            injury_time++;
            return;
        }

        if (referee_action) {
            game_timer++;
            back_status = STATUS_WAIT_FOR_FOUL;
            game_status = STATUS_ACTIVATE_REFEREE;
            return;
        }

        if (sprite[victim_player].Injured && sprite[victim_player].disabled == 0) {
            for (i = 0; i < 11; i++) {
                player = position_swap_table[victim_player / 16][i];
                if (player != victim_player && sprite[player].disabled == 0) {
                    sprite[player].Injured = 0;
                }
            }

            if (rand() % 100 < 75) {
                InfoBar(15, victim_player, 0);
                if (sprite[victim_player].Pace) {
                    sprite[victim_player].Pace -= rand() % sprite[victim_player].Pace;
                }
                if (sprite[victim_player].Power) {
                    sprite[victim_player].Power -= rand() % sprite[victim_player].Power;
                }
                if (sprite[victim_player].Stamina) {
                    sprite[victim_player].Stamina -= rand() % sprite[victim_player].Stamina;
                }
                if (sprite[victim_player].Keeping) {
                    sprite[victim_player].Keeping -= rand() % sprite[victim_player].Keeping;
                }
                if (no_subs[victim_player / 16] < MaxSubs) {
                    Football_AwaitingSubstitution[victim_player / 16] = 1;
                } else {
                    sprite[victim_player].Injured = 0;
                }
            } else {
                sprite[victim_player].Injured = 2;

                InfoBar(5, victim_player, 0);
                Football_AwaitingSubstitution[victim_player / 16] = 1;
            }
        }

        if (substitution_check()) {
            return;
        }

        NoPlay();
        team = victim_player / 16;

        possession = victim_player / 16;
        zero_the_ball();
        zball = 0;

        team = fouling_team ^ 1;

        set_sprite_actions(ACTION_PLAYER_TACTICAL);

        sprite[position_swap_table[0][0]].action = ACTION_KEEPER_WATCHING_GAME;
        sprite[position_swap_table[1][0]].action = ACTION_KEEPER_WATCHING_GAME;

        if ((freekick_y > PENALTY_AREA_TOP && team != which_way) || (freekick_y < PENALTY_AREA_BOTTOM && team == which_way) ||
            freekick_x < PENALTY_AREA_LEFT || freekick_x > PENALTY_AREA_RIGHT || game_status == STATUS_WAIT_FOR_BACKPASS) {
            if (which_way == team) {
                where = GOALLINE_BOTTOM;
            } else {
                where = GOALLINE_TOP;
            }

            dir = FindDirection256(freekick_x, freekick_y, CENTRELINE_X, where);
            if (FindDistance(freekick_x, freekick_y, CENTRELINE_X, where) > YARD_SCALE * 40 || (dir > 54 && dir < 74) || (dir > 182 && dir < 202)) {
                game_status = STATUS_ACTIVATE_FREEKICK;

                taker = FindNearestToPoint(freekick_x, freekick_y, -1);
                NewAction(taker, ACTION_PLAYER_COLLECTING_BALL);

                pass_to = FindNearestToPoint(freekick_x, freekick_y, taker);
                NewAction(pass_to, ACTION_PLAYER_AWAITING_FREEKICK);
            } else {
                if (sprite[taker_of_spfk[team]].disabled) {
                    taker = FindNearestToPoint(freekick_x, freekick_y, -1);
                } else {
                    taker = taker_of_spfk[team];
                }
                NewAction(taker, ACTION_PLAYER_COLLECTING_BALL);

                pass_to = FindNearestToPoint(freekick_x, freekick_y, taker);
                NewAction(pass_to, ACTION_PLAYER_AWAITING_FREEKICK);

                team = fouling_team;
                if (game_status == STATUS_WAIT_FOR_BACKPASS) {
                    SetNewWall(10);
                } else {
                    SetNewWall(4);
                }
                game_status = STATUS_ACTIVATE_SPFK;
            }
        } else {
            if (team == which_way) {
                freekick_y = PENALTY_SPOT_BOTTOM;
            } else {
                freekick_y = PENALTY_SPOT_TOP;
            }
            freekick_x = CENTRELINE_X;
            game_status = STATUS_ACTIVATE_PENALTY;

            if (sprite[taker_of_penalties[team]].disabled) {
                taker = FindNearestToPoint(freekick_x, freekick_y, -1);
            } else {
                taker = taker_of_penalties[team];
            }
            NewAction(taker, ACTION_PLAYER_COLLECTING_BALL);
        }

        game_timer = 0;
        clear_offside_flags();

        ball_with_keeper = 0;
        ball_with_player = 0;

        possession = taker / 16;
        scroll_target = 35;
        sprite[taker].xpos = freekick_x;
        sprite[taker].xpos_long = freekick_x << 16;
        sprite[taker].ypos = freekick_y;
        sprite[taker].ypos_long = freekick_y << 16;
    }
}

/*
================
activate_freekick

Counts injury time during a free kick and places the camera's predicted target thirty yards ahead of the ball, clamped to the goal lines
================
*/
void activate_freekick(void)
{
    injury_time++;
    ball_status = 0;
    ball_with_keeper = 0;

    if (possession == which_way) {
        predicted_ypos = sprite[35].ypos + YARD_SCALE * 30;
    } else {
        predicted_ypos = sprite[35].ypos - YARD_SCALE * 30;
    }
    predicted_xpos = CENTRELINE_X;

    if (predicted_ypos < GOALLINE_TOP) {
        predicted_ypos = GOALLINE_TOP;
    } else if (predicted_ypos > GOALLINE_BOTTOM) {
        predicted_ypos = GOALLINE_BOTTOM;
    }
}

/*
================
activate_spfk

A direct free kick is about to be taken. When a person controls the defending team, the button together with right adds a player to the wall
and with left takes one away, up to 10 and down to 1. It counts when the button is let go.
================
*/
void activate_spfk(void)
{
    short where;
    short i;
    short wallsize;
    short dir;
    short button;
    static int okaynew = 0;

    old_block[0] = rand() % 60;
    old_block[1] = rand() % 60;

    injury_time++;

    if (which_way == (fouling_team ^ 1)) {
        where = GOALLINE_BOTTOM;
    } else {
        where = GOALLINE_TOP;
    }
    predicted_xpos = CENTRELINE_X;
    predicted_ypos = where;

    if (InputType[fouling_team]) {
        wallsize = 0;
        for (i = 1; i < 11; i++) {
            if (sprite[position_swap_table[fouling_team][i]].action == ACTION_PLAYER_SPFK_WALL) {
                wallsize++;
            }
        }

        dir = FakeJoystick(fouling_team);
        button = CheckFireButton(fouling_team);
        if (dir == 64 && button && wallsize < 10) {
            okaynew = 1;
        } else if (dir == 64 && button == 0 && okaynew == 1) {
            SetNewWall(wallsize + 1);    // called without a prototype
            okaynew = 0;
        }
        if (dir == 192 && button && wallsize > 1) {
            okaynew = -1;
        } else if (dir == 192 && button == 0 && okaynew == -1) {
            SetNewWall(wallsize - 1);
            okaynew = 0;
        }
        if (dir == -1) {
            okaynew = 0;
        }
    }
}

/*
================
SetNewWall

Lines up Size players of the defending team in a wall ten yards from the free kick, or closer when the goal line is nearer.
Players beyond Size go back to the tactic, and each empty slot takes the free player furthest from the ball.
================
*/
void SetNewWall(short Size)
{
    short i;
    short j;
    short player;
    short found;
    short dir;
    short where;
    short dist;    // our name

    team = fouling_team;

    if (which_way == (team ^ 1)) {
        where = GOALLINE_BOTTOM;
    } else {
        where = GOALLINE_TOP;
    }
    dir = FindDirection256(freekick_x, freekick_y, CENTRELINE_X, where);

    for (i = 1; i < 11; i++) {
        player = position_swap_table[team][i];
        if (sprite[player].action == ACTION_PLAYER_SPFK_WALL && sprite[player].Info >= Size) {
            NewAction(player, ACTION_PLAYER_TACTICAL);
        }
    }

    for (j = 0; j < Size; j++) {
        found = 0;
        for (i = 1; i < 11; i++) {
            player = position_swap_table[team][i];
            if (sprite[player].action == ACTION_PLAYER_SPFK_WALL && sprite[player].Info == j) {
                found++;
            }
        }

        if (found == 0) {
            player = FindFurthestToPoint(freekick_x, freekick_y, -1);
            if (player == 0) {
                return;
            }
            NewAction(player, ACTION_PLAYER_SPFK_WALL);
            sprite[player].Info = j;

            dist = FindDistance(freekick_x, freekick_y, CENTRELINE_X, where);

            if (dist < YARD_SCALE * 10) {
                AngleToCoords(dir, dist, 256);
            } else {
                AngleToCoords(dir, YARD_SCALE * 10, 256);
            }
            sprite[player].ActionX = freekick_x + MoveX;
            sprite[player].ActionY = freekick_y - MoveY;

            if (j & 1) {
                AngleToCoords((dir - 64) & 255, YARD_SCALE * ((j + 1) / 2), 256);
                sprite[player].ActionX += MoveX;
                sprite[player].ActionY -= MoveY;
            } else {
                AngleToCoords((dir + 64) & 255, YARD_SCALE * ((j + 1) / 2), 256);
                sprite[player].ActionX += MoveX;
                sprite[player].ActionY -= MoveY;
            }

            if (sprite[player].ActionY < GOALLINE_TOP) {
                sprite[player].ActionY = GOALLINE_TOP + 6;
            }
            if (sprite[player].ActionY > GOALLINE_BOTTOM) {
                sprite[player].ActionY = GOALLINE_BOTTOM - 6;
            }
        }
    }
}

/*
================
activate_penalty

Counts injury time during a penalty, aims the predicted target at the nearer goal line, and switches to the penalty camera
================
*/
void activate_penalty(void)
{
    injury_time++;
    if (sprite[35].ypos < CENTRELINE_Y) {
        predicted_ypos = GOALLINE_TOP;
    } else {
        predicted_ypos = GOALLINE_BOTTOM;
    }
    predicted_xpos = CENTRELINE_X;
    ball_status = 0;
    ball_with_keeper = 0;

    SetCameraMode(4);
}

/*
================
activate_shootout

The penalties that decide the match. It is over when one team can't be caught any more, or when they differ after five each, and then
the winners celebrate and the others leave. Otherwise, 100 steps after the last one, everybody goes to their places around the middle of the pitch
and the next player steps up. penalties_taken counts both teams.
================
*/
void activate_shootout(void)
{
    short count;
    short taker;
    // where everybody waits: from the middle of the pitch, and from the goal line
    static short penalty_table[32][2] = {
        { -200, 550 }, { -240, 560 }, { -170, 545 }, { -210, 535 }, { -150, 595 }, { -190, 570 }, { -230, 575 }, { -220, 540 },
        { -190, 545 }, { -180, 525 }, { -160, 540 }, { -235, 570 }, { -225, 545 }, { -195, 540 }, { -185, 520 }, { -165, 545 },
        { 200, 550 }, { 240, 560 }, { 170, 545 }, { 210, 535 }, { 150, 595 }, { 190, 570 }, { 230, 575 }, { 220, 540 },
        { 190, 545 }, { 180, 525 }, { 160, 540 }, { 225, 570 }, { 215, 545 }, { 195, 540 }, { 185, 520 }, { 165, 545 }
    };

    GetEnterInfo();

    if (((penalties_taken == 10 || (penalties_taken > 10 && (penalties_taken & 1) == 0)) && pen_gamegoals[0] != pen_gamegoals[1]) ||
            ((pen_gamegoals[0] - pen_gamegoals[1] > 5 - penalties_taken / 2 ||
            pen_gamegoals[1] - pen_gamegoals[0] > 5 - (penalties_taken + 1) / 2) && penalties_taken < 10)) {
        if (pen_gamegoals[0] > pen_gamegoals[1]) {
            IngameSFX(26, 0);
            IngameSFX(32, 1);
        } else {
            IngameSFX(26, 1);
            IngameSFX(32, 0);
        }

        game_status = STATUS_ALL_LEAVE_PITCH;
        game_timer = 0;
        ball_status = 0;
        set_sprite_actions(ACTION_PLAYER_LEAVING);

        celebrating = 0;

        if (pen_gamegoals[0] < pen_gamegoals[1]) {
            for (count = 1; count < 16; count++) {
                sprite[position_swap_table[1][count]].action = ACTION_PLAYER_CELEBRATION;
                if (sprite[count].disabled == 0) {    // BUG: here and below count is taken for a player, without position_swap_table
                    goal_scorer = count;
                }
                sprite[count].Info = 1;
            }
        } else if (pen_gamegoals[1] < pen_gamegoals[0]) {
            for (count = 1; count < 16; count++) {
                sprite[position_swap_table[0][count]].action = ACTION_PLAYER_CELEBRATION;
                if (sprite[count].disabled == 0) {
                    goal_scorer = count;
                }
                sprite[count].Info = 1;
            }
        }

        all_in_position++;
        clock_initialised = 0;
        controlled_player[0] = 255;
        controlled_player[1] = 255;
        return;
    }

    if (game_timer < 100) {
        game_timer++;
        return;
    }

    if (ball_speed || goal_timer) {
        return;
    }

    team = penalties_taken & 1;

    which_way = team ^ 1;
    taker = get_shootout_taker();

    ball_with_keeper = 0;
    ball_with_player = 0;
    zero_the_ball();
    zball = 0;

    freekick_y = PENALTY_SPOT_TOP;
    freekick_x = CENTRELINE_X;

    game_status = STATUS_ACTIVATE_PENALTY;
    game_timer = 0;

    for (count = 0; count < 32; count++) {
        NewAction(count, ACTION_PLAYER_AWAITING_PENALTY);

        sprite[count].xpos_long = (penalty_table[count][0] + CENTRELINE_X) << 16;
        sprite[count].xpos = penalty_table[count][0] + CENTRELINE_X;
        sprite[count].ypos_long = (penalty_table[count][1] + GOALLINE_TOP) << 16;
        sprite[count].ypos = penalty_table[count][1] + GOALLINE_TOP;
    }

    NewAction(taker, ACTION_PLAYER_COLLECTING_BALL);
    last_team[taker / 16] = taker;
    controlled_player[taker / 16] = taker;

    sprite[position_swap_table[0][0]].action = ACTION_KEEPER_WATCHING_GAME;
    sprite[position_swap_table[1][0]].action = ACTION_KEEPER_WATCHING_GAME;

    sprite[position_swap_table[team ^ 1][0]].ypos_long = (GOALLINE_TOP + 10) << 16;
    sprite[position_swap_table[team ^ 1][0]].ypos = GOALLINE_TOP + 10;
    sprite[position_swap_table[team ^ 1][0]].xpos_long = (long) CENTRELINE_X << 16;
    sprite[position_swap_table[team ^ 1][0]].xpos = CENTRELINE_X;

    penalties_taken++;
}

/*
================
activate_referee

Counts injury time while the referee deals with an incident and returns to the previous match state once the referee is done and no sending-off
is active
================
*/
void activate_referee(void)
{
    injury_time++;
    if (rand() % 2 == 1) {
        injury_time++;
    }
    if (referee_action == 0 && SentOff == 0) {
        game_status = back_status;
        game_timer = 1;
        scroll_target = 35;
    }
}

/*
================
wait_for_backpass

Handles a backpass offence in the same way as a foul
================
*/
void wait_for_backpass(void)
{
    wait_for_foul();
}

/*
================
activate_backpass

Does nothing
================
*/
void activate_backpass(void)
{
}

/*
================
activate_half

Starts a half, extra time or the shootout. In a practice it sets up the chosen drill, and before the first half it walks the camera
along both line-ups until a button is pressed, then sends the kick-off team to the centre spot.
================
*/
void activate_half(void)
{
    short i;
    static short music = 0;
    static short scan_timer = 0;
    static short linetable[23] = {
        10, 9, 8, 7, 6, 5, 4, 3, 2, 1, 0,
        16, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26
    };

    if (match_portion >= 4) {
        sprite[35].ypos = PENALTY_SPOT_TOP;
        sprite[35].xpos = CENTRELINE_X;
        game_status = STATUS_ACTIVATE_SHOOTOUT;
        game_timer = 0;
    } else {
        sprite[35].ypos = CENTRELINE_Y;
        sprite[35].xpos = CENTRELINE_X;
    }

    if (PracticeFlag == 3) {
        SetUpFreekickSituation();
    } else if (PracticeFlag == 4) {
        SetUpCornerSituation();
    } else {
        if (match_portion == 0) {
            if (music == 0) {
                IngameSFX(39, -1);
                music = 1;
            }

            scroll_target = 10;

            for (i = 0; i < 11; i++) {
                if (which_way == 0) {
                    sprite[position_swap_table[0][i]].targety = CENTRELINE_Y - 48 - i * 20;
                } else {
                    sprite[position_swap_table[0][i]].targety = CENTRELINE_Y + 48 + i * 20;
                }
                sprite[position_swap_table[0][i]].targetx = TOUCHLINE_LEFT + 100;
            }

            for (i = 0; i < 11; i++) {
                if (which_way) {
                    sprite[position_swap_table[1][i]].targety = CENTRELINE_Y - 48 - i * 20;
                } else {
                    sprite[position_swap_table[1][i]].targety = CENTRELINE_Y + 48 + i * 20;
                }
                sprite[position_swap_table[1][i]].targetx = TOUCHLINE_LEFT + 100;
            }

            teampanel_mode = -1;
        }

        if (PracticeFlag) {
            kickoff_team = 0;
        }

        if (all_in_position == 0) {
            game_timer++;
        } else {
            game_timer = 0;
        }

        if ((game_timer >= 15 && match_portion < 4) || PracticeFlag) {
            if (match_portion || PracticeFlag) {
                scan_timer = 30000;
            } else {
                SetCameraMode(1);
            }

            if (scan_timer) {
                scan_timer++;
                if (fire_button[0] || fire_button[1]) {
                    scan_timer = 30000;
                }

                if (scan_timer < 960) {
                    scroll_target = linetable[scan_timer / 40];    // BUG: linetable has 23 entries, but scan_timer / 40 reaches 23
                    teampanel_mode = 0;
                    if (scroll_target < 16) {
                        controlled_player[0] = scroll_target;
                        controlled_player[1] = 255;
                        teampanel_team = 0;
                        teampanel_player = scroll_target;
                    } else {
                        controlled_player[0] = 255;
                        controlled_player[1] = scroll_target;
                        teampanel_team = 1;
                        teampanel_player = scroll_target - 16;
                    }
                } else {
                    SetCameraMode(0);
                    teampanel_mode = -1;

                    music = 0;
                    game_status = STATUS_WAIT_FOR_KICKOFF;
                    game_timer = 0;
                    find_tactic_blocks();
                    get_tactic_targets();

                    team = kickoff_team;
                    kickoff_taker = FindNearestToPoint(CENTRELINE_X, CENTRELINE_Y, -1);
                    scroll_target = kickoff_taker;
                    NewAction(kickoff_taker, ACTION_PLAYER_COLLECTING_KICKOFF);
                    kickoff_receiver = FindNearestToPoint(CENTRELINE_X, CENTRELINE_Y, kickoff_taker);
                    NewAction(kickoff_receiver, ACTION_PLAYER_KICKOFF_RECEIVE);
                    possession = kickoff_team;
                    scan_timer = 0;
                }
            } else {
                scan_timer++;
            }
        }
    }
}

/*
================
skip_setup

Does nothing
================
*/
void skip_setup(void)
{
}

/*
================
SetUpThrow

Does nothing
================
*/
void SetUpThrow(short Defender, short Attacker)
{
}

/*
================
effectcomputersub

Does nothing
================
*/
void effectcomputersub(short team)
{
}

/*
================
DoTallyArea

Does nothing
================
*/
void DoTallyArea(ExitGameInfoT *Info)
{
}

/*
================
CheckKOEncroachment

Pushes any opposing player whose target lies inside the centre circle back into their own half
================
*/
void CheckKOEncroachment(short TheTeam)
{
    short i;
    short player;

    for (i = 0; i < 11; i++) {
        player = position_swap_table[TheTeam ^ 1][i];
        if (sprite[player].targety < CENTRELINE_Y) {
            if (sprite[player].targetx > CENTRELINE_X - 200 && sprite[player].targetx < CENTRELINE_X + 200 &&
                    sprite[player].targety > CENTRELINE_Y - 200) {
                sprite[player].targety -= 150;
            }
        } else {
            if (sprite[player].targetx > CENTRELINE_X - 200 && sprite[player].targetx < CENTRELINE_X + 200 &&
                    sprite[player].targety < CENTRELINE_Y + 200) {
                sprite[player].targety += 150;
            }
        }
    }
}

/*
================
FindSubDude

Finds an available substitute among the five bench slots starting at temp who matches the position group of the outgoing player. Returns the bench
slot, or -1 if none fits.
================
*/
short FindSubDude(short temp, short off)
{
    short i;
    short player;
    short real;

    player = -1;
    for (i = temp; i < temp + 5; i++) {
        real = position_swap_table[temp / 16][i - (temp / 16) * 16];

        if (sprite[real].Performance == 0 || sprite[real].Substitute != 0) {
            if (sprite[off].Position == 0) {
                if (sprite[real].Position == 0) {
                    player = i;
                }
            } else if (sprite[off].Position >= 1 && sprite[off].Position <= 4) {
                if (sprite[real].Position >= 1 && sprite[real].Position <= 4) {
                    player = i;
                }
            } else if (sprite[off].Position >= 5 && sprite[off].Position <= 9) {
                if (sprite[real].Position >= 5 && sprite[real].Position <= 9) {
                    player = i;
                }
            } else {
                if (sprite[real].Position >= 10 && sprite[real].Position <= 12) {
                    player = i;
                }
            }
        }
    }
    return player;
}

/*
================
Start_Game_CloseDown

Hands the result of the match to the menus: goals, cards and the other counts of both teams, the player of the match (the one with the most points),
and each player's marks, cards and injury. A red card counts as three yellow ones.
================
*/
void Start_Game_CloseDown(void)
{
    long i;
    short MOM;
    short teamno;
    long best;
    ExitGameInfoT *Info;
    TeamReturnT *Teams;

    Info = GetExitInfo();

    best = -1;
    for (i = 0; i < 32; i++) {
        if (sprite[i].MOM > best) {
            best = sprite[i].MOM;
            MOM = i;
        }
    }

    // nothing uses what this loop works out. guess: its body. Only a trace of it is left: a condition, and behind it a look into the result
    // of the player's team. Which condition and which member it was isn't known
    for (i = 0; i < 32; i++) {
        if (sprite[i].disabled) {
            best = Info->TeamReturn[i / 16].Goals;
        }
    }

    for (teamno = 0; teamno < 2; teamno++) {
        Teams = &Info->TeamReturn[teamno];
        Teams->Goals = gamegoals[teamno];
        Teams->PenGoals = pen_gamegoals[teamno];
        Teams->Corners = Corners[teamno];
        Teams->Fouls = Fouls[teamno];
        Teams->Posession = Posession[teamno];
        Teams->Yellow = Yellow[teamno];
        Teams->Red = Red[teamno];
        Teams->Attempts = Attempts[teamno];
        Teams->OnTarget = OnTarget[teamno];
        Teams->Offside = Offsides_team[teamno];
        Teams->MOM = MOM;

        for (i = 0; i < 16; i++) {
            Teams->PlayerExtras[i].Performance = sprite[i + teamno * 16].Performance;

            if (ChallengeNo == 20 && match_portion != 0) {
                // BUG: only the first team began this challenge with a yellow card for everybody, but the second team is counted down as well, to -1
                sprite[i + teamno * 16].yellow_card_flag--;
            }
            Teams->PlayerExtras[i].Cards = sprite[i + teamno * 16].yellow_card_flag;
            Teams->PlayerExtras[i].Cards += sprite[i + teamno * 16].red_card_flag * 3;
            if (sprite[i + teamno * 16].Injured == 2) {
                Teams->PlayerExtras[i].Injury = 1;
            } else {
                Teams->PlayerExtras[i].Injury = 0;
            }
        }

        for (i = 0; i < 100; i++) {
            Teams->GoalRecord.Minute[i] = GoalDetails[teamno].Minute[i];
            Teams->GoalRecord.Scorer[i] = GoalDetails[teamno].Scorer[i];
        }
    }
}

/*
================
AmbulanceLogic

Does nothing
================
*/
void AmbulanceLogic(void)
{
}

/*
================
AmbulanceTurn

Does nothing
================
*/
void AmbulanceTurn(short ADir, short Dir)
{
}

/*
================
Ambulance_Detection

Does nothing
================
*/
void Ambulance_Detection(void)
{
}
