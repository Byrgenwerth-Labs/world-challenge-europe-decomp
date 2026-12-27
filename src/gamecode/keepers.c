// keepers.c -- the goalkeepers: watching the ball, diving, catching and pushing it away, goal kicks and kicks out of the hands

#include "common.h"

short Diving_Style;
short Dive_Dir;

/*
================
keeper_collecting_goalkick

Puts the ball on its place for the goal kick and lets the goalkeeper run to where his run-up begins
================
*/
void keeper_collecting_goalkick(short player)
{
    short run_up;

    ball_with_keeper = 0;
    if (goalkick_y < CENTRELINE_Y) {
        run_up = -68;
    } else if (goalkick_y >= CENTRELINE_Y) {
        run_up = 68;
    }

    sprite[35].xpos = goalkick_x;
    sprite[35].ypos = goalkick_y;
    zball = 0;
    NoPlay();

    if (AmIThere(sprite_xpos, sprite_ypos, goalkick_x, goalkick_y + run_up, 1000) == 0) {
        NewAction(player, ACTION_KEEPER_GOALKICKING);
    } else {
        RunToPoint(player, goalkick_x, goalkick_y + run_up);
    }
}

/*
================
keeper_pick_up

Empty
================
*/
void keeper_pick_up(short player)
{
}

/*
================
keeper_drop

Empty
================
*/
void keeper_drop(short player)
{
}

/*
================
keeper_goalkicking

The goalkeeper stands at the ball and looks where to kick it. After a while he takes the kick, the harder the longer he has waited. Until then
somebody with a pad controls him.
================
*/
void keeper_goalkicking(short player)
{
    spinfo *item;
    short dir;    // our name

    item = &sprite[player];
    zball = 0;
    NoPlay();
    if (item->timer == 0) {
        item->Info = rand() % 50 + 50;
    }

    ball_with_keeper = 0;
    possession = team;
    dir = FindDirection256(sprite[35].xpos, sprite[35].ypos, sprite[35].xpos - 300 + rand() % 600, CENTRELINE_Y);
    LookInDirection(player, dir);
    item->timer++;

    if (item->timer >= item->Info) {
        predicted_xpos = CENTRELINE_X;
        predicted_ypos = CENTRELINE_Y;
        AngleToCoords(dir, (item->timer * 1024 + 0x90000) * VELOCITY_SCALE, 256);
        goalkick_xv = MoveX;
        goalkick_yv = -MoveY;
        NoPlay();
        goalkick_zv = item->timer * 1792 + 0x10000;
        NewAction(player, ACTION_GOALKICK_WALK_BACK);
        item->kicked = 0;
        game_timer = 0;
        player_last_touch = player;
        last_team[team] = player;
    } else if (InputType[team] != 0) {
        controlled_player[team] = player;
        ClrRun(team, player, -1);
    }
}

/*
================
goalkick_walk_back

Lets the goalkeeper walk back from the ball for his run-up
================
*/
void goalkick_walk_back(short player)
{
    spinfo *item;
    short dist;    // our name

    item = &sprite[player];
    zball = 0;
    NoPlay();
    scroll_target = 35;
    ball_with_keeper = 0;
    item->dir = item->bdir;
    FindDirection256(sprite_xpos, sprite_ypos, sprite[35].xpos, sprite[35].ypos);
    AnimationLoop(player, 6, 1, 0);
    Movement(player, 0, 0);
    dist = FindDistance(sprite_xpos, sprite_ypos, sprite[35].xpos, sprite[35].ypos);
    if (dist > 70) {
        NewAction(player, ACTION_GOALKICKING);
        item->inertia = 64;
    }
}

/*
================
goalkicking

The goalkeeper runs up and kicks the ball from the ground
================
*/
void goalkicking(short player)
{
    spinfo *item;

    item = &sprite[player];
    predicted_xpos = CENTRELINE_X;
    predicted_ypos = CENTRELINE_Y;
    item->dir = FindDirection256(sprite_xpos, sprite_ypos, sprite[35].xpos, sprite[35].ypos);
    Animation(player, 253, item->Struck + 1, ACTION_KEEPER_WATCHING_GAME);
    Movement(player, 0, 0);

    if (item->MotionFrame > 75 && item->Struck == 0 && item->action != ACTION_KEEPER_WATCHING_GAME) {
        item->Struck = 1;
        xvball = goalkick_xv;
        yvball = goalkick_yv;
        zvball = goalkick_zv * 10;
        if (game_status != STATUS_WAIT_FOR_GOAL && game_status != STATUS_ACTIVATE_GOAL) {
            PlayBall();
        }
        item->ktimer = 16;
        find_ball_dir();
        IngameSFX(1, -1);
        player_last_touch = player;
        ball_with_keeper = 0;
        game_timer = 0;
    }
}

/*
================
keeper_watching_game

What the goalkeeper does as long as he has no other action: he turns to the ball and stays between it and his goal, comes out for a loose ball, or
begins the save that PredictFlightpath() chooses. A player who isn't his team's goalkeeper is sent back to standing.
================
*/
void keeper_watching_game(short player)
{
    short temp_x;
    short temp_y;
    short cover_distance;
    short reaction;
    short direction;
    short keeper_distance;
    short keeper_predicted_distance;
    short temp_distance;
    short temp;
    short angle;
    short them_dist;
    short action_pending;
    short runout;
    spinfo *item;
    short collided;    // our name

    item = &sprite[player];
    runout = 0;
    if (player != position_swap_table[team][0]) {
        NewAction(player, ACTION_PLAYER_STANDING);
        if (sprite[position_swap_table[team][0]].action < 120) {
            NewAction(position_swap_table[team][0], ACTION_KEEPER_WATCHING_GAME);
        }
    }

    item->dir = item->bdir;
    direction = FindDirection256(sprite_xpos, sprite_ypos, sprite[35].xpos, sprite[35].ypos);
    item->bdir = direction;
    item->PlayedInGoal = 1;

    if (team == which_way) {
        cover_distance = FindDistance(CENTRELINE_X, GOALLINE_TOP, sprite[35].xpos, sprite[35].ypos);
        // guess: how far he has to turn to face the ball. Proven is only that the two directions are compared here, for nothing reads the angle
        if (item->dir < direction) {
            angle = direction - item->dir;
        } else {
            angle = item->dir - direction;
        }
        if (angle > 128) {
            angle = 256 - angle;
        }
        keeper_predicted_distance = FindDistance(sprite_xpos, sprite_ypos, predicted_xpos_close, predicted_ypos_close);
        keeper_distance = FindDistance(sprite_xpos, sprite_ypos, sprite[35].xpos, sprite[35].ypos);
        if (game_status < STATUS_ACTIVATE_THROW_IN && sprite[35].ypos > GOALLINE_TOP) {
            temp = sprite[35].ypos - GOALLINE_TOP;
            temp /= 8;
            temp_y = temp + GOALLINE_TOP;
            temp = 128 - direction;    // the side of the goal that the ball is on
            temp *= 2;
            temp = temp * 85 / 100;
            temp_x = temp + CENTRELINE_X;
        } else {
            temp_y = GOALLINE_TOP + 14;
            temp_x = CENTRELINE_X;
            item->targetx = temp_x;
            item->targety = temp_y;
        }
    } else {
        cover_distance = FindDistance(CENTRELINE_X, GOALLINE_BOTTOM, sprite[35].xpos, sprite[35].ypos);
        // guess: how far he has to turn, as above. Nothing reads it
        if (item->dir < direction) {
            angle = direction - item->dir;
        } else {
            angle = item->dir - direction;
        }
        if (angle > 128) {
            angle = 256 - angle;
        }
        keeper_predicted_distance = FindDistance(sprite_xpos, sprite_ypos, predicted_xpos_close, predicted_ypos_close);
        keeper_distance = FindDistance(sprite_xpos, sprite_ypos, sprite[35].xpos, sprite[35].ypos);
        if (game_status < STATUS_ACTIVATE_THROW_IN && sprite[35].ypos < GOALLINE_BOTTOM) {
            temp = GOALLINE_BOTTOM - sprite[35].ypos;
            temp /= 8;
            temp_y = GOALLINE_BOTTOM - temp;
            if (direction < 128) {
                temp = direction;
            } else {
                temp = direction - 256;
            }
            temp *= 2;
            temp = temp * 85 / 100;
            temp_x = temp + CENTRELINE_X;
        } else if (match_portion == 4) {
            temp_y = PENALTY_AREA_TOP + 100;
            temp_x = CENTRELINE_X;
            item->targetx = temp_x;
            item->targety = temp_y;
        } else {
            temp_y = GOALLINE_BOTTOM - 14;
            temp_x = CENTRELINE_X;
            item->targetx = temp_x;
            item->targety = temp_y;
        }
    }

    reaction = cover_distance / 2;
    reaction += cover_distance * NewRandom / 150;
    temp_distance = keeper_distance / 2 + keeper_distance * item->Keeping / 200;
    temp_distance = temp_distance / 2 + temp_distance * item->Keeping / 200;
    action_pending = PredictFlightpath(temp_x, temp_y, player);

    // The player can call the keeper out with the fire button when the ball is behind the last defender
    if (((temp_y < CENTRELINE_Y && last_defender[team] - sprite[35].ypos > 32) || (temp_y >= CENTRELINE_Y
            && sprite[35].ypos - last_defender[team] > 32))
            && zball < 80 && InputType[team] != 0 && CheckFireButton(team) != 0 && game_status == STATUS_GAME_IN_PROGRESS) {
        item->dir = item->bdir;
        Movement(player, 0, 0);
        AnimationLoop(player, 13, 1, 0);
        runout = 1;
    }

    if (penalty_timer != 0 && action_pending == ACTION_KEEPER_WATCHING_GAME) {
        return;
    }

    // How far the opponent who is after the ball is away from it
    if (controlled_player[team ^ 1] / 16 == (team ^ 1)) {
        them_dist = sprite[controlled_player[team ^ 1]].bdist;
    } else {
        them_dist = 1000;
    }

    if (game_status < STATUS_WAIT_FOR_THROW && sprite[35].ypos > GOALLINE_TOP && ball_status == 0 && sprite[35].ypos < GOALLINE_BOTTOM
            && keeper_distance < YARD_SCALE * 50) {
        if (((((predicted_ypos_far > sprite_ypos + 100 && temp_y < CENTRELINE_Y) || (predicted_ypos_far < sprite_ypos - 100
                && temp_y >= CENTRELINE_Y))
                && action_pending == ACTION_KEEPER_WATCHING_GAME) || (ball_speed < 4 && zball <= 80)
                || (sprite_ypos > PENALTY_AREA_TOP && temp_y < CENTRELINE_Y) || (sprite_ypos < PENALTY_AREA_BOTTOM && temp_y >= CENTRELINE_Y)
                || sprite_xpos < PENALTY_AREA_LEFT || sprite_xpos > PENALTY_AREA_RIGHT || action_pending == ACTION_KEEPER_WATCHING_GAME)
                && penalty_timer == 0) {
            // The ball isn't coming at the goal: he goes for it if he gets there first, or if it lies in the penalty area
            temp = temp_distance * 70 / (item->Keeping + 300);
            if ((temp < them_dist && game_status < STATUS_WAIT_FOR_THROW && temp_distance < YARD_SCALE * 35)
                    || (temp_distance < YARD_SCALE * 12 && game_status < STATUS_WAIT_FOR_THROW
                    && ((sprite[35].ypos < PENALTY_AREA_TOP && temp_y < CENTRELINE_Y) || (sprite[35].ypos > PENALTY_AREA_BOTTOM
                    && temp_y >= CENTRELINE_Y)))) {
                if (keeper_distance <= YARD_SCALE || keeper_predicted_distance <= YARD_SCALE) {
                    if (zball <= 80 && ball_speed < 7 && them_dist < 32 && game_status == STATUS_GAME_IN_PROGRESS) {
                        if (((sprite[35].ypos < PENALTY_AREA_TOP - 20 && temp_y < CENTRELINE_Y) || (sprite[35].ypos > PENALTY_AREA_BOTTOM + 20
                                && temp_y >= CENTRELINE_Y))
                                && sprite[35].xpos < PENALTY_AREA_RIGHT && sprite[35].xpos > PENALTY_AREA_LEFT) {
                            Dive_Dir = item->bdir;
                            item->ChallengesMade++;
                            NewAction(player, ACTION_SMOTHERING);
                            if ((which_way == team && predicted_xpos_close < sprite_xpos) || (which_way != team
                                    && predicted_xpos_close > sprite_xpos)) {
                                item->Info = 0;
                            } else {
                                item->Info = 1;
                            }
                            item->inertia = 80;
                        } else {
                            NewAction(player, ACTION_CLEARING);
                        }
                    } else if (zball <= 80 && ball_speed < 7 && game_status == STATUS_GAME_IN_PROGRESS && them_dist > 32) {
                        if (((sprite[35].ypos < PENALTY_AREA_TOP - 20 && temp_y < CENTRELINE_Y) || (sprite[35].ypos > PENALTY_AREA_BOTTOM + 20
                                && temp_y >= CENTRELINE_Y))
                                && sprite[35].xpos < PENALTY_AREA_RIGHT && sprite[35].xpos > PENALTY_AREA_LEFT && item->bdist < 8) {
                            if (backpass_team == team) {
                                NewAction(player, ACTION_CLEARING);
                            } else {
                                NewAction(player, ACTION_KEEPER_STOOPING);
                            }
                        } else if (runout == 0) {
                            if (item->bdist <= 8) {
                                if (backpass_team == team) {
                                    NewAction(player, ACTION_CLEARING);
                                } else {
                                    NewAction(player, ACTION_KEEPER_STOOPING);
                                }
                            } else {
                                item->dir = item->bdir;
                                Movement(player, 0, 0);
                                AnimationLoop(player, 13, 1, 0);
                            }
                        }
                    } else if (ball_speed > 6 && zball <= 120 && game_status == STATUS_GAME_IN_PROGRESS) {
                        if (predicted_xpos_close > sprite_xpos) {
                            NewAction(player, ACTION_KEEPER_LEG_BLOCK_RIGHT);
                            item->Info = zball;
                        } else {
                            NewAction(player, ACTION_KEEPER_LEG_BLOCK_LEFT);
                            item->Info = zball;
                        }
                    } else if (zball <= 120 && ball_speed < 7 && them_dist > 32 && game_status == STATUS_GAME_IN_PROGRESS) {
                        if (((sprite[35].ypos < PENALTY_AREA_TOP - 20 && temp_y < CENTRELINE_Y) || (sprite[35].ypos > PENALTY_AREA_BOTTOM + 20
                                && temp_y >= CENTRELINE_Y))
                                && sprite[35].xpos < PENALTY_AREA_RIGHT && sprite[35].xpos > PENALTY_AREA_LEFT && item->bdist < 8) {
                            NewAction(player, ACTION_CLUTCHING);
                        } else if (runout == 0) {
                            if (item->bdist <= 8) {
                                if (backpass_team == team) {
                                    NewAction(player, ACTION_CLEARING);
                                }
                            } else {
                                item->dir = item->bdir;
                                Movement(player, 0, 0);
                                AnimationLoop(player, 13, 1, 0);
                            }
                        }
                    } else if (game_status == STATUS_GAME_IN_PROGRESS) {
                        if (((sprite[35].ypos < PENALTY_AREA_TOP - 20 && temp_y < CENTRELINE_Y) || (sprite[35].ypos > PENALTY_AREA_BOTTOM + 20
                                && temp_y >= CENTRELINE_Y))
                                && sprite[35].xpos < PENALTY_AREA_RIGHT && sprite[35].xpos > PENALTY_AREA_LEFT && item->bdist < 8) {
                            if (zball < 80) {
                                if (backpass_team == team) {
                                    NewAction(player, ACTION_CLEARING);
                                } else {
                                    NewAction(player, ACTION_KEEPER_STOOPING);
                                }
                            } else if (zball < 120) {
                                NewAction(player, ACTION_CLUTCHING);
                            } else if (zball < 160) {
                                NewAction(player, ACTION_KEEPER_JUMP);
                            } else {
                                NewAction(player, ACTION_PUNCHING);
                            }
                            sprite[player].ActionX = prediction_xpos;
                            sprite[player].ActionY = prediction_ypos;
                        } else if (runout == 0) {
                            if (item->bdist <= 8) {
                                NewAction(player, ACTION_CLEARING);
                            } else {
                                item->dir = item->bdir;
                                Movement(player, 0, 0);
                                AnimationLoop(player, 13, 1, 0);
                            }
                        }
                    } else if (runout == 0) {
                        item->dir = item->bdir;
                        LookInDirection(player, item->dir);
                    }
                } else if (((temp_y < CENTRELINE_Y && last_defender[team] - sprite[35].ypos > 32) || (temp_y >= CENTRELINE_Y
                        && sprite[35].ypos - last_defender[team] > 32))
                        && zball < 80 && runout == 0 && reaction < YARD_SCALE * 12) {
                    item->dir = item->bdir;
                    collided = CollisionDetection(player);
                    if (collided == 0) {
                        Movement(player, 0, 0);
                        AnimationLoop(player, 13, 1, 0);
                    }
                } else if (zball < 80 && runout == 0 && reaction < YARD_SCALE * 9) {
                    item->dir = item->bdir;
                    collided = CollisionDetection(player);
                    if (collided == 0) {
                        Movement(player, 0, 0);
                        AnimationLoop(player, 13, 1, 0);
                    }
                } else if (runout == 0) {
                    KeeperPositioning(player, temp_x, temp_y);
                }
            } else if (runout == 0) {
                KeeperPositioning(player, temp_x, temp_y);
            }
        } else {
            // A shot: the save that PredictFlightpath() chose
            NewAction(player, action_pending);
            if ((which_way == team && prediction_xpos < sprite_xpos) || (which_way != team && prediction_xpos > sprite_xpos)) {
                item->Info = 0;
            } else {
                item->Info = 1;
            }
            item->dir = item->bdir;
            if (action_pending == ACTION_PUNCHING || action_pending == ACTION_KEEPER_JUMP || action_pending == ACTION_TIPPING) {
                sprite[player].Info = prediction_frames;
            }
        }
    } else if (item->action == ACTION_KEEPER_WATCHING_GAME && runout == 0) {
        angle = FindDirection256(sprite_xpos, sprite_ypos, sprite[35].xpos, sprite[35].ypos);
        item->bdir = angle;
        if (AmIThere(sprite_xpos, sprite_ypos, temp_x, temp_y, 1000) != 0 && temp_y > GOALLINE_TOP && temp_y < GOALLINE_BOTTOM) {
            item->dir = FindDirection256(sprite_xpos, sprite_ypos, temp_x, temp_y);
            RunToPoint(player, temp_x, temp_y);
        } else {
            if (game_status != STATUS_GAME_IN_PROGRESS) {
                sprite_xpos_long = temp_x << 16;
                sprite_ypos_long = temp_y << 16;
            }
            item->dir = item->bdir;
            LookInDirection(player, item->dir);
        }
    }
}

