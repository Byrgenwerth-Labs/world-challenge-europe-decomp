// humans.c -- what the persons with the pads do: running, passing, kicks, throws, corners, free kicks and penalties

#include "common.h"

int AfterTouchTable[8][8][2] = {
    {
        { 0 },
        { 4096 },
        { 4096 },
        { 4096 },
        { 0 },
        { -4096 },
        { -4096 },
        { -4096 }
    },
    {
        { -3200, -3200 },
        { 0 },
        { 3200, 3200 },
        { 4096, 4096 },
        { 3200, 3200 },
        { 0 },
        { -4096, -4096 },
        { -3200, -3200 }
    },
    {
        { 0, -4096 },
        { 0, -4096 },
        { 0 },
        { 0, 4096 },
        { 0, 4096 },
        { 0, 4096 },
        { 0 },
        { 0, -4096 }
    },
    {
        { 3200, -3200 },
        { 4096, -4096 },
        { 3200, -3200 },
        { 0 },
        { -3200, 3200 },
        { -4096, 4096 },
        { -3200, 3200 }
    },
    {
        { 0 },
        { 4096 },
        { 4096 },
        { 4096 },
        { 0 },
        { -4096 },
        { -4096 },
        { -4096 }
    },
    {
        { -3200, -3200 },
        { 0 },
        { 3200, 3200 },
        { 4096, 4096 },
        { 3200, 3200 },
        { 0 },
        { -3200, -3200 },
        { -4096, -4096 }
    },
    {
        { 0, -4096 },
        { 0, -4096 },
        { 0 },
        { 0, 4096 },
        { 0, 4096 },
        { 0, 4096 },
        { 0 },
        { 0, -4096 }
    },
    {
        { 3200, -3200 },
        { 4096, -4096 },
        { 3200, -3200 },
        { 0 },
        { -3200, 3200 },
        { -4096, 4096 },
        { -3200, 3200 }
    }
};
int ChipAfterTouchTable[8][8][2] = {
    {
        { 0, 4096 },
        { 4096 },
        { 4096 },
        { 4096 },
        { 0, -2048 },
        { -4096 },
        { -4096 },
        { -4096 }
    },
    {
        { -3200, -3200 },
        { 0 },
        { 3200, 3200 },
        { 4096, 4096 },
        { 3200, 3200 },
        { 0 },
        { -4096, -4096 },
        { -3200, -3200 }
    },
    {
        { 0, -4096 },
        { 0, -4096 },
        { -4096 },
        { 0, 4096 },
        { 0, 4096 },
        { 0, 4096 },
        { 2048 },
        { 0, -4096 }
    },
    {
        { 3200, -3200 },
        { 4096, -4096 },
        { 3200, -3200 },
        { 0 },
        { -3200, 3200 },
        { -4096, 4096 },
        { -3200, 3200 }
    },
    {
        { 0, 2048 },
        { 4096 },
        { 4096 },
        { 4096 },
        { 0, -4096 },
        { -4096 },
        { -4096 },
        { -4096 }
    },
    {
        { -3200, -3200 },
        { 0 },
        { 3200, 3200 },
        { 4096, 4096 },
        { 3200, 3200 },
        { 0 },
        { -3200, -3200 },
        { -4096, -4096 }
    },
    {
        { 0, -4096 },
        { 0, -4096 },
        { -2048 },
        { 0, 4096 },
        { 0, 4096 },
        { 0, 4096 },
        { -4096 },
        { 0, -4096 }
    },
    {
        { 3200, -3200 },
        { 4096, -4096 },
        { 3200, -3200 },
        { 0 },
        { -3200, 3200 },
        { -4096, 4096 },
        { -3200, 3200 }
    }
};
short cornerdir;
short spfkdir;

/*
================
AftertouchRig

For trying out the aftertouch with the keyboard: ten keys choose the direction of a kick from the middle of the pitch, ten others that
of the stick behind it, and one kicks. The score shows both numbers. Nothing calls it.
================
*/
void AftertouchRig(void)
{
    static int kickdir = 0;
    static int touchdir = 0;
    static int kick_time;

    gamegoals[0] = kickdir;
    gamegoals[1] = touchdir;

    if (ball_speed == 0) {
        if (KeyDown(2)) {
            kickdir = 1;
        }
        if (KeyDown(3)) {
            kickdir = 2;
        }
        if (KeyDown(4)) {
            kickdir = 3;
        }
        if (KeyDown(5)) {
            kickdir = 4;
        }
        if (KeyDown(6)) {
            kickdir = 5;
        }
        if (KeyDown(7)) {
            kickdir = 6;
        }
        if (KeyDown(8)) {
            kickdir = 7;
        }
        if (KeyDown(11)) {
            kickdir = 0;
        }

        if (KeyDown(16)) {
            touchdir = 1;
        }
        if (KeyDown(17)) {
            touchdir = 2;
        }
        if (KeyDown(18)) {
            touchdir = 3;
        }
        if (KeyDown(19)) {
            touchdir = 4;
        }
        if (KeyDown(20)) {
            touchdir = 5;
        }
        if (KeyDown(21)) {
            touchdir = 6;
        }
        if (KeyDown(22)) {
            touchdir = 7;
        }
        if (KeyDown(25)) {
            touchdir = 0;
        }

        if (kickdir >= 1 && kickdir <= 3) {
            sprite[35].xpos = CENTRELINE_X - 500;
        } else if (kickdir >= 5 && kickdir <= 7) {
            sprite[35].xpos = CENTRELINE_X + 500;
        } else {
            sprite[35].xpos = CENTRELINE_X;
        }
        sprite[35].ypos = CENTRELINE_Y;
        scroll_target = 35;

        if (KeyDown(57) && kick_time == 0) {
            kick_time = 16;
            StandardKick(kickdir * 32, 0);
        }
    } else if (kick_time) {
        if (touchdir != kickdir) {
            switch ((touchdir * 32 - kickdir * 32) & 255) {
            case 64:
            case 192:
                curl_z += 7680;
                break;

            case 96:
            case 160:
                curl_z += 12800;
                break;

            case 128:
                curl_z += 17920;
                break;
            }
            curl_x += AfterTouchTable[kickdir][touchdir][0] * kick_time / 16;
            curl_y += AfterTouchTable[kickdir][touchdir][1] * kick_time / 16;
            curl_timer++;
        }
    }

    if (kick_time) {
        kick_time--;
    }
}

