// players.c -- what the players do: a function for each action, and the tables that player_actions() picks them from

#include "common.h"

void FindIdealDirection(short Player, short Mode, short Team);    // not as in its definition, which returns a short: the code of player_throwing() shows it

action_func action_table[] = {
    player_standing, player_standing_turn_left, player_running_to_help, player_tactical, player_running_to_ball,
    player_foot_on_ball, player_run_foot_on_ball, player_dribble_turn1r, player_dribble_turn2r,
    player_dribble_turn3r, player_dribble_turn4, player_dribble_turn1l, player_dribble_turn2l,
    player_dribble_turn3l, player_intercept, player_dribbled, player_double_dribble, player_receiving,
    player_crossed_left, player_throwing, player_cornerkicking, player_collecting_throw, player_collecting_corner,
    player_collecting_goal, player_collecting_kickoff, player_kickoff_wait, player_kickoff_receive,
    player_kickoff_pass, player_hook_tackle, player_passed, player_leaving, player_needs_bath, player_clean_tackle,
    player_fallen_backwards, player_backheeled, throwing, corner_taking, player_skipping, player_subbed_off,
    player_subbed_on, player_sub_reset, throw_walk_back, throwing_short, spfk_walk_back, fk_walk_back,
    corner_walk_back, player_defensive_heading, player_power_heading, player_downward_heading, player_chesting,
    player_overhead_kicking, player_dive_heading, player_kicked, player_collecting_ball, player_awaiting_freekick,
    player_taking_freekick, player_slide_tackle, player_waiting_for_touch, player_spfk_wall, player_taking_spfk,
    player_taking_penalty, player_awaiting_penalty, player_awaiting_corner, player_milling, player_picking_up_ball,
    player_dropping_ball, player_run_backheel, corner_signalling, corner_runup, player_celebration,
    player_run_to_scorer, spfk_taking, player_takes_dive, player_fallen_forwards, player_chipped,
    player_crossed_right, player_throw_receiver, player_running_pass, player_running_shot, player_jumping_chest,
    player_volleying, player_dribble_shot, player_directional_heading, player_run_volley, player_sprint_volley,
    player_preparing_penalty, player_cushion_heading, player_back_heading, player_layoff, player_hook_tackle,
    player_hooked_ball, player_pull_shirt, player_celebration_freestyle, player_stumble, fk_taking, pen_taking,
    player_corner_defend, player_curl_shot, player_run_curl_shot, player_handball, player_calling, player_limber1,
    player_keeper_collision, player_run_short, player_disapointed1, player_slide_shot, player_side_foot_shot,
    player_run_side_foot_shot, player_throw_back_short, player_dribble_pass, player_dribble_backheel,
    stop_ball_push, player_ball_stop_turn_left, player_ball_stop_turn_right, player_react_left, player_react_right,
    player_dirty_tackle, player_corner_attack, PlayerDiveClear, unused, keeper_save_recovery, unused,
    keeper_watching_game, keeper_kick_from_hands, wait_for_handskicker, keeper_jump, keeper_dive,
    keeper_dive_lo_close, keeper_caught, keeper_save, keeper_dive_close, dropkicking, goalkicking, clearing,
    punching, tipping, keeper_dive_lo, keeper_save_lo, keeper_pick_up, keeper_drop, keeper_stooping,
    keeper_dive_hi_close, keeper_caught_backpass_hi, clutching, unused, smothering, keeper_rolling, keeper_angry,
    keeper_dismay, keeper_caught_mid, keeper_caught_low, smother_claim, keeper_dive_hi, keeper_save_hi,
    keeper_leg_block_right, keeper_leg_block_left, keeper_goalkicking, keeper_collecting_goalkick,
    goalkick_walk_back, keeperbowling, keeper_waving_arms1, keeper_waving_arms2, keeper_caught_backpass_mid,
    keeper_caught_backpass_low, unused, keeper_push_lo, keeper_push, keeper_push_hi, keeper_push_lo_close,
    keeper_push_close, keeper_push_hi_close, keeper_save_lo_close, keeper_save_close, keeper_save_hi_close
};
human_func human_table[] = {
    human_running_to_ball, human_running_to_ball, human_running_to_ball, human_running_to_ball,
    human_running_to_ball, human_foot_on_ball, player_run_foot_on_ball, player_dribble_turn1r,
    player_dribble_turn2r, player_dribble_turn3r, player_dribble_turn4, player_dribble_turn1l,
    player_dribble_turn2l, player_dribble_turn3l, player_intercept, player_dribbled, player_double_dribble,
    player_receiving, player_crossed_left, player_throwing, player_cornerkicking, player_collecting_throw,
    player_collecting_corner, player_collecting_goal, player_collecting_kickoff, player_kickoff_wait,
    player_kickoff_receive, player_kickoff_pass, player_hook_tackle, player_passed, player_leaving,
    player_needs_bath, player_clean_tackle, player_fallen_backwards, player_backheeled, human_throwing,
    human_corner, player_skipping, player_subbed_off, player_subbed_on, player_sub_reset, throw_walk_back,
    human_throwing, spfk_walk_back, fk_walk_back, corner_walk_back, human_defensive_heading, human_power_heading,
    player_downward_heading, player_chesting, player_overhead_kicking, player_dive_heading, human_kicked,
    player_collecting_ball, player_awaiting_freekick, player_taking_freekick, player_slide_tackle,
    player_waiting_for_touch, player_spfk_wall, player_taking_spfk, human_taking_penalty, player_awaiting_penalty,
    player_awaiting_corner, player_milling, player_picking_up_ball, player_dropping_ball, player_run_backheel,
    corner_signalling, corner_runup, player_celebration, player_run_to_scorer, human_spfk_taking,
    player_takes_dive, player_fallen_forwards, player_chipped, player_crossed_right, player_throw_receiver,
    player_running_pass, player_running_shot, player_jumping_chest, player_volleying, human_dribble_shot,
    player_directional_heading, player_run_volley, player_sprint_volley, player_preparing_penalty,
    player_cushion_heading, player_back_heading, player_layoff, player_hook_tackle, player_hooked_ball,
    player_pull_shirt, player_celebration_freestyle, player_stumble, human_freekick_taking, pen_taking,
    player_corner_defend, player_curl_shot, player_run_curl_shot, player_handball, player_calling, player_limber1,
    player_keeper_collision, player_run_short, player_disapointed1, player_slide_shot, player_side_foot_shot,
    player_run_side_foot_shot, player_throw_back_short, player_dribble_pass, player_dribble_backheel,
    stop_ball_push, player_ball_stop_turn_left, player_ball_stop_turn_right, player_react_left, player_react_right,
    player_dirty_tackle, player_corner_attack, PlayerDiveClear, unused, keeper_save_recovery, unused,
    keeper_watching_game, human_dropkicking, wait_for_handskicker, keeper_jump, keeper_dive, keeper_dive_lo_close,
    keeper_caught, keeper_save, keeper_dive_close, dropkicking, goalkicking, clearing, punching, tipping,
    keeper_dive_lo, keeper_save_lo, keeper_pick_up, keeper_drop, keeper_stooping, keeper_dive_hi_close,
    keeper_caught_backpass_hi, clutching, unused, smothering, keeper_rolling, keeper_angry, keeper_dismay,
    keeper_caught_mid, keeper_caught_low, smother_claim, keeper_dive_hi, keeper_save_hi, keeper_leg_block_right,
    keeper_leg_block_left, human_goalkicking, keeper_collecting_goalkick, goalkick_walk_back, keeperbowling,
    keeper_waving_arms1, keeper_waving_arms2, keeper_caught_backpass_mid, keeper_caught_backpass_low, unused,
    keeper_push_lo, keeper_push, keeper_push_hi, keeper_push_lo_close, keeper_push_close, keeper_push_hi_close,
    keeper_save_lo_close, keeper_save_close, keeper_save_hi_close
};

/*
================
player_info

Notes for each team how far back its last man stands, which the offside rule needs. The goalkeeper doesn't count, and neither does anybody beside
the pitch. In a practice the second team's line is the edge of the penalty area.
================
*/
void player_info(void)
{
    short count;
    short last_man;
    short loop;

    for (team = 0; team < 2; team++) {
        if (team == which_way) {
            last_man = 10000;
        } else {
            last_man = 0;
        }
        for (loop = 1; loop < 11; loop++) {
            count = position_swap_table[team][loop];
            if (team == which_way) {
                if (sprite[count].ypos < last_man && sprite[count].disabled == 0
                        && sprite[count].xpos < TOUCHLINE_RIGHT && sprite[count].xpos > TOUCHLINE_LEFT) {
                    last_man = sprite[count].ypos;
                }
            } else {
                if (sprite[count].ypos > last_man && sprite[count].disabled == 0
                        && sprite[count].xpos < TOUCHLINE_RIGHT && sprite[count].xpos > TOUCHLINE_LEFT) {
                    last_man = sprite[count].ypos;
                }
            }
        }
        last_defender[team] = last_man;
    }

    if (PracticeFlag) {
        last_defender[1] = PENALTY_AREA_BOTTOM;
    }
}

/*
================
player_actions

Moves all players on: each does what his action says, from human_table when somebody with a pad plays him, else from action_table. A player who has
been sent off is taken off the pitch here. In the practice with one team only its players and the other goalkeeper take part.
================
*/
void player_actions(void)
{
    short count;
    short to;
    spinfo *item;

    to = 32;

    if (PracticeFlag == 1) {
        to = 17;
        for (count = 17; count < 32; count++) {
            sprite[count].disabled = 1;
            sprite[count].MotionNum = -1;
        }
    }

    all_in_position = 0;
    team = 0;
    for (count = 0; count < to; count++) {
        item = &sprite[count];

        if (count == 16) {
            team = 1;
        }
        if (item->disabled == 0) {
            sprite_xpos = item->xpos;
            sprite_ypos = item->ypos;
            sprite_xpos_long = item->xpos_long;
            sprite_ypos_long = item->ypos_long;

            if (item->action < ACTION_PLAYER_RUNNING_TO_BALL && game_status >= STATUS_WAIT_FOR_THROW) {
                action_table[item->action](count);
            } else if ((controlled_player[team] == count || count == position_swap_table[0][0] || count == position_swap_table[1][0])
                    && InputType[team] != 0) {
                human_table[item->action](count);
            } else {
                action_table[item->action](count);
            }

            item->xpos_long = sprite_xpos_long;
            item->ypos_long = sprite_ypos_long;
            item->xpos = sprite_xpos_long / 65536;
            item->ypos = sprite_ypos_long / 65536;

            if (game_status == STATUS_GAME_IN_PROGRESS) {
                Register_Player(count);
            }
        }

        if ((item->disabled != 0 || item->yellow_card_flag >= 2 || item->red_card_flag != 0) && referee_action == 0 && SentOff == 0) {
            if (item->disabled == 0) {
                ManagerTactics();
            }
            item->xpos_long = 0;
            item->ypos_long = 0;
            item->xpos = 0;
            item->ypos = 0;
            item->action = ACTION_PLAYER_STANDING;
            item->disabled = 1;
            item->MotionNum = -1;
        }
    }
}

/*
================
unused

Empty
================
*/
void unused(short player)
{
}

/*
================
player_standing

The player stands and watches the ball. He starts to run when his place on the pitch has moved, and a goalkeeper goes back to his own action.
================
*/
void player_standing(short player)
{
    spinfo *item;
    short dist;    // our name

    item = &sprite[player];

    if (game_status == STATUS_ACTIVATE_HALF) {
        if (sprite_ypos < CENTRELINE_Y) {
            item->dir = FindDirection8(sprite_xpos, sprite_ypos, sprite_xpos + 100, sprite_ypos, player);
        } else {
            item->dir = FindDirection8(sprite_xpos, sprite_ypos, sprite_xpos + 100, sprite_ypos, player);
        }
    } else {
        if (player == position_swap_table[0][0] || player == position_swap_table[1][0]) {
            item->action = ACTION_KEEPER_WATCHING_GAME;
            return;
        }
        item->dir = item->bdir;
    }

    dist = AmIThere(sprite_xpos, sprite_ypos, item->targetx, item->targety, 1000);
    if (dist != 0) {
        NewAction(player, ACTION_PLAYER_TACTICAL);
        return;
    }
    AnimationLoop(player, 0, 1, 0);
}

/*
================
player_standing_turn_left

Empty
================
*/
void player_standing_turn_left(short player)
{
}

/*
================
player_standing_turn_right

Empty
================
*/
void player_standing_turn_right(short player)
{
}

/*
================
player_tactical

The player runs to the place that his team's tactic gives him. A goalkeeper goes back to his own action while the match is on.
================
*/
void player_tactical(short player)
{
    spinfo *item;
    short dist;    // our name

    item = &sprite[player];

    if (game_status != STATUS_GAME_IN_PROGRESS) {
        if (item->targetx < TOUCHLINE_LEFT) {
            item->targetx = TOUCHLINE_LEFT + 64;
        }
        if (item->targetx > TOUCHLINE_RIGHT) {
            item->targetx = TOUCHLINE_RIGHT - 64;
        }
    }
    if (game_status == STATUS_GAME_IN_PROGRESS && player == position_swap_table[team][0]) {
        NewAction(player, ACTION_KEEPER_WATCHING_GAME);
        return;
    }

    dist = AmIThere(sprite_xpos, sprite_ypos, item->targetx, item->targety, 1000);
    if (dist > 8) {
        all_in_position++;
        item->dir = FindDirection256(sprite_xpos, sprite_ypos, item->targetx, item->targety);

        AnimationLoop(player, 13, 1, 0);
        Movement(player, 0, 0);
    } else {
        NewAction(player, ACTION_PLAYER_STANDING);
    }
}