/*
================
keeper_kick_from_hands

The goalkeeper has the ball in his hands. He waits for a while, goes back a little when he is near the edge of his penalty area, and then rolls the
ball to a team mate or kicks it up the pitch, both by chance. Until then somebody with a pad controls him.
================
*/
void keeper_kick_from_hands(short player)
{
    long angle;
    spinfo *item;

    item = &sprite[player];
    if (item->timer == 0) {
        item->Info = rand() % 50 + 50;
    }

    possession = team;
    predicted_xpos = CENTRELINE_X;
    predicted_ypos = CENTRELINE_Y;
    angle = FindDirection256(sprite[35].xpos, sprite[35].ypos, sprite[35].xpos - 300 + rand() % 600, CENTRELINE_Y);
    pass_to = -1;

    item->timer++;
    if (item->timer >= item->Info) {
        item->timer--;
        if (sprite_ypos < CENTRELINE_Y && sprite_ypos > PENALTY_AREA_TOP - 128) {
            item->dir = 0;
            CentreBall(player, 0);
            Movement(player, 0, 0);
            AnimationLoop(player, 7, 1, 0);
            return;
        }
        if (sprite_ypos > CENTRELINE_Y && sprite_ypos < PENALTY_AREA_BOTTOM + 128) {
            item->dir = 128;
            CentreBall(player, 0);
            Movement(player, 0, 0);
            AnimationLoop(player, 7, 1, 0);
            return;
        }

        item->dir = angle;
        if (rand() % 10 == 0) {
            if (sprite_ypos < CENTRELINE_Y) {
                if ((rand() & 1) == 0) {
                    pass_to = FindPassTargetInDir(team, 160);
                } else {
                    pass_to = FindPassTargetInDir(team, 96);
                }
            } else if ((rand() & 1) == 0) {
                pass_to = FindPassTargetInDir(team, 224);
            } else {
                pass_to = FindPassTargetInDir(team, 32);
            }
        }

        if (pass_to != -1) {
            AngleToCoords(item->dir, 0xA0000, 256);
            goalkick_xv = MoveX;
            goalkick_yv = -MoveY;
            goalkick_zv = 0x10000;
            NewAction(player, ACTION_KEEPERBOWLING);
            return;
        }

        AngleToCoords(angle, item->timer * 1024 + 0x90000, 256);
        goalkick_xv = MoveX;
        goalkick_yv = -MoveY;
        NoPlay();
        goalkick_zv = item->timer * 2048 + 0x10000;
        NewAction(player, ACTION_DROPKICKING);
        item->inertia = 0;
        item->kicked = 0;
        game_timer = 0;
        scroll_target = 35;
        player_last_touch = player;
        last_team[team] = player;
        ball_with_keeper = player + 1;
        sprite[35].xpos = sprite_xpos;
        sprite[35].ypos = sprite_ypos;
        set_offside_flags(player);
    } else if (InputType[team] != 0) {
        controlled_player[team] = player;
        ClrRun(team, player, -1);
    }
}

/*
================
dropkicking

The goalkeeper kicks the ball up the pitch out of his hands. Until he does the ball stays with him while he is in his penalty area.
================
*/
void dropkicking(short player)
{
    spinfo *item;

    item = &sprite[player];
    predicted_xpos = CENTRELINE_X;
    predicted_ypos = CENTRELINE_Y;
    if (yball > CENTRELINE_Y) {
        item->dir = 0;
        MovementWithDirection(player, 64, 0, 1);
        if (item->frame >= 114 && sprite[35].ypos > PENALTY_AREA_BOTTOM && item->frame < 160) {
            CentreBall(player, 0);
        }
    } else {
        item->dir = 128;
        MovementWithDirection(player, 64, 128, 1);
        if (item->frame >= 114 && sprite[35].ypos < PENALTY_AREA_TOP && item->frame < 160) {
            CentreBall(player, 0);
        }
    }

    Animation(player, 254, 1, ACTION_KEEPER_WATCHING_GAME);

    if (item->MotionFrame >= 160 && item->Struck == 0 && item->bdist <= 8 && item->action != ACTION_KEEPER_WATCHING_GAME) {
        xvball = goalkick_xv;
        yvball = goalkick_yv;
        zvball = goalkick_zv * 10;
        item->Struck = 1;
        if (game_status != STATUS_WAIT_FOR_GOAL && game_status != STATUS_ACTIVATE_GOAL) {
            PlayBall();
        }
        item->ktimer = 16;
        find_ball_dir();
        IngameSFX(1, -1);
        player_last_touch = player;
        ball_with_keeper = 0;
        game_timer = 0;
        set_offside_flags(player);
    }

    if (item->action == ACTION_KEEPER_WATCHING_GAME && game_status == STATUS_ACTIVATE_KICK_FROM_HANDS) {
        game_status = STATUS_GAME_IN_PROGRESS;
        ball_with_keeper = 0;
    }
}

/*
================
wait_for_handskicker

The goalkeeper holds the ball and looks up the pitch until he kicks it or rolls it
================
*/
void wait_for_handskicker(short player)
{
    spinfo *item;

    item = &sprite[player];
    if (sprite[35].ypos < CENTRELINE_Y) {
        item->dir = 128;
    } else {
        item->dir = 0;
    }
    CentreBall(player, 0);
    NoPlay();
    player_last_touch = player;
    predicted_xpos = CENTRELINE_X;
    predicted_ypos = CENTRELINE_Y;
}

/*
================
keeper_jump

The goalkeeper jumps for a high ball and catches it when he gets there
================
*/
void keeper_jump(short player)
{
    short dist;
    spinfo *item;
    short dir;    // our name

    item = &sprite[player];
    if (item->bdist > 16) {
        item->dir = item->bdir;
    }

    Animation(player, 263, 1, ACTION_KEEPER_WATCHING_GAME);

    if (item->Struck == 0 && item->Info < 25) {
        if (Animation(player, 263, 1, ACTION_KEEPER_WATCHING_GAME) == 0) {
            return;
        }
        item->Info++;
    }

    dist = AmIThereJump(sprite_xpos, sprite_ypos, sprite[35].xpos, sprite[35].ypos, 30, item->Keeping / 2 + 160);
    if (dist != 0 && parry_timer == 0) {
        dir = FindDirection256(sprite_xpos, sprite_ypos, predicted_targetx, predicted_targety);
        if (AmIThere(sprite_xpos, sprite_ypos, predicted_targetx, predicted_targety, item->Keeping / 2 + 160) != 0) {
            MovementWithDirection(player, 120, dir, 8);
        }
    } else if (parry_timer == 0 && item->Struck == 0 && zball <= sprite[player].Keeping / 2 + 160
            && game_status == STATUS_GAME_IN_PROGRESS) {
        item->Struck++;
        if (item->Info < 25) {
            dist = 25 - item->Info;
            item->frame += dist;
        }

        if (backpass_team == team && PracticeFlag == 0) {
            item->action = ACTION_KEEPER_CAUGHT_BACKPASS_HI;
        } else {
            item->action = ACTION_KEEPER_CAUGHT;
        }

        if (shot_timer != 0) {
            OnTarget[team ^ 1]++;
        }
        IngameSFX(29, -1);

        if (penalty_timer != 0) {
            sprite[player].PensSaved++;
        }
        IngameSFX(5, -1);

        if (player_that_shot != -1) {
            sprite[player_that_shot].ShotsOnTarget++;
            GoodShots[player_that_shot / 16]++;
            player_that_shot = -1;
        }
    }

    if (item->MotionFrame > 70) {
        NewAction(player, ACTION_KEEPER_WATCHING_GAME);
    }
}

