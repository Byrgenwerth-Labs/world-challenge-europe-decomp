// extras.c -- the referee and the linesmen: where they run, the whistle, the cards and the flags

#include "common.h"

extra_func extra_table[] = {
    no_extra, referee_on_patrol, linesman1_on_patrol, linesman2_on_patrol, referee_leaving, linesman_leaving,
    referee_is_whistling, referee_is_tick_off, referee_is_yellow, referee_is_red, linesman1_is_flagging,
    linesman2_is_flagging, linesman1_is_flag_throw, linesman2_is_flag_throw, unused, official_needs_bath
};

/*
================
extra_actions

Lets the referee and the two linesmen do what their actions say, and moves them. They aren't shown in two of the kinds of practice.
================
*/
void extra_actions(void)
{
    short count;
    spinfo *item;    // our name

    for (count = 32; count < 35; count++) {
        item = &sprite[count];

        sprite_xpos = item->xpos;
        sprite_ypos = item->ypos;
        sprite_xpos_long = item->xpos_long;
        sprite_ypos_long = item->ypos_long;

        if (PracticeFlag == 1 || PracticeFlag == 2) {
            item->MotionNum = -1;
        } else {
            extra_table[item->action](count);

            item->xpos_long = sprite_xpos_long;
            item->ypos_long = sprite_ypos_long;
            item->xpos = sprite_xpos_long / 65536;
            item->ypos = sprite_ypos_long / 65536;
        }
    }
}

/*
================
no_extra

Empty
================
*/
void no_extra(short player)
{
}