/*
================
player_running_to_ball

The player runs after the ball. When it is near he heads it, takes it over, or bumps into an opponent, and the computer's players decide here
whether to slide into the opponent who is nearest to the ball.
================
*/
void player_running_to_ball(short player)
{
    short dist;
    short where;
    short bang;
    short TackleAngle;
    short rate;
    short dir;         // our name
    short otherdir;    // our name
    spinfo *item;      // our name

    dir = sprite[player].dir;
    otherdir = sprite[closestplayer[team ^ 1]].dir;
    TackleAngle = abs((dir & 0xE0) - (otherdir & 0xE0));
    item = &sprite[player];
    rate = item->Shooting + (item->Passing + item->Tackling);
    dist = item->bdist;

    if (game_status >= STATUS_WAIT_FOR_THROW || ball_with_keeper != 0) {
        NewAction(player, ACTION_PLAYER_TACTICAL);
        return;
    }
    if (game_status == STATUS_GAME_IN_PROGRESS && player == position_swap_table[team][0]) {
        NewAction(player, ACTION_KEEPER_WATCHING_GAME);
        return;
    }

    bang = CollisionDetection(player);

    if (dist > 8) {
        item->dir = sprite[player].bdir;
        if (dist < 16 && zball > 80 && zball < sprite[player].Power / 4 + 160 && throw_timer != 0 && (rand() & 1)) {
            NewAction(player, ACTION_PLAYER_POWER_HEADING);
            if (InputType[team] == 0) {
                if (rand() % 500 < item->Shooting) {
                    item->dir = (item->dir + 128) & 0xFF;
                    NewAction(player, ACTION_PLAYER_OVERHEAD_KICKING);
                }
            }
            return;
        }

        if (bang == 0) {
            AnimationLoop(player, 13, 1, 0);
            if (InputType[team] == 0 && player_last_touch != player) {
                if (rand() % 100 > rate) {
                    MovementSlow(player, 0, 0);
                } else {
                    Movement(player, 0, 0);
                }
            } else {
                Movement(player, 0, 0);
            }

            if (InputType[team] == 0 && item->tackle_timer == 0) {
                item->tackle_timer = (100 - item->Tackling) / 5;
                dist = sprite[player].Tackling / 4 + 24;

                if (xball < PENALTY_AREA_RIGHT && xball > PENALTY_AREA_LEFT && yball < PENALTY_AREA_TOP && yball > GOALLINE_TOP) {
                    if (rand() % 100 < item->Tackling) {
                        dist = 0;
                    }
                }
                if (xball < PENALTY_AREA_RIGHT && xball > PENALTY_AREA_LEFT && yball > PENALTY_AREA_BOTTOM && yball < GOALLINE_BOTTOM) {
                    if (rand() % 100 < item->Tackling) {
                        dist = 0;
                    }
                }
                if (TackleAngle < 96) {
                    dist = 0;
                }
                if (sprite[closestplayer[team ^ 1]].bdist < item->bdist && rand() % 100 <= item->Tackling
                        && item->bdist < dist && zball < 40 && player_last_touch != player
                        && AngleCheck(item->dir, item->bdir, 32) >= 0) {
                    IngameSFX(8, -1);
                    NewAction(player, ACTION_PLAYER_SLIDE_TACKLE);
                    item->Info = closestplayer[team ^ 1];
                }
            }
        } else {
            Bump(player, controlled_player[team ^ 1]);

            if (InputType[team] != 0) {
                if (sprite[player].bdist < sprite[controlled_player[team]].bdist) {
                    controlled_player[team] = player;
                    ClrRun(team, player, -1);
                }
            } else {
                item->dir = (item->dir + 32) & 0xFF;
                AnimationLoop(player, 13, 1, 0);
                if (InputType[team] == 0 && player_last_touch != player) {
                    if (rand() % 100 > rate) {
                        MovementSlow(player, 0, 0);
                    } else {
                        Movement(player, 0, 0);
                    }
                }
            }
        }
    } else if (zball < 121) {
        AnimationLoop(player, 13, 1, 0);
        if (InputType[team] == 0 && player_last_touch != player) {
            if (rand() % 100 > rate) {
                MovementSlow(player, 0, 0);
            } else {
                Movement(player, 0, 0);
            }
        } else {
            Movement(player, 0, 0);
        }

        if (InputType[team] != 0) {
            NewAction(player, ACTION_PLAYER_FOOT_ON_BALL);
            CentreBall(player, 0);
        } else {
            AtBallLogic(player);
        }
    } else if (InputType[team] != 0) {
        PlayerLookatObject(player, 35);
    } else {
        PlayerLookatObject(player, 35);

        if (team == which_way) {
            where = GOALLINE_BOTTOM;
        } else {
            where = GOALLINE_TOP;
        }
        item->dir = FindDirection256(sprite_xpos, sprite_ypos, CENTRELINE_X, where);

        if (zball > 80 && zball < sprite[player].Power / 4 + 160) {
            NewAction(player, ACTION_PLAYER_POWER_HEADING);
            if (rand() % 500 < item->Shooting) {
                item->dir = (item->dir + 128) & 0xFF;
                NewAction(player, ACTION_PLAYER_OVERHEAD_KICKING);
            }
        }
    }
}

/*
================
player_running_to_help

The player follows the one of his team who has the ball, 148 units away from him, so that he can be passed to. When that one loses the ball or the
match stops he goes back to his place.
================
*/
void player_running_to_help(short player)
{
    short dir;
    spinfo *item;
    short tx;      // our name
    short ty;      // our name
    short dist;    // our name

    item = &sprite[player];
    if (controlled_player[team] == 255 || game_status != STATUS_GAME_IN_PROGRESS || ball_with_keeper != 0) {
        NewAction(player, ACTION_PLAYER_TACTICAL);
        return;
    }

    // the first half is certain here: the line is copied, it stands in player_running_to_ball() and player_tactical() as well
    if (game_status == STATUS_GAME_IN_PROGRESS && player == position_swap_table[team][0]) {
        NewAction(player, ACTION_KEEPER_WATCHING_GAME);
        return;
    }

    if (controlled_player[team] == player) {
        ClrRun(team, -1, -1);
        ClrHelpRun(team, -1, -1);
        NewAction(player, ACTION_PLAYER_RUNNING_TO_BALL);
        player_running_to_ball(player);
        return;
    }

    dir = FindDistance(sprite_xpos, sprite_ypos, sprite[controlled_player[team]].xpos, sprite[controlled_player[team]].ypos);
    if ((dir < 148 && item->MotionFrame == 0) || dir < 74) {
        item->timer++;
        if (item->timer > 16) {
            PlayerLookatObject(player, 35);
        }
    } else {
        item->timer = 0;
        dir = FindDirection256(sprite_xpos, sprite_ypos, sprite[controlled_player[team]].xpos, sprite[controlled_player[team]].ypos);
        AngleToCoords(dir, 148, 256);
        tx = sprite[controlled_player[team]].xpos;
        ty = sprite[controlled_player[team]].ypos;
        tx += MoveX;
        ty -= MoveY;
        item->targetx = tx;
        item->targety = ty;
        dist = AmIThere(sprite_xpos, sprite_ypos, tx, ty, 1000);
        if (dist > 8) {
            all_in_position++;
            item->dir = FindDirection256(sprite_xpos, sprite_ypos, item->targetx, item->targety);
            AnimationLoop(player, 13, 1, 0);
            Movement(player, 0, 0);
        } else if (ball_speed == 0) {
            PlayerLookatObject(player, 35);
        }
    }
}

/*
================
player_foot_on_ball

The player has the ball. When the match stops he goes back to his place.
================
*/
void player_foot_on_ball(short player)
{
    if (game_status != STATUS_GAME_IN_PROGRESS) {
        NewAction(player, ACTION_PLAYER_TACTICAL);
    }
}

/*
================
stop_ball_push

Empty
================
*/
void stop_ball_push(short player)
{
}

/*
================
player_ball_stop_turn_left

Empty
================
*/
void player_ball_stop_turn_left(short player)
{
}

/*
================
player_ball_stop_turn_right

Empty
================
*/
void player_ball_stop_turn_right(short player)
{
}

/*
================
player_run_foot_on_ball

Empty
================
*/
void player_run_foot_on_ball(short player)
{
}

/*
================
player_dribbled

Empty
================
*/
void player_dribbled(short player)
{
}

/*
================
player_kicked

The player kicks the ball. While he follows through, the pad can still bend its flight (Aftertouch).
================
*/
void player_kicked(short player)
{
    short dist;    // our name

    if (Animation(player, 38, 1, ACTION_PLAYER_RUNNING_TO_BALL) == 0) {
        return;
    }
    Movement(player, 0, 0);

    if (sprite[player].MotionFrame == 24) {
        if (player_last_touch == player && sprite[player].bdist <= 18) {
            StandardKick(sprite[player].dir, player);
            sprite[player].ktimer = 16;
            set_offside_flags(player);
            LogAttempt(player, 35);
            LogBackpass(player);
        }
    } else if (player_last_touch == player) {
        Aftertouch(player);
    } else {
        dist = sprite[player].bdist;    // guess: which statement stood here, for nothing reads the value. That one with `player` did is proven
    }
}

/*
================
player_passed

The player passes the ball to pass_to, who then runs towards it. The kick-off is played in the same way, and starts the match.
================
*/
void player_passed(short player)
{
    if (Animation(player, 29, 2, ACTION_PLAYER_TACTICAL) == 0) {
        return;
    }
    if (game_status == STATUS_WAITING_FOR_KICKOFF) {
        pass_to = kickoff_receiver;
    }
    if (pass_to >= 0) {
        TurnToPoint(player, FindDirection256(sprite_xpos, sprite_ypos, sprite[pass_to].xpos, sprite[pass_to].ypos));
    }

    if (sprite[player].MotionFrame == 8) {
        if (game_status == STATUS_WAITING_FOR_KICKOFF) {
            WeakPassKick(FindDirection256(sprite_xpos, sprite_ypos, sprite[pass_to].xpos, sprite[pass_to].ypos), player);
            set_offside_flags(player);
            sprite[player].ktimer = 16;

            IngameSFX(2, -1);

            if (game_status == STATUS_WAITING_FOR_KICKOFF) {
                NewAction(kickoff_receiver, ACTION_PLAYER_RECEIVING);
                controlled_player[team] = kickoff_receiver;
                PlayBall();
            }
        } else if (player_last_touch == player && sprite[player].bdist <= 18) {
            pass_destx = 0;
            pass_desty = 0;

            PassKick(FindDirection256(sprite_xpos, sprite_ypos, sprite[pass_to].xpos, sprite[pass_to].ypos), player);
            NewAction(pass_to, ACTION_PLAYER_RECEIVING);
            set_offside_flags(player);
        }
    }
}

/*
================
player_crossed_left

The player crosses the ball in front of the goal. While he swings his leg the ball is kept near him.
================
*/
void player_crossed_left(short player)
{
    short cross;
    long temp;

    if (team == which_way) {
        cross = GOALLINE_BOTTOM - 100;
    } else {
        cross = GOALLINE_TOP + 100;
    }

    if (Animation(player, 75, 1, ACTION_PLAYER_RUNNING_TO_BALL) == 0) {
        return;
    }
    TurnToPoint(player, FindDirection256(sprite_xpos, sprite_ypos, CENTRELINE_X, cross));
    TurnToPoint(player, FindDirection256(sprite_xpos, sprite_ypos, CENTRELINE_X, cross));

    Movement(player, 0, 0);

    if (sprite[player].MotionFrame < 24) {
        if (sprite[player].bdist > 18 && AngleCheck(sprite[player].dir, ball_dir, 16) >= 0) {
            temp = xvball / 16;
            xvball -= temp;
            temp = yvball / 16;
            yvball -= temp;
        } else if (player_last_touch == player) {
            CentreBall(player, 6);
        }
    } else if (sprite[player].MotionFrame == 24 && player_last_touch == player) {
        sprite[player].ktimer = 16;
        ChipKick(sprite[player].dir, player);

        set_offside_flags(player);
        LogAttempt(player, 35);
        LogBackpass(player);
    }
}

/*
================
player_crossed_right

The same as player_crossed_left()
================
*/
void player_crossed_right(short player)
{
    short cross;
    long temp;

    if (team == which_way) {
        cross = GOALLINE_BOTTOM - 100;
    } else {
        cross = GOALLINE_TOP + 100;
    }

    if (Animation(player, 75, 1, ACTION_PLAYER_RUNNING_TO_BALL) == 0) {
        return;
    }
    TurnToPoint(player, FindDirection256(sprite_xpos, sprite_ypos, CENTRELINE_X, cross));
    TurnToPoint(player, FindDirection256(sprite_xpos, sprite_ypos, CENTRELINE_X, cross));

    Movement(player, 0, 0);

    if (sprite[player].MotionFrame < 24) {
        if (sprite[player].bdist > 18 && AngleCheck(sprite[player].dir, ball_dir, 16) >= 0) {
            temp = xvball / 16;
            xvball -= temp;
            temp = yvball / 16;
            yvball -= temp;
        } else if (player_last_touch == player) {
            CentreBall(player, 6);
        }
    } else if (sprite[player].MotionFrame == 24 && player_last_touch == player) {
        sprite[player].ktimer = 16;
        ChipKick(sprite[player].dir, player);

        set_offside_flags(player);
        LogAttempt(player, 35);
        LogBackpass(player);
    }
}

/*
================
player_throwing

The player holds the ball for a throw-in and decides where it is to go, somewhere near him on the pitch. The throw itself comes next.
================
*/
void player_throwing(short player)
{
    short angle;
    spinfo *item;

    item = &sprite[player];

    sprite[35].xpos = sprite_xpos;
    sprite[35].ypos = sprite_ypos;
    zball = 0;
    zero_the_ball();

    item->frame = 0;

    Animation(player, 92, 1, ACTION_PLAYER_TACTICAL);

    Movement(player, 0, 0);

    FindIdealDirection(player, 1, team);

    // guess: what was divided, for nothing reads the result. That something was divided by 3 is proven
    angle = 3;
    angle = player / angle;

    if (throw_in_x < CENTRELINE_X) {
        pass_destx = sprite_xpos + 100;
    } else {
        pass_destx = sprite_xpos - 100;
    }
    pass_desty = sprite_ypos;

    if (throw_in_y < CENTRELINE_Y) {
        pass_desty += rand() % 100;
    } else {
        pass_desty -= rand() % 100;
    }
    throw_height = rand() % 100;

    NewAction(player, ACTION_PLAYER_THROW_BACK_SHORT);

    scroll_target = 35;
}

/*
================
player_cornerkicking

The player has the ball at the corner and aims at the middle of the penalty area. Next he takes some steps back.
================
*/
void player_cornerkicking(short player)
{
    NewAction(player, ACTION_CORNER_WALK_BACK);
    pass_destx = CENTRELINE_X;
    if (corner_y < CENTRELINE_Y) {
        pass_desty = GOALLINE_TOP + 100;
    } else {
        pass_desty = GOALLINE_BOTTOM - 100;
    }
    scroll_target = 35;
}

/*
================
player_collecting_throw

The player runs to the place of the throw-in with the ball. The nearest other player of his team is chosen to receive it.
================
*/
void player_collecting_throw(short player)
{
    spinfo *item;

    item = &sprite[player];

    predicted_xpos = throw_in_x;
    predicted_ypos = throw_in_y;

    if (item->timer == 0) {
        pass_to = FindNearestToPoint(throw_in_x, throw_in_y, player);
        item->timer++;
        pass_desty = sprite_ypos;
        if (throw_in_x < CENTRELINE_X) {
            pass_destx = throw_in_x + 150;
        } else {
            pass_destx = throw_in_x - 150;
        }
        NewAction(pass_to, ACTION_PLAYER_THROW_RECEIVER);
    }

    if (AmIThere(sprite_xpos, sprite_ypos, throw_in_x, throw_in_y, 1000) == 0) {
        sprite_xpos_long = (long) throw_in_x << 16;
        sprite_ypos_long = (long) throw_in_y << 16;
        sprite_xpos = throw_in_x;
        sprite_ypos = throw_in_y;
        NewAction(player, ACTION_PLAYER_THROWING);
        sprite[35].xpos = sprite_xpos;
        sprite[35].ypos = sprite_ypos;
        scroll_target = 35;
        clear_possession(player);
        return;
    }
    item->dir = FindDirection256(sprite_xpos, sprite_ypos, throw_in_x, throw_in_y);
    RunToPoint(player, throw_in_x, throw_in_y);
    sprite[35].xpos = throw_in_x;
    sprite[35].ypos = throw_in_y;
    possession = team;
    zball = 0;
}

/*
================
player_collecting_corner

The player runs to the corner to take the corner kick
================
*/
void player_collecting_corner(short player)
{
    spinfo *item;

    item = &sprite[player];

    sprite[35].xpos = corner_x;
    sprite[35].ypos = corner_y;

    if (AmIThere(sprite_xpos, sprite_ypos, corner_x, corner_y, 1000) == 0) {
        NewAction(player, ACTION_PLAYER_CORNERKICKING);
        return;
    }
    item->dir = FindDirection256(sprite_xpos, sprite_ypos, corner_x, corner_y);
    RunToPoint(player, corner_x, corner_y);
}

/*
================
player_collecting_goal

Empty
================
*/
void player_collecting_goal(short player)
{
}