/*
================
punching

The goalkeeper jumps for a high ball and punches it away
================
*/
void punching(short player)
{
    short dist;
    spinfo *item;
    short dir;    // our name

    item = &sprite[player];
    if (Animation(player, 301, item->Struck + 1, ACTION_KEEPER_WATCHING_GAME) == 0) {
        return;
    }

    if (item->Struck == 0 && item->Info < 33) {
        if (Animation(player, 301, 1, ACTION_KEEPER_WATCHING_GAME) == 0) {
            return;
        }
        item->Info++;
    }

    dist = AmIThereJump(sprite_xpos, sprite_ypos, sprite[35].xpos, sprite[35].ypos, 30, item->Keeping / 2 + 160);
    if (dist != 0 && parry_timer == 0) {
        dir = FindDirection256(sprite_xpos, sprite_ypos, predicted_targetx, predicted_targety);
        item->dir = dir;
        if (AmIThere(sprite_xpos, sprite_ypos, predicted_targetx, predicted_targety, item->Keeping / 2 + 160) != 0) {
            MovementWithDirection(player, 120, dir, 8);
        } else {
            predicted_targety = sprite[35].ypos;
        }
    } else if (item->Struck == 0 && zball <= item->Keeping + 160) {
        item->Struck = 1;
        if (item->Info < 33) {
            dist = 33 - item->Info;
            item->frame += dist;
        }

        if (shot_timer != 0) {
            OnTarget[team ^ 1]++;
        }
        IngameSFX(9, -1);
        AngleToCoords(item->dir, item->Power / 2 + 50, 256);

        if (rand() % 100 > item->Keeping) {
            // guess: that `dist` took this value, for nothing reads it. Proven is a division of rand() by 7168, the factor of the lines below
            dist = rand() % 7168;
        }

        xvball = MoveX * 7168;
        yvball = -MoveY * 7168;
        zvball = 0xF0000;
        zvball += (rnd_number & 15) * 0xF000;
        find_ball_dir();
        set_offside_flags(player);
        player_last_touch = player;
        possession = team;
        item->CrossesCleared++;
    }
}

/*
================
tipping

The goalkeeper jumps for a ball that is almost too high for him and tips it over the bar
================
*/
void tipping(short player)
{
    spinfo *item;
    short dir;    // our name
    short dist;    // our name

    item = &sprite[player];
    Animation(player, 299, item->Struck + 1, ACTION_KEEPER_WATCHING_GAME);

    if (item->Struck == 0 && item->Info < 32) {
        if (Animation(player, 299, 1, ACTION_KEEPER_WATCHING_GAME) == 0) {
            return;
        }
        item->Info++;
    }

    if (AmIThereJump(sprite_xpos, sprite_ypos, sprite[35].xpos, sprite[35].ypos, 30, item->Keeping + 160) != 0
            && item->Struck == 0 && item->Info < 33) {
        dir = FindDirection256(sprite_xpos, sprite_ypos, predicted_targetx, predicted_targety);
        if (AmIThere(sprite_xpos, sprite_ypos, predicted_targetx, predicted_targety, item->Keeping + 160) != 0) {
            MovementWithDirection(player, 120, dir, 8);
        }
    } else if (item->Struck == 0 && zball <= item->Keeping + 160) {
        IngameSFX(10, -1);
        zvball += 0xA0000;
        parry_timer = 25;
        xvball /= 3;
        yvball /= 3;

        if (item->Info < 32) {
            dist = 32 - item->Info;
            item->frame += dist;
        }

        player_last_touch = player;
        possession = team;
        if (shot_timer != 0) {
            OnTarget[team ^ 1]++;
        }

        item->ShotsTipped++;
        item->Struck = 1;
        if (player_that_shot != -1) {
            sprite[player_that_shot].ShotsOnTarget++;
            GoodShots[player_that_shot / 16]++;
            player_that_shot = -1;
        }
    }
}

/*
================
PredictFlightpath

Lets the ball fly on in advance and gives back the action with which the goalkeeper saves it, or ACTION_KEEPER_WATCHING_GAME when there is nothing
to do. How high the ball will be, how far to the side and in how many frames decide between them. A very fast ball is only pushed away, and so is a
fast one that a weak keeper is unlucky with.

At a penalty the player chooses the side and the height with the pad and the fire button; for the computer both are left to chance.
================
*/
short PredictFlightpath(short Targetx, short Targety, short Player)
{
    short action;
    short temp;
    short dir;
    short fire;    // our name

    action = 0;
    if ((ball_dir > 40 && ball_dir < 88) || (ball_dir > 168 && ball_dir < 216)) {
        FakeBallMove(24, sprite_xpos, sprite_ypos, Player);
    } else {
        FakeBallMove(12, sprite_xpos, sprite_ypos, Player);
    }

    if (prediction_distance == 10000) {
        return ACTION_KEEPER_WATCHING_GAME;
    }

    if (prediction_distance < YARD_SCALE * 15 && prediction_frames < 50) {
        if (penalty_timer != 0) {
            if (sprite[position_swap_table[team][0]].action != ACTION_KEEPER_WATCHING_GAME) {
                return ACTION_KEEPER_WATCHING_GAME;
            }

            if (InputType[team] != 0) {
                dir = FakeJoystick(team);
                fire = CheckFireButton(team);
                if (fire == 0) {
                    return ACTION_KEEPER_WATCHING_GAME;
                }

                switch (dir) {
                case 96:
                    Dive_Dir = 64;
                    sprite[Player].ActionX = sprite_xpos + penalty_timer;
                    sprite[Player].ActionY = sprite_ypos;
                    predicted_targetx = sprite_xpos + penalty_timer;
                    predicted_targety = sprite_ypos;
                    prediction_xpos = sprite_xpos + penalty_timer;
                    prediction_height = 40;
                    prediction_frames = 15;
                    break;

                case 64:
                    Dive_Dir = 64;
                    sprite[Player].ActionX = sprite_xpos + penalty_timer;
                    sprite[Player].ActionY = sprite_ypos;
                    predicted_targetx = sprite_xpos + penalty_timer;
                    predicted_targety = sprite_ypos;
                    prediction_xpos = sprite_xpos + penalty_timer;
                    prediction_height = 80;
                    prediction_frames = 15;
                    break;

                case 32:
                    Dive_Dir = 64;
                    sprite[Player].ActionX = sprite_xpos + penalty_timer;
                    sprite[Player].ActionY = sprite_ypos;
                    predicted_targetx = sprite_xpos + penalty_timer;
                    predicted_targety = sprite_ypos;
                    prediction_xpos = sprite_xpos + penalty_timer;
                    prediction_height = 160;
                    prediction_frames = 15;
                    break;

                case 160:
                    Dive_Dir = 192;
                    sprite[Player].ActionX = sprite_xpos - penalty_timer;
                    sprite[Player].ActionY = sprite_ypos;
                    predicted_targetx = sprite_xpos - penalty_timer;
                    predicted_targety = sprite_ypos;
                    prediction_xpos = sprite_xpos - penalty_timer;
                    prediction_height = 40;
                    prediction_frames = 15;
                    break;

                case 192:
                    Dive_Dir = 192;
                    sprite[Player].ActionX = sprite_xpos - penalty_timer;
                    sprite[Player].ActionY = sprite_ypos;
                    predicted_targetx = sprite_xpos - penalty_timer;
                    predicted_targety = sprite_ypos;
                    prediction_xpos = sprite_xpos - penalty_timer;
                    prediction_height = 80;
                    prediction_frames = 15;
                    break;

                case 224:
                    Dive_Dir = 192;
                    sprite[Player].ActionX = sprite_xpos - penalty_timer;
                    sprite[Player].ActionY = sprite_ypos;
                    predicted_targetx = sprite_xpos - penalty_timer;
                    predicted_targety = sprite_ypos;
                    prediction_xpos = sprite_xpos - penalty_timer;
                    prediction_height = 160;
                    prediction_frames = 15;
                    break;

                case 0:
                    sprite[Player].ActionX = sprite_xpos - penalty_timer;
                    sprite[Player].ActionY = sprite_ypos;
                    predicted_targetx = sprite_xpos - penalty_timer;
                    predicted_targety = sprite_ypos;
                    prediction_xpos = sprite_xpos - penalty_timer;
                    return ACTION_KEEPER_JUMP;

                case 128:
                    sprite[Player].ActionX = sprite_xpos;
                    sprite[Player].ActionY = sprite_ypos;
                    predicted_targetx = sprite_xpos;
                    predicted_targety = sprite_ypos;
                    prediction_xpos = sprite_xpos;
                    return ACTION_KEEPER_STOOPING;

                case -1:
                    sprite[Player].ActionX = sprite_xpos;
                    sprite[Player].ActionY = sprite_ypos;
                    predicted_targetx = sprite_xpos;
                    predicted_targety = sprite_ypos;
                    prediction_xpos = sprite_xpos;
                    return ACTION_CLUTCHING;
                }

                prediction_distance = abs(prediction_xpos - sprite_xpos);
            } else {
                prediction_ypos = sprite_ypos;
                prediction_xpos = CENTRELINE_X;
                temp = rand() % 3;
                if (temp == 0) {
                    Dive_Dir = 192;
                    prediction_xpos -= 30 + rand() % 90;
                } else if (temp == 1) {
                    Dive_Dir = 64;
                    prediction_xpos += 30 + rand() % 90;
                } else {
                    Dive_Dir = 0;
                    prediction_xpos -= 120;
                    prediction_xpos += rand() % 240;
                }

                prediction_height += rand() % 70;
                prediction_frames = 15;
                prediction_distance = abs(prediction_xpos - sprite_xpos);
                prediction_distance /= 2;

                sprite[Player].ActionX = prediction_xpos;
                sprite[Player].ActionY = sprite_ypos;
                predicted_targetx = prediction_xpos;
                predicted_targety = sprite_ypos;
            }
        }

        if (ball_speed < 7 && penalty_timer == 0) {
            return ACTION_KEEPER_WATCHING_GAME;
        }

        temp = prediction_ypos;
        if (temp > GOALLINE_BOTTOM || temp < GOALLINE_TOP) {
            temp = sprite_ypos;
        }

        Dive_Dir = FindDirection256(sprite_xpos, sprite_ypos, prediction_xpos, temp);

        if ((ball_dir > 40 && ball_dir < 88) || (ball_dir > 168 && ball_dir < 216)) {
            if (prediction_height >= 80 && prediction_height <= 160 + sprite[Player].Keeping / 2 && abs(prediction_ypos - sprite_ypos) < 64
                    && prediction_frames >= 7 && prediction_frames <= 25) {
                action = ACTION_KEEPER_JUMP;
            } else if (prediction_height >= 80 && prediction_height <= 160 + sprite[Player].Keeping / 2 && prediction_distance < 96
                    && prediction_frames > 8 && prediction_frames <= 33) {
                action = ACTION_PUNCHING;
            } else if (prediction_height > 40 && prediction_height <= 80 && prediction_distance <= 16 && prediction_frames >= 4
                    && prediction_frames < 25) {
                action = ACTION_CLUTCHING;
            } else if (prediction_height <= 40 && prediction_distance <= 16 && prediction_frames >= 4 && prediction_frames <= 30) {
                if (backpass_team == team) {
                    action = ACTION_CLEARING;
                } else {
                    action = ACTION_KEEPER_STOOPING;
                }
            } else if (prediction_height > 80 && prediction_height <= 120 && prediction_distance < 40 && prediction_distance > 8
                    && prediction_frames > 0 && prediction_frames <= 30) {
                Dive_Dir = FindDirection256(sprite_xpos, sprite_ypos, prediction_xpos, temp);
                if (ball_speed > 16 || (sprite[Player].Keeping < rand() % 100 && ball_speed > 10) || prediction_distance >= 40
                        || prediction_frames < 3) {
                    action = ACTION_KEEPER_PUSH_CLOSE;
                } else if (backpass_team == team) {
                    action = ACTION_KEEPER_PUSH_CLOSE;
                } else {
                    action = ACTION_KEEPER_DIVE_CLOSE;
                }
            } else if (prediction_height <= 80 && prediction_distance < 40 && prediction_distance > sprite[Player].Keeping / 20 + 16
                    && prediction_frames > 0 && prediction_frames <= 30) {
                Dive_Dir = FindDirection256(sprite_xpos, sprite_ypos, prediction_xpos, temp);
                if (ball_speed > 16 || (sprite[Player].Keeping < rand() % 100 && ball_speed > 10) || prediction_distance >= 40
                        || prediction_frames < 3) {
                    action = ACTION_KEEPER_PUSH_LO_CLOSE;
                } else if (backpass_team == team) {
                    action = ACTION_KEEPER_PUSH_LO_CLOSE;
                } else {
                    action = ACTION_KEEPER_DIVE_LO_CLOSE;
                }
            }
        } else {
            if (prediction_height > 160 + sprite[Player].Keeping / 2 && prediction_distance <= 16 && prediction_frames > 4
                    && prediction_frames <= 32) {
                action = ACTION_TIPPING;
            } else if (prediction_height <= 160 + sprite[Player].Keeping / 2 && prediction_height > 160 && prediction_distance <= 16
                    && prediction_frames >= 4 && prediction_frames <= 25) {
                action = ACTION_KEEPER_JUMP;
            } else if (prediction_height <= 160 + sprite[Player].Keeping / 2 && prediction_height > 120 && prediction_distance <= 16
                    && prediction_frames >= 4 && prediction_frames <= 25) {
                action = ACTION_KEEPER_JUMP;
            } else if (prediction_height > 120 && prediction_height <= 160 && prediction_distance < 40 && prediction_distance > 8
                    && prediction_frames > 0 && prediction_frames <= 30) {
                if (ball_speed > 16 || (sprite[Player].Keeping < rand() % 100 && ball_speed > 10) || prediction_distance >= 40
                        || prediction_frames < 3) {
                    action = ACTION_KEEPER_PUSH_HI_CLOSE;
                } else if (backpass_team == team) {
                    action = ACTION_KEEPER_PUSH_HI_CLOSE;
                } else {
                    action = ACTION_KEEPER_DIVE_HI_CLOSE;
                }
            } else if (prediction_height > 120 && prediction_height <= 160 && prediction_distance < 90 && prediction_distance > 8
                    && prediction_frames > 0 && prediction_frames <= 30) {
                if (ball_speed > 16 || (sprite[Player].Keeping < rand() % 100 && ball_speed > 10) || prediction_distance >= 74
                        || prediction_frames < 3) {
                    action = ACTION_KEEPER_PUSH_HI;
                } else if (backpass_team == team) {
                    action = ACTION_KEEPER_PUSH_HI;
                } else {
                    action = ACTION_KEEPER_DIVE_HI;
                }
            } else if (prediction_height > 80 && prediction_height <= 120 && prediction_distance <= 16 && prediction_frames >= 4
                    && prediction_frames < 25) {
                action = ACTION_CLUTCHING;
            } else if (prediction_height > 80 && prediction_height <= 120 && prediction_distance < 40 && prediction_distance > 8
                    && prediction_frames > 0 && prediction_frames <= 30) {
                if (ball_speed > 16 || (sprite[Player].Keeping < rand() % 100 && ball_speed > 10) || prediction_distance >= 40
                        || prediction_frames < 3) {
                    action = ACTION_KEEPER_PUSH_CLOSE;
                } else if (backpass_team == team) {
                    action = ACTION_KEEPER_PUSH_CLOSE;
                } else {
                    action = ACTION_KEEPER_DIVE_CLOSE;
                }
            } else if (prediction_height > 80 && prediction_height <= 120 && prediction_distance < 90 && prediction_distance > 8
                    && prediction_frames > 0 && prediction_frames <= 30) {
                if (ball_speed > 16 || (sprite[Player].Keeping < rand() % 100 && ball_speed > 10) || prediction_distance >= 74
                        || prediction_frames < 3) {
                    action = ACTION_KEEPER_PUSH;
                } else if (backpass_team == team) {
                    action = ACTION_KEEPER_PUSH;
                } else {
                    action = ACTION_KEEPER_DIVE;
                }
            } else if (prediction_height <= 80 && prediction_distance <= 16 && prediction_frames >= 4 && prediction_frames <= 30) {
                if (backpass_team == team) {
                    action = ACTION_CLEARING;
                } else {
                    action = ACTION_KEEPER_STOOPING;
                }
            } else if (prediction_height <= 80 && prediction_distance < 40 && prediction_distance > sprite[Player].Keeping / 20 + 16
                    && prediction_frames > 0 && prediction_frames <= 30) {
                if (ball_speed > 16 || (sprite[Player].Keeping < rand() % 100 && ball_speed > 10) || prediction_distance >= 40
                        || prediction_frames < 3) {
                    action = ACTION_KEEPER_PUSH_LO_CLOSE;
                } else if (backpass_team == team) {
                    action = ACTION_KEEPER_PUSH_LO_CLOSE;
                } else {
                    action = ACTION_KEEPER_DIVE_LO_CLOSE;
                }
            } else if (prediction_height <= 80 && prediction_distance < 90 && prediction_distance > sprite[Player].Keeping / 20 + 16
                    && prediction_frames > 0 && prediction_frames <= 30) {
                if (ball_speed > 16 || (sprite[Player].Keeping < rand() % 100 && ball_speed > 10) || prediction_distance >= 74
                        || prediction_frames < 3) {
                    action = ACTION_KEEPER_PUSH_LO;
                } else if (backpass_team == team) {
                    action = ACTION_KEEPER_PUSH_LO;
                } else {
                    action = ACTION_KEEPER_DIVE_LO;
                }
            }
        }
    }

    if (action == ACTION_KEEPER_JUMP) {
        if (sprite[Player].Keeping + 100 < rand() % 200) {
            action = ACTION_TIPPING;
        }
    }

    if (action != 0) {
        sprite[Player].ActionX = prediction_xpos;
        sprite[Player].ActionY = temp;
        predicted_targetx = prediction_xpos;
        predicted_targety = temp;
        return action;
    }

    return ACTION_KEEPER_WATCHING_GAME;
}