/*
================
referee_on_patrol

The referee follows the game: he stays 200 units beside the ball, keeps out of its way, and has a place of his own for corners, goal kicks and
free kicks. Once he is there he watches the ball.
================
*/
void referee_on_patrol(short player)
{
    short target_x;
    short target_y;
    short dist;    // our name

    if (game_status == STATUS_GAME_IN_PROGRESS) {
        referee_action = 0;
    }

    target_y = sprite[35].ypos;
    if (target_y < CENTRELINE_Y) {
        target_y += 100;
    } else {
        target_y -= 100;
    }

    target_x = sprite[35].xpos;
    if (target_x < TOUCHLINE_LEFT) {
        target_x = TOUCHLINE_LEFT;
    }
    if (target_x > TOUCHLINE_RIGHT) {
        target_x = TOUCHLINE_RIGHT;
    }
    if (sprite[35].xpos < CENTRELINE_X) {
        target_x += 200;
    } else {
        target_x -= 200;
    }

    if (game_status == STATUS_ACTIVATE_GOAL || game_status == STATUS_WAIT_FOR_KICKOFF
            || game_status == STATUS_ACTIVATE_HALF) {
        target_x = CENTRELINE_X - YARD_SCALE * 8;
        target_y = CENTRELINE_Y - YARD_SCALE * 8;
    }

    if (game_status == STATUS_ACTIVATE_CORNER) {
        if (sprite_ypos < CENTRELINE_Y) {
            if (sprite[35].xpos < CENTRELINE_X) {
                target_x = PENALTY_AREA_RIGHT;
                target_y = PENALTY_AREA_TOP;
            } else {
                target_x = PENALTY_AREA_LEFT;
                target_y = PENALTY_AREA_TOP;
            }
        } else {
            if (sprite[35].xpos < CENTRELINE_X) {
                target_x = PENALTY_AREA_RIGHT;
                target_y = PENALTY_AREA_BOTTOM;
            } else {
                target_x = PENALTY_AREA_LEFT;
                target_y = PENALTY_AREA_BOTTOM;
            }
        }

        if (sprite_xpos > target_x - 32 && sprite_ypos > target_y - 32 && sprite_xpos < target_x + 32
                && sprite_ypos < target_y + 32) {
            sprite[player].dir = FindDirection256(sprite_xpos, sprite_ypos, sprite[35].xpos, sprite[35].ypos);
            PlayerLookatObject(player, 35);
        } else {
            sprite[player].dir = FindDirection256(sprite_xpos, sprite_ypos, target_x, target_y);
            AnimationLoop(player, 11, 1, 0);
            Movement(player, 64, 1);
        }
    } else if (game_status == STATUS_ACTIVATE_GOALKICK || game_status == STATUS_ACTIVATE_KICK_FROM_HANDS) {
        if (AmIThereJump(sprite_xpos, sprite_ypos, CENTRELINE_X, CENTRELINE_Y, 32, 1000) != 0) {
            if (sprite_xpos < TUNNELX) {
                sprite[player].dir = FindDirection256(sprite_xpos, sprite_ypos, CENTRELINE_X, CENTRELINE_Y);
            } else {
                sprite[player].dir = FindDirection256(sprite_xpos, sprite_ypos, CENTRELINE_X, CENTRELINE_Y);
            }
            AnimationLoop(player, 13, 1, 0);
            Movement(player, 125, 1);
        } else {
            sprite[player].dir = FindDirection256(sprite_xpos, sprite_ypos, xball, yball);
            PlayerLookatObject(player, 35);
        }
    } else if (game_status == STATUS_ACTIVATE_FREEKICK || game_status == STATUS_ACTIVATE_SPFK
            || game_status == STATUS_ACTIVATE_PENALTY) {
        if (xball < CENTRELINE_X) {
            target_x = xball + 220;
        } else {
            target_x = xball - 220;
        }
        if (AmIThereJump(sprite_xpos, sprite_ypos, target_x, yball, 32, 1000) != 0) {
            if (sprite_xpos < TUNNELX) {
                sprite[player].dir = FindDirection256(sprite_xpos, sprite_ypos, target_x, yball);
            } else {
                sprite[player].dir = FindDirection256(sprite_xpos, sprite_ypos, target_x, yball);
            }
            AnimationLoop(player, 13, 1, 0);
            Movement(player, 125, 1);
        } else {
            sprite[player].dir = FindDirection256(sprite_xpos, sprite_ypos, xball, yball);
            PlayerLookatObject(player, 35);
        }
    } else {
        dist = FindDistance(sprite_xpos, sprite_ypos, sprite[35].xpos, sprite[35].ypos);

        if (AmIThereJump(sprite_xpos, sprite_ypos, target_x, target_y, 32, 1000) != 0 && dist > YARD_SCALE * 10) {
            if (sprite_xpos < TUNNELX) {
                sprite[player].dir = FindDirection256(sprite_xpos, sprite_ypos, target_x, sprite_ypos);
            } else {
                sprite[player].dir = FindDirection256(sprite_xpos, sprite_ypos, target_x, target_y);
            }
            AnimationLoop(player, 13, 1, 0);
            Movement(player, 100, 1);
        } else if (AmIThereJump(sprite_xpos, sprite_ypos, predicted_xpos_far, predicted_ypos_far, 32, 1000) == 0) {
            if (yvball > 0) {
                target_y -= 200;
            } else {
                target_y += 200;
            }
            sprite[player].dir = FindDirection256(sprite_xpos, sprite_ypos, 0, target_y);
            AnimationLoop(player, 13, 1, 0);
            Movement(player, 125, 1);
        } else {
            sprite[player].dir = FindDirection256(sprite_xpos, sprite_ypos, xball, yball);
            PlayerLookatObject(player, 35);
        }
    }
}

/*
================
linesman1_on_patrol

The linesman of the left touchline stays level with the ball in the lower half of the pitch, and stands beside a throw-in or a corner
================
*/
void linesman1_on_patrol(short player)
{
    short target_x;
    short target_y;
    short dist;    // our name

    target_x = TOUCHLINE_LEFT - 32;

    target_y = sprite[35].ypos;
    if (target_y < CENTRELINE_Y) {
        target_y = CENTRELINE_Y;
    } else if (target_y > GOALLINE_BOTTOM) {
        target_y = GOALLINE_BOTTOM;
    }

    if (game_status == STATUS_ACTIVATE_THROW_IN) {
        if (target_y > CENTRELINE_Y) {
            target_y = throw_in_y - 64;
        } else if (target_y < CENTRELINE_Y) {
            target_y = throw_in_y + 64;
        }
    } else if (game_status == STATUS_ACTIVATE_CORNER) {
        if (target_y > CENTRELINE_Y) {
            target_y = corner_y - 64;
        } else if (target_y < CENTRELINE_Y) {
            target_y = corner_y + 64;
        }
    }

    if (AmIThereJump(sprite_xpos, sprite_ypos, target_x, target_y, 32, 1000) != 0) {
        if (sprite_xpos < TUNNELX) {
            sprite[player].dir = FindDirection256(sprite_xpos, sprite_ypos, target_x, sprite_ypos);
        } else {
            sprite[player].dir = FindDirection256(sprite_xpos, sprite_ypos, target_x, target_y);
        }
        Movement(player, 64, 1);
        dist = abs(target_x - sprite_xpos);
        if (dist < 10) {
            sprite[player].dir = 64;

            if (sprite_ypos < target_y) {
                AnimationLoop(player, 2, 1, 0);
            } else {
                AnimationLoop(player, 2, 1, 0);
            }
        } else {
            AnimationLoop(player, 2, 1, 0);
        }
    }
}