/*
================
player_collecting_kickoff

The player who kicks off walks to the ball in the middle of the pitch and waits beside it
================
*/
void player_collecting_kickoff(short player)
{
    if (sprite[kickoff_receiver].xpos > CENTRELINE_X) {
        sprite[player].targetx = sprite[35].xpos - 16;
    } else {
        sprite[player].targetx = sprite[35].xpos + 16;
    }
    sprite[player].targety = sprite[35].ypos;
    player_tactical(player);
    if (sprite[player].action != ACTION_PLAYER_COLLECTING_KICKOFF) {
        PlayerLookatObject(player, 35);
        NewAction(player, ACTION_PLAYER_COLLECTING_KICKOFF);
    }
}

/*
================
player_kickoff_wait

The player who kicks off steps up to the ball, and then passes it
================
*/
void player_kickoff_wait(short player)
{
    sprite[player].targetx = sprite[35].xpos;
    sprite[player].targety = sprite[35].ypos;
    player_tactical(player);
    if (sprite[player].action != ACTION_PLAYER_KICKOFF_WAIT) {
        NewAction(player, ACTION_PLAYER_KICKOFF_PASS);
    }
}

/*
================
player_kickoff_receive

The player who gets the ball at the kick-off walks to his place, three yards beside it, and waits
================
*/
void player_kickoff_receive(short player)
{
    if (sprite[player].xpos > CENTRELINE_X) {
        sprite[player].targetx = sprite[35].xpos + 48;
    } else {
        sprite[player].targetx = sprite[35].xpos - 48;
    }
    sprite[player].targety = sprite[35].ypos;
    player_tactical(player);
    if (sprite[player].action != ACTION_PLAYER_KICKOFF_RECEIVE) {
        PlayerLookatObject(player, 35);
        NewAction(player, ACTION_PLAYER_KICKOFF_RECEIVE);
    }
}

/*
================
player_kickoff_pass

The kick-off: the ball goes to the other player in the middle, and the clock starts
================
*/
void player_kickoff_pass(short player)
{
    pass_desty = sprite[kickoff_receiver].ypos;
    pass_destx = sprite[kickoff_receiver].xpos;

    pass_to = kickoff_receiver;
    player_passed_to = kickoff_receiver;

    player_last_touch = player;
    NewAction(player, ACTION_PLAYER_PASSED);
    IngameSFX(39, 0);
    IngameSFX(38, 0);
    IngameSFX(17, -1);
    clock_initialised++;
}

/*
================
player_receiving

The player runs to a ball that was passed to him. He gives up when he has it, when the match stops, or after a while.
================
*/
void player_receiving(short player)
{
    spinfo *item;

    item = &sprite[player];

    item->timer++;

    if (game_status == STATUS_GAME_IN_PROGRESS) {
        item->dir = item->bdir;

        AnimationLoop(player, 13, 1, 0);
        Movement(player, 0, 0);
    } else {
        PlayerLookatObject(player, 35);
    }
    if (game_status != STATUS_GAME_IN_PROGRESS || item->poss != 0 || item->timer > 150) {
        NewAction(player, ACTION_PLAYER_TACTICAL);
    }
}

/*
================
player_leaving

The player jogs to the tunnel, and then through it
================
*/
void player_leaving(short player)
{
    if (AmIThere(sprite_xpos, sprite_ypos, TUNNELX, TUNNELY, 1000) != 0) {
        all_in_position++;
        JogToPoint(player, TUNNELX, TUNNELY);
        return;
    }
    NewAction(player, ACTION_PLAYER_NEEDS_BATH);
}

/*
================
player_needs_bath

The player walks through the tunnel, followed by the camera, and disappears at its end. One who has been sent off disappears after a while in any
case, and with a red card he is out of the match.
================
*/
void player_needs_bath(short player)
{
    spinfo *item;

    item = &sprite[player];

    if (sprite_xpos < TUNNELX + 16) {
        if (AmIThere(sprite_xpos, sprite_ypos, BOTTOM_TUNNELX, TUNNELY, 1000) != 0 && item->timer < 100) {
            scroll_target = player;
            SentOff = 1;
            JogToPoint(player, BOTTOM_TUNNELX, TUNNELY);
            if (item->red_card_flag != 0 || item->yellow_card_flag >= 2) {
                item->timer++;
            }
        } else {
            scroll_target = 35;
            SentOff = 0;
            if (item->red_card_flag != 0) {
                if (item->disabled == 0) {
                    item->disabled++;
                }
            }
            item->MotionNum = -1;
        }
    } else {
        if (AmIThere(sprite_xpos, sprite_ypos, TUNNELX, TUNNELY, 1000) != 0 && item->timer < 100) {
            scroll_target = player;
            SentOff = 1;
            JogToPoint(player, TUNNELX, TUNNELY);

            if (item->red_card_flag != 0 || item->yellow_card_flag >= 2) {
                item->timer++;
            }
        } else {
            scroll_target = 35;
            SentOff = 0;
            if (item->red_card_flag != 0) {
                if (item->disabled == 0) {
                    item->disabled++;
                }
            }
            item->MotionNum = -1;
        }
    }
}

/*
================
player_clean_tackle

Empty
================
*/
void player_clean_tackle(short player)
{
}

/*
================
player_fallen_backwards

The player falls on his back, gets up and runs after the ball again
================
*/
void player_fallen_backwards(short player)
{
    Animation(player, 126, 1, ACTION_PLAYER_RUNNING_TO_BALL);
    Movement(player, 0, 0);
}

/*
================
player_fallen_forwards

The player falls on his face, gets up and runs after the ball again
================
*/
void player_fallen_forwards(short player)
{
    Animation(player, 125, 1, ACTION_PLAYER_RUNNING_TO_BALL);
    Movement(player, 0, 0);
}

/*
================
player_backheeled

Empty
================
*/
void player_backheeled(short player)
{
}

/*
================
throw_walk_back

Empty
================
*/
void throw_walk_back(short player)
{
}

/*
================
player_throw_back_short

The player walks back from the line with the ball before he throws it in. A team of the computer sometimes throws it far instead of to a team mate,
more often near the other goal.
================
*/
void player_throw_back_short(short player)
{
    short where;
    spinfo *item;
    short dist;    // our name

    item = &sprite[player];

    if (which_way == team) {
        where = GOALLINE_BOTTOM;
    } else {
        where = GOALLINE_TOP;
    }

    sprite[35].xpos = sprite_xpos;
    sprite[35].ypos = sprite_ypos;
    ball_with_player = player + 1;

    item->dir = FindDirection256(sprite_xpos, sprite_ypos, CENTRELINE_X, sprite_ypos);

    AnimationLoop(player, 8, 1, 0);
    Movement(player, 0, 0);

    dist = FindDistance(sprite_xpos, sprite_ypos, throw_in_x, throw_in_y);

    if (dist > 48) {
        if (InputType[team] == 0) {
            dist = FindDistance(sprite_xpos, sprite_ypos, CENTRELINE_X, where);

            if (dist < YARD_SCALE * 70) {
                if (rand() % 3 == 0) {
                    pass_to = -1;
                }
            } else {
                if (rand() % 10 == 0) {
                    pass_to = -1;
                }
            }
        }
        NewAction(player, ACTION_THROWING_SHORT);
    }
}

/*
================
throwing

The player throws the ball in, to pass_to or, when that is -1, as far as he can towards the other goal. Nobody is offside after a throw-in.
================
*/
void throwing(short player)
{
    long angle;
    short where;
    spinfo *item;

    item = &sprite[player];

    if (which_way == team) {
        where = GOALLINE_BOTTOM;
    } else {
        where = GOALLINE_TOP;
    }

    if (pass_to >= 0) {
        item->dir = FindDirection256(sprite_xpos, sprite_ypos, sprite[pass_to].xpos, sprite[pass_to].ypos);
    } else {
        item->dir = FindDirection256(sprite_xpos, sprite_ypos, CENTRELINE_X, where);
    }

    if (Animation(player, 92, 1, ACTION_PLAYER_WAITING_FOR_TOUCH) != 0) {
        if (item->MotionFrame < 42) {
            Movement(player, 0, 0);
            CentreBall(player, 0);
            ball_with_player = player + 1;
        }

        if (item->MotionFrame >= 42 && item->Struck == 0) {
            FindDistance(sprite_xpos, sprite_ypos, CENTRELINE_X, where);

            if (pass_to >= 0) {
                angle = FindDirection256(sprite_xpos, sprite_ypos, sprite[pass_to].xpos, sprite[pass_to].ypos);
                item->dir = angle;
                NewAction(pass_to, ACTION_PLAYER_RECEIVING);
                item->timer = 0;
            } else {
                item->timer = 100;
                angle = FindDirection256(sprite_xpos, sprite_ypos, CENTRELINE_X, where);
            }

            throw_timer = 30;

            item->Struck++;
            player_last_kick = 0;
            player_last_touch = player;
            ball_with_player = 0;

            AngleToCoords(angle, (item->timer * 2867 + 0x38000) * VELOCITY_SCALE, 256);

            lastkick = player;
            xvball = MoveX;
            yvball = -MoveY;
            zvball = item->timer * 10240 + 0x50000;
            zball = 110;
            sprite[player].kicked = 16;
            player_last_touch = player;
            last_team[team] = player;
            PlayBall();
            clear_offside_flags();
            indirect = player;
        }
    }
}

/*
================
throwing_short

The same as throwing()
================
*/
void throwing_short(short player)
{
    throwing(player);
}

/*
================
spfk_walk_back

The player walks three yards back from the ball before he takes a free kick at the goal. A ball that lies outside the pitch is put onto it first.
================
*/
void spfk_walk_back(short player)
{
    static short runup;
    short where;
    spinfo *item;
    short dist;    // our name

    item = &sprite[player];

    if (item->Struck == 0) {
        item->Struck++;
        scroll_target = 35;
        runup = 0;

        if (sprite[35].ypos < GOALLINE_TOP) {
            sprite[35].ypos = GOALLINE_TOP + 1;
        }
        if (sprite[35].ypos > GOALLINE_BOTTOM) {
            sprite[35].ypos = GOALLINE_BOTTOM - 1;
        }
        if (sprite[35].xpos < TOUCHLINE_LEFT) {
            sprite[35].xpos = TOUCHLINE_LEFT + 1;
        }
        if (sprite[35].xpos > TOUCHLINE_RIGHT) {
            sprite[35].xpos = TOUCHLINE_RIGHT - 1;
        }
    }

    if (runup == 0) {
        if (which_way == team) {
            where = GOALLINE_BOTTOM;
        } else {
            where = GOALLINE_TOP;
        }

        item->dir = FindDirection256(sprite_xpos, sprite_ypos, CENTRELINE_X, where);
        AnimationLoop(player, 6, 1, 0);
        Movement(player, 0, 0);

        dist = FindDistance(sprite_xpos, sprite_ypos, sprite[35].xpos, sprite[35].ypos);

        if (dist > 48) {
            runup = 1;
        }
    } else {
        NewAction(player, ACTION_SPFK_TAKING);
    }
}

/*
================
fk_walk_back

The player walks three yards back from the ball before he takes a free kick. A ball that lies outside the pitch is put onto it first.
================
*/
void fk_walk_back(short player)
{
    static short runup;
    short where;
    spinfo *item;
    short dist;    // our name

    item = &sprite[player];

    if (item->Struck == 0) {
        item->Struck++;
        scroll_target = 35;
        runup = 0;

        if (sprite[35].ypos < GOALLINE_TOP) {
            sprite[35].ypos = GOALLINE_TOP + 1;
        }
        if (sprite[35].ypos > GOALLINE_BOTTOM) {
            sprite[35].ypos = GOALLINE_BOTTOM - 1;
        }
        if (sprite[35].xpos < TOUCHLINE_LEFT) {
            sprite[35].xpos = TOUCHLINE_LEFT + 1;
        }
        if (sprite[35].xpos > TOUCHLINE_RIGHT) {
            sprite[35].xpos = TOUCHLINE_RIGHT - 1;
        }
    }

    if (runup == 0) {
        if (which_way == team) {
            where = GOALLINE_BOTTOM;
        } else {
            where = GOALLINE_TOP;
        }

        item->dir = FindDirection256(sprite_xpos, sprite_ypos, CENTRELINE_X, where);
        AnimationLoop(player, 6, 1, 0);
        Movement(player, 0, 0);

        dist = FindDistance(sprite_xpos, sprite_ypos, sprite[35].xpos, sprite[35].ypos);

        if (dist > 48) {
            runup = 1;
        }
    } else {
        NewAction(player, ACTION_FK_TAKING);
    }
}

/*
================
corner_walk_back

The player walks back from the ball before he takes the corner. A ball that lies outside the pitch is put onto it first.
================
*/
void corner_walk_back(short player)
{
    spinfo *item;
    short dist;    // our name

    item = &sprite[player];

    if (sprite[35].ypos < GOALLINE_TOP) {
        sprite[35].ypos = GOALLINE_TOP + 1;
    }
    if (sprite[35].ypos > GOALLINE_BOTTOM) {
        sprite[35].ypos = GOALLINE_BOTTOM - 1;
    }
    if (sprite[35].xpos < TOUCHLINE_LEFT) {
        sprite[35].xpos = TOUCHLINE_LEFT + 1;
    }
    if (sprite[35].xpos > TOUCHLINE_RIGHT) {
        sprite[35].xpos = TOUCHLINE_RIGHT - 1;
    }
    item->dir = FindDirection256(sprite_xpos, sprite_ypos, CENTRELINE_X, sprite_ypos);
    AnimationLoop(player, 6, 1, 0);
    Movement(player, 0, 0);

    dist = FindDistance(sprite_xpos, sprite_ypos, sprite[35].xpos, sprite[35].ypos);

    if (dist > 56) {
        NewAction(player, ACTION_CORNER_SIGNALLING);
        item->saction = ACTION_CORNER_RUNUP;
    }
}

/*
================
corner_runup

Goes on to the corner kick at once
================
*/
void corner_runup(short player)
{
    NewAction(player, ACTION_CORNER_TAKING);
}

/*
================
corner_signalling

The player gives a sign before he takes the corner
================
*/
void corner_signalling(short player)
{
    spinfo *item;

    item = &sprite[player];

    if (item->saction == ACTION_CORNER_SIGNALLING) {
        NewAction(player, ACTION_CORNER_RUNUP);
    }
    Animation(player, 3, 1, item->saction);
}