/*
================
DiveChecking

Looks whether a goalkeeper who dives or stretches reaches the ball, and what comes of it: he fumbles it, pushes it away or holds it. A fast ball he
may fumble or only push away, the more often the weaker he is; with Mode 1 he never holds it. Diving_Style is the height at which he dives: 0 in the
middle, 1 low, 2 high.
================
*/
void DiveChecking(short Player, short Mode)
{
    short fingertip;
    short save_xpos;     // our name
    short save_xpos2;
    short save_ypos;     // our name
    short save_ypos2;    // our name
    short dive_coverage;

    fingertip = 0;
    dive_coverage = sprite[Player].Keeping / 5 + 8;
    if (penalty_timer != 0) {
        dive_coverage /= 2;
    }

    // The part of the pitch that he covers with his arms
    AngleToCoords(Dive_Dir, dive_coverage / 2, 256);
    save_xpos = sprite_xpos + MoveX - dive_coverage / 2;
    save_xpos2 = sprite_xpos + MoveX + dive_coverage / 2;
    save_ypos = sprite_ypos - MoveY - dive_coverage / 4;
    save_ypos2 = sprite_ypos - MoveY + dive_coverage / 4;

    if (sprite[35].xpos < save_xpos || sprite[35].xpos > save_xpos2) {
        return;
    }
    if (sprite[35].ypos < save_ypos || sprite[35].ypos > save_ypos2) {
        return;
    }

    if (xvball < 0 && sprite[35].xpos - save_xpos <= 5) {
        fingertip = 1;
    }
    if (xvball > 0 && save_xpos2 - sprite[35].xpos <= 5) {
        fingertip = 1;
    }

    if (ball_status == 0 && sprite[Player].Struck == 0) {
        if ((Diving_Style == 0 && zball >= 40 && zball <= 160) || (Diving_Style == 1 && zball <= 120) || (Diving_Style == 2 && zball >= 80)) {
            player_last_touch = Player;
            sprite[Player].Struck = 1;
            if (shot_timer != 0) {
                OnTarget[team ^ 1]++;
            }

            if (rand() % 300 > sprite[Player].Keeping + 200 && ball_speed > 10) {
                KeeperError(Player, fingertip);
                sprite[Player].ShotsFumbled++;
                IngameSFX(29, -1);
                if (penalty_timer != 0) {
                    sprite[Player].PensSaved++;
                }
                if (player_that_shot != -1) {
                    sprite[player_that_shot].ShotsOnTarget++;
                    GoodShots[player_that_shot / 16]++;
                    player_that_shot = -1;
                }
                ActivateImpetus(3);
                return;
            }

            if ((rand() % 100 > sprite[Player].Keeping && ball_speed > 10) || Mode == 1) {
                KeeperParry(Player, fingertip);
                sprite[Player].ShotsParried++;
                IngameSFX(29, -1);
                if (penalty_timer != 0) {
                    sprite[Player].PensSaved++;
                }
                if (player_that_shot != -1) {
                    GoodShots[player_that_shot / 16]++;
                    sprite[player_that_shot].ShotsOnTarget++;
                    player_that_shot = -1;
                }
                ActivateImpetus(3);
                return;
            }

            if (game_status == STATUS_GAME_IN_PROGRESS) {
                sprite[Player].ShotsHeld++;
                IngameSFX(5, -1);
                if (Diving_Style == 0) {
                    sprite[Player].action = ACTION_KEEPER_SAVE;
                } else if (Diving_Style == 1) {
                    sprite[Player].action = ACTION_KEEPER_SAVE_LO;
                } else {
                    sprite[Player].action = ACTION_KEEPER_SAVE_HI;
                }
                sprite[35].xpos = sprite_xpos;
                sprite[35].ypos = sprite_ypos;
                NoPlay();
                IngameSFX(29, -1);
                if (penalty_timer != 0) {
                    sprite[Player].PensSaved++;
                }
                if (player_that_shot != -1) {
                    sprite[player_that_shot].ShotsOnTarget++;
                    GoodShots[player_that_shot / 16]++;
                    player_that_shot = -1;
                    sprite[Player].MOM += 2;
                }
            }
        }
    }
}

/*
================
KeeperError

The goalkeeper gets to the ball but doesn't stop it: it goes on slower and higher, or a good one lets it bounce back. FingerTip is 1 if he only
touches it with his fingers.
================
*/
void KeeperError(short Player, short FingerTip)
{
    IngameSFX(10, -1);
    if (rand() % 100 < sprite[Player].Keeping) {
        yvball /= 2;
        yvball = -yvball;
    }
    if (FingerTip != 0) {
        KeeperFingertip(Player);
    }

    rnd_number = rand() % 45 + 10;
    yvball = (yvball * rnd_number) / 100;

    rnd_number = rand() % 50 + 50;
    zvball = (zvball * 100) / rnd_number;

    rnd_number = rand() % 45 + 10;
    xvball = (xvball * rnd_number) / 70;

    sprite[Player].MOM -= 5;
    possession = team;
    player_last_touch = Player;
    clear_offside_flags();
}

/*
================
KeeperParry

The goalkeeper pushes the ball away: it comes back slower and higher. FingerTip is 1 if he only touches it with his fingers.
================
*/
void KeeperParry(short Player, short FingerTip)
{
    IngameSFX(10, -1);
    yvball = -yvball;
    if (FingerTip != 0) {
        KeeperFingertip(Player);
    }

    rnd_number = rand() % 49 + 1;
    yvball = (yvball * rnd_number) / 100;

    rnd_number = rand() % 50 + 50;
    zvball = (zvball * 100) / rnd_number;

    rnd_number = rand() % 49 + 1;
    xvball = (xvball * rnd_number) / 50;

    if (backpass_team == team) {
        backpass_timer = 200;
    }

    sprite[Player].MOM++;
    possession = team;
    player_last_touch = Player;
    clear_offside_flags();
}

/*
================
KeeperFingertip

The ball loses speed to the side because the goalkeeper has touched it with his fingers
================
*/
void KeeperFingertip(short Player)
{
    long temp;

    rnd_number = rand() % 49 + 1;
    temp = (xvball * rnd_number) / 100;
    IngameSFX(10, -1);

    if (xvball < 0) {
        xvball = -temp;
    } else {
        xvball = temp;
    }

    sprite[Player].MOM += 2;
    possession = team;
    player_last_touch = Player;
    clear_offside_flags();
}