/*
================
linesman2_on_patrol

The linesman of the right touchline stays level with the ball in the upper half of the pitch, and stands beside a throw-in or a corner
================
*/
void linesman2_on_patrol(short player)
{
    short target_x;
    short target_y;
    short dist;    // our name

    target_x = TOUCHLINE_RIGHT + 32;

    target_y = sprite[35].ypos;
    if (target_y > CENTRELINE_Y) {
        target_y = CENTRELINE_Y;
    } else if (target_y < GOALLINE_TOP) {
        target_y = GOALLINE_TOP;
    }

    if (game_status == STATUS_ACTIVATE_THROW_IN) {
        if (target_y > CENTRELINE_Y) {
            target_y = throw_in_y - 64;
        } else if (target_y < CENTRELINE_Y) {
            target_y = throw_in_y + 64;
        }
    } else if (game_status == STATUS_ACTIVATE_CORNER) {
        if (target_y > CENTRELINE_Y) {
            target_y = corner_y - 64;
        } else if (target_y < CENTRELINE_Y) {
            target_y = corner_y + 64;
        }
    }

    if (AmIThereJump(sprite_xpos, sprite_ypos, target_x, target_y, 32, 1000) != 0) {
        if (sprite_xpos < TUNNELX) {
            sprite[player].dir = FindDirection256(sprite_xpos, sprite_ypos, target_x, sprite_ypos);
        } else {
            sprite[player].dir = FindDirection256(sprite_xpos, sprite_ypos, target_x, target_y);
        }
        Movement(player, 64, 1);
        dist = abs(target_x - sprite_xpos);
        if (dist < 10) {
            sprite[player].dir = 192;

            if (sprite_ypos < target_y) {
                AnimationLoop(player, 2, 1, 0);
            } else {
                AnimationLoop(player, 2, 1, 0);
            }
        } else {
            AnimationLoop(player, 2, 1, 0);
        }
    }
}

/*
================
referee_is_whistling

The referee blows his whistle in one of three ways (Info; the third one makes no sound), and then goes on with what he did before
================
*/
void referee_is_whistling(short player)
{
    sprite[player].dir = FindDirection256(sprite_xpos, sprite_ypos, sprite[35].xpos, sprite[35].ypos);
    if (sprite[player].Info == 1) {
        Animation(player, 241, 1, EXTRA_REFEREE_ON_PATROL);
        if (sprite[player].frame >= 50 && sprite[player].Struck == 0) {
            IngameSFX(16, -1);
            sprite[player].Struck++;
        }
    } else if (sprite[player].Info == 2) {
        Animation(player, 4, 1, EXTRA_REFEREE_ON_PATROL);
        if (sprite[player].frame >= 80 && sprite[player].Struck == 0) {
            IngameSFX(17, -1);
            sprite[player].Struck++;
        }
    } else if (sprite[player].Info == 3) {
        Animation(player, 243, 1, EXTRA_REFEREE_ON_PATROL);
        if (sprite[player].frame >= 50 && sprite[player].Struck == 0) {
            sprite[player].Struck++;
        }
    }

    if (sprite[player].action != EXTRA_REFEREE_IS_WHISTLING) {
        sprite[player].action = sprite[player].saction;
        sprite[player].Struck = 0;
    }
}