/*
================
corner_taking

A player of the computer aims and takes the corner: a short pass to pass_to, or a cross in front of the goal, which bends in the air
================
*/
void corner_taking(short player)
{
    static short kicky = 0;
    static short kickz = 0;
    static short power = 0;
    static short bend;
    short temp;
    long kickpower;
    spinfo *item;

    item = &sprite[player];

    if (item->zpos == 0) {
        item->timer += 2;

        if (item->timer >= 100) {
            item->zpos = 1;
            if (sprite_ypos < CENTRELINE_Y) {
                kicky = GOALLINE_TOP + 100;
            } else {
                kicky = GOALLINE_BOTTOM - 100;
            }
            if ((rand() & 7) == 0) {
                power = 0;
            } else {
                kickz = rand() % 50 + 50;
                power = rand() % 50 + 50;
                if (sprite_ypos < CENTRELINE_Y) {
                    temp = rand() % 100;
                    if (rand() & 1) {
                        kicky += temp;
                        item->ATdir = 0;
                        item->ATtimer = temp / 5;
                        temp /= 5;

                        if (temp != 0) {
                            item->ATtimer += rand() % temp;
                        }
                        if (sprite_xpos < CENTRELINE_X) {
                            cornerdir = 64;
                        } else {
                            cornerdir = 192;
                        }
                    } else {
                        kicky -= temp;
                        item->ATdir = 128;
                        item->ATtimer = temp / 5;
                        temp /= 5;

                        if (temp != 0) {
                            item->ATtimer += rand() % temp;
                        }
                        if (sprite_xpos < CENTRELINE_X) {
                            cornerdir = 64;
                        } else {
                            cornerdir = 192;
                        }
                    }
                } else {
                    temp = rand() % 100;
                    if (rand() & 1) {
                        kicky += temp;
                        item->ATdir = 0;
                        item->ATtimer = temp / 5;
                        temp /= 5;

                        if (temp != 0) {
                            item->ATtimer += rand() % temp;
                        }
                        if (sprite_xpos < CENTRELINE_X) {
                            cornerdir = 64;
                        } else {
                            cornerdir = 192;
                        }
                    } else {
                        kicky -= temp;
                        item->ATdir = 128;
                        item->ATtimer = temp / 5;
                        temp /= 5;

                        if (temp != 0) {
                            item->ATtimer += rand() % temp;
                        }
                        if (sprite_xpos < CENTRELINE_X) {
                            cornerdir = 64;
                        } else {
                            cornerdir = 192;
                        }
                    }
                }
            }
            bend = item->ATtimer;
            if (bend > 32) {
                bend = 32;
            }
        }
    } else {
        if (item->Struck == 0) {
            ball_with_keeper = 0;
        }
        item->dir = FindDirection8(sprite_xpos, sprite_ypos, sprite[35].xpos, sprite[35].ypos, player);

        if (Animation(player, 75, 1, ACTION_PLAYER_WAITING_FOR_TOUCH) == 0) {
            return;
        }
        Movement(player, 0, 0);

        if (item->MotionFrame >= 24 && item->Struck == 0) {
            if (power < 24) {
                clear_offside_flags();
                WeakPassKick(FindDirection256(sprite_xpos, sprite_ypos, sprite[pass_to].xpos, sprite[pass_to].ypos), player);
                item->ktimer = 1;
                NewAction(pass_to, ACTION_PLAYER_RECEIVING);

                IngameSFX(2, -1);

                corner_timer = 50;
                item->Struck = 1;
                PlayBall();
                set_offside_flags(player);
                item->kicked = 16;
                player_last_touch = player;
                last_team[team] = player;
                kicky = 0;
                power = 0;
                kickz = 0;
            } else {
                clear_offside_flags();
                player_last_kick = 0;
                kickpower = power * 4608 + 0x70000;
                AngleToCoords(FindDirection256(sprite[35].xpos, sprite[35].ypos, CENTRELINE_X, kicky), kickpower, 256);
                xvball = MoveX;
                yvball = -MoveY;
                zvball = (kickz * 1024 + 0x10000) * 10;

                lastkick = player;
                corner_timer = 75;
                item->Struck = 1;
                item->ATtimer = bend;

                PlayBall();
                set_offside_flags(player);
                item->ktimer = 32;
                player_last_touch = player;
                last_team[team] = player;
                power = 0;
                kicky = 0;
                kickz = 0;
                find_ball_dir();
                IngameSFX(3, -1);
            }
        } else if (item->Struck == 0) {
            MovementWithDirection(player, 0, item->bdir, 1);
        } else if (item->ATtimer != 0) {
            item->Struck++;
            if (item->Struck >= 8) {
                CornerAftertouch(player);
            }
        } else if (item->ktimer != 0) {
            CornerAftertouch(player);
        }
    }
}

/*
================
player_skipping

Empty
================
*/
void player_skipping(short player)
{
}

/*
================
player_subbed_off

The player who is taken off runs to the tunnel and through it. Then he and the substitute change their places in the team.
================
*/
void player_subbed_off(short player)
{
    static short timer = 0;
    spinfo *item;
    short dist;    // our name

    item = &sprite[player];

    if (sprite_xpos > TUNNELX + 16) {
        item->dir = FindDirection256(sprite_xpos, sprite_ypos, TUNNELX, TUNNELY);

        if (AmIThere(sprite_xpos, sprite_ypos, TUNNELX, TUNNELY, 1000) != 0) {
            scroll_target = player;
            AnimationLoop(player, 13, 1, 0);
            Movement(player, 0, 0);
        }
    } else {
        dist = AmIThere(sprite_xpos, sprite_ypos, BOTTOM_TUNNELX, TUNNELY, 1000);

        if (dist > 8) {
            all_in_position++;
            item->dir = FindDirection256(sprite_xpos, sprite_ypos, BOTTOM_TUNNELX, TUNNELY);

            if (ball_with_keeper - 1 == player) {
                ball_with_keeper = 0;
            }
            if (ball_with_player - 1 == player) {
                ball_with_player = 0;
            }
            AnimationLoop(player, 13, 1, 0);
            Movement(player, 0, 0);
        } else {
            Football_EffectSubstitution(team, position_swap_table[sub_team][sub_player_on - sub_team * 16],
                    position_swap_table[sub_team][sub_player_off - sub_team * 16]);
            if (sub_player_on >= 0) {
                AddToExcitement(250);
                IngameSFX(37, team);
                NewAction(position_swap_table[sub_team][sub_player_off - sub_team * 16], ACTION_PLAYER_SUBBED_ON);
                scroll_target = position_swap_table[sub_team][sub_player_off - sub_team * 16];
            } else {
                DoneSub = 0;
                game_status = back_status;
            }
        }
    }
}

/*
================
player_subbed_on

The substitute runs onto the pitch and to his place, and the match goes on
================
*/
void player_subbed_on(short player)
{
    spinfo *item;
    short dist;    // our name

    item = &sprite[player];

    if (sprite_xpos < TOUCHLINE_LEFT) {
        all_in_position++;
        item->dir = FindDirection256(sprite_xpos, sprite_ypos, item->targetx, CENTRELINE_Y);
        AnimationLoop(player, 5, 1, 0);
        Movement(player, 0, 0);
        return;
    }
    dist = AmIThere(sprite_xpos, sprite_ypos, item->targetx, item->targety, 1000);
    if (dist > 8) {
        all_in_position++;

        if (sprite_xpos < TOUCHLINE_LEFT) {
            item->dir = FindDirection256(sprite_xpos, sprite_ypos, item->targetx, CENTRELINE_Y);
        } else {
            item->dir = FindDirection256(sprite_xpos, sprite_ypos, item->targetx, item->targety);
        }
        AnimationLoop(player, 13, 1, 0);
        Movement(player, 0, 0);
    } else {
        scroll_target = 35;
        DoneSub = 0;
        game_status = back_status;
        NewAction(player, ACTION_PLAYER_STANDING);
        if (InputType[team] != 0) {
            Football_AwaitingSubstitution[team] = 1;
        }
    }
}

/*
================
player_sub_reset

Empty
================
*/
void player_sub_reset(short player)
{
}

/*
================
player_jumping_chest

Empty
================
*/
void player_jumping_chest(short player)
{
}

/*
================
player_defensive_heading

The player jumps and heads the ball away, towards the other goal
================
*/
void player_defensive_heading(short player)
{
    short where;

    if (Animation(player, 95, 2, ACTION_PLAYER_RUNNING_TO_BALL) != 0) {
        Movement(player, 0, 0);
        if (AmIThereJump(sprite_xpos, sprite_ypos, xball, yball, 16, sprite[player].Power / 4 + 160) == 0 && sprite[player].Struck == 0) {
            if (team == which_way) {
                where = GOALLINE_BOTTOM;
            } else {
                where = GOALLINE_TOP;
            }
            sprite[player].dir = FindDirection256(sprite_xpos, sprite_ypos, CENTRELINE_X, where);

            LogAttempt(player, 12);
            backpass_team = -1;
            backpass_timer = -1;
            HeadKick(sprite[player].dir, player);
            possession = team;
            set_offside_flags(player);
            sprite[player].ktimer = 0;
        }
    }
}

/*
================
player_power_heading

The player jumps and heads the ball hard at the other goal
================
*/
void player_power_heading(short player)
{
    short where;

    if (Animation(player, 97, 2, ACTION_PLAYER_RUNNING_TO_BALL) != 0) {
        Movement(player, 0, 0);
        sprite[player].timer2 += 2;

        if (sprite[player].timer2 < 125) {
            Movement(player, 0, 0);
        }

        if (AmIThereJump(sprite_xpos, sprite_ypos, xball, yball, 16, sprite[player].Power / 4 + 160) == 0 && sprite[player].Struck == 0) {
            if (team == which_way) {
                where = GOALLINE_BOTTOM;
            } else {
                where = GOALLINE_TOP;
            }
            sprite[player].dir = FindDirection256(sprite_xpos, sprite_ypos, CENTRELINE_X, where);

            check_offside_flags(player);
            LogAttempt(player, 12);
            backpass_team = -1;
            backpass_timer = -1;
            HeadKick(sprite[player].dir, player);
            possession = team;
            set_offside_flags(player);
            sprite[player].ktimer = 0;
        }
    }
}

/*
================
player_downward_heading

Empty
================
*/
void player_downward_heading(short player)
{
}

/*
================
player_chesting

Empty
================
*/
void player_chesting(short player)
{
}

/*
================
player_overhead_kicking

The player turns over in the air and kicks the ball at the goal behind him
================
*/
void player_overhead_kicking(short player)
{
    short where;

    if (Animation(player, 128, 1, ACTION_PLAYER_STANDING) != 0) {
        Movement(player, 0, 0);

        if (AmIThereJump(sprite_xpos, sprite_ypos, xball, yball, 30, sprite[player].Power / 2 + 320) == 0 && sprite[player].Struck == 0) {
            if (team == which_way) {
                where = GOALLINE_BOTTOM;
            } else {
                where = GOALLINE_TOP;
            }
            sprite[player].dir = FindDirection256(sprite_xpos, sprite_ypos, CENTRELINE_X, where);
            sprite[player].dir += 128;
            sprite[player].dir &= 0xFF;
            check_offside_flags(player);
            LogAttempt(player, 20);
            OverHeadKick((sprite[player].dir + 128) & 0xFF, player);
            possession = team;
            set_offside_flags(player);
            sprite[player].ktimer = 0;
        }
    }
}

/*
================
player_dive_heading

The player throws himself forward and heads a low ball where he is looking
================
*/
void player_dive_heading(short player)
{
    spinfo *item;

    item = &sprite[player];

    item->timer2 += 6;

    if (Animation(player, 91, 1, ACTION_PLAYER_RUNNING_TO_BALL) == 0) {
        return;
    }

    Movement(player, 0, 0);

    if (ball_with_keeper == 0 && item->bdist <= 16 && item->Struck == 0 && zball < 160) {
        LogAttempt(player, 16);
        backpass_team = -1;
        backpass_timer = -1;

        HeadKick(item->dir, player);

        check_offside_flags(player);
        possession = team;
        last_team[team] = player;
        set_offside_flags(player);
    }
}

/*
================
player_double_dribble

Empty
================
*/
void player_double_dribble(short player)
{
}

/*
================
player_collecting_ball

The player runs to the ball that lies ready for a free kick, and looks at the goal. For a penalty the others have to make room first.
================
*/
void player_collecting_ball(short player)
{
    short targetx;
    short targety;
    spinfo *item;

    item = &sprite[player];

    safety_timer = 0;

    sprite[35].xpos = freekick_x;
    sprite[35].ypos = freekick_y;

    zero_the_ball();

    if (game_status == STATUS_ACTIVATE_PENALTY) {
        NewAction(player, ACTION_PLAYER_PREPARING_PENALTY);
    } else if (AmIThere(sprite_xpos, sprite_ypos, freekick_x, freekick_y, 1000) == 0) {
        sprite_xpos_long = (long) freekick_x << 16;
        sprite_ypos_long = (long) freekick_y << 16;
        sprite_xpos = freekick_x;
        sprite_ypos = freekick_y;

        if (game_status == STATUS_ACTIVATE_FREEKICK) {
            NewAction(player, ACTION_PLAYER_TAKING_FREEKICK);
        } else if (game_status == STATUS_ACTIVATE_SPFK) {
            NewAction(player, ACTION_PLAYER_TAKING_SPFK);
        }

        if (game_status != STATUS_ACTIVATE_PENALTY) {
            targetx = CENTRELINE_X;

            if (team == which_way) {
                targety = GOALLINE_BOTTOM;
            } else {
                targety = GOALLINE_TOP;
            }
            item->dir = FindDirection256(sprite_xpos, sprite_ypos, targetx, targety);
        }
    } else {
        RunToPoint(player, freekick_x, freekick_y);
    }
}

/*
================
player_awaiting_freekick

The player stands five yards beside the ball at a free kick, to be passed to
================
*/
void player_awaiting_freekick(short player)
{
    short where;
    short dir;
    spinfo *item;
    short dist;    // our name

    item = &sprite[player];

    if (game_status != STATUS_GAME_IN_PROGRESS) {
        if (which_way == team) {
            where = GOALLINE_BOTTOM + 128;
        } else {
            where = GOALLINE_TOP - 128;
        }

        dir = FindDirection256(freekick_x, freekick_y, CENTRELINE_X, where);

        if (dir >= 64 && dir <= 128) {
            dir -= 64;
        } else if (dir >= 128 && dir < 192) {
            dir += 64;
        } else if (dir < 64) {
            dir += 64;
        } else if (dir >= 192) {
            dir -= 64;
        }

        AngleToCoords(dir, YARD_SCALE * 5, 256);

        item->targetx = freekick_x + MoveX;
        item->targety = freekick_y - MoveY;

        dist = AmIThere(sprite_xpos, sprite_ypos, item->targetx, item->targety, 1000);
        if (dist > 8) {
            item->dir = FindDirection256(sprite_xpos, sprite_ypos, item->targetx, item->targety);
            AnimationLoop(player, 13, 1, 0);
            Movement(player, 0, 0);
        } else {
            AnimationLoop(player, 0, 1, 0);
        }
    } else {
        NewAction(player, ACTION_PLAYER_STANDING);
    }
}

/*
================
player_taking_freekick

The player waits with a free kick while the others go ten yards away from the ball, but not for ever (safety_timer)
================
*/
void player_taking_freekick(short player)
{
    short who;
    short warning;

    warning = 0;

    safety_timer++;

    possession = team;
    sprite[35].xpos = freekick_x;
    sprite[35].ypos = freekick_y;
    zero_the_ball();
    zball = 0;

    for (who = 0; who < 32; who++) {
        if (who != player) {
            if (sprite[who].bdist <= YARD_SCALE * 10) {
                if (sprite[who].xpos >= TOUCHLINE_LEFT + 10 && sprite[who].xpos <= TOUCHLINE_RIGHT - 10
                        && sprite[who].action != ACTION_PLAYER_AWAITING_FREEKICK
                        && sprite[who].action != ACTION_PLAYER_SPFK_WALL
                        && sprite[who].action < ACTION_KEEPER_SAVE_RECOVERY
                        && sprite[who].ypos >= GOALLINE_TOP + 10 && sprite[who].ypos <= GOALLINE_BOTTOM - 10) {
                    AngleToCoords((sprite[who].bdir + 128) & 0xFF, 4, 255);

                    warning++;
                    sprite[who].targetx += MoveX;
                    sprite[who].targety -= MoveY;
                }
            }
        }
    }

    if (safety_timer < 50) {
        warning = 1;
    }

    if (warning == 0 || safety_timer > 300) {
        NewAction(player, ACTION_FK_WALK_BACK);
        scroll_target = 35;
    } else {
        AnimationLoop(player, 0, 1, 0);
    }
}