/*
================
just_got_ball

What comes after a catch: the goalkeeper kicks the ball out of his hands, or falls onto it when it lies low. In a shootout the next penalty follows.
When the game has been stopped he lets the ball go.
================
*/
void just_got_ball(short player)
{
    spinfo *item;

    item = &sprite[player];
    sprite[35].xpos = sprite_xpos;
    sprite[35].ypos = sprite_ypos;

    if (game_status != STATUS_GAME_IN_PROGRESS || ball_status != 0) {
        ball_with_keeper = 0;
        item->poss = 0;
        zero_the_ball();
        NewAction(player, ACTION_KEEPER_WATCHING_GAME);
        return;
    }

    if (match_portion == 4) {
        NoPlay();
        game_status = STATUS_ACTIVATE_SHOOTOUT;
        game_timer = 0;
    } else if (zball <= 40) {
        if (referee_action == 0) {
            sprite[35].xpos = sprite_xpos;
            sprite[35].ypos = sprite_ypos;
            NoPlay();
            player_last_touch = player;
            Dive_Dir = item->bdir;
            item->ChallengesMade++;
            NewAction(player, ACTION_SMOTHERING);
            if ((which_way == team && predicted_xpos_close < sprite_xpos) || (which_way != team && predicted_xpos_close > sprite_xpos)) {
                item->Info = 0;
            } else {
                item->Info = 1;
            }
            handskick_setup();
            possession = team;
        } else {
            ball_with_keeper = 0;
            NewAction(player, ACTION_KEEPER_WATCHING_GAME);
        }
    } else {
        if (referee_action == 0) {
            sprite[35].xpos = sprite_xpos;
            sprite[35].ypos = sprite_ypos;
            NoPlay();
            player_last_touch = player;
            NewAction(player, ACTION_WAIT_FOR_HANDSKICKER);
            ball_with_keeper = player + 1;
            handskick_setup();
            possession = team;
        } else {
            ball_with_keeper = 0;
            NewAction(player, ACTION_KEEPER_WATCHING_GAME);
        }
    }
}

/*
================
keeper_caught

The goalkeeper lands with the ball that he has jumped for
================
*/
void keeper_caught(short player)
{
    spinfo *item;    // our name

    item = &sprite[player];    // guess: only `sprite` is proven here, for nothing reads the pointer
    ball_with_keeper = player + 1;
    clear_possession(player);
    sprite[35].xpos = sprite_xpos;
    sprite[35].ypos = sprite_ypos;
    NoPlay();
    player_last_touch = player;

    if (Animation(player, 263, 1, ACTION_KEEPER_WATCHING_GAME) == 0) {
        zball = 80;
        just_got_ball(player);
    }
}

/*
================
keeper_stooping

The goalkeeper bends down for a low ball and picks it up when it is there
================
*/
void keeper_stooping(short player)
{
    spinfo *item;

    item = &sprite[player];
    Animation(player, 260, 1, ACTION_KEEPER_WATCHING_GAME);

    if (item->bdist > 16) {
        item->dir = item->bdir;
    }

    if (AmIThereJump(sprite_xpos, sprite_ypos, sprite[35].xpos, sprite[35].ypos, 16, 120) == 0 && parry_timer == 0
            && game_status == STATUS_GAME_IN_PROGRESS) {
        if (shot_timer != 0) {
            OnTarget[team ^ 1]++;
        }

        if (backpass_team == team && PracticeFlag == 0) {
            item->action = ACTION_KEEPER_CAUGHT_BACKPASS_LOW;
        } else {
            item->action = ACTION_KEEPER_CAUGHT_LOW;
        }

        IngameSFX(5, -1);
        if (penalty_timer != 0) {
            sprite[player].PensSaved++;
        }
        IngameSFX(29, -1);

        if (player_that_shot != -1) {
            sprite[player_that_shot].ShotsOnTarget++;
            player_that_shot = -1;
            item->ShotsHeld++;
        }
    }
}

/*
================
keeper_push_lo_close

The goalkeeper pushes away a low ball close to him. Info is the side to which he goes, 0 or 1.
================
*/
void keeper_push_lo_close(short player)
{
    short temp = 0;
    spinfo *item;

    item = &sprite[player];
    if (rand() % 100 < item->Keeping || penalty_timer != 0) {
        temp++;
    }
    if (rand() % 100 < item->Keeping || penalty_timer != 0) {
        temp++;
    }
    if (rand() % 100 < item->Keeping || penalty_timer != 0) {
        temp++;
    }

    Diving_Style = 1;
    if (item->Info == 0) {
        Animation(player, 279, temp * item->Struck + 1, ACTION_KEEPER_WATCHING_GAME);
    } else {
        Animation(player, 291, temp * item->Struck + 1, ACTION_KEEPER_WATCHING_GAME);
    }

    if (AmIThere(sprite_xpos, sprite_ypos, item->ActionX, item->ActionY, 1000) != 0) {
        if (penalty_timer != 0) {
            item->timer += 2;
        } else {
            item->timer += 4;
        }
        if (item->timer < 120) {
            if (item->Info == 0 && item->MotionFrame < 16 && item->MotionFrame >= 7) {
                ForcedMovementWithDirection(player, 120 - item->timer, Dive_Dir, 8);
            }
            if (item->Info == 1 && item->MotionFrame < 24 && item->MotionFrame >= 9) {
                ForcedMovementWithDirection(player, 120 - item->timer, Dive_Dir, 8);
            }
        }
    }

    DiveChecking(player, 1);
    Diving_Style = 0;
}

/*
================
keeper_push_close

The goalkeeper pushes away a ball close to him at the height of his body. Info is the side to which he goes, 0 or 1.
================
*/
void keeper_push_close(short player)
{
    short temp = 0;
    spinfo *item;

    item = &sprite[player];
    if (rand() % 100 < item->Keeping || penalty_timer != 0) {
        temp++;
    }
    if (rand() % 100 < item->Keeping || penalty_timer != 0) {
        temp++;
    }
    if (rand() % 100 < item->Keeping || penalty_timer != 0) {
        temp++;
    }

    Diving_Style = 0;
    if (item->Info == 0) {
        Animation(player, 280, temp * item->Struck + 1, ACTION_KEEPER_WATCHING_GAME);
    } else {
        Animation(player, 292, temp * item->Struck + 1, ACTION_KEEPER_WATCHING_GAME);
    }

    if (AmIThere(sprite_xpos, sprite_ypos, item->ActionX, item->ActionY, 1000) != 0) {
        if (penalty_timer != 0) {
            item->timer += 2;
        } else {
            item->timer += 4;
        }
        if (item->timer < 120) {
            if (item->Info == 0 && item->MotionFrame < 20 && item->MotionFrame >= 5) {
                ForcedMovementWithDirection(player, 120 - item->timer, Dive_Dir, 8);
            }
            if (item->Info == 1 && item->MotionFrame < 29 && item->MotionFrame >= 7) {
                ForcedMovementWithDirection(player, 120 - item->timer, Dive_Dir, 8);
            }
        }
    }

    DiveChecking(player, 1);
}

/*
================
keeper_push_hi_close

The goalkeeper pushes away a high ball close to him. Info is the side to which he goes, 0 or 1.
================
*/
void keeper_push_hi_close(short player)
{
    short temp = 0;
    spinfo *item;

    item = &sprite[player];
    if (rand() % 100 < item->Keeping || penalty_timer != 0) {
        temp++;
    }
    if (rand() % 100 < item->Keeping || penalty_timer != 0) {
        temp++;
    }
    if (rand() % 100 < item->Keeping || penalty_timer != 0) {
        temp++;
    }

    Diving_Style = 2;
    if (item->Info == 0) {
        Animation(player, 281, temp * item->Struck + 1, ACTION_KEEPER_WATCHING_GAME);
    } else {
        Animation(player, 293, temp * item->Struck + 1, ACTION_KEEPER_WATCHING_GAME);
    }

    if (AmIThere(sprite_xpos, sprite_ypos, item->ActionX, item->ActionY, 1000) != 0) {
        if (penalty_timer != 0) {
            item->timer += 2;
        } else {
            item->timer += 4;
        }
        if (item->timer < 120) {
            if (item->Info == 0 && item->MotionFrame < 24 && item->MotionFrame >= 2) {
                ForcedMovementWithDirection(player, 120 - item->timer, Dive_Dir, 8);
            }
            if (item->Info == 1 && item->MotionFrame < 25 && item->MotionFrame >= 7) {
                ForcedMovementWithDirection(player, 120 - item->timer, Dive_Dir, 8);
            }
        }
    }

    DiveChecking(player, 1);
    Diving_Style = 0;
}

/*
================
keeper_push_lo

The goalkeeper dives and pushes a low ball away. Info is the side to which he goes, 0 or 1.
================
*/
void keeper_push_lo(short player)
{
    short temp = 0;
    spinfo *item;

    item = &sprite[player];
    if (rand() % 100 < item->Keeping || penalty_timer != 0) {
        temp++;
    }
    if (rand() % 100 < item->Keeping || penalty_timer != 0) {
        temp++;
    }
    if (rand() % 100 < item->Keeping || penalty_timer != 0) {
        temp++;
    }

    Diving_Style = 1;
    if (item->Info == 0) {
        Animation(player, 276, temp * item->Struck + 1, ACTION_KEEPER_WATCHING_GAME);
    } else {
        Animation(player, 288, temp * item->Struck + 1, ACTION_KEEPER_WATCHING_GAME);
    }

    if (AmIThere(sprite_xpos, sprite_ypos, item->ActionX, item->ActionY, 1000) != 0) {
        if (penalty_timer != 0) {
            item->timer += 2;
        } else {
            item->timer += 4;
        }
        if (item->timer < 200) {
            if (item->Info == 0 && item->MotionFrame < 33 && item->MotionFrame >= 7) {
                ForcedMovementWithDirection(player, 200 - item->timer, Dive_Dir, 8);
            }
            if (item->Info == 1 && item->MotionFrame < 30 && item->MotionFrame >= 15) {
                ForcedMovementWithDirection(player, 200 - item->timer, Dive_Dir, 8);
            }
        }
    }

    DiveChecking(player, 1);
    Diving_Style = 0;
}

/*
================
keeper_push

The goalkeeper dives and pushes a ball away that comes at the height of his body. Info is the side to which he goes, 0 or 1.
================
*/
void keeper_push(short player)
{
    short temp = 0;
    spinfo *item;

    item = &sprite[player];
    if (rand() % 100 < item->Keeping || penalty_timer != 0) {
        temp++;
    }
    if (rand() % 100 < item->Keeping || penalty_timer != 0) {
        temp++;
    }
    if (rand() % 100 < item->Keeping || penalty_timer != 0) {
        temp++;
    }

    Diving_Style = 0;
    if (item->Info == 0) {
        Animation(player, 277, temp * item->Struck + 1, ACTION_KEEPER_WATCHING_GAME);
    } else {
        Animation(player, 289, temp * item->Struck + 1, ACTION_KEEPER_WATCHING_GAME);
    }

    if (AmIThere(sprite_xpos, sprite_ypos, item->ActionX, item->ActionY, 1000) != 0) {
        if (penalty_timer != 0) {
            item->timer += 2;
        } else {
            item->timer += 4;
        }
        if (item->timer < 200) {
            if (item->Info == 0 && item->MotionFrame < 28 && item->MotionFrame >= 3) {
                ForcedMovementWithDirection(player, 200 - item->timer, Dive_Dir, 8);
            }
            if (item->Info == 1 && item->MotionFrame < 33 && item->MotionFrame >= 14) {
                ForcedMovementWithDirection(player, 200 - item->timer, Dive_Dir, 8);
            }
        }
    }

    DiveChecking(player, 1);
}

/*
================
keeper_push_hi

The goalkeeper dives and pushes a high ball away. Info is the side to which he goes, 0 or 1.
================
*/
void keeper_push_hi(short player)
{
    short temp = 0;
    spinfo *item;

    item = &sprite[player];
    if (rand() % 100 < item->Keeping || penalty_timer != 0) {
        temp++;
    }
    if (rand() % 100 < item->Keeping || penalty_timer != 0) {
        temp++;
    }
    if (rand() % 100 < item->Keeping || penalty_timer != 0) {
        temp++;
    }

    Diving_Style = 2;
    if (item->Info == 0) {
        Animation(player, 278, temp * item->Struck + 1, ACTION_KEEPER_WATCHING_GAME);
    } else {
        Animation(player, 290, temp * item->Struck + 1, ACTION_KEEPER_WATCHING_GAME);
    }

    if (AmIThere(sprite_xpos, sprite_ypos, item->ActionX, item->ActionY, 1000) != 0) {
        if (penalty_timer != 0) {
            item->timer += 2;
        } else {
            item->timer += 4;
        }
        if (item->timer < 200) {
            if (item->Info == 0 && item->MotionFrame < 30 && item->MotionFrame >= 8) {
                ForcedMovementWithDirection(player, 200 - item->timer, Dive_Dir, 8);
            }
            if (item->Info == 1 && item->MotionFrame < 30 && item->MotionFrame >= 7) {
                ForcedMovementWithDirection(player, 200 - item->timer, Dive_Dir, 8);
            }
        }
    }

    DiveChecking(player, 1);
    Diving_Style = 0;
}