/*
================
referee_is_tick_off

The referee runs to the player who has committed the foul and gives him a talking-to. The camera follows him, and goes back to the ball afterwards.
================
*/
void referee_is_tick_off(short player)
{
    static short there;
    short target_x;
    short target_y;

    scroll_target = player;

    target_x = sprite[fouling_player].xpos;
    target_y = sprite[fouling_player].ypos;

    if (AmIThereJump(sprite_xpos, sprite_ypos, target_x, target_y, 32, 1000) != 0) {
        sprite[fouling_player].action = ACTION_PLAYER_STANDING;
        sprite[fouling_player].targetx = target_x;
        sprite[fouling_player].targety = target_y;
        sprite[player].dir = FindDirection256(sprite_xpos, sprite_ypos, target_x, target_y);

        AnimationLoop(player, 13, 1, 0);
        Movement(player, 125, 1);
    } else if (there == 0) {
        there++;
        sprite[player].ktimer = 80;
    } else {
        sprite[fouling_player].dir = FindDirection256(target_x, target_y, sprite_xpos, sprite_ypos);

        Animation(player, sprite[player].Info + 248, 1, EXTRA_REFEREE_ON_PATROL);

        PlayerLookatObject(fouling_player, player);

        if (sprite[player].action != EXTRA_REFEREE_IS_TICK_OFF) {
            there = 0;
            referee_action = 0;
            scroll_target = 35;
        }
    }
}

/*
================
referee_is_yellow

The referee runs to the player who has committed the foul and shows him the yellow card, and the red one behind it when it is his second
================
*/
void referee_is_yellow(short player)
{
    static short there = 0;
    short target_x;
    short target_y;

    scroll_target = player;

    target_x = sprite[fouling_player].xpos;
    target_y = sprite[fouling_player].ypos;

    if (AmIThereJump(sprite_xpos, sprite_ypos, target_x, target_y, 32, 1000) != 0) {
        sprite[fouling_player].action = ACTION_PLAYER_STANDING;
        sprite[fouling_player].targetx = target_x;
        sprite[fouling_player].targety = target_y;

        sprite[player].dir = FindDirection256(sprite_xpos, sprite_ypos, target_x, target_y);
        sprite[fouling_player].dir = FindDirection256(target_x, target_y, sprite_xpos, sprite_ypos);

        AnimationLoop(player, 13, 1, 0);
        Movement(player, 125, 1);
    } else if (there == 0) {
        there++;
        IngameSFX(32, (fouling_player / 16) ^ 1);
        if (sprite[fouling_player].yellow_card_flag == 0) {
            InfoBar(6, fouling_player, 0);
        }
        sprite[player].ktimer = 80;
    } else {
        sprite[fouling_player].dir = FindDirection256(target_x, target_y, sprite_xpos, sprite_ypos);

        PlayerLookatObject(fouling_player, player);

        Animation(player, 246, 1, EXTRA_REFEREE_ON_PATROL);
        if (sprite[player].action != EXTRA_REFEREE_IS_YELLOW) {
            sprite[fouling_player].MOM -= 5;
            sprite[fouling_player].yellow_card_flag++;
            Yellow[fouling_player / 16]++;
            if (sprite[fouling_player].yellow_card_flag >= 2) {
                players_lost[fouling_player / 16]++;
                NewAction(player, EXTRA_REFEREE_IS_RED);
            } else {
                referee_action = 0;
            }
            there = 0;
            scroll_target = 35;
        }
    }
}

/*
================
referee_is_red

The referee runs to the player who has committed the foul and shows him the red card. The player leaves the pitch.
================
*/
void referee_is_red(short player)
{
    static short there = 0;
    short target_x;
    short target_y;
    short loop;
    short PlayersLeft = 0;    // our name

    scroll_target = player;

    target_x = sprite[fouling_player].xpos;
    target_y = sprite[fouling_player].ypos;

    if (AmIThereJump(target_x, target_y, sprite_xpos, sprite_ypos, 32, 1000) != 0) {
        sprite[fouling_player].action = ACTION_PLAYER_STANDING;
        sprite[fouling_player].targetx = sprite[fouling_player].xpos;
        sprite[fouling_player].targety = sprite[fouling_player].ypos;

        sprite[player].dir = FindDirection256(sprite_xpos, sprite_ypos, target_x, target_y);
        sprite[fouling_player].dir = FindDirection256(target_x, target_y, sprite_xpos, sprite_ypos);

        AnimationLoop(player, 13, 1, 0);
        Movement(player, 125, 1);
    } else if (there == 0) {
        IngameSFX(32, (fouling_player / 16) ^ 1);
        there++;
        InfoBar(7, fouling_player, 0);
        sprite[player].ktimer = 80;
    } else {
        sprite[fouling_player].dir = FindDirection256(target_x, target_y, sprite_xpos, sprite_ypos);
        PlayerLookatObject(fouling_player, player);

        if (Animation(player, 246, 1, EXTRA_REFEREE_ON_PATROL) == 0) {
            Red[fouling_player / 16]++;
            if (sprite[fouling_player].yellow_card_flag < 2) {
                sprite[fouling_player].MOM -= 25;
                sprite[fouling_player].red_card_flag++;
            }
            for (loop = fouling_player / 16 * 16; loop < fouling_player / 16 * 16 + 16; loop++) {
                if (sprite[loop].disabled == 0 && sprite[loop].red_card_flag == 0 && sprite[loop].yellow_card_flag < 2) {
                    PlayersLeft++;    // guess: that the players were counted. Nothing reads it, only the three tests are proven
                }
            }
            SentOff = 1;
            NewAction(fouling_player, ACTION_PLAYER_NEEDS_BATH);
            there = 0;
            referee_action = 0;
        } else if (sprite[player].frame == 200) {
            IngameSFX(34, (fouling_player / 16) ^ 1);
        }
    }
}