/*
================
player_slide_tackle

The player slides at the ball and kicks it away when he reaches it. When he hits the opponent instead, chance and the referee (his sight, venom and
patience) decide whether it is a foul, and whether he is talked to or gets a card. With ProFoul the last man in front of the goal gets the red one.
================
*/
void player_slide_tackle(short player)
{
    short loop;
    short distance;
    short count;
    short last_man;
    short last_line;
    short skip;
    short joy;
    short button;
    static short skid = 0;
    short slideability;
    spinfo *item;
    short tackling;    // our name
    short patience;    // our name

    joy = FakeJoystick(team);
    button = CheckFireButton(team);

    item = &sprite[player];

    slideability = item->Tackling;

    slideability += Slippery;

    if (slideability > 100) {
        slideability = 100;
    }
    if (slideability <= 0) {
        slideability = 1;
    }

    item->timer2 += 2;

    if (item->MotionFrame < slideability / 4 + 40) {
        if (rand() % 100 >= slideability) {
            item->timer2 += 5;
        }
        if (item->timer2 < 160) {
            ForcedMovement(player, 160 - item->timer2, 8);
        }
    }

    if (Animation(player, 121, 1, ACTION_PLAYER_RUNNING_TO_BALL) == 0) {
        item->dir &= 0xFF;
        skid = 0;
        return;
    }

    distance = FindDistance(sprite_xpos, sprite_ypos, sprite[item->Info].xpos, sprite[item->Info].ypos);
    item->bdist = FindDistance(sprite_xpos, sprite_ypos, xball, yball);

    if (ball_with_keeper == 0 && item->bdist <= 16 && item->timer == 0 && zball < 40) {
        if (InputType[team] != 0 && button == 0) {
            zero_the_ball();
            item->timer2 += 80;
        } else if (InputType[team] != 0 && joy != -1) {
            if (item->timer2 < 160) {
                AngleToCoords(joy, (item->Tackling / 2 + 50) * 6144, 256);
                xvball += MoveX;
                yvball -= MoveY;
                zvball = 0x50000;
            } else {
                zero_the_ball();
            }
            item->timer2 += 80;
        } else {
            if (item->timer2 < 160) {
                AngleToCoords(item->dir, (item->Tackling / 2 + 50) * 6144, 256);
                xvball += MoveX;
                yvball -= MoveY;
                zvball = 0x50000;
            } else {
                zero_the_ball();
            }
        }

        sprite[player].MOM++;
        LogAttempt(player, 12);
        LogBackpass(player);

        check_offside_flags(player);
        item->timer = 1;
        set_offside_flags(player);

        sprite[item->Info].poss = 0;
        possession = team;
        last_team[team] = player;
        player_last_touch = player;
        lastkick = player;
    }

    if (skid == 0 && PracticeFlag == 0 && game_status == STATUS_GAME_IN_PROGRESS) {
        if (sprite[position_swap_table[team ^ 1][0]].bdist < 16) {
            if (sprite[position_swap_table[team ^ 1][0]].bdist < sprite[item->Info].bdist) {
                item->Info = position_swap_table[team ^ 1][0];
            }
        }
    }

    if (distance < 16 && item->kicked == 0 && sprite[item->Info].action < ACTION_KEEPER_SAVE_RECOVERY
            && item->Info / 16 != team && sprite[item->Info].Hit == 0) {
        if (skid == 0) {
            skid++;
            PlaceSkid(sprite_xpos, sprite_ypos, 1.0, item->dir, 2);
        }

        skip = KnockPlayer(item->Info, player);
        tackling = item->Tackling;

        if ((rand() % 100 < referee_sight && sprite[item->Info].bdist < 96
                && sprite[item->Info].bdist > tackling / 12 && item->timer == 0
                && skip == 0 && sprite[item->Info].Struck == 0) || sprite[item->Info].Injured != 0) {
            if (((game_status == STATUS_GAME_IN_PROGRESS && controlled_player[team ^ 1] == item->Info
                    && CheckBias(team) == 0) || item->Info == position_swap_table[team ^ 1][0])
                    && PracticeFlag == 0) {
                InfoBar(16, 0, 0);
                victim_player = item->Info;
                Fouls[team]++;
                game_status = STATUS_WAIT_FOR_FOUL;
                game_timer = 0;
                freekick_x = sprite[item->Info].xpos;
                freekick_y = sprite[item->Info].ypos;
                fouling_team = team;
                fouling_player = player;
                SetUpSoccerFever(team ^ 1, freekick_x, freekick_y);

                patience = referee_patience / 10;

                if (players_lost[team] < 7 && player != position_swap_table[team][0]) {
                    if (rand() % 100 < referee_venom || item->warnings > patience) {
                        referee_action = EXTRA_REFEREE_IS_YELLOW;
                        if (referee_patience == 0) {
                            if (rand() % 100 < referee_venom) {
                                referee_action = EXTRA_REFEREE_IS_RED;
                            }
                        }
                        scroll_target = fouling_player;
                    } else if (rand() % 7 == 0) {
                        referee_action = EXTRA_REFEREE_IS_TICK_OFF;
                        item->warnings++;
                        scroll_target = fouling_player;
                    } else {
                        item->warnings++;
                    }

                    if (referee_action != 0 && ProFoul != 0) {
                        if (team == which_way) {
                            last_line = 10000;
                        } else {
                            last_line = 0;
                        }
                        for (loop = 1; loop < 11; loop++) {
                            count = position_swap_table[team][loop];
                            if (team == which_way) {
                                if (sprite[count].ypos < last_line && sprite[count].disabled == 0) {
                                    last_line = sprite[count].ypos;
                                    last_man = count;
                                }
                            } else {
                                if (sprite[count].ypos > last_line && sprite[count].disabled == 0) {
                                    last_line = sprite[count].ypos;
                                    last_man = count;
                                }
                            }
                        }
                        if (last_man == player && sprite[35].xpos > X_SEGMENT2 && sprite[35].xpos < X_SEGMENT5) {
                            referee_action = EXTRA_REFEREE_IS_RED;
                            scroll_target = fouling_player;
                        }
                    }
                }

                sprite[32].action = EXTRA_REFEREE_IS_WHISTLING;
                sprite[32].saction = EXTRA_REFEREE_ON_PATROL;
                if (referee_action != 0) {
                    sprite[32].saction = referee_action;
                }
                sprite[32].Info = 2;
            }
        }
    }
}

/*
================
player_waiting_for_touch

The player has thrown or kicked the ball and watches it: he may not touch it again before somebody else has
================
*/
void player_waiting_for_touch(short player)
{
    PlayerLookatObject(player, 35);
    if (player_last_touch != player || game_status != STATUS_GAME_IN_PROGRESS) {
        NewAction(player, ACTION_PLAYER_RUNNING_TO_HELP);
        sprite[player].timer = 0;
    }
}

/*
================
player_spfk_wall

The player runs to his place in the wall at a free kick and stands there until it has been taken
================
*/
void player_spfk_wall(short player)
{
    spinfo *item;
    short dist;    // our name

    item = &sprite[player];

    if (game_status != STATUS_GAME_IN_PROGRESS) {
        dist = AmIThere(sprite_xpos, sprite_ypos, item->ActionX, item->ActionY, 1000);
        if (dist > 8) {
            item->dir = FindDirection256(sprite_xpos, sprite_ypos, item->ActionX, item->ActionY);
            AnimationLoop(player, 13, 1, 0);
            Movement(player, 0, 0);
        } else {
            sprite_xpos_long = (long) item->ActionX << 16;
            sprite_xpos = item->ActionX;
            sprite_ypos_long = (long) item->ActionY << 16;
            sprite_ypos = item->ActionY;
            PlayerLookatObject(player, 35);
        }
    }
    if ((ball_with_keeper != 0 || game_status == STATUS_WAIT_FOR_GOAL || ball_status != 0) && spfk_timer == 0) {
        NewAction(player, ACTION_PLAYER_TACTICAL);
    }
}

/*
================
player_taking_spfk

The player waits with a free kick at the goal while the others go ten yards away from the ball, but not for ever (safety_timer)
================
*/
void player_taking_spfk(short player)
{
    short who;
    short warning;

    warning = 0;

    safety_timer++;

    possession = team;
    sprite[35].xpos = freekick_x;
    sprite[35].ypos = freekick_y;
    zero_the_ball();
    zball = 0;

    for (who = 0; who < 32; who++) {
        if (who != player) {
            if (sprite[who].bdist <= YARD_SCALE * 10) {
                if (sprite[who].xpos >= TOUCHLINE_LEFT + 10 && sprite[who].xpos <= TOUCHLINE_RIGHT - 10
                        && sprite[who].action != ACTION_PLAYER_SPFK_WALL
                        && sprite[who].action != ACTION_PLAYER_AWAITING_FREEKICK
                        && sprite[who].action < ACTION_KEEPER_SAVE_RECOVERY
                        && sprite[who].ypos >= GOALLINE_TOP + 10 && sprite[who].ypos <= GOALLINE_BOTTOM - 10) {
                    AngleToCoords((sprite[who].bdir + 128) & 0xFF, 4, 255);

                    warning++;
                    sprite[who].targetx += MoveX;
                    sprite[who].targety -= MoveY;
                }
            }
        }
    }

    if (safety_timer < 50) {
        warning = 1;
    }

    if (warning == 0 || safety_timer > 300) {
        NewAction(player, ACTION_SPFK_WALK_BACK);
        scroll_target = 35;
    } else {
        AnimationLoop(player, 0, 1, 0);
    }
}

/*
================
player_taking_penalty

The player walks back from the ball at a penalty, and a mark wanders from post to post. After a while that chance decides, the computer shoots at
the first moment when the mark is well inside the goal.
================
*/
void player_taking_penalty(short player)
{
    static short timing;
    static short runup;
    spinfo *item;
    short dist;    // our name

    item = &sprite[player];

    sprite[35].xpos = freekick_x;
    sprite[35].ypos = freekick_y;

    if (item->Struck == 0) {
        item->Struck++;
        scroll_target = 35;
        runup = 0;

        if (sprite[35].ypos < GOALLINE_TOP) {
            sprite[35].ypos = GOALLINE_TOP + 1;
        }
        if (sprite[35].ypos > GOALLINE_BOTTOM) {
            sprite[35].ypos = GOALLINE_BOTTOM - 1;
        }
        if (sprite[35].xpos < TOUCHLINE_LEFT) {
            sprite[35].xpos = TOUCHLINE_LEFT + 1;
        }
        if (sprite[35].xpos > TOUCHLINE_RIGHT) {
            sprite[35].xpos = TOUCHLINE_RIGHT - 1;
        }
    }

    if (runup == 0) {
        item->dir = FindDirection256(sprite_xpos, sprite_ypos, freekick_x, freekick_y);
        AnimationLoop(player, 6, 1, 0);
        Movement(player, 0, 0);

        dist = FindDistance(sprite_xpos, sprite_ypos, sprite[35].xpos, sprite[35].ypos);
        if (dist > 16) {
            runup = 1;
        }

        sprite[36].xpos = CENTRELINE_X;
        if (freekick_y < CENTRELINE_Y) {
            sprite[36].ypos = GOALLINE_TOP + 90;
        } else {
            sprite[36].ypos = GOALLINE_BOTTOM - 90;
        }
        sprite[36].frame = 12;
        sprite[36].dir = 0;
        timing = rand() % 100 + 100;

        return;
    }

    runup++;

    safety_timer++;

    if (all_in_position != 0 && safety_timer < 1000) {
        return;
    }

    PenaltyMarker();

    scroll_target = 36;

    sprite[36].frame = 12;

    if (runup >= timing) {
        if (sprite[36].xpos > GOALPOST_LEFT + 36 && sprite[36].xpos < GOALPOST_RIGHT - 36) {
            sprite[36].frame = 12;
            NewAction(player, ACTION_PEN_TAKING);
            penalty_timer = 75;
            item->Info = rand() % 20;
        }
    }
}

/*
================
player_awaiting_penalty

Empty
================
*/
void player_awaiting_penalty(short player)
{
}

/*
================
player_awaiting_corner

The player stands five yards beside the corner, to be passed to
================
*/
void player_awaiting_corner(short player)
{
    spinfo *item;
    short dir;    // our name
    short dist;    // our name

    item = &sprite[player];

    if (game_status != STATUS_GAME_IN_PROGRESS) {
        dir = FindDirection256(corner_x, corner_y, CENTRELINE_X, CENTRELINE_Y);

        AngleToCoords(dir, YARD_SCALE * 5, 256);

        item->targetx = corner_x + MoveX;
        item->targety = corner_y - MoveY;

        dist = AmIThere(sprite_xpos, sprite_ypos, item->targetx, item->targety, 1000);
        if (dist > 8) {
            item->dir = FindDirection256(sprite_xpos, sprite_ypos, item->targetx, item->targety);
            AnimationLoop(player, 13, 1, 0);
            Movement(player, 0, 0);
            return;
        }
        AnimationLoop(player, 0, 1, 0);
        return;
    }
    NewAction(player, ACTION_PLAYER_STANDING);
}

/*
================
player_milling

The player stands about
================
*/
void player_milling(short player)
{
    AnimationLoop(player, 0, 1, 0);
}

/*
================
player_picking_up_ball

Empty
================
*/
void player_picking_up_ball(short player)
{
}

/*
================
player_dropping_ball

Empty
================
*/
void player_dropping_ball(short player)
{
}