/*
================
keeper_dive_lo

The goalkeeper dives for a low ball. Info is the side to which he goes, 0 or 1. If he holds it, keeper_save_lo() follows.
================
*/
void keeper_dive_lo(short player)
{
    short temp = 0;
    spinfo *item;

    item = &sprite[player];
    Diving_Style = 1;
    if (rand() % 100 < item->Keeping || penalty_timer != 0) {
        temp++;
    }
    if (rand() % 100 < item->Keeping || penalty_timer != 0) {
        temp++;
    }
    if (rand() % 100 < item->Keeping || penalty_timer != 0) {
        temp++;
    }

    if (item->Info == 0) {
        Animation(player, 270, temp * item->Struck + 1, ACTION_KEEPER_WATCHING_GAME);
    } else {
        Animation(player, 282, temp * item->Struck + 1, ACTION_KEEPER_WATCHING_GAME);
    }

    if (AmIThere(sprite_xpos, sprite_ypos, item->ActionX, item->ActionY, 1000) != 0) {
        if (penalty_timer != 0) {
            item->timer += 2;
        } else {
            item->timer += 4;
        }
        if (item->timer < 200) {
            if (item->Info == 0 && item->MotionFrame < 34 && item->MotionFrame >= 13) {
                ForcedMovementWithDirection(player, 200 - item->timer, Dive_Dir, 8);
            }
            if (item->Info == 1 && item->MotionFrame < 30 && item->MotionFrame >= 13) {
                ForcedMovementWithDirection(player, 200 - item->timer, Dive_Dir, 8);
            }
        }
    }

    DiveChecking(player, 0);
    Diving_Style = 0;
}

/*
================
keeper_dive

The goalkeeper dives for a ball at the height of his body. Info is the side to which he goes, 0 or 1. If he holds it, keeper_save() follows.
================
*/
void keeper_dive(short player)
{
    short temp = 0;
    spinfo *item;

    item = &sprite[player];
    if (rand() % 100 < item->Keeping || penalty_timer != 0) {
        temp++;
    }
    if (rand() % 100 < item->Keeping || penalty_timer != 0) {
        temp++;
    }
    if (rand() % 100 < item->Keeping || penalty_timer != 0) {
        temp++;
    }

    Diving_Style = 0;
    if (item->Info == 0) {
        Animation(player, 271, temp * item->Struck + 1, ACTION_KEEPER_WATCHING_GAME);
    } else {
        Animation(player, 283, temp * item->Struck + 1, ACTION_KEEPER_WATCHING_GAME);
    }

    if (AmIThere(sprite_xpos, sprite_ypos, item->ActionX, item->ActionY, 1000) != 0) {
        if (penalty_timer != 0) {
            item->timer += 2;
        } else {
            item->timer += 4;
        }
        if (item->timer < 200) {
            if (item->Info == 0 && item->MotionFrame < 33 && item->MotionFrame >= 8) {
                ForcedMovementWithDirection(player, 200 - item->timer, Dive_Dir, 8);
            }
            if (item->Info == 1 && item->MotionFrame < 34 && item->MotionFrame >= 13) {
                ForcedMovementWithDirection(player, 200 - item->timer, Dive_Dir, 8);
            }
        }
    }

    DiveChecking(player, 0);
}

/*
================
keeper_dive_hi

The goalkeeper dives for a high ball. Info is the side to which he goes, 0 or 1. If he holds it, keeper_save_hi() follows.
================
*/
void keeper_dive_hi(short player)
{
    short temp = 0;
    spinfo *item;

    item = &sprite[player];
    if (rand() % 100 < item->Keeping || penalty_timer != 0) {
        temp++;
    }
    if (rand() % 100 < item->Keeping || penalty_timer != 0) {
        temp++;
    }
    if (rand() % 100 < item->Keeping || penalty_timer != 0) {
        temp++;
    }

    Diving_Style = 2;
    if (item->Info == 0) {
        Animation(player, 272, temp * item->Struck + 1, ACTION_KEEPER_WATCHING_GAME);
    } else {
        Animation(player, 284, temp * item->Struck + 1, ACTION_KEEPER_WATCHING_GAME);
    }

    if (AmIThere(sprite_xpos, sprite_ypos, item->ActionX, item->ActionY, 1000) != 0) {
        if (penalty_timer != 0) {
            item->timer += 2;
        } else {
            item->timer += 4;
        }
        if (item->timer < 200) {
            if (item->Info == 0 && item->MotionFrame < 28 && item->MotionFrame >= 7) {
                ForcedMovementWithDirection(player, 200 - item->timer, Dive_Dir, 8);
            }
            if (item->Info == 1 && item->MotionFrame < 31 && item->MotionFrame >= 13) {
                ForcedMovementWithDirection(player, 200 - item->timer, Dive_Dir, 8);
            }
        }
    }

    DiveChecking(player, 0);
    Diving_Style = 0;
}

/*
================
keeper_save_lo

The goalkeeper has caught the ball in a low dive: he slides on and gets up with it
================
*/
void keeper_save_lo(short player)
{
    spinfo *item;

    item = &sprite[player];
    if (item->Info == 0) {
        Animation(player, 270, item->Struck + 1, ACTION_KEEPER_SAVE_RECOVERY);
    } else {
        Animation(player, 282, item->Struck + 1, ACTION_KEEPER_SAVE_RECOVERY);
    }

    if (AmIThere(sprite_xpos, sprite_ypos, item->ActionX, item->ActionY, 1000) != 0) {
        if (penalty_timer != 0) {
            item->timer += 2;
        } else {
            item->timer += 4;
        }
        if (item->timer < 200) {
            if (item->Info == 0 && item->MotionFrame < 34 && item->MotionFrame >= 13) {
                ForcedMovementWithDirection(player, 200 - item->timer, Dive_Dir, 8);
            }
            if (item->Info == 1 && item->MotionFrame < 30 && item->MotionFrame >= 13) {
                ForcedMovementWithDirection(player, 200 - item->timer, Dive_Dir, 8);
            }
        }
    }

    ball_with_keeper = player + 1;
    sprite[35].xpos = sprite_xpos;
    sprite[35].ypos = sprite_ypos;
    NoPlay();
    player_last_touch = player;
}

/*
================
keeper_save

The goalkeeper has caught the ball in a dive at the height of his body: he slides on and gets up with it
================
*/
void keeper_save(short player)
{
    spinfo *item;

    item = &sprite[player];
    if (item->Info == 0) {
        Animation(player, 271, item->Struck + 1, ACTION_KEEPER_SAVE_RECOVERY);
    } else {
        Animation(player, 283, item->Struck + 1, ACTION_KEEPER_SAVE_RECOVERY);
    }

    if (AmIThere(sprite_xpos, sprite_ypos, item->ActionX, item->ActionY, 1000) != 0) {
        if (penalty_timer != 0) {
            item->timer += 2;
        } else {
            item->timer += 4;
        }
        if (item->timer < 200) {
            if (item->Info == 0 && item->MotionFrame < 33 && item->MotionFrame >= 8) {
                ForcedMovementWithDirection(player, 200 - item->timer, Dive_Dir, 8);
            }
            if (item->Info == 1 && item->MotionFrame < 34 && item->MotionFrame >= 13) {
                ForcedMovementWithDirection(player, 200 - item->timer, Dive_Dir, 8);
            }
        }
    }

    ball_with_keeper = player + 1;
    sprite[35].xpos = sprite_xpos;
    sprite[35].ypos = sprite_ypos;
    NoPlay();
    player_last_touch = player;
}

/*
================
keeper_save_hi

The goalkeeper has caught the ball in a high dive: he slides on and gets up with it
================
*/
void keeper_save_hi(short player)
{
    spinfo *item;

    item = &sprite[player];
    if (item->Info == 0) {
        Animation(player, 272, item->Struck + 1, ACTION_KEEPER_SAVE_RECOVERY);
    } else {
        Animation(player, 284, item->Struck + 1, ACTION_KEEPER_SAVE_RECOVERY);
    }

    if (AmIThere(sprite_xpos, sprite_ypos, item->ActionX, item->ActionY, 1000) != 0) {
        if (penalty_timer != 0) {
            item->timer += 2;
        } else {
            item->timer += 4;
        }
        if (item->timer < 200) {
            if (item->Info == 0 && item->MotionFrame < 28 && item->MotionFrame >= 7) {
                ForcedMovementWithDirection(player, 200 - item->timer, Dive_Dir, 8);
            }
            if (item->Info == 1 && item->MotionFrame < 31 && item->MotionFrame >= 13) {
                ForcedMovementWithDirection(player, 200 - item->timer, Dive_Dir, 8);
            }
        }
    }

    ball_with_keeper = player + 1;
    sprite[35].xpos = sprite_xpos;
    sprite[35].ypos = sprite_ypos;
    NoPlay();
    player_last_touch = player;
}

/*
================
keeper_dive_lo_close

The goalkeeper drops onto a low ball close to him. Info is the side to which he goes, 0 or 1.
================
*/
void keeper_dive_lo_close(short player)
{
    short temp = 0;
    spinfo *item;

    item = &sprite[player];
    if (rand() % 100 < item->Keeping || penalty_timer != 0) {
        temp++;
    }
    if (rand() % 100 < item->Keeping || penalty_timer != 0) {
        temp++;
    }
    if (rand() % 100 < item->Keeping || penalty_timer != 0) {
        temp++;
    }

    Diving_Style = 1;
    if (item->Info == 0) {
        Animation(player, 273, temp * item->Struck + 1, ACTION_KEEPER_WATCHING_GAME);
    } else {
        Animation(player, 285, temp * item->Struck + 1, ACTION_KEEPER_WATCHING_GAME);
    }

    if (AmIThere(sprite_xpos, sprite_ypos, item->ActionX, item->ActionY, 1000) != 0) {
        if (penalty_timer != 0) {
            item->timer += 2;
        } else {
            item->timer += 4;
        }
        if (item->timer < 120) {
            if (item->Info == 0 && item->MotionFrame < 28 && item->MotionFrame >= 10) {
                ForcedMovementWithDirection(player, 120 - item->timer, Dive_Dir, 8);
            }
            if (item->Info == 1 && item->MotionFrame < 22 && item->MotionFrame >= 6) {
                ForcedMovementWithDirection(player, 120 - item->timer, Dive_Dir, 8);
            }
        }
    }

    DiveChecking(player, 0);
    Diving_Style = 0;
}

/*
================
keeper_dive_close

The goalkeeper goes for a ball close to him at the height of his body. Info is the side to which he goes, 0 or 1.
================
*/
void keeper_dive_close(short player)
{
    short temp = 0;
    spinfo *item;

    item = &sprite[player];
    if (rand() % 100 < item->Keeping || penalty_timer != 0) {
        temp++;
    }
    if (rand() % 100 < item->Keeping || penalty_timer != 0) {
        temp++;
    }
    if (rand() % 100 < item->Keeping || penalty_timer != 0) {
        temp++;
    }

    Diving_Style = 0;
    if (item->Info == 0) {
        Animation(player, 274, temp * item->Struck + 1, ACTION_KEEPER_WATCHING_GAME);
    } else {
        Animation(player, 286, temp * item->Struck + 1, ACTION_KEEPER_WATCHING_GAME);
    }

    if (AmIThere(sprite_xpos, sprite_ypos, item->ActionX, item->ActionY, 1000) != 0) {
        if (penalty_timer != 0) {
            item->timer += 2;
        } else {
            item->timer += 4;
        }
        if (item->timer < 120) {
            if (item->Info == 0 && item->MotionFrame < 23 && item->MotionFrame >= 10) {
                ForcedMovementWithDirection(player, 120 - item->timer, Dive_Dir, 8);
            }
            if (item->Info == 1 && item->MotionFrame < 20 && item->MotionFrame >= 8) {
                ForcedMovementWithDirection(player, 120 - item->timer, Dive_Dir, 8);
            }
        }
    }

    DiveChecking(player, 0);
}

/*
================
keeper_dive_hi_close

The goalkeeper stretches for a high ball close to him. Info is the side to which he goes, 0 or 1.
================
*/
void keeper_dive_hi_close(short player)
{
    short temp = 0;
    spinfo *item;

    item = &sprite[player];
    if (rand() % 100 < item->Keeping || penalty_timer != 0) {
        temp++;
    }
    if (rand() % 100 < item->Keeping || penalty_timer != 0) {
        temp++;
    }
    if (rand() % 100 < item->Keeping || penalty_timer != 0) {
        temp++;
    }

    Diving_Style = 2;
    if (item->Info == 0) {
        Animation(player, 275, temp * item->Struck + 1, ACTION_KEEPER_WATCHING_GAME);
    } else {
        Animation(player, 287, temp * item->Struck + 1, ACTION_KEEPER_WATCHING_GAME);
    }

    if (AmIThere(sprite_xpos, sprite_ypos, item->ActionX, item->ActionY, 1000) != 0) {
        if (penalty_timer != 0) {
            item->timer += 2;
        } else {
            item->timer += 4;
        }
        if (item->timer < 120) {
            if (item->Info == 0 && item->MotionFrame < 35 && item->MotionFrame >= 19) {
                ForcedMovementWithDirection(player, 120 - item->timer, Dive_Dir, 8);
            }
            if (item->Info == 1 && item->MotionFrame < 20 && item->MotionFrame >= 7) {
                ForcedMovementWithDirection(player, 120 - item->timer, Dive_Dir, 8);
            }
        }
    }

    DiveChecking(player, 0);
    Diving_Style = 0;
}