/*
================
human_running_to_ball

The player with the marker, as the person with the pad wants: runs, dribbles, passes, crosses, shoots, and slides or dives when the ball is near.
The buttons are 1 for a pass, 2 for a high ball, 4 for a shot or a tackle, and 8 for a sprint.
================
*/
void human_running_to_ball(short player)
{
    short dir;
    short button;
    short change;
    short temp;
    short temp2;
    short bang;
    short target;    // our name
    static short slideplayer[2];

    dir = FakeJoystick(team);
    button = CheckFireButton(team);
    change = 0;

    // guess: a statement that read which_way stood here, and nothing uses what came of it. That it was a plain copy isn't known
    temp2 = which_way;

    // the next slide or dive is only allowed when all buttons were released
    if (button == 0 && slideplayer[team] != -1) {
        slideplayer[team] = -1;
    }
    sprite[player].Trap = 0;

    if (player == position_swap_table[team][0] &&
            (sprite[player].bdist >= 96 || controlled_player[team] != player)) {
        NewAction(player, ACTION_KEEPER_WATCHING_GAME);
        return;
    }
    if (game_status > STATUS_WAIT_FOR_OFFSIDE || ball_with_keeper) {
        NewAction(player, ACTION_PLAYER_TACTICAL);
    }

    if (sprite[player].bdist < 16 && zball > 80 && button == 4 && zball < 320) {
        if (dir != -1) {
            sprite[player].dir = dir;
            NewAction(player, ACTION_PLAYER_POWER_HEADING);
        } else {
            NewAction(player, ACTION_PLAYER_DEFENSIVE_HEADING);
        }
        return;
    }

    if (dir != -1) {
        if (sprite[player].ktimer) {
            if (button == 2) {
                if (xball < PENALTY_AREA_LEFT || xball > PENALTY_AREA_RIGHT) {
                    if (team == which_way) {
                        if (yball > PENALTY_AREA_BOTTOM) {
                            if (xball < PENALTY_AREA_LEFT) {
                                NewAction(player, ACTION_PLAYER_CROSSED_LEFT);
                            } else {
                                NewAction(player, ACTION_PLAYER_CROSSED_RIGHT);
                            }
                        } else {
                            NewAction(player, ACTION_PLAYER_CHIPPED);
                        }
                    } else {
                        if (yball < PENALTY_AREA_TOP) {
                            if (xball < PENALTY_AREA_LEFT) {
                                NewAction(player, ACTION_PLAYER_CROSSED_RIGHT);
                            } else {
                                NewAction(player, ACTION_PLAYER_CROSSED_LEFT);
                            }
                        } else {
                            NewAction(player, ACTION_PLAYER_CHIPPED);
                        }
                    }
                } else {
                    NewAction(player, ACTION_PLAYER_CHIPPED);
                }
                return;
            }
        } else if (sprite[player].bdist < 16 && zball > 80 && zball < sprite[player].Power + 320) {
            if (button == 2) {
                NewAction(player, ACTION_PLAYER_OVERHEAD_KICKING);
                return;
            }
        }

        if (button == 8 && sprite[player].Burst == 0) {
            sprite[player].Burst = 200 - sprite[player].Tiredness;
        }

        if (dir != sprite[player].dir) {
            change++;
        }
        sprite[player].dir = dir;
        bang = CollisionDetection(player);

        if (Control[team] == 16 && sprite[player].bdist < 24 && sprite[player].ktimer == 0 &&
                sprite[player].bdist > 8 && dir != -1 && zball < 160) {
            sprite[player].dir = sprite[player].bdir;
            AnimationLoop(player, 13, 1, 0);
            Movement(player, 0, 0);
        } else if (Control[team] == 13 && sprite[player].bdist < 12 && sprite[player].ktimer == 0 &&
                sprite[player].bdist > 8 && dir != -1 && zball < 160) {
            sprite[player].dir = sprite[player].bdir;
            AnimationLoop(player, 13, 1, 0);
            Movement(player, 0, 0);
        } else if (bang == 0) {
            AnimationLoop(player, 13, 1, 0);
            Movement(player, 0, 0);
        } else {
            if (lastkick != player) {
                Bump(player, controlled_player[team ^ 1]);
            } else {
                PlayerLookatObject(player, 35);
            }
        }

        if (sprite[player].poss) {
            if (button == 1 && sprite[player].ktimer == 0) {
                NewAction(player, ACTION_PLAYER_FOOT_ON_BALL);
                CentreBall(player, 0);
            } else if (button == 4) {
                xvball /= 2;
                yvball /= 2;
                NewAction(player, ACTION_PLAYER_DRIBBLE_SHOT);
            } else {
                DribbleVelocity(sprite[player].dir, player);
                set_offside_flags(player);
                sprite[player].Touches++;
                sprite[player].ktimer = Control[team];
            }
        } else if (sprite[player].ktimer) {
            if (button == 1) {
                target = FindPassTarget(player);
                if (target != -1) {
                    pass_to = target;
                    sprite[player].ktimer = 1;
                    NewAction(player, ACTION_PLAYER_DRIBBLE_PASS);
                    NewAction(target, ACTION_PLAYER_RECEIVING);
                }
            } else if (button == 4) {
                xvball /= 2;
                yvball /= 2;
                NewAction(player, ACTION_PLAYER_DRIBBLE_SHOT);
            } else if (change) {
                sprite[player].Touches = 0;
                DribbleVelocity(sprite[player].dir, player);
                set_offside_flags(player);
            }
        } else {
            if (sprite[closestplayer[team ^ 1]].bdist < sprite[player].bdist && button == 4 &&
                    sprite[player].bdist < 96 && zball < 40 && player_last_touch != player &&
                    AngleCheck(sprite[player].dir, sprite[player].bdir, 32) >= 0 && slideplayer[team] == -1) {
                IngameSFX(8, -1);
                NewAction(player, ACTION_PLAYER_SLIDE_TACKLE);
                sprite[player].Info = closestplayer[team ^ 1];
                slideplayer[team] = player;
            }

            if (team == which_way) {
                temp2 = GOALLINE_BOTTOM;
            } else {
                temp2 = GOALLINE_TOP;
            }
            temp = FindDistance(sprite_xpos, sprite_ypos, CENTRELINE_X, temp2);
            temp /= YARD_SCALE;

            if (sprite[player].bdist > 32 && ball_speed > 5 && sprite[player].bdist < 80 &&
                    button == 4 && ball_with_keeper == 0 && zball < 40 && temp < 12 &&
                    AngleCheck(sprite[player].dir, sprite[player].bdir, 32) >= 0 && slideplayer[team] == -1) {
                IngameSFX(8, -1);
                NewAction(player, ACTION_PLAYER_SLIDE_SHOT);
                sprite[player].Info = closestplayer[team ^ 1];
                slideplayer[team] = player;
            } else if (sprite[player].bdist > 32 && ball_speed && sprite[player].bdist < 80 &&
                    button == 4 && ball_with_keeper == 0 && zball < 160 && zball >= 40 && temp < 12 &&
                    AngleCheck(sprite[player].dir, sprite[player].bdir, 32) >= 0 && slideplayer[team] == -1) {
                NewAction(player, ACTION_PLAYER_DIVE_HEADING);
                sprite[player].Info = closestplayer[team ^ 1];
                slideplayer[team] = player;
            } else if (sprite[player].bdist > 64 && sprite[player].bdist < 128 &&
                    button == 4 && ball_with_keeper == 0 && zball < 40 && temp >= 12 &&
                    AngleCheck(sprite[player].dir, sprite[player].bdir, 8) >= 0 && slideplayer[team] == -1) {
                IngameSFX(8, -1);
                NewAction(player, ACTION_PLAYER_SLIDE_TACKLE);
                sprite[player].Info = closestplayer[team ^ 1];
                slideplayer[team] = player;
            }
        }
    } else {
        AnimationLoop(player, 0, 1, 0);
    }

    PitchChecking(player);
}

/*
================
human_foot_on_ball

Holds the ball under the player's foot while the button is held and turns with the stick. Releasing the button with a direction passes to a
teammate in that direction; otherwise the player returns to running for the ball.
================
*/
void human_foot_on_ball(short player)
{
    short dir;
    short button;
    short target;    // our name

    dir = FakeJoystick(team);
    button = CheckFireButton(team);

    if (game_status != STATUS_GAME_IN_PROGRESS) {
        NewAction(player, ACTION_PLAYER_TACTICAL);
        return;
    }

    if (button == 1 && sprite[player].poss != 0) {
        sprite[player].Trap++;
        sprite[player].Touches = 0;
        AnimationLoop(player, 0, 1, 0);
        if (dir != -1) {
            sprite[player].dir = dir;
        }
    } else if (dir == -1 || sprite[player].poss == 0) {
        NewAction(player, ACTION_PLAYER_RUNNING_TO_BALL);
    } else {
        target = FindPassTarget(player);
        if (target != -1) {
            pass_to = target;
            sprite[player].ktimer = 1;
            NewAction(player, ACTION_PLAYER_PASSED);
            NewAction(target, ACTION_PLAYER_RECEIVING);
        }
    }
}

/*
================
human_kicked

Plays a human-controlled player's kick animation, slowing or centring the ball during the backswing, striking it on the contact frame, and
applying aftertouch during the follow-through
================
*/
void human_kicked(short player)
{
    long temp;

    if (Animation(player, 38, 1, ACTION_PLAYER_RUNNING_TO_BALL) == 0) {
        return;
    }
    Movement(player, 0, 0);

    if (sprite[player].frame < 24) {
        if (sprite[player].bdist > 18 && AngleCheck(sprite[player].dir, ball_dir, 16) >= 0) {
            temp = xvball / 16;
            xvball -= temp;
            temp = yvball / 16;
            yvball -= temp;
        } else if (player_last_touch == player) {
            CentreBall(player, 6);
        }
    } else if (sprite[player].frame == 24 && player_last_touch == player && sprite[player].bdist < 18) {
        StandardKick(sprite[player].dir, player);
        sprite[player].ktimer = 16;
        set_offside_flags(player);
        LogAttempt(player, 35);
        LogBackpass(player);
    } else if (sprite[player].frame > 24 && player_last_touch == player && sprite[player].Struck == 0) {
        Aftertouch(player);
    }
}