/*
================
player_celebration

The player who has scored celebrates in one of 16 ways (Info). For most of them he runs to a certain place first. Somebody with a pad can end it
with a button, but has to let go of the button that he scored with before.
================
*/
void player_celebration(short player)
{
    short button;
    spinfo *item;

    button = CheckFireButton(team);

    item = &sprite[player];

    if (InputType[team] != 0) {
        if (button == 0 && item->Hit == 0) {
            item->Hit = 1;
        }
        if (button != 0 && item->Hit == 1) {
            item->Hit = 2;
        }
        if (button == 0 && item->Hit == 2) {
            ClearCelebration();
            return;
        }
    }

    switch (item->Info) {
    case 1:
        Movement(player, 0, 0);
        if (Animation(player, 157, 1, ACTION_PLAYER_TACTICAL) == 0) {
            celebrating = 0;
        }
        break;

    case 3:
        if (item->Struck != 0) {
            Movement(player, 0, 0);
            if (Animation(player, 159, 1, ACTION_PLAYER_TACTICAL) == 0) {
                celebrating = 0;
                NewAction(player, ACTION_PLAYER_TACTICAL);
            }
        } else {
            if (sprite_xpos > CENTRELINE_X && sprite_ypos < CENTRELINE_Y) {
                item->targetx = GOALPOST_RIGHT + 300;
                item->targety = GOALLINE_TOP + 64;
            } else if (sprite_xpos < CENTRELINE_X && sprite_ypos < CENTRELINE_Y) {
                item->targetx = GOALPOST_LEFT - 300;
                item->targety = GOALLINE_TOP + 64;
            } else if (sprite_xpos < CENTRELINE_X && sprite_xpos > CENTRELINE_Y) {
                // BUG: never true, because it asks for sprite_xpos twice, and CENTRELINE_X is smaller than CENTRELINE_Y.
                // In the lower half he always runs to the left.
                item->targety = GOALLINE_BOTTOM - 64;
                item->targetx = GOALPOST_RIGHT + 300;
            } else {
                item->targety = GOALLINE_BOTTOM - 64;
                item->targetx = GOALPOST_LEFT - 300;
            }

            if (AmIThere(sprite_xpos, sprite_ypos, item->targetx, item->targety, 1000) != 0) {
                item->dir = FindDirection256(sprite_xpos, sprite_ypos, item->targetx, item->targety);
                AnimationLoop(player, 13, 1, 0);
                Movement(player, 0, 0);
            } else {
                item->Struck = 1;
            }
        }
        break;

    case 5:
        if (item->Struck != 0) {
            Movement(player, 0, 0);
            if (Animation(player, 153, 1, ACTION_PLAYER_TACTICAL) == 0) {
                celebrating = 0;
                NewAction(player, ACTION_PLAYER_TACTICAL);
            }
        } else {
            if (sprite_xpos > CENTRELINE_X && sprite_ypos < CENTRELINE_Y) {
                item->targetx = TOUCHLINE_RIGHT;
                item->targety = GOALLINE_TOP + 12;
            } else if (sprite_xpos < CENTRELINE_X && sprite_ypos < CENTRELINE_Y) {
                item->targetx = TOUCHLINE_LEFT;
                item->targety = GOALLINE_TOP - 12;
            } else if (sprite_xpos < CENTRELINE_X && sprite_xpos > CENTRELINE_Y) {
                // BUG: never true, as in case 3
                item->targety = GOALLINE_BOTTOM + 12;
                item->targetx = TOUCHLINE_RIGHT;
            } else {
                item->targety = GOALLINE_BOTTOM - 12;
                item->targetx = TOUCHLINE_LEFT;
            }
            if (AmIThere(sprite_xpos, sprite_ypos, item->targetx, item->targety, 1000) != 0) {
                item->dir = FindDirection256(sprite_xpos, sprite_ypos, item->targetx, item->targety);
                AnimationLoop(player, 13, 1, 0);
                Movement(player, 0, 0);
            } else {
                item->Struck = 1;
            }
        }
        break;

    case 9:
        if (item->Struck != 0) {
            Movement(player, 0, 0);
            if (Animation(player, 161, 1, ACTION_PLAYER_TACTICAL) == 0) {
                celebrating = 0;
                NewAction(player, ACTION_PLAYER_TACTICAL);
            }
        } else {
            if (sprite_xpos > CENTRELINE_X && sprite_ypos < CENTRELINE_Y) {
                item->targetx = TOUCHLINE_RIGHT - 150;
                item->targety = GOALLINE_TOP + 12;
            } else if (sprite_xpos < CENTRELINE_X && sprite_ypos < CENTRELINE_Y) {
                item->targetx = TOUCHLINE_LEFT + 150;
                item->targety = GOALLINE_TOP - 12;
            } else if (sprite_xpos < CENTRELINE_X && sprite_xpos > CENTRELINE_Y) {
                // BUG: never true, as in case 3
                item->targety = GOALLINE_BOTTOM + 12;
                item->targetx = TOUCHLINE_RIGHT - 150;
            } else {
                item->targety = GOALLINE_BOTTOM - 12;
                item->targetx = TOUCHLINE_LEFT + 150;
            }
            if (AmIThere(sprite_xpos, sprite_ypos, item->targetx, item->targety, 1000) != 0) {
                item->dir = FindDirection256(sprite_xpos, sprite_ypos, item->targetx, item->targety);
                AnimationLoop(player, 13, 1, 0);
                Movement(player, 0, 0);
            } else {
                item->Struck = 1;
            }
        }
        break;

    case 7:
        Movement(player, 0, 0);
        if (Animation(player, 155, 1, ACTION_PLAYER_TACTICAL) == 0) {
            celebrating = 0;
            NewAction(player, ACTION_PLAYER_TACTICAL);
        }
        break;

    case 2:
        if (item->Struck != 0) {
            Movement(player, 0, 0);
            if (Animation(player, 158, 1, ACTION_PLAYER_TACTICAL) == 0) {
                celebrating = 0;
                NewAction(player, ACTION_PLAYER_TACTICAL);
            }
        } else {
            if (sprite_xpos > CENTRELINE_X && sprite_ypos < CENTRELINE_Y) {
                item->targetx = GOALPOST_RIGHT + 200;
                item->targety = GOALLINE_TOP + 264;
            } else if (sprite_xpos < CENTRELINE_X && sprite_ypos < CENTRELINE_Y) {
                item->targetx = GOALPOST_LEFT - 200;
                item->targety = GOALLINE_TOP + 264;
            } else if (sprite_xpos < CENTRELINE_X && sprite_xpos > CENTRELINE_Y) {
                // BUG: never true, as in case 3
                item->targety = GOALLINE_BOTTOM - 264;
                item->targetx = GOALPOST_RIGHT + 200;
            } else {
                item->targety = GOALLINE_BOTTOM - 264;
                item->targetx = GOALPOST_LEFT - 200;
            }
            if (AmIThere(sprite_xpos, sprite_ypos, item->targetx, item->targety, 1000) != 0) {
                item->dir = FindDirection256(sprite_xpos, sprite_ypos, item->targetx, item->targety);
                AnimationLoop(player, 13, 1, 0);
                Movement(player, 0, 0);
            } else {
                item->Struck = 1;
            }
        }
        break;

    case 4:
        Movement(player, 0, 0);
        if (Animation(player, 152, 1, ACTION_PLAYER_TACTICAL) == 0) {
            celebrating = 0;
            NewAction(player, ACTION_PLAYER_TACTICAL);
        }
        break;

    case 8:
        Movement(player, 0, 0);
        if (Animation(player, 156, 1, ACTION_PLAYER_TACTICAL) == 0) {
            celebrating = 0;
            NewAction(player, ACTION_PLAYER_TACTICAL);
        }
        break;

    case 6:
        Movement(player, 0, 0);
        if (Animation(player, 154, 1, ACTION_PLAYER_TACTICAL) == 0) {
            celebrating = 0;
            NewAction(player, ACTION_PLAYER_TACTICAL);
        }
        break;

    case 10:
        if (item->Struck != 0) {
            Movement(player, 0, 0);
            if (Animation(player, 162, 1, ACTION_PLAYER_TACTICAL) == 0) {
                celebrating = 0;
                NewAction(player, ACTION_PLAYER_TACTICAL);
            }
        } else {
            if (sprite_xpos > CENTRELINE_X && sprite_ypos < CENTRELINE_Y) {
                item->targetx = GOALPOST_RIGHT + 300;
                item->targety = GOALLINE_TOP + 64;
            } else if (sprite_xpos < CENTRELINE_X && sprite_ypos < CENTRELINE_Y) {
                item->targetx = GOALPOST_LEFT - 300;
                item->targety = GOALLINE_TOP + 64;
            } else if (sprite_xpos < CENTRELINE_X && sprite_xpos > CENTRELINE_Y) {
                // BUG: never true, as in case 3
                item->targety = GOALLINE_BOTTOM - 64;
                item->targetx = GOALPOST_RIGHT + 300;
            } else {
                item->targety = GOALLINE_BOTTOM - 64;
                item->targetx = GOALPOST_LEFT - 300;
            }
            if (AmIThere(sprite_xpos, sprite_ypos, item->targetx, item->targety, 1000) != 0) {
                item->dir = FindDirection256(sprite_xpos, sprite_ypos, item->targetx, item->targety);
                AnimationLoop(player, 13, 1, 0);
                Movement(player, 0, 0);
            } else {
                item->Struck = 1;
            }
        }
        break;

    case 11:
        if (item->Struck != 0) {
            Movement(player, 0, 0);
            if (Animation(player, 329, 1, ACTION_PLAYER_TACTICAL) == 0) {
                celebrating = 0;
                NewAction(player, ACTION_PLAYER_TACTICAL);
            }
        } else {
            if (sprite_xpos > CENTRELINE_X && sprite_ypos < CENTRELINE_Y) {
                item->targetx = TOUCHLINE_RIGHT - 400;
                item->targety = GOALLINE_TOP + 12;
            } else if (sprite_xpos < CENTRELINE_X && sprite_ypos < CENTRELINE_Y) {
                item->targetx = TOUCHLINE_LEFT + 400;
                item->targety = GOALLINE_TOP - 12;
            } else if (sprite_xpos < CENTRELINE_X && sprite_xpos > CENTRELINE_Y) {
                // BUG: never true, as in case 3
                item->targety = GOALLINE_BOTTOM + 12;
                item->targetx = TOUCHLINE_RIGHT - 400;
            } else {
                item->targety = GOALLINE_BOTTOM - 12;
                item->targetx = TOUCHLINE_LEFT + 400;
            }
            if (AmIThere(sprite_xpos, sprite_ypos, item->targetx, item->targety, 1000) != 0) {
                item->dir = FindDirection256(sprite_xpos, sprite_ypos, item->targetx, item->targety);
                AnimationLoop(player, 13, 1, 0);
                Movement(player, 0, 0);
            } else {
                item->Struck = 1;
            }
        }
        break;

    case 12:
        if (item->Struck != 0) {
            Movement(player, 0, 0);
            if (Animation(player, 330, 1, ACTION_PLAYER_TACTICAL) == 0) {
                celebrating = 0;
                NewAction(player, ACTION_PLAYER_TACTICAL);
            }
        } else {
            if (sprite_xpos > CENTRELINE_X && sprite_ypos < CENTRELINE_Y) {
                item->targetx = TOUCHLINE_RIGHT;
                item->targety = CENTRELINE_Y - 64;
            } else if (sprite_xpos < CENTRELINE_X && sprite_ypos < CENTRELINE_Y) {
                item->targetx = TOUCHLINE_LEFT;
                item->targety = CENTRELINE_Y - 64;
            } else if (sprite_xpos < CENTRELINE_X && sprite_xpos > CENTRELINE_Y) {
                // BUG: never true, as in case 3
                item->targety = CENTRELINE_Y + 64;
                item->targetx = TOUCHLINE_RIGHT;
            } else {
                item->targety = CENTRELINE_Y + 64;
                item->targetx = TOUCHLINE_LEFT;
            }
            if (AmIThere(sprite_xpos, sprite_ypos, item->targetx, item->targety, 1000) != 0) {
                item->dir = FindDirection256(sprite_xpos, sprite_ypos, item->targetx, item->targety);
                AnimationLoop(player, 13, 1, 0);
                Movement(player, 0, 0);
            } else {
                item->Struck = 1;
            }
        }
        break;

    case 13:
        if (item->Struck != 0) {
            Movement(player, 0, 0);
            if (Animation(player, 348, 1, ACTION_PLAYER_TACTICAL) == 0) {
                celebrating = 0;
                NewAction(player, ACTION_PLAYER_TACTICAL);
            }
        } else {
            if (sprite_xpos > CENTRELINE_X && sprite_ypos < CENTRELINE_Y) {
                item->targetx = GOALPOST_RIGHT + 64;
                item->targety = GOALLINE_TOP + 100;
            } else if (sprite_xpos < CENTRELINE_X && sprite_ypos < CENTRELINE_Y) {
                item->targetx = GOALPOST_LEFT - 64;
                item->targety = GOALLINE_TOP + 100;
            } else if (sprite_xpos < CENTRELINE_X && sprite_xpos > CENTRELINE_Y) {
                // BUG: never true, as in case 3
                item->targety = GOALLINE_BOTTOM - 100;
                item->targetx = GOALPOST_RIGHT + 64;
            } else {
                item->targety = GOALLINE_BOTTOM - 100;
                item->targetx = GOALPOST_LEFT - 64;
            }
            if (AmIThere(sprite_xpos, sprite_ypos, item->targetx, item->targety, 1000) != 0) {
                item->dir = FindDirection256(sprite_xpos, sprite_ypos, item->targetx, item->targety);
                AnimationLoop(player, 13, 1, 0);
                Movement(player, 0, 0);
            } else {
                item->Struck = 1;
            }
        }
        break;

    case 15:
        Movement(player, 0, 0);
        if (Animation(player, 349, 1, ACTION_PLAYER_TACTICAL) == 0) {
            celebrating = 0;
            NewAction(player, ACTION_PLAYER_TACTICAL);
        }
        break;

    case 16:
        if (item->Struck != 0) {
            Movement(player, 0, 0);
            if (Animation(player, 350, 1, ACTION_PLAYER_TACTICAL) == 0) {
                celebrating = 0;
                NewAction(player, ACTION_PLAYER_TACTICAL);
            }
        } else {
            if (sprite_xpos > CENTRELINE_X && sprite_ypos < CENTRELINE_Y) {
                item->targetx = TOUCHLINE_RIGHT;
                item->targety = sprite_ypos;
            } else if (sprite_xpos < CENTRELINE_X && sprite_ypos < CENTRELINE_Y) {
                item->targetx = TOUCHLINE_LEFT;
                item->targety = sprite_ypos;
            } else if (sprite_xpos < CENTRELINE_X && sprite_xpos > CENTRELINE_Y) {
                // BUG: never true, as in case 3
                item->targety = sprite_ypos;
                item->targetx = TOUCHLINE_RIGHT;
            } else {
                item->targety = sprite_ypos;
                item->targetx = TOUCHLINE_LEFT;
            }
            if (AmIThere(sprite_xpos, sprite_ypos, item->targetx, item->targety, 1000) != 0) {
                item->dir = FindDirection256(sprite_xpos, sprite_ypos, item->targetx, item->targety);
                AnimationLoop(player, 13, 1, 0);
                Movement(player, 0, 0);
            } else {
                item->Struck = 1;
            }
        }
        break;

    case 14:
        if (item->Struck != 0) {
            Movement(player, 0, 0);
            if (Animation(player, 351, 1, ACTION_PLAYER_TACTICAL) == 0) {
                celebrating = 0;
                NewAction(player, ACTION_PLAYER_TACTICAL);
            }
        } else {
            if (sprite_xpos > CENTRELINE_X && sprite_ypos < CENTRELINE_Y) {
                item->targetx = GOALPOST_RIGHT + 128;
                item->targety = GOALLINE_TOP;
            } else if (sprite_xpos < CENTRELINE_X && sprite_ypos < CENTRELINE_Y) {
                item->targetx = GOALPOST_LEFT - 128;
                item->targety = GOALLINE_TOP;
            } else if (sprite_xpos < CENTRELINE_X && sprite_xpos > CENTRELINE_Y) {
                // BUG: never true, as in case 3
                item->targety = GOALLINE_BOTTOM;
                item->targetx = GOALPOST_RIGHT + 128;
            } else {
                item->targety = GOALLINE_BOTTOM;
                item->targetx = GOALPOST_LEFT - 128;
            }

            if (AmIThere(sprite_xpos, sprite_ypos, item->targetx, item->targety, 1000) != 0) {
                item->dir = FindDirection256(sprite_xpos, sprite_ypos, item->targetx, item->targety);
                AnimationLoop(player, 13, 1, 0);
                Movement(player, 0, 0);
            } else {
                item->Struck = 1;
            }
        }
        break;
    }

    if (item->action == ACTION_PLAYER_TACTICAL && game_status == STATUS_ALL_LEAVE_PITCH) {
        NewAction(player, ACTION_PLAYER_LEAVING);
    }
}

/*
================
player_run_to_scorer

The player runs to the one who has scored and celebrates with him
================
*/
void player_run_to_scorer(short player)
{
    if (celebrating == 0) {
        NewAction(player, ACTION_PLAYER_TACTICAL);
        return;
    }
    if (FindDistance(sprite_xpos, sprite_ypos, sprite[goal_scorer].xpos, sprite[goal_scorer].ypos) >= rand() % 64 + 32
            && sprite[player].Info == 0) {
        sprite[player].dir = FindDirection256(sprite_xpos, sprite_ypos, sprite[goal_scorer].xpos, sprite[goal_scorer].ypos);
        AnimationLoop(player, 13, 1, 0);
        Movement(player, 0, 0);
        return;
    }
    sprite[player].Info = 1;

    sprite[player].dir = FindDirection256(sprite_xpos, sprite_ypos, sprite[goal_scorer].xpos, sprite[goal_scorer].ypos);

    Movement(player, 0, 0);
    if (Animation(player, 157, 1, ACTION_PLAYER_TACTICAL) == 0) {
        if (celebrating != 0) {
            if (sprite[goal_scorer].Info >= 14 && sprite[goal_scorer].Info < 16) {
                NewAction(player, ACTION_PLAYER_CELEBRATION);
                sprite[player].Info = sprite[goal_scorer].Info;
            }
        }
    }
}