/*
================
keeper_save_lo_close

The goalkeeper has caught a low ball close to him and gets up with it
================
*/
void keeper_save_lo_close(short player)
{
    spinfo *item;

    item = &sprite[player];
    if (item->Info == 0) {
        Animation(player, 273, item->Struck + 1, ACTION_KEEPER_SAVE_RECOVERY);
    } else {
        Animation(player, 285, item->Struck + 1, ACTION_KEEPER_SAVE_RECOVERY);
    }

    if (AmIThere(sprite_xpos, sprite_ypos, item->ActionX, item->ActionY, 1000) != 0) {
        if (penalty_timer != 0) {
            item->timer += 2;
        } else {
            item->timer += 4;
        }
        if (item->timer < 120) {
            if (item->Info == 0 && item->MotionFrame < 28 && item->MotionFrame >= 10) {
                ForcedMovementWithDirection(player, 120 - item->timer, Dive_Dir, 8);
            }
            if (item->Info == 1 && item->MotionFrame < 22 && item->MotionFrame >= 6) {
                ForcedMovementWithDirection(player, 120 - item->timer, Dive_Dir, 8);
            }
        }
    }

    ball_with_keeper = player + 1;
    sprite[35].xpos = sprite_xpos;
    sprite[35].ypos = sprite_ypos;
    NoPlay();
    player_last_touch = player;
}

/*
================
keeper_save_close

The goalkeeper has caught a ball close to him at the height of his body and gets up with it
================
*/
void keeper_save_close(short player)
{
    spinfo *item;

    item = &sprite[player];
    if (item->Info == 0) {
        Animation(player, 274, item->Struck + 1, ACTION_KEEPER_SAVE_RECOVERY);
    } else {
        Animation(player, 286, item->Struck + 1, ACTION_KEEPER_SAVE_RECOVERY);
    }

    if (AmIThere(sprite_xpos, sprite_ypos, item->ActionX, item->ActionY, 1000) != 0) {
        if (penalty_timer != 0) {
            item->timer += 2;
        } else {
            item->timer += 4;
        }
        if (item->timer < 120) {
            if (item->Info == 0 && item->MotionFrame < 23 && item->MotionFrame >= 10) {
                ForcedMovementWithDirection(player, 120 - item->timer, Dive_Dir, 8);
            }
            if (item->Info == 1 && item->MotionFrame < 20 && item->MotionFrame >= 8) {
                ForcedMovementWithDirection(player, 120 - item->timer, Dive_Dir, 8);
            }
        }
    }

    ball_with_keeper = player + 1;
    sprite[35].xpos = sprite_xpos;
    sprite[35].ypos = sprite_ypos;
    NoPlay();
    player_last_touch = player;
}

/*
================
keeper_save_hi_close

The goalkeeper has caught a high ball close to him and gets up with it
================
*/
void keeper_save_hi_close(short player)
{
    spinfo *item;

    item = &sprite[player];
    if (item->Info == 0) {
        Animation(player, 275, item->Struck + 1, ACTION_KEEPER_SAVE_RECOVERY);
    } else {
        Animation(player, 287, item->Struck + 1, ACTION_KEEPER_SAVE_RECOVERY);
    }

    if (AmIThere(sprite_xpos, sprite_ypos, item->ActionX, item->ActionY, 1000) != 0) {
        if (penalty_timer != 0) {
            item->timer += 2;
        } else {
            item->timer += 4;
        }
        if (item->timer < 120) {
            if (item->Info == 0 && item->MotionFrame < 35 && item->MotionFrame >= 19) {
                ForcedMovementWithDirection(player, 120 - item->timer, Dive_Dir, 8);
            }
            if (item->Info == 1 && item->MotionFrame < 20 && item->MotionFrame >= 7) {
                ForcedMovementWithDirection(player, 120 - item->timer, Dive_Dir, 8);
            }
        }
    }

    ball_with_keeper = player + 1;
    sprite[35].xpos = sprite_xpos;
    sprite[35].ypos = sprite_ypos;
    NoPlay();
    player_last_touch = player;
}

/*
================
keeper_save_recovery

The goalkeeper stands again after a save and has the ball in his hands
================
*/
void keeper_save_recovery(short player)
{
    zball = 80;
    just_got_ball(player);
}

/*
================
clearing

The goalkeeper kicks a loose ball or a backpass away with his foot: to a team mate when he has the time, otherwise simply forwards
================
*/
void clearing(short player)
{
    short dist;
    short them_dist;
    short distance;
    spinfo *item;

    item = &sprite[player];
    if (controlled_player[team ^ 1] / 16 == (team ^ 1)) {
        them_dist = sprite[controlled_player[team ^ 1]].bdist;
    } else {
        them_dist = 1000;
    }

    item->Info++;
    item->dir = item->bdir;
    dist = AmIThereJump(sprite_xpos, sprite_ypos, sprite[35].xpos, sprite[35].ypos, 16, 120);
    if (game_status == STATUS_GAME_IN_PROGRESS) {
        Movement(player, 0, 0);
    }
    Animation(player, 75, item->Struck + 1, ACTION_KEEPER_WATCHING_GAME);

    if (dist != 0) {
        return;
    }

    if (item->Info <= 12 && them_dist > 100) {
        item->dir = FindDirection256(sprite_xpos, sprite_ypos, sprite[closestplayer[team]].xpos, sprite[closestplayer[team]].ypos);
        pass_to = FindPassTargetInDir(team, item->dir);
        if (pass_to == -1) {
            sprite[player].ktimer = 1;
            NewAction(player, ACTION_PLAYER_KICKED);
            StandardKick(sprite[player].dir, player);
            return;
        }

        sprite[player].ktimer = 1;
        NewAction(player, ACTION_PLAYER_KICKED);
        NewAction(pass_to, ACTION_PLAYER_RECEIVING);
        pass_destx = 0;
        pass_desty = 0;
        if (rand() % 100 > sprite[player].Passing) {
            distance = FindDistance(sprite_xpos, sprite_ypos, sprite[pass_to].xpos, sprite[pass_to].ypos);
            distance /= 5;
            if (distance != 0) {
                pass_destx = rand() % distance;
                pass_destx -= distance / 2;
                pass_desty = rand() % distance;
                pass_desty -= distance / 2;
            }
        }
        PassKick(FindDirection256(sprite_xpos, sprite_ypos, sprite[pass_to].xpos + pass_destx, sprite[pass_to].ypos + pass_desty), player);
        possession = team;
        set_offside_flags(player);
        return;
    }

    if (item->Struck != 0) {
        return;
    }

    CentreBall(player, 0);
    item->Struck = 1;
    lastkick = player;
    AngleToCoords(item->dir, 180, 256);
    xvball = MoveX * 4096;
    yvball = -MoveY * 4096;
    zvball = 0x168000;
    player_last_touch = player;
    possession = team;
    set_offside_flags(player);
}

/*
================
keeper_caught_backpass_hi

The goalkeeper has caught a high ball that a team mate played back to him. That isn't allowed: the other team gets a free kick, outside the goal area.
================
*/
void keeper_caught_backpass_hi(short player)
{
    spinfo *item;    // our name

    item = &sprite[player];    // guess: only `sprite` is proven here, for nothing reads the pointer
    ball_with_keeper = player + 1;
    clear_possession(player);
    sprite[35].xpos = sprite_xpos;
    sprite[35].ypos = sprite_ypos;
    NoPlay();
    player_last_touch = player;
    Movement(player, 0, 0);

    if (Animation(player, 263, 1, ACTION_KEEPER_WATCHING_GAME) == 0) {
        freekick_x = sprite_xpos;
        freekick_y = sprite_ypos;
        if (freekick_y < GOALLINE_TOP + YARD_SCALE * 6) {
            freekick_y = GOALLINE_TOP + YARD_SCALE * 6;
        }
        if (freekick_y > GOALLINE_BOTTOM - YARD_SCALE * 6) {
            freekick_y = GOALLINE_BOTTOM - YARD_SCALE * 6;
        }
        game_status = STATUS_WAIT_FOR_BACKPASS;
        fouling_team = team;
        fouling_player = player;
        zball = 0;
    }
}

/*
================
keeper_caught_backpass_mid

The goalkeeper has caught a ball at the height of his chest that a team mate played back to him: a free kick for the other team, outside the goal area
================
*/
void keeper_caught_backpass_mid(short player)
{
    spinfo *item;    // our name

    item = &sprite[player];    // guess: only `sprite` is proven here, for nothing reads the pointer
    ball_with_keeper = player + 1;
    clear_possession(player);
    sprite[35].xpos = sprite_xpos;
    sprite[35].ypos = sprite_ypos;
    NoPlay();
    player_last_touch = player;
    Movement(player, 0, 0);

    if (Animation(player, 261, 1, ACTION_KEEPER_WATCHING_GAME) == 0) {
        freekick_x = sprite_xpos;
        freekick_y = sprite_ypos;
        if (freekick_y < GOALLINE_TOP + YARD_SCALE * 6) {
            freekick_y = GOALLINE_TOP + YARD_SCALE * 6;
        }
        if (freekick_y > GOALLINE_BOTTOM - YARD_SCALE * 6) {
            freekick_y = GOALLINE_BOTTOM - YARD_SCALE * 6;
        }
        game_status = STATUS_WAIT_FOR_BACKPASS;
        fouling_team = team;
        fouling_player = player;
        zball = 0;
    }
}

/*
================
keeper_caught_backpass_low

The goalkeeper has picked up a ball that a team mate played back to him: a free kick for the other team, outside the goal area
================
*/
void keeper_caught_backpass_low(short player)
{
    spinfo *item;    // our name

    item = &sprite[player];    // guess: only `sprite` is proven here, for nothing reads the pointer
    ball_with_keeper = player + 1;
    clear_possession(player);
    sprite[35].xpos = sprite_xpos;
    sprite[35].ypos = sprite_ypos;
    NoPlay();
    player_last_touch = player;
    Movement(player, 0, 0);

    if (Animation(player, 260, 1, ACTION_KEEPER_WATCHING_GAME) == 0) {
        freekick_x = sprite_xpos;
        freekick_y = sprite_ypos;
        if (freekick_y < GOALLINE_TOP + YARD_SCALE * 6) {
            freekick_y = GOALLINE_TOP + YARD_SCALE * 6;
        }
        if (freekick_y > GOALLINE_BOTTOM - YARD_SCALE * 6) {
            freekick_y = GOALLINE_BOTTOM - YARD_SCALE * 6;
        }
        game_status = STATUS_WAIT_FOR_BACKPASS;
        fouling_team = team;
        fouling_player = player;
        zball = 0;
    }
}

/*
================
clutching

The goalkeeper stands in the way of a ball that comes at him at the height of his chest and catches it, or only pushes it away if he is unlucky and it is fast
================
*/
void clutching(short player)
{
    spinfo *item;

    item = &sprite[player];
    if (item->bdist > 16) {
        item->dir = item->bdir;
    }
    Movement(player, 0, 0);
    Animation(player, 261, 1, ACTION_KEEPER_WATCHING_GAME);

    if (AmIThereJump(sprite_xpos, sprite_ypos, sprite[35].xpos, sprite[35].ypos, 16, item->Keeping / 10 + 160) == 0 && parry_timer == 0
            && game_status == STATUS_GAME_IN_PROGRESS) {
        if (rand() % 100 > item->Keeping && ball_speed > 7) {
            KeeperParry(player, 0);
            return;
        }

        if (shot_timer != 0) {
            OnTarget[team ^ 1]++;
        }
        if (backpass_team == team && PracticeFlag == 0) {
            item->action = ACTION_KEEPER_CAUGHT_BACKPASS_MID;
        } else {
            item->action = ACTION_KEEPER_CAUGHT_MID;
        }
        IngameSFX(29, -1);
        if (penalty_timer != 0) {
            sprite[player].PensSaved++;
        }
        IngameSFX(5, -1);
        if (player_that_shot != -1) {
            sprite[player_that_shot].ShotsOnTarget++;
            GoodShots[player_that_shot / 16]++;
            player_that_shot = -1;
            item->ShotsHeld++;
        }
    }
}