/*
================
linesman1_is_flagging

The linesman of the left touchline raises his flag, and then follows the ball again
================
*/
void linesman1_is_flagging(short player)
{
    sprite[player].dir = 64;
    Animation(player, 2, 1, EXTRA_LINESMAN1_ON_PATROL);
}

/*
================
linesman2_is_flagging

The linesman of the right touchline raises his flag, and then follows the ball again
================
*/
void linesman2_is_flagging(short player)
{
    sprite[player].dir = 192;
    Animation(player, 2, 1, EXTRA_LINESMAN2_ON_PATROL);
}

/*
================
linesman1_is_flag_throw

The linesman of the left touchline shows a throw-in. It looks the same for both teams.
================
*/
void linesman1_is_flag_throw(short player)
{
    sprite[player].dir = 64;
    if (which_way == possession) {
        Animation(player, 2, 1, EXTRA_LINESMAN1_ON_PATROL);
    } else {
        Animation(player, 2, 1, EXTRA_LINESMAN1_ON_PATROL);
    }
}

/*
================
linesman2_is_flag_throw

The linesman of the right touchline shows a throw-in. It looks the same for both teams.
================
*/
void linesman2_is_flag_throw(short player)
{
    sprite[player].dir = 192;
    if (which_way == possession) {
        Animation(player, 2, 1, EXTRA_LINESMAN2_ON_PATROL);
    } else {
        Animation(player, 2, 1, EXTRA_LINESMAN2_ON_PATROL);
    }
}

/*
================
referee_leaving

The referee walks to the tunnel, and into it
================
*/
void referee_leaving(short player)
{
    if (AmIThere(sprite_xpos, sprite_ypos, TUNNELX, TUNNELY, 1000) != 0) {
        sprite[player].dir = FindDirection256(sprite_xpos, sprite_ypos, TUNNELX, TUNNELY);

        AnimationLoop(player, 11, 1, 0);
        Movement(player, 64, 1);
    } else {
        NewAction(player, EXTRA_OFFICIAL_NEEDS_BATH);
    }
}

/*
================
linesman_leaving

A linesman walks to the tunnel, and into it
================
*/
void linesman_leaving(short player)
{
    if (AmIThere(sprite_xpos, sprite_ypos, TUNNELX, TUNNELY, 1000) != 0) {
        sprite[player].dir = FindDirection256(sprite_xpos, sprite_ypos, TUNNELX, TUNNELY);

        AnimationLoop(player, 11, 1, 0);
        Movement(player, 64, 1);
    } else {
        NewAction(player, EXTRA_OFFICIAL_NEEDS_BATH);
    }
}

/*
================
official_needs_bath

The referee or a linesman walks through the tunnel, and disappears at its end
================
*/
void official_needs_bath(short player)
{
    if (AmIThere(sprite_xpos, sprite_ypos, BOTTOM_TUNNELX, TUNNELY, 1000) != 0) {
        sprite[player].dir = FindDirection256(sprite_xpos, sprite_ypos, BOTTOM_TUNNELX, TUNNELY);

        AnimationLoop(player, 11, 1, 0);
        Movement(player, 64, 1);
    } else {
        sprite[player].MotionNum = -1;
    }
}

/*
================
CheckBias

Whether the referee overlooks a foul of a team: in 30 of 100 cases when he favours it (referee_bias), else never
================
*/
short CheckBias(short Team)
{
    if (team + 1 == referee_bias) {    // BUG: team, whose player is moved just now, instead of Team
        if (rand() % 100 < 30) {
            return 1;
        }
    }
    return 0;
}