/*
================
spfk_taking

A player of the computer aims and takes a free kick at the goal: past the wall on one side and with a bend, or as a short pass to pass_to
================
*/
void spfk_taking(short player)
{
    static short kickx = 0;
    static short kickz = 0;
    static long angle;
    static short power;
    short temp;
    spinfo *item;

    item = &sprite[player];

    if (InputType[team] != 0 && item->Struck == 0) {
        controlled_player[team] = player;
        ClrRun(team, player, -1);
        ClrHelpRun(team, -1, -1);
    }

    if (item->zpos == 0) {
        if (item->timer == 0) {
            if (rand() % 10 == 0) {
                item->Info = 0;
            } else {
                temp = rand() % 10;

                if (temp < 2) {
                    kickx = 0;
                } else if (temp < 4) {
                    kickx = 60;
                } else if (temp < 6) {
                    kickx = -60;
                } else if (temp < 8) {
                    kickx = rand() % 60;
                } else {
                    kickx = -rand() % 60;
                }
                kickz = rand() % 64;
                item->Info = sprite[player].Shooting / 2 + 64;
            }
        }

        item->timer++;
        power++;
        if (item->timer >= item->Info) {
            item->zpos = 1;
            if (team == which_way) {
                angle = FindDirection256(sprite_xpos, sprite_ypos, CENTRELINE_X, GOALLINE_BOTTOM);
                angle += kickx / 5;
                angle &= 0xFF;
                spfkdir = 128;
                if (kickx < 0) {
                    item->ATdir = 192;
                    if (kickz > 32) {
                        item->ATdir = 160;
                    }
                } else {
                    item->ATdir = 64;
                    if (kickz > 32) {
                        item->ATdir = 96;
                    }
                }
            } else {
                angle = FindDirection256(sprite_xpos, sprite_ypos, CENTRELINE_X, GOALLINE_TOP);
                angle -= kickx / 5;
                angle &= 0xFF;
                spfkdir = 0;
                if (kickx < 0) {
                    item->ATdir = 192;
                    if (kickz > 32) {
                        item->ATdir = 224;
                    }
                } else {
                    item->ATdir = 64;
                    if (kickz > 32) {
                        item->ATdir = 32;
                    }
                }
            }
        }
    } else {
        if (item->Struck == 0) {
            ball_with_keeper = 0;
        }
        clear_offside_flags();

        item->dir = FindDirection256(sprite_xpos, sprite_ypos, sprite[35].xpos, sprite[35].ypos);

        if (Animation(player, 75, 1, ACTION_PLAYER_TACTICAL) == 0) {
            return;
        }
        if (item->MotionFrame >= 24 && item->Struck == 0) {
            if (power < 24) {
                WeakPassKick(FindDirection256(sprite_xpos, sprite_ypos, sprite[pass_to].xpos, sprite[pass_to].ypos), player);
                sprite[player].ktimer = 1;
                NewAction(pass_to, ACTION_PLAYER_RECEIVING);

                IngameSFX(2, -1);

                spfk_timer = 30;
                item->Struck = 1;
                PlayBall();
                possession = team;
                set_offside_flags(player);
                item->kicked = 16;
                player_last_touch = player;
                last_team[team] = player;
                kickx = 0;
                power = 0;
                kickz = 0;
            } else {
                player_last_kick = 0;
                power = 128;

                AngleToCoords(angle, 0xD0000, 256);
                xvball = MoveX;
                yvball = -MoveY;
                zvball = (kickz * 1024 + 0xB000) * 10;

                lastkick = player;
                item->Struck = 1;

                spfk_timer = 30;

                item->ATtimer = abs(kickx) / 5;

                PlayBall();
                possession = team;
                set_offside_flags(player);
                item->ktimer = 32;
                player_last_touch = player;
                last_team[team] = player;
                kickx = 0;
                power = 0;
                kickz = 0;
                LogAttempt(player, 40);
                LogBackpass(player);
                find_ball_dir();
                IngameSFX(3, -1);
            }
        } else if (item->Struck == 0) {
            MovementWithDirection(player, 125, item->bdir, 1);
        } else if (item->ktimer != 0) {
            if (player_last_touch == player) {
                SPFKAftertouch(player);
            }
        } else if (item->ATtimer >= 0) {
            if (player_last_touch == player) {
                SPFKAftertouch(player);
            }
        }
    }
}

/*
================
fk_taking

A player of the computer takes a free kick far from the goal: a short pass to pass_to when he passes well or the goal is near, else high and far
forward
================
*/
void fk_taking(short player)
{
    static short kickx = 0;
    static short kickz = 0;
    static long angle;
    static long power;
    short where;
    spinfo *item;
    short dist;    // our name

    item = &sprite[player];

    if (InputType[team] != 0 && item->Struck == 0) {
        controlled_player[team] = player;
        ClrRun(team, player, -1);
        ClrHelpRun(team, -1, -1);
    }

    if (item->zpos == 0) {
        if (item->timer == 0) {
            if (which_way == team) {
                where = GOALLINE_BOTTOM;
            } else {
                where = GOALLINE_TOP;
            }
            dist = FindDistance(sprite_xpos, sprite_ypos, CENTRELINE_X, where);

            if (dist < YARD_SCALE * 50) {
                item->Info = 0;
            } else if (rand() % 100 < item->Passing) {
                item->Info = 0;
            } else {
                item->Info = rand() % 96 + 32;
            }
        }

        item->timer++;
        power += 2;
        kickz += 2;
        if (item->timer >= item->Info) {
            item->zpos = 1;
            if (team == which_way) {
                angle = FindDirection256(sprite_xpos, sprite_ypos, CENTRELINE_X, GOALLINE_BOTTOM);
                angle += kickx / 5;
                angle &= 0xFF;
            } else {
                angle = FindDirection256(sprite_xpos, sprite_ypos, CENTRELINE_X, GOALLINE_TOP);
                angle -= kickx / 5;
                angle &= 0xFF;
            }
        }
    } else {
        if (item->Struck == 0) {
            ball_with_keeper = 0;
        }
        clear_offside_flags();

        item->dir = FindDirection256(sprite_xpos, sprite_ypos, sprite[35].xpos, sprite[35].ypos);

        if (Animation(player, 75, item->Struck + 1, ACTION_PLAYER_STANDING) == 0) {
            return;
        }
        if (item->MotionFrame >= 24 && item->Struck == 0) {
            indirect = player;
            if (power < 24) {
                WeakPassKick(FindDirection256(sprite_xpos, sprite_ypos, sprite[pass_to].xpos, sprite[pass_to].ypos), player);
                sprite[player].ktimer = 1;
                NewAction(pass_to, ACTION_PLAYER_RECEIVING);

                IngameSFX(2, -1);
                item->Struck = 1;
                PlayBall();
                possession = team;
                set_offside_flags(player);
                item->kicked = 16;
                player_last_touch = player;
                last_team[team] = player;
                kickx = 0;
                power = 0;
                kickz = 0;
            } else {
                player_last_kick = 0;
                power = item->timer * 2048 + 0x80000;

                AngleToCoords(angle, power, 256);
                xvball = MoveX;
                yvball = -MoveY;
                zvball = (kickz * 640 + 0x18000) * 10;

                lastkick = player;
                item->Struck = 1;

                freekick_timer = 30;
                PlayBall();

                set_offside_flags(player);
                item->ktimer = 16;
                player_last_touch = player;
                last_team[team] = player;
                kickx = 0;
                kickz = 0;
                find_ball_dir();
                IngameSFX(3, -1);
            }
        } else if (item->ktimer != 0) {
            if (InputType[team] != 0) {
                Aftertouch(player);
            }
        } else if (item->Struck == 0) {
            MovementWithDirection(player, 125, item->bdir, 1);
        }
    }
}

/*
================
player_dribble_shot

The player shoots while he runs with the ball. Afterwards the pad can still bend its flight (Aftertouch).
================
*/
void player_dribble_shot(short player)
{
    long temp;

    if (Animation(player, 70, 2, ACTION_PLAYER_RUNNING_TO_BALL) == 0) {
        return;
    }

    Movement(player, 0, 0);

    if (sprite[player].MotionFrame < 8) {
        if (sprite[player].bdist > 18 && AngleCheck(sprite[player].dir, ball_dir, 16) >= 0) {
            temp = xvball / 16;
            xvball -= temp;
            temp = yvball / 16;
            yvball -= temp;
        } else if (player_last_touch == player) {
            CentreBall(player, 6);
        }
    } else if (sprite[player].Struck == 0 && player_last_touch == player && sprite[player].bdist < 18) {
        Shot(player);
    } else if (player_last_touch == player && sprite[player].Struck != 0) {
        Aftertouch(player);
    } else {
        sprite[player].ATtimer = 0;
    }
}

/*
================
player_running_shot

Empty
================
*/
void player_running_shot(short player)
{
}

/*
================
player_running_pass

Empty
================
*/
void player_running_pass(short player)
{
}

/*
================
player_volleying

Empty
================
*/
void player_volleying(short player)
{
}

/*
================
player_run_volley

Empty
================
*/
void player_run_volley(short player)
{
}

/*
================
player_sprint_volley

Empty
================
*/
void player_sprint_volley(short player)
{
}

/*
================
player_cushion_heading

Empty
================
*/
void player_cushion_heading(short player)
{
}

/*
================
player_layoff

Empty
================
*/
void player_layoff(short player)
{
}

/*
================
player_hook_tackle

Empty
================
*/
void player_hook_tackle(short player)
{
}

/*
================
player_hooked_ball

Empty
================
*/
void player_hooked_ball(short player)
{
}

/*
================
player_pull_shirt

Empty
================
*/
void player_pull_shirt(short player)
{
}

/*
================
player_stumble

The player stumbles but doesn't fall. The stronger he is, the sooner he runs after the ball again.
================
*/
void player_stumble(short player)
{
    short temp;
    spinfo *item;

    item = &sprite[player];

    Animation(player, 116, 1, ACTION_PLAYER_RUNNING_TO_BALL);
    Movement(player, 0, 0);

    temp = 110 - item->Power;
    if (temp <= 0) {
        temp = 1;
    }

    if (rand() % temp == 0 || item->MotionFrame >= 16) {
        NewAction(player, ACTION_PLAYER_RUNNING_TO_BALL);
    }
}

/*
================
player_dribble_turn1r

Empty
================
*/
void player_dribble_turn1r(short player)
{
}

/*
================
player_dribble_turn2r

Empty
================
*/
void player_dribble_turn2r(short player)
{
}

/*
================
player_dribble_turn3r

Empty
================
*/
void player_dribble_turn3r(short player)
{
}

/*
================
player_dribble_turn4

Empty
================
*/
void player_dribble_turn4(short player)
{
}

/*
================
player_dribble_turn1l

Empty
================
*/
void player_dribble_turn1l(short player)
{
}

/*
================
player_dribble_turn2l

Empty
================
*/
void player_dribble_turn2l(short player)
{
}

/*
================
player_dribble_turn3l

Empty
================
*/
void player_dribble_turn3l(short player)
{
}

/*
================
player_chipped

The player lifts the ball: over the goalkeeper when the goal is nearer than 18 yards, else high and far
================
*/
void player_chipped(short player)
{
    short where;
    long temp;

    if (team == which_way) {
        where = GOALLINE_BOTTOM;
    } else {
        where = GOALLINE_TOP;
    }

    if (Animation(player, 75, 1, ACTION_PLAYER_RUNNING_TO_BALL) == 0) {
        return;
    }

    Movement(player, 0, 0);

    if (sprite[player].MotionFrame < 24) {
        if (sprite[player].bdist > 18 && AngleCheck(sprite[player].dir, ball_dir, 16) >= 0) {
            temp = xvball / 16;
            xvball -= temp;
            temp = yvball / 16;
            yvball -= temp;
        } else if (player_last_touch == player) {
            CentreBall(player, 6);
        }
    } else if (sprite[player].MotionFrame == 24 && player_last_touch == player) {
        sprite[player].ktimer = 16;
        if (FindDistance(xball, yball, CENTRELINE_X, where) < YARD_SCALE * 18) {
            DinkKick(sprite[player].dir, player);
        } else {
            ChipKick(sprite[player].dir, player);
        }
        set_offside_flags(player);
        LogAttempt(player, 35);
        LogBackpass(player);
    }
}

/*
================
player_preparing_penalty

Before a penalty all but its taker and the goalkeepers leave the penalty area and go ten yards away from the ball. Then the taker walks to the ball,
and the goalkeeper looks at it.
================
*/
void player_preparing_penalty(short player)
{
    short who;
    short warning;
    short runup;
    short dir;    // our name

    warning = 0;

    for (who = 0; who < 32; who++) {
        if (who != player && who != position_swap_table[0][0] && who != position_swap_table[1][0] && sprite[who].disabled == 0) {
            if (sprite[who].ypos <= PENALTY_AREA_TOP || sprite[who].ypos >= PENALTY_AREA_BOTTOM
                    || sprite[who].targety <= PENALTY_AREA_TOP || sprite[who].targety >= PENALTY_AREA_BOTTOM
                    || sprite[who].bdist <= YARD_SCALE * 10) {
                if (sprite[who].xpos >= TOUCHLINE_LEFT && sprite[who].xpos <= TOUCHLINE_RIGHT) {
                    if (team == which_way) {
                        if (sprite[position_swap_table[team ^ 1][0]].ypos < GOALLINE_BOTTOM - 20) {
                            return;
                        }
                    } else {
                        if (sprite[position_swap_table[team ^ 1][0]].ypos > GOALLINE_TOP + 20) {
                            return;
                        }
                    }

                    warning++;
                    if (sprite[35].ypos < CENTRELINE_Y) {
                        sprite[who].targety = PENALTY_SPOT_TOP + 20 + YARD_SCALE * 10;
                    } else {
                        sprite[who].targety = PENALTY_SPOT_BOTTOM - 20 - YARD_SCALE * 10;
                    }
                }
            }
        }
    }

    if (warning == 0) {
        if (sprite[35].ypos < CENTRELINE_Y) {
            runup = 16;
        } else {
            runup = -16;
        }

        if (AmIThere(sprite_xpos, sprite_ypos, freekick_x, runup + freekick_y, 1000) != 0) {
            sprite[player].dir = FindDirection256(sprite_xpos, sprite_ypos, freekick_x, runup + freekick_y);
            AnimationLoop(player, 11, 1, 0);
            Movement(player, 0, 0);
        } else {
            sprite[player].dir = FindDirection256(sprite_xpos, sprite_ypos, freekick_x, freekick_y);
            NewAction(player, ACTION_PLAYER_TAKING_PENALTY);
            IngameSFX(32, team ^ 1);

            if (player < 16) {
                dir = FindDirection256(sprite[position_swap_table[1][0]].xpos, sprite[position_swap_table[1][0]].ypos,
                        sprite[35].xpos, sprite[35].ypos);
                LookInDirection(position_swap_table[1][0], dir);
            } else {
                dir = FindDirection256(sprite[position_swap_table[0][0]].xpos, sprite[position_swap_table[0][0]].ypos,
                        sprite[35].xpos, sprite[35].ypos);
                LookInDirection(position_swap_table[0][0], dir);
            }
        }
    }
}