/*
================
smothering

The goalkeeper throws himself onto a loose ball. If he is unlucky and an opponent is close, he only knocks it away. Otherwise he has it, and now and
then he collides with the opponent: a foul by one of them, and somebody is hurt.
================
*/
void smothering(short player)
{
    short temp = 0;
    spinfo *item;

    item = &sprite[player];
    if (sprite_xpos != sprite[35].xpos || sprite_ypos != sprite[35].ypos) {
        item->dir = FindDirection256(sprite_xpos, sprite_ypos, sprite[35].xpos, sprite[35].ypos);
    }

    if (team == which_way) {
        if (sprite[35].ypos < PENALTY_AREA_TOP && item->frame < 30) {
            Movement(player, 0, 0);
        }
    } else {
        if (sprite[35].ypos > PENALTY_AREA_BOTTOM && item->frame < 30) {
            Movement(player, 0, 0);
        }
    }

    if (rand() % 100 < item->Keeping) {
        temp++;
    }
    if (rand() % 100 < item->Keeping) {
        temp++;
    }

    Movement(player, 0, 0);
    if (item->Info == 0) {
        Animation(player, 296, item->Struck + 1 + temp, ACTION_KEEPER_WATCHING_GAME);
    } else {
        Animation(player, 294, item->Struck + 1 + temp, ACTION_KEEPER_WATCHING_GAME);
    }

    if (item->Struck == 0 && zball <= 40 && item->bdist <= 18 && game_status == STATUS_GAME_IN_PROGRESS) {
        IngameSFX(10, -1);
        item->Struck = 1;
        if (rand() % 100 > item->Keeping && rand() % 3 == 0 && sprite[controlled_player[team ^ 1]].bdist < 32) {
            AngleToCoords(item->dir, (item->Tackling / 2 + 50) * 6144, 256);
            possession = team;
            xvball += MoveX;
            yvball -= MoveY;
            zvball = 0x50000;
            item->timer = 1;
            set_offside_flags(player);
            sprite[item->Info].poss = 0;    // BUG: Info is the side to which he throws himself here, 0 or 1, not a player
            last_team[possession] = player;
            player_last_touch = player;
        } else {
            CentreBall(player, 0);
            NoPlay();
            temp = item->Info;
            NewAction(player, ACTION_SMOTHER_CLAIM);
            item->Info = temp;
            item->frame = item->MotionFrame;
            if (sprite[controlled_player[team ^ 1]].bdist <= 16) {
                IngameSFX(29, -1);
            }

            if (rand() % 100 < 15 && PracticeFlag == 0) {
                if ((sprite[controlled_player[team ^ 1]].poss != 0 || sprite[controlled_player[team ^ 1]].ktimer != 0)
                        && sprite[controlled_player[team ^ 1]].bdist <= 16) {
                    ControlCheck(team ^ 1);
                    NewAction(controlled_player[team ^ 1], ACTION_PLAYER_KEEPER_COLLISION);
                    if (rand() % 100 > item->Keeping && rand() % 3 == 0) {
                        Fouls[team]++;
                        InfoBar(16, 0, 0);
                        victim_player = controlled_player[team ^ 1];
                        sprite[victim_player].Injured++;
                        NewAction(victim_player, ACTION_PLAYER_FALLEN_BACKWARDS);
                        game_status = STATUS_WAIT_FOR_FOUL;
                        game_timer = 0;
                        freekick_x = sprite_xpos;
                        freekick_y = sprite_ypos;
                        SetUpSoccerFever(team ^ 1, sprite_xpos, sprite_ypos);
                        fouling_team = team;
                        fouling_player = player;
                    } else if (rand() % 100 > item->Resilience && rand() % 20 < 15 && players_lost[team ^ 1] < 7) {
                        Fouls[team ^ 1]++;
                        InfoBar(16, 0, 0);
                        victim_player = player;
                        item->Injured = 1;
                        NewAction(victim_player, ACTION_PLAYER_FALLEN_BACKWARDS);
                        game_status = STATUS_WAIT_FOR_FOUL;
                        game_timer = 0;
                        freekick_x = sprite_xpos;
                        freekick_y = sprite_ypos;
                        SetUpSoccerFever(team ^ 1, sprite_xpos, sprite_ypos);
                        fouling_team = team ^ 1;
                        fouling_player = controlled_player[team ^ 1];
                        NewAction(fouling_player, ACTION_PLAYER_FALLEN_FORWARDS);
                    }
                    IngameSFX(12, -1);
                }
            }
        }
    }
}

/*
================
smother_claim

The goalkeeper lies on the ball and then gets up with it, if the game hasn't been stopped meanwhile
================
*/
void smother_claim(short player)
{
    spinfo *item;

    item = &sprite[player];
    Movement(player, 0, 0);
    if (item->Info == 0) {
        Animation(player, 297, 1, ACTION_KEEPER_WATCHING_GAME);
    } else {
        Animation(player, 295, 1, ACTION_KEEPER_WATCHING_GAME);
    }

    CentreBall(player, 0);
    NoPlay();
    player_last_touch = player;
    if (item->frame > 30) {
        ball_with_keeper = player + 1;
    }
    zball = 80;

    if (item->action == ACTION_KEEPER_WATCHING_GAME) {
        if (game_status == STATUS_GAME_IN_PROGRESS) {
            just_got_ball(player);
        } else {
            item->poss = 0;
            ball_with_keeper = 0;
        }
    }
}

/*
================
keeper_angry

Empty
================
*/
void keeper_angry(short player)
{
}

/*
================
keeper_dismay

Empty
================
*/
void keeper_dismay(short player)
{
}

/*
================
keeper_caught_mid

The goalkeeper holds a ball that he has caught in front of his chest
================
*/
void keeper_caught_mid(short player)
{
    spinfo *item;    // our name

    item = &sprite[player];    // guess: only `sprite` is proven here, for nothing reads the pointer
    clear_possession(player);
    ball_with_keeper = player + 1;
    sprite[35].xpos = sprite_xpos;
    sprite[35].ypos = sprite_ypos;
    NoPlay();
    player_last_touch = player;
    Movement(player, 0, 0);

    if (Animation(player, 261, 1, ACTION_KEEPER_WATCHING_GAME) == 0) {
        zball = 80;
        just_got_ball(player);
    }
}

/*
================
keeper_caught_low

The goalkeeper gets up with a ball that he has picked up from the ground
================
*/
void keeper_caught_low(short player)
{
    spinfo *item;    // our name

    item = &sprite[player];    // guess: only `sprite` is proven here, for nothing reads the pointer
    clear_possession(player);
    ball_with_keeper = player + 1;
    sprite[35].xpos = sprite_xpos;
    sprite[35].ypos = sprite_ypos;
    NoPlay();
    player_last_touch = player;
    Movement(player, 0, 0);

    if (Animation(player, 260, 1, ACTION_KEEPER_WATCHING_GAME) == 0) {
        zball = 80;
        just_got_ball(player);
    }
}

/*
================
keeperbowling

The goalkeeper rolls the ball out of his hands, to a team mate if one has been chosen
================
*/
void keeperbowling(short player)
{
    spinfo *item;
    short dir;    // our name

    item = &sprite[player];
    predicted_xpos = CENTRELINE_X;
    predicted_ypos = CENTRELINE_Y;
    dir = FindDirection256(sprite_xpos, sprite_ypos, sprite_xpos, CENTRELINE_Y);
    item->dir = dir;
    MovementWithDirection(player, 64, dir, 1);

    if (item->frame >= 10 && item->frame < 74) {
        CentreBall(player, 0);
    }

    if (Animation(player, 256, item->Struck + 1, ACTION_KEEPER_WATCHING_GAME) == 0) {
        return;
    }

    if (item->MotionFrame >= 74 && item->Struck == 0) {
        lastkick = player;
        item->Struck = 1;
        xvball = goalkick_xv;
        yvball = goalkick_yv;
        zvball = goalkick_zv * 10;
        zball = 160;
        if (game_status != STATUS_WAIT_FOR_GOAL && game_status != STATUS_ACTIVATE_GOAL) {
            PlayBall();
        }
        possession = team;
        set_offside_flags(player);
        item->ktimer = 16;
        if (pass_to >= 0) {
            NewAction(pass_to, ACTION_PLAYER_RECEIVING);
        }
        player_last_touch = player;
        ball_with_keeper = 0;
        game_timer = 0;
    }
}

/*
================
keeper_leg_block_right

The goalkeeper stops a fast ball close to him with his right leg. It bounces off.
================
*/
void keeper_leg_block_right(short player)
{
    spinfo *item;

    item = &sprite[player];
    Movement(player, 0, 0);
    if (item->Info < 4) {
        Animation(player, 267, item->Struck + 1, ACTION_KEEPER_WATCHING_GAME);
    } else if (item->Info < 8) {
        Animation(player, 268, item->Struck + 1, ACTION_KEEPER_WATCHING_GAME);
    } else {
        Animation(player, 269, item->Struck + 1, ACTION_KEEPER_WATCHING_GAME);
    }

    if (item->bdist <= item->Keeping / 10 + 9 && item->Struck == 0 && zball <= 120 && game_status == STATUS_GAME_IN_PROGRESS) {
        item->Struck = 1;
        KeeperParry(player, 0);
        rnd_number = rand() % 64;
        IngameSFX(29, -1);
        if (shot_timer != 0) {
            OnTarget[team ^ 1]++;
        }
        AngleToCoords((item->dir + 192) & 0xFF, 0x10000, 255);
        xvball += MoveX;
        yvball -= MoveY;
        zvball = rnd_number * 512 + 0x8000;
        zvball *= 10;
        player_last_touch = player;
    }
}

/*
================
keeper_leg_block_left

The goalkeeper stops a fast ball close to him with his left leg. It bounces off.
================
*/
void keeper_leg_block_left(short player)
{
    spinfo *item;

    item = &sprite[player];
    Movement(player, 0, 0);
    if (item->Info < 4) {
        Animation(player, 264, item->Struck + 1, ACTION_KEEPER_WATCHING_GAME);
    } else if (item->Info < 8) {
        Animation(player, 265, item->Struck + 1, ACTION_KEEPER_WATCHING_GAME);
    } else {
        Animation(player, 266, item->Struck + 1, ACTION_KEEPER_WATCHING_GAME);
    }

    if (item->bdist <= item->Keeping / 10 + 9 && item->Struck == 0 && zball <= 120 && game_status == STATUS_GAME_IN_PROGRESS) {
        item->Struck = 1;
        KeeperParry(player, 0);
        IngameSFX(29, -1);
        rnd_number = rand() % 64;
        if (shot_timer != 0) {
            OnTarget[team ^ 1]++;
        }
        AngleToCoords((item->dir + 64) & 0xFF, 0x10000, 255);
        xvball += MoveX;
        yvball -= MoveY;
        zvball = rnd_number * 512 + 0x8000;
        zvball *= 10;
        player_last_touch = player;
    }
}

/*
================
keeper_rolling

Empty
================
*/
void keeper_rolling(short player)
{
}

/*
================
keeper_waving_arms1

The goalkeeper waves his arms, the first way, and then goes on with what he did before
================
*/
void keeper_waving_arms1(short player)
{
    Animation(player, 258, 1, sprite[player].saction);
}

/*
================
keeper_waving_arms2

The goalkeeper waves his arms, the second way, and then goes on with what he did before
================
*/
void keeper_waving_arms2(short player)
{
    Animation(player, 259, 1, sprite[player].saction);
}

/*
================
KeeperPositioning

Lets the goalkeeper go to the place between the ball and his goal. A short way he goes sideways and keeps his eyes on the ball, a longer one he runs.
================
*/
void KeeperPositioning(short Player, short Temp_x, short Temp_y)
{
    short direction;
    spinfo *item;
    short dist;    // our name

    item = &sprite[Player];
    if (item->Info != 0) {
        item->Info--;
    }

    if (AmIThere(sprite_xpos, sprite_ypos, Temp_x, Temp_y, 1000) != 0) {
        direction = FindDirection256(sprite_xpos, sprite_ypos, Temp_x, Temp_y);
        dist = FindDistance(sprite_xpos, sprite_ypos, Temp_x, Temp_y);
        if (dist <= 16 && item->Info == 0) {
            item->dir = item->bdir;
            AnimationLoop(Player, 251, 1, 0);
        } else {
            item->dir = direction;
            AnimationLoop(Player, 18, 1, 0);
            item->Info = 16;
        }
        MovementWithDirection(Player, 160, direction, 1);
    } else {
        if (item->Info == 0) {
            item->dir = item->bdir;
            AnimationLoop(Player, 251, 0, 0);
        }
    }
}

/*
================
SetUpSmotherAttempt

Begins smothering(), towards the side on which the ball will pass
================
*/
void SetUpSmotherAttempt(short Player)
{
    spinfo *item;

    item = &sprite[Player];
    Dive_Dir = item->bdir;
    item->ChallengesMade++;
    NewAction(Player, ACTION_SMOTHERING);

    if ((which_way == (team ^ 1) && predicted_xpos_close < sprite_xpos)
            || (which_way != (team ^ 1) && predicted_xpos_close > sprite_xpos)) {
        item->Info = 0;
    } else {
        item->Info = 1;
    }

    item->inertia = 80;
}

/*
================
NoPlay

Stops the ball, and nobody controls a player or runs for it any more
================
*/
void NoPlay(void)
{
    zero_the_ball();
    ClrActionMen();
}

/*
================
ClrActionMen

Takes the control of the players away from both teams, and ends all runs
================
*/
void ClrActionMen(void)
{
    controlled_player[0] = 255;
    ClrRun(0, -1, -1);
    ClrHelpRun(0, -1, -1);
    controlled_player[1] = 255;
    ClrRun(1, -1, -1);
    ClrHelpRun(1, -1, -1);
}