/*
================
human_chipped

Plays the follow-through of a human-controlled player's chip kick and applies chip aftertouch while it runs
================
*/
void human_chipped(short player)
{
    short speed;    // our name

    if (sprite[player].ktimer == 0) {
        speed = 1;
    } else {
        speed = 0;
    }

    if (Animation(player, 38, speed, ACTION_PLAYER_RUNNING_TO_BALL) != 0) {
        ChipAftertouch(player);
    }
}

/*
================
human_throwing

A throw-in by a person. The button is held for the strength, and the stick turns the player, never away from the pitch. The release throws the ball:
with button 1 to the player pass_to, with button 4 where the player looks. After 300 steps the computer throws.
================
*/
void human_throwing(short player)
{
    short dir;
    short button;
    long angle;
    spinfo *item;
    static short old_button;

    dir = FakeJoystick(team);
    button = CheckFireButton(team);

    item = &sprite[player];

    if (item->zpos == 0) {
        if (dir == -1) {
            dir = item->dir;
        }

        item->Info++;
        if (item->Info > 300) {
            throwing(player);
            return;
        }

        if (sprite_xpos < CENTRELINE_X) {
            if (dir < 32 || dir > 223) {
                dir = 32;
            }
            if (dir == 192) {
                dir = 64;
            }
            if (dir > 96 && dir <= 160) {
                dir = 96;
            }
        } else {
            if (dir == 32 || dir == 0) {
                dir = 224;
            }
            if (dir == 64) {
                dir = 192;
            }
            if (dir == 96 || dir == 128) {
                dir = 160;
            }
        }
        item->dir = dir;

        if ((button == 4 || button == 1) && item->timer < 100) {
            old_button = button;
            item->timer += 2;
        } else if (item->timer) {
            item->zpos = 1;
        }
        item->frame = 0;
        Animation(player, 92, 1, 3);
    } else if (Animation(player, 92, 1, ACTION_PLAYER_WAITING_FOR_TOUCH)) {
        if (item->MotionFrame < 42) {
            MovementWithDirection(player, 32, item->dir, 1);
            CentreBall(player, 0);
            ball_with_player = player + 1;

            if (item->timer >= 24) {
                if (dir == 0) {
                    if (item->dir < 128) {
                        if (item->dir > 6) {
                            item->dir--;
                        }
                    } else {
                        if (item->dir < 250) {
                            item->dir++;
                        }
                    }
                }
                if (dir == 128) {
                    if (item->dir < 128) {
                        if (item->dir < 122) {
                            item->dir++;
                        }
                    } else {
                        if (item->dir > 134) {
                            item->dir--;
                        }
                    }
                }
            } else {
                item->dir = FindDirection256(sprite_xpos, sprite_ypos, sprite[pass_to].xpos, sprite[pass_to].ypos);
            }
        }

        if (item->MotionFrame >= 42 && item->Struck == 0) {
            if (old_button == 1) {
                angle = FindDirection256(sprite_xpos, sprite_ypos, sprite[pass_to].xpos, sprite[pass_to].ypos);
                item->dir = angle;
                NewAction(pass_to, ACTION_PLAYER_RECEIVING);
                item->timer = 0;
            } else {
                angle = item->dir;
                pass_to = -1;
            }

            throw_timer = 40;
            item->Struck++;
            player_last_kick = 0;

            ball_with_player = 0;
            player_last_touch = player;

            AngleToCoords(angle, (item->timer * 2867 + 0x38000) * VELOCITY_SCALE, 256);

            lastkick = player;
            xvball = MoveX;
            yvball = -MoveY;
            zvball = item->timer * 10240 + 0x50000;
            zball = 110;
            sprite[player].ktimer = 16;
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
human_goalkicking

A goal kick by a person. Button 4 is held for the strength, and the stick moves the place that the ball is aimed at, on the line through
the middle of the pitch, to the side. After 300 steps the computer kicks.
================
*/
void human_goalkicking(short player)
{
    short dir;
    short joy_dir;
    short button;
    spinfo *item;
    static short kickx = 0;

    joy_dir = FakeJoystick(team);
    button = CheckFireButton(team);
    dir = joy_dir;
    item = &sprite[player];

    if (item->zpos == 0) {
        if (joy_dir == -1) {
            dir = item->dir;
        }

        if (item->Info == 0) {
            PlayerLookatObject(player, 35);
            kickx = 0;
            item->MotionFrame = 0;
        }
        item->Info++;
        if (item->Info > 300) {
            kickx = 0;
            item->timer = rand() % 50 + 50;
            item->Info = 0;
            keeper_goalkicking(player);
            return;
        }

        item->dir = dir;
        if (button == 4 && item->timer < 100) {
            item->timer += 2;
            if (joy_dir == 224 || joy_dir == 192 || joy_dir == 160) {
                kickx -= 10;
            }
            if (joy_dir == 32 || joy_dir == 64 || joy_dir == 96) {
                kickx += 10;
            }
        } else if (item->timer) {
            item->zpos = 1;
            kickx = sprite_xpos + kickx;
            predicted_ypos = CENTRELINE_Y;
        }
    } else {
        predicted_ypos = CENTRELINE_Y;
        predicted_xpos = CENTRELINE_X;

        item->dir = FindDirection256(sprite_xpos, sprite_ypos, sprite[35].xpos, sprite[35].ypos);

        Animation(player, 253, item->Struck + 1, ACTION_KEEPER_WATCHING_GAME);

        if (item->frame > 15 && item->frame < 76) {
            MovementWithDirection(player, 84, item->dir, 1);
        }

        if (item->MotionFrame >= 76 && item->Struck == 0 && item->action != ACTION_KEEPER_WATCHING_GAME) {
            AngleToCoords(FindDirection256(sprite[35].xpos, sprite[35].ypos, kickx, CENTRELINE_Y),
                    (item->timer * 1024 + 0x90000) * VELOCITY_SCALE, 256);
            goalkick_xv = MoveX;
            goalkick_yv = -MoveY;
            goalkick_zv = item->timer * 1792 + 0x10000;

            lastkick = player;
            item->Struck = 1;
            xvball = goalkick_xv;
            yvball = goalkick_yv;
            zvball = goalkick_zv * 10;

            if (game_status != STATUS_WAIT_FOR_GOAL && game_status != STATUS_ACTIVATE_GOAL) {
                PlayBall();
            }
            set_offside_flags(player);
            item->ktimer = 16;

            find_ball_dir();
            IngameSFX(1, -1);

            player_last_touch = player;
            ball_with_keeper = 0;
            game_timer = 0;
            kickx = 0;
        }
    }
}

/*
================
human_dropkicking

The goalkeeper of a person has the ball in their hands. A button is held for the strength, and the stick turns the goalkeeper and moves the place
that the ball is aimed at to the side. The release decides: button 1 throws the ball to a team mate, button 8 lets it fall
to the goalkeeper's own feet, and any other kicks it. Without a button the goalkeeper walks. After 300 steps the computer kicks.
================
*/
void human_dropkicking(short player)
{
    short speedy;
    short direction;
    short dir;
    short joy_dir;
    short button;
    short temp;
    spinfo *item;
    static short kickx = 0;
    static short bowldir = 0;
    static short old_button;

    speedy = 0;
    dir = FakeJoystick(team);
    joy_dir = dir;
    button = CheckFireButton(team);

    item = &sprite[player];

    if (item->zpos == 0) {
        if (dir == -1) {
            dir = item->dir;
        }
        if (item->Info == 0) {
            kickx = 0;
        }
        item->Info++;
        if (item->Info > 300) {
            kickx = 0;
            item->timer = rand() % 50 + 50;
            item->Info = 0;
            keeper_kick_from_hands(player);
            return;
        }

        item->dir = dir;
        if (button && item->timer < 100) {
            old_button = button;
            item->timer += 2;
            if (joy_dir == 224 || joy_dir == 192 || joy_dir == 160) {
                kickx -= 10;
            }
            if (joy_dir == 32 || joy_dir == 64 || joy_dir == 96) {
                kickx += 10;
            }
        } else if (item->timer) {
            item->zpos = 1;
            kickx = sprite_xpos + kickx;
            predicted_ypos = CENTRELINE_Y;

            joy_dir = FakeJoystick(team);
            bowldir = -1;

            if ((joy_dir == 224 || joy_dir == 192 || joy_dir == 160) && yball < CENTRELINE_Y) {
                bowldir = 160;
            }
            if ((joy_dir == 224 || joy_dir == 192 || joy_dir == 160) && yball > CENTRELINE_Y) {
                bowldir = 224;
            }
            if ((joy_dir == 32 || joy_dir == 64 || joy_dir == 96) && yball < CENTRELINE_Y) {
                bowldir = 96;
            }
            if ((joy_dir == 32 || joy_dir == 64 || joy_dir == 96) && yball > CENTRELINE_Y) {
                bowldir = 32;
            }
            if (joy_dir == 128) {
                bowldir = 128;
            }
            if (joy_dir == 0) {
                bowldir = 0;
            }

            if ((sprite_ypos < CENTRELINE_Y && bowldir == 0) || (sprite_ypos > CENTRELINE_Y && bowldir == 128)) {
                item->frame = 80;
                item->timer = 100;
            }
        } else {
            dir = FakeJoystick(team);
            if (dir != -1) {
                if (dir < 64 || dir > 192) {
                    if (sprite_ypos < GOALLINE_TOP + 4) {
                        return;
                    }
                }
                if (dir > 64 && dir < 192) {
                    if (sprite_ypos > GOALLINE_BOTTOM - 4) {
                        return;
                    }
                }
                item->dir = dir;
                CentreBall(player, 0);
                AnimationLoop(player, 7, 1, 0);
                Movement(player, 0, 0);
            }
        }
    } else {
        if (old_button == 2) {
            predicted_ypos = CENTRELINE_Y;
            predicted_xpos = CENTRELINE_X;

            if (sprite_ypos < CENTRELINE_Y && bowldir == 0) {
                kickx = sprite_xpos;
                item->timer = 100;
                temp = rand() % 500;
                temp -= 250;
                kickx += temp;
                speedy = 1;
            } else if (sprite_ypos > CENTRELINE_Y && bowldir == 128) {
                kickx = sprite_xpos;
                item->timer = 100;
                temp = rand() % 500;
                temp -= 250;
                kickx += temp;
                speedy = 1;
            }
        }

        if (old_button == 8) {
            AngleToCoords(item->dir, 0xA000, 256);
            goalkick_xv = MoveX;
            goalkick_yv = -MoveY;
            goalkick_zv = 0xE000;
            lastkick = player;
            item->Struck = 1;
            xvball = goalkick_xv;
            yvball = goalkick_yv;
            zvball = goalkick_zv * 10;
            kickx = 0;

            if (game_status != STATUS_WAIT_FOR_GOAL && game_status != STATUS_ACTIVATE_GOAL) {
                PlayBall();
            }
            set_offside_flags(player);

            NewAction(player, ACTION_PLAYER_RUNNING_TO_BALL);
            controlled_player[team] = player;
            item->ktimer = 16;
            player_last_touch = player;
            ball_with_keeper = 0;
            game_timer = 0;
        } else if (old_button == 1) {
            pass_to = -1;
            if (bowldir >= 0) {
                // BUG: the team where the function wants the player, so it always looks through the first team
                pass_to = FindPassTargetInDir(team, bowldir);
            }
            if (pass_to == -1) {
                pass_to = closestplayer[team];
            }

            item->dir = FindDirection256(sprite[35].xpos, sprite[35].ypos, sprite[pass_to].xpos, sprite[pass_to].ypos);

            Animation(player, 256, 1, ACTION_KEEPER_WATCHING_GAME);

            if (item->frame > 9 && item->frame < 74) {
                MovementWithDirection(player, 64, item->dir, 1);
                CentreBall(player, 0);
            }

            if (item->MotionFrame >= 74 && item->Struck == 0 && item->bdist < 9 && item->action != ACTION_KEEPER_WATCHING_GAME) {
                AngleToCoords(item->dir, 0xA0000, 256);
                goalkick_xv = MoveX;
                goalkick_yv = -MoveY;
                goalkick_zv = 0x10000;

                lastkick = player;
                item->Struck = 1;
                xvball = goalkick_xv;
                yvball = goalkick_yv;
                zvball = goalkick_zv * 10;
                kickx = 0;

                if (game_status != STATUS_WAIT_FOR_GOAL && game_status != STATUS_ACTIVATE_GOAL) {
                    PlayBall();
                }
                possession = team;
                set_offside_flags(player);
                item->ktimer = 16;

                NewAction(pass_to, ACTION_PLAYER_RECEIVING);

                player_last_touch = player;
                ball_with_keeper = 0;
                game_timer = 0;
            }
        } else {
            if (speedy) {
                Animation(player, 254, item->Struck + 2, ACTION_KEEPER_WATCHING_GAME);
            } else {
                Animation(player, 254, item->Struck + 1, ACTION_KEEPER_WATCHING_GAME);
            }

            if (yball > CENTRELINE_Y) {
                item->dir = 0;
                if (item->frame > 113 && item->frame < 160) {
                    MovementWithDirection(player, 64, item->dir, 1);
                    CentreBall(player, 0);
                }
            } else {
                item->dir = 128;
                if (item->frame > 113 && item->frame < 160) {
                    MovementWithDirection(player, 64, item->dir, 1);
                    CentreBall(player, 0);
                }
            }

            if (item->MotionFrame >= 160 && item->Struck == 0 && item->bdist < 9 && item->action != ACTION_KEEPER_WATCHING_GAME) {
                direction = FindDirection256(sprite[35].xpos, sprite[35].ypos, kickx, CENTRELINE_Y);
                if (speedy) {
                    AngleToCoords(direction, item->timer * 3072 + 0x90000, 256);
                } else {
                    AngleToCoords(direction, item->timer * 1024 + 0x90000, 256);
                }
                goalkick_xv = MoveX;
                goalkick_yv = -MoveY;
                goalkick_zv = item->timer * 2048 + 0x10000;

                if (speedy) {
                    goalkick_zv >>= 1;
                }
                lastkick = player;
                item->Struck = 1;
                xvball = goalkick_xv;
                yvball = goalkick_yv;
                zvball = goalkick_zv * 10;
                kickx = 0;
                if (game_status != STATUS_WAIT_FOR_GOAL && game_status != STATUS_ACTIVATE_GOAL) {
                    PlayBall();
                }
                set_offside_flags(player);
                item->ktimer = 16;

                find_ball_dir();
                IngameSFX(1, -1);

                player_last_touch = player;
                ball_with_keeper = 0;
                game_timer = 0;
            }

            if (item->action == ACTION_KEEPER_WATCHING_GAME && game_status == STATUS_ACTIVATE_KICK_FROM_HANDS) {
                kickx = 0;
                game_status = STATUS_GAME_IN_PROGRESS;
                ball_with_keeper = 0;
            }
        }
    }
}

/*
================
player_celebration_freestyle

The scorer of a goal as long as the person with the pad wants to celebrate: runs with the button and the stick, and without the button
begins one of the celebrations. To press the button, let it go and press it once more ends it. Too long a celebration can cost a booking.
================
*/
void player_celebration_freestyle(short player)
{
    short dir;
    short button;

    dir = FakeJoystick(team);
    button = CheckFireButton(team);

    if (InputType[team]) {
        if (button == 0 && sprite[player].Hit == 0) {
            sprite[player].Hit = 1;
        }
        if (button && sprite[player].Hit == 1) {
            sprite[player].Hit = 2;
        }
        if (button == 0 && sprite[player].Hit == 2) {
            ClearCelebration();
            return;
        }
    }

    sprite[player].timer++;

    if (sprite[player].timer > 250 - referee_venom) {
        if (rand() % 200 == referee_sight && PracticeFlag == 0 && referee_action == 0) {
            booking_pending = 1;
            fouling_player = player;
        }
    }

    if (button) {
        if (dir != -1) {
            sprite[player].dir = dir;
            AnimationLoop(player, 13, 1, 0);
            Movement(player, 0, 0);
        } else {
            AnimationLoop(player, 0, 1, 0);
        }
    } else {
        if (dir != -1) {
            NewAction(player, ACTION_PLAYER_CELEBRATION);
            sprite[player].Info = 9;
        } else {
            NewAction(player, ACTION_PLAYER_CELEBRATION);
            sprite[player].Info = 0;
        }
    }

    PitchChecking(player);
}

/*
================
human_corner

A corner by a person. A button is held for the strength, and the stick moves the place that the ball is aimed at along the goal line,
or raises the ball when it points away from the pitch. Button 1 passes to pass_to instead. After 300 steps the computer takes it.
================
*/
void human_corner(short player)
{
    long kickpower;
    short origdir;
    short button;
    short dir;
    spinfo *item;
    static short kicky = 0;
    static short kickz = 0;
    static short power = 0;
    static short old_button;

    origdir = FakeJoystick(team);
    button = CheckFireButton(team);

    item = &sprite[player];
    dir = origdir;

    if (item->zpos == 0) {
        if (origdir == -1) {
            dir = item->dir & 224;
        }

        item->Info++;
        if (item->Info > 300) {
            kicky = 0;
            kickz = 0;
            power = 0;
            corner_taking(player);
            return;
        }

        item->dir = dir;
        if ((button == 4 || button == 1 || item->timer) && item->timer < 100) {
            old_button = button;
            item->timer += 2;

            if (button) {
                power += 2;
            }
            if (dir == 224 || dir == 0 || dir == 32) {
                kicky -= 2;
            }
            if (dir == 160 || dir == 128 || dir == 96) {
                kicky += 2;
            }
            if (sprite_xpos < CENTRELINE_X) {
                cornerdir = 64;
                if (dir == 224 || dir == 192 || dir == 160) {
                    kickz += 2;
                }
            } else {
                cornerdir = 192;
                if (dir == 32 || dir == 64 || dir == 96) {
                    kickz += 2;
                }
            }
        }

        if (item->timer >= 100 || (button == 0 && origdir == -1 && power)) {
            item->zpos = 1;
            if (sprite_ypos < CENTRELINE_Y) {
                kicky += GOALLINE_TOP + 100;
            } else {
                kicky += GOALLINE_BOTTOM - 100;
            }
        }
    } else {
        if (item->Struck == 0) {
            ball_with_keeper = 0;
        }
        clear_offside_flags();

        item->dir = FindDirection8(sprite_xpos, sprite_ypos, sprite[35].xpos, sprite[35].ypos, player);

        if (Animation(player, 75, 1, ACTION_PLAYER_WAITING_FOR_TOUCH)) {
            if (item->MotionFrame > 23 && item->Struck == 0) {
                if (old_button == 1) {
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
                    player_last_kick = 0;
                    kickpower = power * 4608 + 0x70000;
                    AngleToCoords(FindDirection256(sprite[35].xpos, sprite[35].ypos, CENTRELINE_X, kicky), kickpower, 256);
                    xvball = MoveX;
                    yvball = -MoveY;
                    zvball = (kickz * 1024 + 0x10000) * 10;

                    lastkick = player;
                    corner_timer = 75;
                    item->Struck = 1;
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
            } else if (item->ktimer) {
                CornerAftertouch(player);
            } else if (item->Struck == 0) {
                MovementWithDirection(player, 125, item->bdir, 1);
            }
        }
    }
}

/*
================
human_spfk_taking

A free kick near the goal by a person. A button is held for the time of the run-up, and the stick moves the direction to the side of the goal's middle
or raises the ball when it points away from the goal. Button 1 passes to pass_to instead. The strength is always the same.
================
*/
void human_spfk_taking(short player)
{
    short joydir;
    short button;
    short dir;
    spinfo *item;
    static short kickx = 0;
    static short kickz = 0;
    static short power = 0;
    static long angle;
    static short old_button;

    joydir = FakeJoystick(team);
    button = CheckFireButton(team);

    item = &sprite[player];
    dir = joydir;

    if (item->zpos == 0) {
        if (joydir == -1) {
            dir = item->dir & 224;
        }
        item->dir = dir;

        if ((button == 4 || button == 1 || item->timer) && item->timer < 128) {
            old_button = button;
            if (item->timer == 0) {
                kickz = 0;
                kickx = 0;
                power = 0;
            }

            item->timer += 2;

            if (button) {
                power += 2;
            }

            if (joydir == 32 || joydir == 64 || joydir == 96) {
                kickx -= 2;
            }
            if (joydir == 160 || joydir == 192 || joydir == 224) {
                kickx += 2;
            }
            if (sprite_ypos > CENTRELINE_Y) {
                if (joydir == 224 || joydir == 0 || joydir == 32) {
                    kickz += 2;
                }
            } else {
                if (joydir == 160 || joydir == 128 || joydir == 96) {
                    kickz += 2;
                }
            }
        } else if (item->timer >= 128) {
            item->zpos = 1;
            if (team == which_way) {
                angle = FindDirection256(sprite_xpos, sprite_ypos, CENTRELINE_X, GOALLINE_BOTTOM);
                spfkdir = 128;
                angle += kickx / 5;
                angle &= 255;
            } else {
                angle = FindDirection256(sprite_xpos, sprite_ypos, CENTRELINE_X, GOALLINE_TOP);
                spfkdir = 0;
                angle -= kickx / 5;
                angle &= 255;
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

        if (item->MotionFrame > 23 && item->Struck == 0) {
            if (old_button == 1) {
                WeakPassKick(FindDirection256(sprite_xpos, sprite_ypos, sprite[pass_to].xpos, sprite[pass_to].ypos), player);
                item->ktimer = 1;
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
                power = 128;

                player_last_kick = 0;

                AngleToCoords(angle, 0x100000, 256);
                xvball = MoveX;
                yvball = -MoveY;
                zvball = (kickz * 1024 + 0xB000) * 10;

                lastkick = player;

                spfk_timer = 30;
                item->Struck = 1;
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
        } else if (item->ktimer) {
            SPFKAftertouch(player);
        } else if (item->Struck == 0) {
            MovementWithDirection(player, 125, item->bdir, 1);
        }
    }
}

/*
================
human_freekick_taking

A free kick far from the goal by a person: like human_spfk_taking(), but the time that the button is held is the strength.
After 300 steps the player kicks by themselves, weakly.
================
*/
void human_freekick_taking(short player)
{
    short joydir;
    short button;
    short dir;
    spinfo *item;
    static short kickx = 0;
    static short kickz = 0;
    static short power = 0;
    static long angle;
    static short old_button;

    joydir = FakeJoystick(team);
    button = CheckFireButton(team);

    item = &sprite[player];
    dir = joydir;

    if (item->zpos == 0) {
        if (joydir == -1) {
            dir = item->dir & 224;
        }

        item->Info++;
        if (item->Info > 300) {
            // BUG: angle is still that of the free kick before, so this one goes in the same direction
            kickx = 0;
            kickz = 0;
            item->zpos = 1;
            power = 1;
        } else {
            item->dir = dir;
            if ((button == 4 || button == 1) && item->timer < 128) {
                old_button = button;

                if (item->timer == 0) {
                    kickz = 0;
                    kickx = 0;
                    power = 0;
                }

                item->timer += 2;

                if (button) {
                    power += 2;
                }

                if (joydir == 32 || joydir == 64 || joydir == 96) {
                    kickx -= 2;
                }
                if (joydir == 160 || joydir == 192 || joydir == 224) {
                    kickx += 2;
                }
                if (team == which_way) {
                    if (joydir == 224 || joydir == 0 || joydir == 32) {
                        kickz += 2;
                    }
                } else {
                    if (joydir == 160 || joydir == 128 || joydir == 96) {
                        kickz += 2;
                    }
                }
            } else if (item->timer) {
                item->zpos = 1;
                if (team == which_way) {
                    angle = FindDirection256(sprite_xpos, sprite_ypos, CENTRELINE_X, GOALLINE_BOTTOM);
                    spfkdir = angle & 224;
                    angle += kickx / 5;
                    angle &= 255;
                } else {
                    angle = FindDirection256(sprite_xpos, sprite_ypos, CENTRELINE_X, GOALLINE_TOP);
                    spfkdir = angle & 224;
                    angle -= kickx / 5;
                    angle &= 255;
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

        if (item->MotionFrame > 23 && item->Struck == 0) {
            indirect = player;
            if (old_button == 1) {
                WeakPassKick(FindDirection256(sprite_xpos, sprite_ypos, sprite[pass_to].xpos, sprite[pass_to].ypos), player);
                item->ktimer = 1;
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
                AngleToCoords(angle, power * 2048 + 0x80000, 256);
                xvball = MoveX;
                yvball = -MoveY;
                zvball = (kickz * 640 + 0x18000) * 10;

                lastkick = player;

                freekick_timer = 30;
                item->Struck = 1;
                PlayBall();
                possession = team;
                set_offside_flags(player);
                item->ktimer = 16;
                player_last_touch = player;
                last_team[team] = player;
                kickx = 0;
                power = 0;
                kickz = 0;
                find_ball_dir();
                IngameSFX(3, -1);
            }
        } else if (item->ktimer) {
            Aftertouch(player);
        } else if (item->Struck == 0) {
            MovementWithDirection(player, 125, item->bdir, 1);
        }
    }
}

/*
================
human_taking_penalty

A penalty kick by a person. The player first backs away from the ball for a run-up, then aims with the sweeping marker and holds the
button for power. Releasing the button or reaching full power starts the kick.
================
*/
void human_taking_penalty(short player)
{
    short dir;
    short button;
    spinfo *item;
    short dist;    // our name
    static short runup;
    static short power;

    dir = FakeJoystick(team);
    button = CheckFireButton(team);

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
        power = 0;
    } else {
        PenaltyMarker();

        scroll_target = 36;

        if (button != 0) {
            power += 2;
        }

        if (dir == 64) {
            sprite[36].xpos++;
        }
        if (dir == 192) {
            sprite[36].xpos--;
        }

        if ((button == 0 && power != 0) || power > 50) {
            sprite[36].frame = 12;
            NewAction(player, ACTION_PEN_TAKING);
            sprite[player].Info = power;
            penalty_timer = 75;
        }
    }
}

/*
================
human_dribble_shot

Steers the player towards the pad direction during the run-up, slows or centres the ball before contact, strikes the shot and applies aftertouch
================
*/
void human_dribble_shot(short player)
{
    long temp;
    short dir;
    short yourdir;

    dir = FakeJoystick(team);
    yourdir = sprite[player].dir;

    if (sprite[player].MotionFrame < 8) {
        if (dir < yourdir) {
            temp = yourdir - dir;
            temp -= 128;
            if (temp < 0) {
                sprite[player].dir -= 8;
            } else {
                sprite[player].dir += 8;
            }
        } else {
            temp = dir - yourdir;
            temp -= 128;
            if (temp < 0) {
                sprite[player].dir += 8;
            } else {
                sprite[player].dir -= 8;
            }
        }
    }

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
    } else if (sprite[player].frame >= 8 && sprite[player].Struck == 0 && player_last_touch == player && sprite[player].bdist < 18) {
        ShotKick(sprite[player].dir, player);
        LogAttempt(player, 35);
    } else if (player_last_touch == player && sprite[player].Struck != 0) {
        Aftertouch(player);
    } else {
        sprite[player].ATtimer = 0;
    }
}

/*
================
human_defensive_heading

Plays a human-controlled player's defensive header, steering into the stick direction and heading the ball when it is within jumping reach
================
*/
void human_defensive_heading(short player)
{
    short dir;    // our name

    dir = FakeJoystick(team);

    if (Animation(player, 95, 2, ACTION_PLAYER_RUNNING_TO_BALL) != 0) {
        if (dir != -1) {
            sprite[player].dir = dir;
        }

        if (AmIThereJump(sprite_xpos, sprite_ypos, xball, yball, 16, sprite[player].Power / 4 + 160) == 0 && sprite[player].Struck == 0) {
            check_offside_flags(player);
            HeadKick(sprite[player].dir, player);
            LogAttempt(player, 12);
            backpass_team = -1;
            backpass_timer = -1;

            set_offside_flags(player);
            sprite[player].ktimer = 0;
        }
    }
}

/*
================
human_power_heading

Plays a human-controlled player's running power header, steering into the stick direction, moving forward early in the jump, and heading the ball
when it is within reach
================
*/
void human_power_heading(short player)
{
    short dir;    // our name

    dir = FakeJoystick(team);

    if (Animation(player, 97, 2, ACTION_PLAYER_RUNNING_TO_BALL) != 0) {
        sprite[player].timer2 += 2;

        if (dir != -1) {
            sprite[player].dir = dir;
        }
        if (sprite[player].timer2 < 125) {
            Movement(player, 0, 0);
        }
        if (AmIThereJump(sprite_xpos, sprite_ypos, xball, yball, 16, sprite[player].Power / 4 + 160) == 0 && sprite[player].Struck == 0) {
            check_offside_flags(player);
            HeadKick(sprite[player].dir, player);

            LogAttempt(player, 12);
            backpass_team = -1;
            backpass_timer = -1;

            set_offside_flags(player);
            sprite[player].ktimer = 0;
        }
    }
}

/*
================
PenaltyMarker

Sweeps the penalty aiming marker back and forth across the goal mouth and keeps the camera focused on it
================
*/
void PenaltyMarker(void)
{
    sprite[36].frame = 13;

    if (sprite[36].dir == 0) {
        sprite[36].xpos += 4;
    } else {
        sprite[36].xpos -= 4;
    }
    if (sprite[36].xpos > GOALPOST_RIGHT + 2) {
        sprite[36].dir = 1;
    }
    if (sprite[36].xpos < GOALPOST_LEFT - 2) {
        sprite[36].dir = 0;
    }
    scroll_target = 36;
}

/*
================
FindCompPassTarget

Picks the best teammate in front of Player who is within passing range and not blocked by an opponent. Returns the teammate's sprite index, or -1 if
none is open.
================
*/
short FindCompPassTarget(short Player)
{
    short pass = -1;
    short bad;
    short i;
    short j;
    short who;
    short dir;
    short temp;
    short temp2;
    short worst;
    short opp;    // our name
    short oppdir;    // our name
    short vision;    // our name

    worst = 10000;

    for (i = 1; i < 11; i++) {
        who = position_swap_table[Player / 16][i];
        if (Player == who) {
            continue;
        }
        if (sprite[who].disabled != 0) {
            continue;
        }

        dir = (sprite[who].bdir + 128) & 255;
        temp = abs(dir - sprite[Player].dir);
        if (temp > 128) {
            temp = 256 - temp;
        }
        if (temp <= 56) {
            bad = 0;
            for (j = 1; j < 11; j++) {
                opp = position_swap_table[(Player / 16) ^ 1][j];
                if (sprite[opp].bdist <= sprite[who].bdist) {
                    oppdir = (sprite[opp].bdir + 128) & 255;
                    temp2 = abs(oppdir - dir);
                    if (temp2 > 128) {
                        temp = 256 - temp2;    // BUG: overwrites temp instead of temp2
                    }
                    if (temp2 <= 32) {
                        bad++;
                    }
                }
            }

            if (bad == 0) {
                temp /= 8;
                temp++;

                vision = sprite[Player].Passing * 8 + 500;

                if (sprite[who].bdist <= vision) {
                    temp *= sprite[who].bdist / 32;

                    if (temp < worst) {
                        worst = temp;
                        pass = who;
                    }
                }
            }
        }
    }

    return pass;
}

/*
================
FindPassTarget

Picks the best available teammate in front of Player to receive a pass, preferring smaller angles and shorter distances within passing range.
Returns the teammate's sprite index, or -1 if none is suitable.
================
*/
short FindPassTarget(short Player)
{
    short pass = -1;
    short i;
    short who;
    short temp;
    short worst;
    short dir;    // our name
    short vision;    // our name

    worst = 10000;

    for (i = 1; i < 11; i++) {
        who = position_swap_table[Player / 16][i];
        if (Player != who) {
            if (sprite[who].disabled == 0) {
                dir = (sprite[who].bdir + 128) & 255;
                temp = abs(dir - sprite[Player].dir);
                if (temp > 128) {
                    temp = 256 - temp;
                }
                if (temp <= 56) {
                    temp /= 8;
                    temp++;

                    vision = sprite[Player].Passing * 8 + 500;

                    if (sprite[who].bdist <= vision) {
                        temp *= sprite[who].bdist / 32;

                        if (temp < worst) {
                            worst = temp;
                            pass = who;
                        }
                    }
                }
            }
        }
    }

    return pass;
}

/*
================
FindPassTargetInDir

Picks the best teammate in direction Dir from Player within a fixed range, preferring smaller angles and shorter distances. Returns the
teammate's sprite index, or -1 if none is suitable.
================
*/
short FindPassTargetInDir(short Player, short Dir)
{
    short pass = -1;
    short i;
    short who;
    short temp;
    short vision;
    short worst;
    short dir;    // our name

    worst = 10000;

    for (i = 1; i < 11; i++) {
        who = position_swap_table[Player / 16][i];
        if (Player != who) {
            dir = (sprite[who].bdir + 128) & 255;
            temp = abs(dir - Dir);
            if (temp > 128) {
                temp = 256 - temp;
            }
            if (temp <= 48) {
                temp /= 8;
                temp++;
                vision = 1000;
                if (sprite[who].bdist <= vision) {
                    temp *= sprite[who].bdist / 32;

                    if (temp < worst) {
                        worst = temp;
                        pass = who;
                    }
                }
            }
        }
    }

    return pass;
}

/*
================
Aftertouch

Curls the ball after a kick according to the pad direction for a human team or the player's stored aftertouch direction for the computer. Pulling back
lifts the ball and pushing forward dips it.
================
*/
void Aftertouch(short player)
{
    short playerdir;
    short dir;
    short temp;

    sprite[player].dir &= 0xE0;
    playerdir = sprite[player].dir;
    dir = FakeJoystick(team);

    if (InputType[team] != 0) {
        if (sprite[player].ktimer != 0) {
            if (dir != -1 && dir != playerdir) {
                if (freekick_timer == 0) {
                    switch ((playerdir - dir) & 255) {
                    case 96:
                    case 160:
                        curl_z += 12800;
                        break;
                    case 128:
                        curl_z += 17920;
                        break;
                    }
                }

                temp = AfterTouchTable[playerdir / 32][dir / 32][0] * sprite[player].ktimer / 16;
                curl_x += temp;
                temp = AfterTouchTable[playerdir / 32][dir / 32][1] * sprite[player].ktimer / 16;
                curl_y += temp;
                curl_timer++;
            }
            if (dir == playerdir) {
                if (zvball > -32768) {
                    curl_z -= 7680;
                    curl_timer++;
                }
            }
        }
    } else {
        if (sprite[player].ATtimer != 0) {
            if (sprite[player].ATdir != -1 && sprite[player].ATdir != playerdir) {
                if (freekick_timer == 0) {
                    switch ((playerdir - sprite[player].ATdir) & 255) {
                    case 96:
                    case 160:
                        curl_z += 12800;
                        break;
                    case 128:
                        curl_z += 17920;
                        break;
                    }
                }

                temp = AfterTouchTable[playerdir / 32][sprite[player].ATdir / 32][0] * sprite[player].ATtimer / 16;
                curl_x += temp;
                temp = AfterTouchTable[playerdir / 32][sprite[player].ATdir / 32][1] * sprite[player].ATtimer / 16;
                curl_y += temp;
                curl_timer++;
            }
            if (sprite[player].ATdir == playerdir) {
                if (zvball > -32768) {
                    curl_z -= 7680;
                    curl_timer++;
                }
            }
        }
    }
}

/*
================
ChipAftertouch

Curls a chipped ball sideways or back according to the pad direction while the kick timer is running
================
*/
void ChipAftertouch(short player)
{
    short playerdir;    // our name
    short dir;    // our name

    sprite[player].dir &= 0xE0;
    playerdir = sprite[player].dir;
    dir = FakeJoystick(team);

    if (sprite[player].ktimer != 0) {
        if (dir != -1) {
            curl_x += ChipAfterTouchTable[playerdir / 32][dir / 32][0] * sprite[player].ktimer / 16;
            curl_y += ChipAfterTouchTable[playerdir / 32][dir / 32][1] * sprite[player].ktimer / 16;
            curl_timer++;
        }
    }
}

/*
================
SPFKAftertouch

Applies curl and dip to a direct free kick while the kick window lasts. A human-controlled team steers the curl with the stick;
a computer team uses the player's preset aftertouch direction and timer.
================
*/
void SPFKAftertouch(short player)
{
    short temp;
    short temp2;
    short dir;
    short currentdir;

    dir = FakeJoystick(team);

    if (InputType[team] != 0) {
        if (sprite[player].ktimer != 0) {
            temp = sprite[player].ktimer;

            if (dir != -1 && dir != spfkdir) {
                currentdir = FindDirection256(0, 0, xvball / 4096, yvball / 4096);

                switch ((spfkdir - dir) & 255) {
                case 0:
                case 32:
                case 224:
                    curl_z -= 3584;
                    break;
                }

                switch ((spfkdir - dir) & 255) {
                case 32:
                case 64:
                case 96:
                    currentdir += 64;
                    currentdir &= 255;
                    break;

                case 160:
                case 192:
                case 224:
                    currentdir -= 64;
                    currentdir &= 255;
                    break;

                default:
                    MoveX = 0;
                    MoveY = 0;
                    break;
                }

                AngleToCoords(currentdir, temp * 50, 255);

                curl_x -= MoveX;
                curl_y += MoveY;

                curl_timer++;
            }
        }
    } else {
        if (sprite[player].ATtimer != 0) {
            temp = sprite[player].ATtimer;
            temp2 = temp;
            if (temp > 16) {
                temp2 = 16;
                temp = 32 - temp;
            }

            switch ((spfkdir - sprite[player].ATdir) & 255) {
            case 0:
            case 32:
            case 224:
                curl_z -= 3584;
                break;
            }

            temp2 = AfterTouchTable[spfkdir / 32][sprite[player].ATdir / 32][0] * temp2 / 48;
            curl_x += temp2;

            if (curl_x < 0 && xvball > 0) {
                if (spfkdir != 0) {
                    temp = abs(AfterTouchTable[spfkdir / 32][sprite[player].ATdir / 32][0]) * temp / 48;
                    curl_y += temp;
                } else {
                    temp = abs(AfterTouchTable[spfkdir / 32][sprite[player].ATdir / 32][0]) * temp / 48;
                    curl_y -= temp;
                }
            } else if (curl_x > 0 && xvball < 0) {
                if (spfkdir != 0) {
                    temp = abs(AfterTouchTable[spfkdir / 32][sprite[player].ATdir / 32][0]) * temp / 48;
                    curl_y += temp;
                } else {
                    temp = abs(AfterTouchTable[spfkdir / 32][sprite[player].ATdir / 32][0]) * temp / 48;
                    curl_y -= temp;
                }
            }
            curl_timer++;
        }
    }
}

/*
================
CornerAftertouch

Applies swerve to a corner kick relative to the initial corner direction, using the pad for a human team and the stored aftertouch direction for the
computer
================
*/
void CornerAftertouch(short player)
{
    short temp;
    short dir;    // our name

    dir = FakeJoystick(team);

    if (InputType[team] != 0) {
        if (sprite[player].ktimer != 0) {
            temp = 3;
            if (dir != -1 && dir != cornerdir) {
                curl_x += AfterTouchTable[cornerdir / 32][dir / 32][0] * temp / 16;
                curl_y += AfterTouchTable[cornerdir / 32][dir / 32][1] * temp / 16;
                curl_timer++;
            }
        }
    } else {
        if (sprite[player].ATtimer != 0) {
            temp = 4;
            curl_x += AfterTouchTable[cornerdir / 32][sprite[player].ATdir / 32][0] * temp / 16;
            curl_y += AfterTouchTable[cornerdir / 32][sprite[player].ATdir / 32][1] * temp / 16;
            curl_timer++;
        }
    }
}

/*
================
FakeJoystick

Returns the team's current stick direction as an angle on the 256-step circle (0 to 224 in steps of 32), or -1 when neutral
================
*/
short FakeJoystick(short Team)
{
    short dir;

    dir = joystick[Team];

    if (dir != -1) {
        dir *= 32;
    }
    return dir;
}

/*
================
CheckFireButton

Returns the current fire button state for Team
================
*/
short CheckFireButton(short Team)
{
    short button;    // our name

    button = fire_button[Team];

    return button;
}

/*
================
Bump

Handles a collision between You and an opponent Them during open play. Depending on their directions and strength, Them stumbles or
falls, both players are nudged apart with pad vibration, and a push from behind can draw a foul and a free kick.
================
*/
void Bump(short You, short Them)
{
    short YourDir;
    short TheirDir;    // our name
    short angle;

    YourDir = sprite[You].dir;
    TheirDir = sprite[Them].dir;
    angle = (YourDir & 224) - (TheirDir & 224);

    if (game_status != STATUS_GAME_IN_PROGRESS || player_last_touch == You) {
        return;
    }

    if (angle <= 64 || angle >= 192) {
        if (sprite[Them].action < ACTION_PLAYER_RECEIVING) {
            if (sprite[You].Power >= sprite[Them].Power || sprite[You].action == ACTION_PLAYER_STANDING ||
                    sprite[You].action == ACTION_PLAYER_FOOT_ON_BALL) {
                NewAction(Them, ACTION_PLAYER_STUMBLE);

                AngleToCoords(YourDir, 6, 256);
                sprite[Them].xpos_long += MoveX * 65536;
                sprite[Them].ypos_long -= MoveY * 65536;
                sprite[Them].xpos = sprite[Them].xpos_long / 65536;
                sprite[Them].ypos = sprite[Them].ypos_long / 65536;
                ShockValue[Them / 16].Timer[0] = 8;

                AngleToCoords((YourDir + 128) & 255, 6, 256);
                sprite_xpos_long += MoveX * 65536;
                sprite_ypos_long -= MoveY * 65536;
                sprite_xpos = sprite_xpos_long / 65536;
                sprite_ypos = sprite_ypos_long / 65536;
                ShockValue[You / 16].Timer[1] = 4;

                if ((angle <= 32 || angle >= 224) && game_status == STATUS_GAME_IN_PROGRESS) {
                    if (rand() % 500 < referee_sight && PushRule != 0 && zball < 40 && push_timer != 0 && sprite[Them].bdist < 64) {
                        if (game_status == STATUS_GAME_IN_PROGRESS && CheckBias(team) == 0 && PracticeFlag == 0) {
                            victim_player = sprite[You].Info = Them;
                            game_status = STATUS_WAIT_FOR_FOUL;
                            NewAction(victim_player, ACTION_PLAYER_FALLEN_FORWARDS);
                            IngameSFX(15, -1);
                            InfoBar(14, 0, 0);
                            Fouls[team]++;
                            game_timer = 0;
                            freekick_x = sprite[sprite[You].Info].xpos;
                            freekick_y = sprite[sprite[You].Info].ypos;
                            SetUpSoccerFever(team ^ 1, sprite[sprite[You].Info].xpos, sprite[sprite[You].Info].ypos);
                            fouling_team = team;
                            fouling_player = You;
                            sprite[32].action = EXTRA_REFEREE_IS_WHISTLING;
                            sprite[32].saction = EXTRA_REFEREE_ON_PATROL;
                            if (referee_action != 0) {
                                sprite[32].saction = referee_action;
                            }
                            sprite[32].Info = 2;
                        }
                    }
                }

                push_timer = 50;
            }

            if (sprite[Them].poss != 0) {
                sprite[Them].ktimer = 2;
                PushVelocity(sprite[Them].dir, Them);
                set_offside_flags(Them);
            }
        }
    } else if (sprite[Them].action < ACTION_PLAYER_RECEIVING) {
        if (player_last_touch == Them) {
            ShockValue[Them / 16].Timer[0] = 8;
            NewAction(Them, ACTION_PLAYER_FALLEN_FORWARDS);
            IngameSFX(15, -1);
        } else if (sprite[Them].poss != 0) {
            ShockValue[Them / 16].Timer[1] = 2;
            sprite[Them].ktimer = 2;
            PushVelocity(sprite[Them].dir, Them);
            set_offside_flags(Them);
        }
    }
}

/*
================
PitchChecking

Keeps a player's next position within the pitch perimeter and stops them from walking through the goalposts
================
*/
void PitchChecking(short player)
{
    if (sprite[player].dir > 64 && sprite[player].dir < 192) {
        if (sprite_ypos > GOALLINE_BOTTOM + 16) {
            sprite_ypos_long = (GOALLINE_BOTTOM + 16) << 16;
            sprite_ypos = GOALLINE_BOTTOM + 16;
        }
    }
    if (sprite[player].dir < 64 || sprite[player].dir > 192) {
        if (sprite_ypos < GOALLINE_TOP - 16) {
            sprite_ypos_long = (GOALLINE_TOP - 16) << 16;
            sprite_ypos = GOALLINE_TOP - 16;
        }
    }
    if (sprite[player].dir > 0 && sprite[player].dir < 128) {
        if (((sprite_xpos >= GOALPOST_LEFT - 3 && sprite_xpos <= GOALPOST_LEFT + 3) ||
                (sprite_xpos >= GOALPOST_RIGHT - 3 && sprite_xpos <= GOALPOST_RIGHT + 3)) &&
                sprite_ypos < GOALLINE_TOP + 3 && sprite_ypos > GOALLINE_TOP - 28) {
            sprite_xpos_long = sprite[player].xpos_long;
            sprite_xpos = sprite[player].xpos;
        }

        if (((sprite_xpos >= GOALPOST_LEFT - 3 && sprite_xpos <= GOALPOST_LEFT + 3) ||
                (sprite_xpos >= GOALPOST_RIGHT - 3 && sprite_xpos <= GOALPOST_RIGHT + 3)) &&
                sprite_ypos > GOALLINE_BOTTOM - 3 && sprite_ypos < GOALLINE_BOTTOM + 28) {
            sprite_xpos_long = sprite[player].xpos_long;
            sprite_xpos = sprite[player].xpos;
        }

        if (sprite_xpos > TOUCHLINE_RIGHT + 16) {
            sprite_xpos_long = (TOUCHLINE_RIGHT + 16) << 16;
            sprite_xpos = TOUCHLINE_RIGHT + 16;
        }
    }

    if (((sprite_xpos >= GOALPOST_LEFT - 3 && sprite_xpos <= GOALPOST_LEFT + 3) ||
            (sprite_xpos >= GOALPOST_RIGHT - 3 && sprite_xpos <= GOALPOST_RIGHT + 3)) &&
            sprite_ypos < GOALLINE_TOP + 3 && sprite_ypos > GOALLINE_TOP - 28) {
        sprite_xpos_long = sprite[player].xpos_long;
        sprite_xpos = sprite[player].xpos;
    }

    if (((sprite_xpos >= GOALPOST_LEFT - 3 && sprite_xpos <= GOALPOST_LEFT + 3) ||
            (sprite_xpos >= GOALPOST_RIGHT - 3 && sprite_xpos <= GOALPOST_RIGHT + 3)) &&
            sprite_ypos > GOALLINE_BOTTOM - 3 && sprite_ypos < GOALLINE_BOTTOM + 28) {
        sprite_xpos_long = sprite[player].xpos_long;
        sprite_xpos = sprite[player].xpos;
    }

    if (sprite_xpos < TOUCHLINE_LEFT - 16) {
        sprite_xpos_long = (TOUCHLINE_LEFT - 16) << 16;
        sprite_xpos = TOUCHLINE_LEFT - 16;
    }
}

/*
================
LogAttempt

Records a shot attempt and raises crowd excitement if the ball is within distance yards of the opposing goal and the player is facing it.
Returns 1 when an attempt is logged, 0 otherwise.
================
*/
short LogAttempt(short player, short distance)
{
    short where;

    if (team == which_way) {
        where = GOALLINE_BOTTOM;
    } else {
        where = GOALLINE_TOP;
    }

    if (FindDistance(xball, yball, CENTRELINE_X, where) < distance * YARD_SCALE) {
        if (AngleCheck(FindDirection256(xball, yball, CENTRELINE_X, where), sprite[player].dir, 32) >= 0) {
            AddToExcitement(500);
            Attempts[team]++;
            shot_timer = 150;

            return 1;
        }
    }
    return 0;
}

/*
================
LogBackpass

Starts the backpass window for the kicking team when the backpass rule is on, or clears it when the rule is off
================
*/
void LogBackpass(short player)
{
    if (BackpassRule != 0) {
        backpass_team = team;
        backpass_timer = 200;
    } else {
        backpass_team = -1;
        backpass_timer = 0;
    }
}

/*
================
AngleCheck

Computes the shortest angular difference between dir1 and dir2 on the 256-step circle. Returns that difference if it is within angle, or -1
otherwise.
================
*/
short AngleCheck(short dir1, short dir2, short angle)
{
    short temp;

    if (dir1 < dir2) {
        temp = dir2 - dir1;
    } else {
        temp = dir1 - dir2;
    }
    if (temp > 128) {
        temp = 256 - temp;
    }
    return temp <= angle ? temp : -1;
}