/*
================
pen_taking

The player takes the penalty: at the mark, or, when a button is held, softly over the goalkeeper or sideways to a team mate. The computer does that
sometimes.
================
*/
void pen_taking(short player)
{
    long angle;
    short height;
    short button;
    short dir;
    spinfo *item;

    button = CheckFireButton(team);
    dir = FakeJoystick(team);

    item = &sprite[player];

    clear_offside_flags();

    item->dir = FindDirection256(sprite_xpos, sprite_ypos, xball, yball);

    if (Animation(player, 74, 3, ACTION_PLAYER_WAITING_FOR_TOUCH) == 0) {
        return;
    }

    if (item->MotionFrame >= 26 && ball_with_keeper == 0 && item->Struck == 0) {
        if (InputType[team] == 0) {
            button = 0;
            dir = 0;
            if (item->Info < 10) {
                if (rand() % 400 < item->Shooting) {
                    button = 1;
                }
            }
        }

        item->Struck = 1;

        height = item->Info;

        shot_destx = sprite[36].xpos;
        shot_desty = sprite[36].ypos;

        angle = FindDirection256(sprite[35].xpos, sprite[35].ypos, sprite[36].xpos, sprite[36].ypos);

        if (height < 20 && button != 0) {
            if (dir == 32 || dir == 64 || dir == 96) {
                PenaltySquare(dir, player);
                pass_to = FindNearestToPoint(sprite_xpos + 100, sprite_ypos, player);
                if (pass_to >= 0) {
                    NewAction(pass_to, ACTION_PLAYER_RECEIVING);
                }
            } else if (dir == 160 || dir == 192 || dir == 224) {
                PenaltySquare(dir, player);
                pass_to = FindNearestToPoint(sprite_xpos - 100, sprite_ypos, player);
                if (pass_to >= 0) {
                    NewAction(pass_to, ACTION_PLAYER_RECEIVING);
                }
            } else {
                PenaltyDinkKick(angle, player);
            }
        } else {
            PowerStandardKick(angle, player, height);
            zvball = height * 40960 + 0x8000;
        }

        penalty_timer = 75;
        PlayBall();

        LogAttempt(player, 20);
        LogBackpass(player);

        clear_offside_flags();
        set_offside_flags(player);
        item->ktimer = 16;
        ball_kicked = 16;
        player_last_touch = player;
        last_team[team] = player;

        player_that_shot = player;

        item->Shots++;
    } else if (item->Struck == 0) {
        MovementWithDirection(player, 70, item->bdir, 1);
    }
}

/*
================
player_corner_defend

The player runs to his place in front of his goal at a corner, and leaves it when the ball comes near or after a while
================
*/
void player_corner_defend(short player)
{
    spinfo *item;
    short dist;    // our name

    item = &sprite[player];

    if (game_status != STATUS_GAME_IN_PROGRESS) {
        dist = AmIThere(sprite_xpos, sprite_ypos, item->ActionX, item->ActionY, 1000);
        if (dist > 8) {
            item->dir = FindDirection256(sprite_xpos, sprite_ypos, item->ActionX, item->ActionY);
            AnimationLoop(player, 13, 1, 0);
            Movement(player, 0, 0);
            return;
        }
        sprite_xpos_long = (long) item->ActionX << 16;
        sprite_xpos = item->ActionX;
        sprite_ypos_long = (long) item->ActionY << 16;
        sprite_ypos = item->ActionY;
        PlayerLookatObject(player, 35);
        item->targetx = item->ActionX;
        item->targety = item->ActionY;

        return;
    }

    if (corner_timer != 0 && item->bdist >= 100) {
        return;
    }
    NewAction(player, ACTION_PLAYER_STANDING);
}

/*
================
player_calling

Empty
================
*/
void player_calling(short player)
{
}

/*
================
player_limber1

Empty
================
*/
void player_limber1(short player)
{
}

/*
================
player_disapointed1

Empty
================
*/
void player_disapointed1(short player)
{
}

/*
================
player_dribble_pass

The player passes the ball to pass_to while he runs with it
================
*/
void player_dribble_pass(short player)
{
    long temp;

    if (Animation(player, 30, 2, ACTION_PLAYER_TACTICAL) == 0) {
        return;
    }

    Movement(player, 2, 0);

    if (pass_to >= 0) {
        TurnToPoint(player, FindDirection256(sprite_xpos, sprite_ypos, sprite[pass_to].xpos, sprite[pass_to].ypos));
    }

    if (sprite[player].MotionFrame < 6) {
        if (sprite[player].bdist > 18 && AngleCheck(sprite[player].dir, ball_dir, 16) >= 0) {
            temp = xvball / 16;
            xvball -= temp;
            temp = yvball / 16;
            yvball -= temp;
        } else if (player_last_touch == player) {
            CentreBall(player, 6);
        }
    } else if (sprite[player].MotionFrame == 6) {
        if (player_last_touch == player && sprite[player].bdist <= 18) {
            pass_destx = 0;
            pass_desty = 0;

            PassKick(FindDirection256(sprite_xpos, sprite_ypos, sprite[pass_to].xpos, sprite[pass_to].ypos), player);
            NewAction(pass_to, ACTION_PLAYER_RECEIVING);

            set_offside_flags(player);
        }
    }
}

/*
================
player_dribble_backheel

Empty
================
*/
void player_dribble_backheel(short player)
{
}

/*
================
player_run_backheel

Empty
================
*/
void player_run_backheel(short player)
{
}

/*
================
player_alert_defend

Empty
================
*/
void player_alert_defend(short player)
{
}

/*
================
player_handball

What the player does after a handball, with his face to the ball
================
*/
void player_handball(short player)
{
    spinfo *item;

    item = &sprite[player];
    item->dir = item->bdir;
    if (Animation(player, 146, item->Struck + 1, ACTION_PLAYER_STANDING) != 0) {
        Movement(player, 0, 0);
    }
}

/*
================
player_react_left

Empty
================
*/
void player_react_left(short player)
{
}

/*
================
player_react_right

Empty
================
*/
void player_react_right(short player)
{
}

/*
================
player_back_heading

Empty
================
*/
void player_back_heading(short player)
{
}

/*
================
player_directional_heading

Empty
================
*/
void player_directional_heading(short player)
{
}

/*
================
player_intercept

Empty
================
*/
void player_intercept(short player)
{
}

/*
================
player_dirty_tackle

Empty
================
*/
void player_dirty_tackle(short player)
{
}

/*
================
player_takes_dive

Empty
================
*/
void player_takes_dive(short player)
{
}

/*
================
player_throw_receiver

The player who is to get the throw-in walks to his place. As soon as the ball is thrown he runs after it, and the pad moves him.
================
*/
void player_throw_receiver(short player)
{
    if (game_status != STATUS_GAME_IN_PROGRESS) {
        if (AmIThere(sprite_xpos, sprite_ypos, pass_destx, pass_desty, 1000) == 0) {
            PlayerLookatObject(player, 35);
        } else {
            sprite[player].dir = FindDirection256(sprite_xpos, sprite_ypos, throw_in_x, throw_in_y);
            RunToPoint(player, pass_destx, pass_desty);
            possession = team;
            zball = 0;
        }
    } else {
        NewAction(player, ACTION_PLAYER_RUNNING_TO_BALL);
        controlled_player[team] = player;
    }
}

/*
================
player_side_foot_shot

Empty
================
*/
void player_side_foot_shot(short player)
{
}

/*
================
player_run_side_foot_shot

Empty
================
*/
void player_run_side_foot_shot(short player)
{
}

/*
================
player_slide_shot

The player slides at the ball and shoots with it when he reaches it. An opponent who is hit makes it a foul, as in player_slide_tackle().
================
*/
void player_slide_shot(short player)
{
    short loop;
    short distance;
    short count;
    short last_man;
    short last_line;
    short skip;
    short joy;
    short button;
    static short skid = 0;
    short slideability;
    spinfo *item;
    short tackling;    // our name
    short patience;    // our name

    joy = FakeJoystick(team);
    button = CheckFireButton(team);

    item = &sprite[player];

    slideability = item->Tackling;

    slideability += Slippery;

    if (slideability > 100) {
        slideability = 100;
    }
    if (slideability <= 0) {
        slideability = 1;
    }

    item->timer2 += 2;

    if (item->MotionFrame < slideability / 4 + 21) {
        if (item->timer2 < 128) {
            ForcedMovement(player, 128 - item->timer2, 0);
        }
    }

    if (Animation(player, 129, 1, ACTION_PLAYER_RUNNING_TO_BALL) == 0) {
        item->dir = (item->dir + 128) & 0xFF;
        skid = 0;
        return;
    }

    distance = FindDistance(sprite_xpos, sprite_ypos, sprite[item->Info].xpos, sprite[item->Info].ypos);
    item->bdist = FindDistance(sprite_xpos, sprite_ypos, xball, yball);

    if (ball_with_keeper == 0 && item->bdist <= 16 && item->timer == 0 && zball < 40) {
        if (InputType[team] != 0 && button == 0) {
            zero_the_ball();
            item->timer2 += 80;
        } else if (InputType[team] != 0 && joy != -1) {
            if (item->timer2 < 160) {
                AngleToCoords(joy, (item->Shooting / 2 + 50) * 10240, 256);
                xvball += MoveX;
                yvball -= MoveY;
                zvball = 0x50000;
                zvball += rand() % 100 * 768;
            } else {
                zero_the_ball();
            }
            item->timer2 += 80;
        } else {
            if (item->timer2 < 160) {
                AngleToCoords(item->dir, (item->Shooting / 2 + 50) * 10240, 256);
                xvball += MoveX;
                yvball -= MoveY;
                zvball = 0x50000;
                zvball += rand() % 100 * 768;
            } else {
                zero_the_ball();
            }
        }

        sprite[player].MOM++;

        LogAttempt(player, 12);
        LogBackpass(player);

        check_offside_flags(player);
        item->timer = 1;
        set_offside_flags(player);

        sprite[item->Info].poss = 0;
        possession = team;
        last_team[team] = player;
        player_last_touch = player;
        lastkick = player;
    }

    if (skid == 0 && PracticeFlag == 0 && game_status == STATUS_GAME_IN_PROGRESS) {
        if (sprite[position_swap_table[team ^ 1][0]].bdist < 16) {
            if (sprite[position_swap_table[team ^ 1][0]].bdist < sprite[item->Info].bdist) {
                item->Info = position_swap_table[team ^ 1][0];
            }
        }
    }

    if (distance < 16 && item->kicked == 0 && sprite[item->Info].action < ACTION_KEEPER_SAVE_RECOVERY
            && item->Info / 16 != team && sprite[item->Info].Hit == 0) {
        if (skid == 0) {
            skid++;
            PlaceSkid(sprite_xpos, sprite_ypos, 1.0, item->dir, 5);
        }

        skip = KnockPlayer(item->Info, player);
        tackling = item->Tackling;

        if (rand() % 100 < referee_sight && sprite[item->Info].bdist < 96
                && sprite[item->Info].bdist > tackling / 12 && item->timer == 0
                && skip == 0 && sprite[item->Info].Struck == 0) {
            if (game_status == STATUS_GAME_IN_PROGRESS && controlled_player[team ^ 1] == item->Info
                    && CheckBias(team) == 0 && PracticeFlag == 0) {
                InfoBar(16, 0, 0);
                victim_player = item->Info;
                Fouls[team]++;
                game_status = STATUS_WAIT_FOR_FOUL;
                game_timer = 0;
                freekick_x = sprite[item->Info].xpos;
                freekick_y = sprite[item->Info].ypos;
                fouling_team = team;
                fouling_player = player;
                SetUpSoccerFever(team ^ 1, freekick_x, freekick_y);

                patience = referee_patience / 10;

                if (players_lost[team] < 7 && player != position_swap_table[team][0]) {
                    if (rand() % 100 < referee_venom || item->warnings > patience) {
                        referee_action = EXTRA_REFEREE_IS_YELLOW;
                        if (referee_patience == 0) {
                            if (rand() % 100 < referee_venom) {
                                referee_action = EXTRA_REFEREE_IS_RED;
                            }
                        }
                    } else if (rand() % 7 == 0) {
                        referee_action = EXTRA_REFEREE_IS_TICK_OFF;
                        item->warnings++;
                    } else {
                        item->warnings++;
                    }

                    if (referee_action != 0 && ProFoul != 0) {
                        if (team == which_way) {
                            last_line = 10000;
                        } else {
                            last_line = 0;
                        }
                        for (loop = 1; loop < 11; loop++) {
                            count = position_swap_table[team][loop];
                            if (team == which_way) {
                                if (sprite[count].ypos < last_line && sprite[count].disabled == 0) {
                                    last_line = sprite[count].ypos;
                                    last_man = count;
                                }
                            } else {
                                if (sprite[count].ypos > last_line && sprite[count].disabled == 0) {
                                    last_line = sprite[count].ypos;
                                    last_man = count;
                                }
                            }
                        }
                        if (last_man == player && sprite[35].xpos > X_SEGMENT2 && sprite[35].xpos < X_SEGMENT5) {
                            referee_action = EXTRA_REFEREE_IS_RED;
                        }
                    }
                }

                sprite[32].action = EXTRA_REFEREE_IS_WHISTLING;
                sprite[32].saction = EXTRA_REFEREE_ON_PATROL;
                if (referee_action != 0) {
                    sprite[32].saction = referee_action;
                }
                sprite[32].Info = 2;
            }
        }
    }
}

/*
================
player_keeper_collision

The player has run into the goalkeeper. Afterwards he runs after the ball again.
================
*/
void player_keeper_collision(short player)
{
    Animation(player, 122, 2, ACTION_PLAYER_RUNNING_TO_BALL);
    Movement(player, 0, 3);
}

/*
================
player_curl_shot

Empty
================
*/
void player_curl_shot(short player)
{
}

/*
================
player_run_curl_shot

Empty
================
*/
void player_run_curl_shot(short player)
{
}

/*
================
player_run_short

Empty
================
*/
void player_run_short(short player)
{
}

/*
================
player_corner_attack

The player runs to his place in front of the other goal at a corner and waits there until it has been taken
================
*/
void player_corner_attack(short player)
{
    spinfo *item;
    short dist;    // our name

    item = &sprite[player];

    if (game_status != STATUS_GAME_IN_PROGRESS) {
        dist = AmIThere(sprite_xpos, sprite_ypos, item->ActionX, item->ActionY, 1000);
        if (dist > 8) {
            item->dir = FindDirection256(sprite_xpos, sprite_ypos, item->ActionX, item->ActionY);
            AnimationLoop(player, 13, 1, 0);
            Movement(player, 0, 0);
        } else {
            sprite_xpos_long = (long) item->ActionX << 16;
            sprite_xpos = item->ActionX;
            sprite_ypos_long = (long) item->ActionY << 16;
            sprite_ypos = item->ActionY;
            PlayerLookatObject(player, 35);
            item->targetx = item->ActionX;
            item->targety = item->ActionY;
        }
    } else {
        NewAction(player, ACTION_PLAYER_STANDING);
    }
}

/*
================
ClearCelebration

Ends the celebration of a goal: the players go back to their places, and the camera follows the ball again
================
*/
void ClearCelebration(void)
{
    short i;
    short player;

    for (i = 0; i < 11; i++) {
        player = position_swap_table[team][i];
        if (sprite[player].action == ACTION_PLAYER_CELEBRATION_FREESTYLE
                || sprite[player].action == ACTION_PLAYER_CELEBRATION) {
            NewAction(player, ACTION_PLAYER_TACTICAL);
        } else if (sprite[player].action == ACTION_PLAYER_RUN_TO_SCORER) {
            NewAction(player, ACTION_PLAYER_TACTICAL);
        }
    }
    celebrating = 0;
    scroll_target = 35;
}

/*
================
PlayerDiveClear

The player throws himself at the ball to clear it, and then stands up
================
*/
void PlayerDiveClear(short player)
{
    if (Animation(player, 122, 2, ACTION_PLAYER_TACTICAL) == 0) {
        Movement(player, 0, 0);
        NewAction(player, ACTION_PLAYER_STANDING);
    }
}
