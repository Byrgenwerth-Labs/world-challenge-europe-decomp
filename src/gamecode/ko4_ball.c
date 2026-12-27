// ko4_ball.c -- the ball: how it flies, bounces and rolls, and what happens when it hits a post, a line, the net or a player

#include "common.h"

post_action_func post_table[] = {
    post_angle_fine_right, post_angle_right, post_angle_square_right, post_square, post_angle_square_left,
    post_angle_left, post_angle_fine_left
};
bar_action_func bar_table[] =
        { bar_top, bar_top, bar_upper_square, bar_square, bar_lower_square, bar_underside, bar_underside };
long xball_long;
long yball_long;
long zball_long;
long zball_temp;
short NetCount;

/*
================
init_ball

Puts the ball on the centre spot, at rest
================
*/
void init_ball(void)
{
    sprite[35].xpos = CENTRELINE_X;
    sprite[35].ypos = CENTRELINE_Y;
    zero_the_ball();
    zball = 0;
    zball_long = 0;
}

/*
================
zero_the_ball

Stops the ball, with all its spin
================
*/
void zero_the_ball(void)
{
    xvball = 0;
    yvball = 0;
    zvball = 0;
    curl_z = 0;
    curl_y = 0;
    curl_x = 0;
    curl_timer = 0;
}

/*
================
exec_ball

Moves the ball for one frame: how it flies, what it hits, who plays it, and where it will be soon.
The place is worked out in xball and yball and written back to sprite[35], the ball, at the end.
================
*/
void exec_ball(void)
{
    xball = sprite[35].xpos;
    yball = sprite[35].ypos;
    if (NetCount != 0) {
        NetCount--;
    }
    animate_ball();
    calc_ball_move();
    xball2 = xball;
    yball2 = yball;
    boundary_checks();
    find_ball_dir();
    ball_deflection();
    predict_ball_pos();
    sprite[35].xpos = xball;
    sprite[35].ypos = yball;
    sprite[35].xpos_long = xball_long;
    sprite[35].ypos_long = yball_long;
}

/*
================
calc_ball_move

Moves the ball by its speed, with the spin, the wind and the air, and lets it bounce on the ground. It goes from the old
place to the new one in steps of one, so that it can't jump over a goalpost or a line. xball2 and yball2 are the place on
this way; boundary_checks sets struck when the ball hits something there, and then the way ends.
================
*/
void calc_ball_move(void)
{
    long xvball_temp;
    long yvball_temp;
    long zvball_temp;
    long xball_temp;
    long yball_temp;
    short i;
    short xdiff;
    short ydiff;
    float xdiff_temp;
    float ydiff_temp;
    float xdiff_count;
    float ydiff_count;

    ydiff_temp = 0;
    xdiff_temp = 0;

    xball_long = (xball_long & 0xFFFF) + xball * 65536;
    yball_long = (yball_long & 0xFFFF) + yball * 65536;
    zball_long = (zball_long & 0xFFFF) + zball * 65536;

    xvball_temp = xvball;
    yvball_temp = yvball;
    zvball_temp = zvball;
    xball_temp = xball_long;
    yball_temp = yball_long;
    zball_temp = zball_long;

    if ((zball == 0 && curl_timer != 0) || ball_with_player != 0) {
        curl_timer = 0;
        curl_x = 0;
        curl_y = 0;
        curl_z = 0;
    }

    if (curl_timer == 0) {
        curl_x = 0;
        curl_y = 0;
        curl_z = 0;
    } else {
        curl_timer--;
    }

    xvball_temp += curl_x;
    yvball_temp += curl_y;
    zvball_temp += curl_z;

    if (zball >= 40 && ball_with_keeper == 0 && ball_with_player == 0) {
        xvball_temp += wind_x;
        yvball_temp += wind_y;
    }

    xvball_temp = (xvball_temp * air_friction) / 1000;
    xvball = xvball_temp;
    yvball_temp = (yvball_temp * air_friction) / 1000;
    yvball = yvball_temp;

    zvball_temp -= ball_acceleration;
    zball_temp += zvball_temp;

    if (zball_temp < 0) {
        IngameSFX(0, -1);
        if (bounce_marker != 0) {
            sprite[36].xpos = OFF_SCREEN;
            sprite[36].ypos = OFF_SCREEN;
            bounce_marker = 0;
        }
        zvball_temp = -zvball_temp;
        zball_temp += zvball_temp;
        zvball_temp = zvball_temp * ground_elasticity;
        xvball_temp = xvball_temp * ground_friction;
        yvball_temp = yvball_temp * ground_friction;
    }

    xball_temp += xvball_temp;
    yball_temp += yvball_temp;

    if (xvball_temp > -4095 && xvball_temp < 4095) {
        xvball_temp = 0;
    }
    if (yvball_temp > -4095 && yvball_temp < 4095) {
        yvball_temp = 0;
    }

    xvball = xvball_temp;
    yvball = yvball_temp;
    zvball = zvball_temp;

    zball_long = zball_temp;
    zball = zball_temp / 65536;

    xball2 = sprite[35].xpos;
    yball2 = sprite[35].ypos;

    xdiff = (xball_temp / 65536) - sprite[35].xpos;
    ydiff = (yball_temp / 65536) - sprite[35].ypos;

    if (abs(xdiff) > abs(ydiff)) {
        if (ydiff != 0) {
            xdiff_temp = abs(xdiff) / abs(ydiff);
        } else {
            xdiff_temp = abs(xdiff);
        }
    } else {
        if (xdiff != 0) {
            ydiff_temp = abs(ydiff) / abs(xdiff);
        } else {
            ydiff_temp = abs(ydiff);
        }
    }

    if (xdiff_temp != 0 && xdiff_temp > ydiff_temp) {
        xdiff_count = xdiff_temp;
        for (i = 0; i < abs(xdiff); i++) {
            if (i < xdiff_count) {
                if (xdiff > 0) {
                    xball2++;
                } else {
                    xball2--;
                }
                struck = 0;
                boundary_checks();
                if (struck != 0) {
                    xball_temp = xball2 * 65536;
                    yball_temp = yball2 * 65536;
                    break;
                }
            } else {
                xdiff_count += xdiff_temp;
                if (xdiff > 0) {
                    xball2++;
                } else {
                    xball2--;
                }
                struck = 0;
                boundary_checks();
                if (struck != 0) {
                    xball_temp = xball2 * 65536;
                    yball_temp = yball2 * 65536;
                }
                if (ydiff > 0) {
                    yball2++;
                } else {
                    yball2--;
                }
                struck = 0;
                boundary_checks();
                if (struck != 0) {
                    xball_temp = xball2 * 65536;
                    yball_temp = yball2 * 65536;
                    break;
                }
            }
        }
    } else {
        ydiff_count = ydiff_temp;
        for (i = 0; i < abs(ydiff); i++) {
            if (i < ydiff_count) {
                if (ydiff > 0) {
                    yball2++;
                } else {
                    yball2--;
                }
                struck = 0;
                boundary_checks();
                if (struck != 0) {
                    xball_temp = xball2 * 65536;
                    yball_temp = yball2 * 65536;
                    break;
                }
            } else {
                ydiff_count += ydiff_temp;
                if (ydiff > 0) {
                    yball2++;
                } else {
                    yball2--;
                }
                struck = 0;
                boundary_checks();
                if (struck != 0) {
                    xball_temp = xball2 * 65536;
                    yball_temp = yball2 * 65536;
                }
                if (xdiff > 0) {
                    xball2++;
                } else {
                    xball2--;
                }
                struck = 0;
                boundary_checks();
                if (struck != 0) {
                    xball_temp = xball2 * 65536;
                    yball_temp = yball2 * 65536;
                    break;
                }
            }
        }
    }

    xball_long = xball_temp;
    yball_long = yball_temp;
    zball_long = zball_temp;
    xball = xball_temp / 65536;
    yball = yball_temp / 65536;
    zball = zball_temp / 65536;
}

/*
================
find_ball_dir

Works out ball_dir and ball_speed from the speed of the ball along the ground. A ball that lies still has the direction 256.
================
*/
void find_ball_dir(void)
{
    if (xvball != 0 || yvball != 0) {
        ball_dir = FindDirection256(0, 0, xvball / 4096, yvball / 4096);
        ball_speed = abs(xvball) / 65536 + abs(yvball) / 65536;
    } else {
        ball_dir = 256;
        ball_speed = 0;
    }
}

/*
================
RepositionX

Puts the ball beside a post, 4 to the left or right of Align, on the side on which it is
================
*/
void RepositionX(short Align)
{
    if (xball2 <= Align) {
        xball2 = Align - 4;
    } else {
        xball2 = Align + 4;
    }
}

/*
================
RepositionY

Puts the ball in front of a line or behind it, 4 away from Align, on the side on which it is
================
*/
void RepositionY(short Align)
{
    if (yball2 <= Align) {
        yball2 = Align - 4;
    } else {
        yball2 = Align + 4;
    }
}

/*
================
boundary_checks

What the ball at xball2, yball2 meets, at the upper goal and then at the lower one: posts, crossbar, net and side netting,
and the goal line between and beside the posts, which gives a goal, a corner, a goal kick or ends a penalty of a shootout.
Then the touchlines, which give a throw-in, the walls of the stadium with the tunnel in the middle, and the flags.
Whatever stops the ball counts up struck.
================
*/
void boundary_checks(void)
{
    short angle;

    if (yball2 <= GOALLINE_TOP + 3) {
        if (xball2 >= GOALPOST_LEFT - 3 && xball2 <= GOALPOST_LEFT + 3) {
            if (zball < 145) {
                if (yball2 >= GOALLINE_TOP - 3) {
                    struck++;
                    IngameSFX(4, -1);
                    if (ball_status == 0) {
                        IngameSFX(21, which_way ^ 1);
                    }
                    angle = GOALPOST_LEFT + 3;
                    angle -= xball2;
                    post_table[angle]();
                    RepositionX(GOALPOST_LEFT);
                    RepositionY(GOALLINE_TOP);
                } else if (yball2 >= GOALLINE_TOP - 31) {
                    side_netting();
                    RepositionX(GOALPOST_LEFT);
                }
            }
        }

        if (xball2 >= GOALPOST_RIGHT - 3 && xball2 <= GOALPOST_RIGHT + 3) {
            if (zball < 145) {
                if (yball2 >= GOALLINE_TOP - 3) {
                    struck++;
                    IngameSFX(4, -1);
                    if (ball_status == 0) {
                        IngameSFX(21, which_way ^ 1);
                    }
                    angle = GOALPOST_RIGHT + 3;
                    angle -= xball2;
                    post_table[angle]();
                    RepositionX(GOALPOST_RIGHT);
                    RepositionY(GOALLINE_TOP);
                } else if (yball2 >= GOALLINE_TOP - 31) {
                    side_netting();
                    RepositionX(GOALPOST_RIGHT);
                }
            }
        }

        if (xball2 >= GOALPOST_LEFT + 3 && xball2 <= GOALPOST_RIGHT - 3 && zball < 176) {
            if (yball2 >= GOALLINE_TOP - 3) {
                if (zball >= 145 && zball < 176) {
                    struck++;
                    IngameSFX(14, -1);
                    if (ball_status == 0) {
                        IngameSFX(21, which_way ^ 1);
                    }
                    angle = 175;
                    angle -= zball;
                    angle /= 5;
                    bar_table[angle]();
                    yball2 = GOALLINE_TOP + 4;
                }
            }

            if (yball2 >= GOALLINE_TOP - 31 && yball2 <= GOALLINE_TOP - 25) {
                if (zball < 145) {
                    if (game_status != STATUS_WAIT_FOR_GOALKICK && game_status != STATUS_WAIT_FOR_CORNER) {
                        net();
                        RepositionY(GOALLINE_TOP - 28);
                    }
                }
            } else if (yball2 >= GOALLINE_TOP - 25 && yball2 < GOALLINE_TOP - 3) {
                if (game_status == STATUS_GAME_IN_PROGRESS) {
                    SetupGoal();
                } else if (game_status == STATUS_WAIT_FOR_OFFSIDE) {
                    if (ball_status == 0) {
                        ball_status = 2;
                        IngameSFX(27, which_way ^ 1);
                        IngameSFX(21, which_way ^ 1);
                    }
                }
            }
        }
    }

    if (yball2 >= GOALLINE_BOTTOM - 3) {
        if (xball2 >= GOALPOST_LEFT - 3 && xball2 <= GOALPOST_LEFT + 3) {
            if (zball < 145) {
                if (yball2 <= GOALLINE_BOTTOM + 3) {
                    struck++;
                    IngameSFX(4, -1);
                    if (ball_status == 0) {
                        IngameSFX(21, which_way);
                    }
                    angle = GOALPOST_LEFT + 3;
                    angle -= xball2;
                    post_table[angle]();
                    RepositionX(GOALPOST_LEFT);
                    RepositionY(GOALLINE_BOTTOM);
                } else if (yball2 <= GOALLINE_BOTTOM + 25) {
                    side_netting();
                    RepositionX(GOALPOST_LEFT);
                }
            }
        }

        if (xball2 >= GOALPOST_RIGHT - 3 && xball2 <= GOALPOST_RIGHT + 3) {
            if (zball < 145) {
                if (yball2 <= GOALLINE_BOTTOM + 3) {
                    struck++;
                    IngameSFX(4, -1);
                    if (ball_status == 0) {
                        IngameSFX(21, which_way);
                    }
                    angle = GOALPOST_RIGHT + 3;
                    angle -= xball2;
                    post_table[angle]();
                    RepositionX(GOALPOST_RIGHT);
                    RepositionY(GOALLINE_BOTTOM);
                } else if (yball2 <= GOALLINE_BOTTOM + 25) {
                    side_netting();
                    RepositionX(GOALPOST_RIGHT);
                }
            }
        }

        if (xball2 >= GOALPOST_LEFT + 3 && xball2 <= GOALPOST_RIGHT - 3 && zball < 176) {
            if (yball2 <= GOALLINE_BOTTOM + 3) {
                if (zball >= 145 && zball < 176) {
                    struck++;
                    IngameSFX(14, -1);
                    if (ball_status == 0) {
                        IngameSFX(21, which_way);
                    }
                    angle = 175;
                    angle -= zball;
                    angle /= 5;
                    bar_table[angle]();
                    yball2 = GOALLINE_BOTTOM - 4;
                }
            }

            if (yball2 >= GOALLINE_BOTTOM + 25 && yball2 <= GOALLINE_BOTTOM + 31) {
                if (zball < 145) {
                    if (game_status != STATUS_WAIT_FOR_GOALKICK && game_status != STATUS_WAIT_FOR_CORNER) {
                        net();
                        RepositionY(GOALLINE_BOTTOM + 28);
                    }
                }
            } else if (yball2 <= GOALLINE_BOTTOM + 31 && yball2 > GOALLINE_BOTTOM + 3) {
                if (game_status == STATUS_GAME_IN_PROGRESS) {
                    SetupGoal();
                } else if (game_status == STATUS_WAIT_FOR_OFFSIDE) {
                    if (ball_status == 0) {
                        ball_status = 2;
                        IngameSFX(27, which_way);
                        IngameSFX(21, which_way);
                    }
                }
            }
        }
    }

    if (game_status == STATUS_GAME_IN_PROGRESS) {
        if (yball2 < GOALLINE_TOP - 3) {
            if (match_portion == 4) {
                IngameSFX(27, which_way ^ 1);
                IngameSFX(21, which_way);
                game_status = STATUS_ACTIVATE_SHOOTOUT;
                game_timer = 0;
            } else if (PracticeFlag != 0 && SituationMode == 0 && which_way != 0) {
                corner_setup();
            } else if (PracticeFlag != 0 && SituationMode == 0 && which_way == 0) {
                goalkick_setup();
            } else if (SituationMode == 0) {
                if (player_last_touch / 16 == which_way) {
                    IngameSFX(22, which_way ^ 1);
                    corner_setup();
                } else {
                    IngameSFX(21, which_way ^ 1);
                    goalkick_setup();
                }
            } else {
                if (SituationTimer != 0) {
                    SituationTimer = 1;
                }
            }
        }

        if (yball2 > GOALLINE_BOTTOM + 3) {
            if (match_portion == 4 && game_status < STATUS_ACTIVATE_PENALTY) {
                IngameSFX(21, which_way);
                IngameSFX(21, which_way ^ 1);
                game_status = STATUS_ACTIVATE_SHOOTOUT;
                game_timer = 0;
            } else if (PracticeFlag != 0 && SituationMode == 0 && which_way == 0) {
                corner_setup();
            } else if (PracticeFlag != 0 && SituationMode == 0 && which_way != 0) {
                goalkick_setup();
            } else if (SituationMode == 0) {
                if (player_last_touch / 16 != which_way) {
                    IngameSFX(22, which_way);
                    corner_setup();
                } else {
                    IngameSFX(21, which_way);
                    goalkick_setup();
                }
            } else {
                if (SituationTimer != 0) {
                    SituationTimer = 1;
                }
            }
        }

        if ((xball2 > TOUCHLINE_RIGHT + 1 || xball2 < TOUCHLINE_LEFT - 1) && throw_timer == 0) {
            ball_status = 2;
            game_status = STATUS_WAIT_FOR_THROW;
            IngameSFX(16, -1);
            game_timer = 0;
            throw_in_touch = player_last_touch;
            possession = (throw_in_touch / 16) ^ 1;
            if (PracticeFlag != 0) {
                if (SituationMode == 0) {
                    throw_in_touch = 16;
                    possession = 0;
                } else {
                    if (SituationTimer != 0) {
                        SituationTimer = 1;
                    }
                }
            }

            if (sprite[35].xpos < CENTRELINE_X) {
                sprite[33].action = EXTRA_LINESMAN1_IS_FLAG_THROW;
            } else {
                sprite[34].action = EXTRA_LINESMAN2_IS_FLAG_THROW;
            }

            ClrActionMen();
            if (xball2 < CENTRELINE_X) {
                throw_in_x = TOUCHLINE_LEFT;
            } else {
                throw_in_x = TOUCHLINE_RIGHT;
            }
            throw_in_y = yball2;
            if (yball2 < GOALLINE_TOP) {
                throw_in_y = GOALLINE_TOP + 1;
            }
            if (yball2 > GOALLINE_BOTTOM) {
                throw_in_y = GOALLINE_BOTTOM - 1;
            }
        }
    }

    if (game_status == STATUS_WAIT_FOR_GOAL) {
        if (zball >= 145) {
            zball = 145;
            struck++;
        }

        if (yball2 < CENTRELINE_Y) {
            if (yball2 < GOALLINE_TOP - 28) {
                yball2 = GOALLINE_TOP - 28;
                struck++;
            }
        } else {
            if (yball2 > GOALLINE_BOTTOM + 28) {
                yball2 = GOALLINE_BOTTOM + 28;
                struck++;
            }
        }

        if (xball2 < GOALPOST_LEFT) {
            xball2 = GOALPOST_LEFT;
            struck++;
        }
        if (xball2 > GOALPOST_RIGHT) {
            xball2 = GOALPOST_RIGHT;
            struck++;
        }
    } else if (game_status == STATUS_WAIT_FOR_GOALKICK || game_status == STATUS_WAIT_FOR_CORNER) {
        if (xball2 >= GOALPOST_LEFT + 3 && xball2 <= GOALPOST_RIGHT - 3) {
            if (yball2 >= GOALLINE_BOTTOM + 3 && yball2 < GOALLINE_BOTTOM + 31) {
                if (zball < 176) {
                    zball = 176;
                    zvball = -zvball;
                }
            } else if (yball2 <= GOALLINE_TOP - 3 && yball2 > GOALLINE_TOP - 31) {
                if (zball < 176) {
                    zball = 176;
                    zvball = -zvball;
                }
            }
        }
    }

    if ((match_portion == 4 && game_status < STATUS_ACTIVATE_PENALTY && game_status != STATUS_ALL_LEAVE_PITCH
                && (yvball > 0 || (parry_timer != 0 && yvball >= 0)))
            || (game_status < STATUS_ACTIVATE_PENALTY && game_status != STATUS_ALL_LEAVE_PITCH && yvball >= 0 && ball_speed == 0
                && sprite[35].ypos > GOALLINE_TOP && match_portion == 4)) {
        game_status = STATUS_ACTIVATE_SHOOTOUT;
        game_timer = 0;
    }

    if (yball2 == STADIUM_TOP && zball < 120) {
        sprite[35].ypos = STADIUM_TOP;
        if (yvball < 0) {
            yvball = -yvball;
            if (PracticeFlag != 0) {
                yvball /= 8;
            }
            IngameSFX(13, -1);
        }
    }

    if (yball2 == STADIUM_BOTTOM && zball < 120) {
        sprite[35].ypos = STADIUM_BOTTOM;
        if (yvball > 0) {
            yvball = -yvball;
            if (PracticeFlag != 0) {
                yvball /= 8;
            }
            IngameSFX(13, -1);
        }
    }

    if (yball2 >= CENTRELINE_Y - 48 && yball2 <= CENTRELINE_Y + 48 && PracticeFlag == 0) {
        if (xball2 < STADIUM_LEFT && yball2 == CENTRELINE_Y - 48) {
            sprite[35].ypos = CENTRELINE_Y - 48;
            if (yvball < 0) {
                yvball = -yvball;
                if (PracticeFlag != 0) {
                    yvball /= 8;
                }
                IngameSFX(13, -1);
                struck++;
            }
        } else if (xball2 < STADIUM_LEFT && yball2 == CENTRELINE_Y + 48) {
            sprite[35].ypos = CENTRELINE_Y + 48;
            if (yvball > 0) {
                yvball = -yvball;
                if (PracticeFlag != 0) {
                    yvball /= 8;
                }
                IngameSFX(13, -1);
                struck++;
            }
        } else if (xball2 > STADIUM_RIGHT && yball2 == CENTRELINE_Y - 48) {
            sprite[35].ypos = CENTRELINE_Y - 48;
            if (yvball < 0) {
                yvball = -yvball;
                if (PracticeFlag != 0) {
                    yvball /= 8;
                }
                IngameSFX(13, -1);
                struck++;
            }
        } else if (xball2 > STADIUM_RIGHT && yball2 == CENTRELINE_Y + 48) {
            sprite[35].ypos = CENTRELINE_Y + 48;
            if (yvball > 0) {
                yvball = -yvball;
                if (PracticeFlag != 0) {
                    yvball /= 8;
                }
                IngameSFX(13, -1);
                struck++;
            }
        }
    } else {
        if (xball2 == STADIUM_LEFT && zball < 120) {
            sprite[35].ypos = STADIUM_LEFT;    // BUG: this is a place from left to right, but it goes into ypos
            if (xvball < 0) {
                xvball = -xvball;
                if (PracticeFlag != 0) {
                    xvball /= 8;
                }
                IngameSFX(13, -1);
            }
        }

        if (xball2 == STADIUM_RIGHT && zball < 120) {
            sprite[35].ypos = STADIUM_RIGHT;    // BUG: this is a place from left to right, but it goes into ypos
            if (xvball > 0) {
                xvball = -xvball;
                if (PracticeFlag != 0) {
                    xvball /= 8;
                }
                IngameSFX(13, -1);
            }
        }
    }

    check_for_flags();
}

/*
================
SetupGoal

The ball is over the goal line between the posts: counts a goal, with the noise of the crowd. Nobody can score directly from
a throw-in or an indirect free kick, so a ball that only its taker has touched gives a goal kick.
================
*/
void SetupGoal(void)
{
    goal_scorer = lastkick;
    if (lastkick != indirect) {
        ball_status = 2;
        game_status = STATUS_WAIT_FOR_GOAL;
        game_timer = 0;
        ClrActionMen();
        if (match_portion < 4) {
            if (yball < CENTRELINE_Y) {
                if (which_way != 0) {
                    IngameSFX(38, -1);
                }
            } else if (which_way == 0) {
                IngameSFX(38, -1);
            }
        }
        if (penalty_timer != 0) {
            if (yball < CENTRELINE_Y) {
                IngameSFX(27, which_way ^ 1);
            } else {
                IngameSFX(27, which_way);
            }
        } else if (yball < CENTRELINE_Y) {
            IngameSFX(24, which_way ^ 1);
            IngameSFX(32, which_way);
        } else {
            IngameSFX(24, which_way);
            IngameSFX(32, which_way ^ 1);
        }
        if (match_portion == 4) {
            if (shot_timer != 0) {
                OnTarget[which_way ^ 1]++;
            }
            pen_gamegoals[which_way ^ 1]++;
            goal_timer = 100;
        }
    } else {
        goalkick_setup();
    }
}

/*
================
handskick_setup

The goalkeeper has the ball and will kick it out of the hands, from where it is now
================
*/
void handskick_setup(void)
{
    goalkick_x = xball;
    goalkick_y = yball;
    game_status = STATUS_WAIT_FOR_KICK_FROM_HANDS;
    game_timer = 0;
    goalkick_touch = player_last_touch;
    ClrActionMen();
}

/*
================
goalkick_setup

The ball is out over the goal line: a goal kick for the team that defends this goal
================
*/
void goalkick_setup(void)
{
    ball_with_keeper = 0;
    ball_status = 2;
    goalkick_x = xball2;
    goalkick_y = yball2;
    game_status = STATUS_WAIT_FOR_GOALKICK;
    game_timer = 0;
    ClrActionMen();

    goalkick_touch = player_last_touch;
    if (yball2 < CENTRELINE_Y) {
        if (which_way == 0) {
            possession = 0;
        } else {
            possession = 1;
        }
    } else {
        if (which_way != 0) {
            possession = 0;
        } else {
            possession = 1;
        }
    }

    player_that_shot = -1;
}

/*
================
corner_setup

The ball is out over the goal line: a corner for the team that attacks this goal
================
*/
void corner_setup(void)
{
    ball_with_keeper = 0;
    ball_status = 2;
    corner_x = xball2;
    corner_y = yball2;
    game_status = STATUS_WAIT_FOR_CORNER;
    game_timer = 0;
    corner_touch = player_last_touch;
    ClrActionMen();

    Excitement = 1000;
    if (yball2 < CENTRELINE_Y) {
        if (which_way == 0) {
            possession = 1;
        } else {
            possession = 0;
        }
    } else {
        if (which_way != 0) {
            possession = 1;
        } else {
            possession = 0;
        }
    }
}

/*
================
post_checking

Does nothing, and nobody calls it
================
*/
void post_checking(void)
{
}

/*
================
net

The ball hits the net from inside or falls on it from above: it bounces back slowly, and the net rustles and moves.
That happens at most once in 25 frames.
================
*/
void net(void)
{
    if (zball >= 145) {
        if (zvball < 0) {
            zvball = abs(zvball) / 2;
        }
        if (struck == 0) {
            if (NetCount == 0) {
                IngameSFX(7, -1);
                TriggerGoalNets();
                NetCount = 25;
            }
        }
    } else if (yball2 <= GOALLINE_TOP - 21 || yball2 >= GOALLINE_BOTTOM + 21) {
        if (struck == 0) {
            if (NetCount == 0) {
                IngameSFX(7, -1);
                TriggerGoalNets();
                NetCount = 25;
            }
        }
        struck++;
        if (yvball < 0) {
            yvball = -yvball;
            yvball >>= 2;
        } else {
            yvball >>= 2;
            yvball = -yvball;
        }
    }
}

/*
================
side_netting

The ball hits the net at the side of the goal and comes back with half its speed
================
*/
void side_netting(void)
{
    xvball /= 2;
    xvball = -xvball;
    if (struck == 0) {
        if (NetCount == 0) {
            IngameSFX(7, -1);
            TriggerGoalNets();
            NetCount = 25;
        }
    }
    struck++;
}

/*
================
post

Does nothing, and nobody calls it
================
*/
void post(short deflection)
{
}

/*
================
bar

Does nothing, and nobody calls it
================
*/
void bar(short deflection)
{
}

/*
================
post_angle_square_right

The ball hits a goalpost to the right of its middle. Where it goes depends on where it comes from, as one of eight
directions: 0 up the pitch, 2 to the right, 4 down, 6 to the left.
================
*/
void post_angle_square_right(void)
{
    switch (ball_dir / 32) {
    case 0:
    case 4:
        xvball = abs(yvball / 5);
        yvball = -yvball;
        break;
    case 1:
    case 2:
    case 3:
        xvball = abs(yvball / 2);
        yvball = -yvball / 5;
        break;
    case 6:
        if (yvball > 0) {
            xvball = yvball / 7;
            yvball = xvball;
        } else {
            xvball = yvball / 7;
            yvball = -xvball;
        }
        break;
    case 5:
    case 7:
        xvball = -xvball / 2;
        yvball = -yvball;
        break;
    }
}

/*
================
post_angle_right

post_angle_square_right for a ball that hits the post further to the right, so that more of its speed goes to that side
================
*/
void post_angle_right(void)
{
    switch (ball_dir / 32) {
    case 0:
    case 4:
        xvball = abs(yvball / 2);
        yvball = -yvball;
        break;
    case 1:
    case 2:
    case 3:
        xvball = abs(yvball);
        yvball = -yvball / 8;
        break;
    case 6:
        if (yvball > 0) {
            xvball = yvball;
        } else {
            xvball = yvball;
            yvball = -xvball;
        }
        break;
    case 5:
    case 7:
        xvball = -xvball;
        yvball = -yvball;
        break;
    }
}

/*
================
post_angle_fine_right

The ball only touches a goalpost at its right edge: it flies on past the goal line and to the right. One that already
flies away from the post isn't touched at all.
================
*/
void post_angle_fine_right(void)
{
    // yvball stays as it is. The compiler drops `yvball = yvball;`, but the instructions around it are others without it, and its line is free in each case
    switch (ball_dir / 32) {
    case 0:
        xvball = -yvball;
        yvball = yvball;
        break;
    case 4:
        xvball = yvball;
        yvball = yvball;
        break;
    case 6:
        yvball = yvball;
        break;
    case 5:
    case 7:
        xvball = -xvball;
        yvball = yvball;
        break;
    default:
        struck = 0;
        break;
    }
}

/*
================
post_angle_square_left

post_angle_square_right for the left half of a goalpost
================
*/
void post_angle_square_left(void)
{
    switch (ball_dir / 32) {
    case 0:
        xvball = yvball / 5;
        yvball = -yvball;
        break;
    case 4:
        xvball = -yvball / 5;
        yvball = -yvball;
        break;
    case 5:
    case 6:
    case 7:
        xvball = abs(yvball / 2);
        yvball = -yvball / 5;
        break;
    case 2:
        if (yvball > 0) {
            xvball = yvball / 7;
            yvball = -xvball;
        } else {
            xvball = yvball / 7;
            yvball = xvball;
        }
        break;
    case 1:
    case 3:
        xvball = -xvball / 2;
        yvball = -yvball;
        break;
    }
}

/*
================
post_angle_left

post_angle_right for the left half of a goalpost
================
*/
void post_angle_left(void)
{
    switch (ball_dir / 32) {
    case 0:
        xvball = yvball / 2;
        yvball = -yvball;
        break;
    case 4:
        xvball = -yvball / 2;
        yvball = -yvball;
        break;
    case 5:
    case 6:
    case 7:
        xvball = abs(yvball);
        yvball = -yvball / 8;
        break;
    case 2:
        if (yvball > 0) {
            xvball = yvball;
            yvball = -xvball;
        } else {
            xvball = yvball;
            yvball = xvball;
        }
        break;
    case 1:
    case 3:
        xvball = -xvball;
        yvball = -yvball;
        break;
    }
}

/*
================
post_angle_fine_left

post_angle_fine_right for the left edge of a goalpost
================
*/
void post_angle_fine_left(void)
{
    // the compiler drops `yvball = yvball;` here as well
    switch (ball_dir / 32) {
    case 0:
        xvball = yvball;
        yvball = yvball;
        break;
    case 4:
        xvball = -yvball;
        yvball = yvball;
        break;
    case 2:
        yvball = yvball;
        break;
    case 1:
    case 3:
        xvball = -xvball;
        yvball = yvball;
        break;
    default:
        struck = 0;
        break;
    }
}

/*
================
bar_underside

The ball hits the crossbar from below and flies down, harder the faster it was
================
*/
void bar_underside(void)
{
    long temp;

    temp = abs(xvball);
    temp += abs(yvball);
    if (temp > 0x60000) {
        temp = 0x60000;
    }
    zvball = -(temp / 2);
    bar_top2();
}

/*
================
bar_lower_square

The ball hits the lower half of the crossbar and flies down and back
================
*/
void bar_lower_square(void)
{
    long temp;

    temp = abs(xvball);
    temp += abs(yvball);
    if (temp > 0x60000) {
        temp = 0x60000;
    }
    zvball = -(temp / 4);
    bar_upper2();
}

/*
================
bar_square

The ball hits the middle of the crossbar and comes straight back with half its speed
================
*/
void bar_square(void)
{
    if (yvball < 0) {
        yvball = -yvball;
        yvball /= 2;
    } else {
        yvball /= 2;
        yvball = -yvball;
    }
}

/*
================
post_square

The ball hits a goalpost in the middle and comes back with half its speed
================
*/
void post_square(void)
{
    switch (ball_dir / 32) {
    case 0:
    case 4:
        yvball = -yvball / 2;
        xvball = -xvball / 2;
        break;
    case 1:
    case 3:
    case 5:
    case 7:
        yvball = -yvball / 2;
        xvball = xvball / 2;
        break;
    case 2:
    case 6:
        yvball = -yvball / 2;
        xvball = xvball / 10;
        break;
    }
}

/*
================
bar_upper_square

The ball hits the upper half of the crossbar and flies up a little and back
================
*/
void bar_upper_square(void)
{
    long temp;

    temp = abs(xvball);
    temp += abs(yvball);
    if (temp > 0x60000) {
        temp = 0x60000;
    }
    zvball = temp / 16;
    bar_upper2();
}

/*
================
bar_top

The ball hits the crossbar from above and jumps up
================
*/
void bar_top(void)
{
    long temp;

    temp = abs(xvball);
    temp += abs(yvball);
    if (temp > 0x60000) {
        temp = 0x60000;
    }
    zvball = temp / 8;
    bar_top2();
}

/*
================
bar_upper2

The crossbar takes two thirds of the speed of a ball that flies towards the goal or away from it, and sends it back into the
pitch if it is in front of the goal line
================
*/
void bar_upper2(void)
{
    if (yball2 < CENTRELINE_Y) {
        yvball /= 3;
        if (yball2 > GOALLINE_TOP) {
            yvball = -yvball;
        }
    } else {
        yvball /= 3;
        if (yball2 < GOALLINE_BOTTOM) {
            yvball = -yvball;
        }
    }
}

/*
================
bar_top2

The crossbar takes three quarters of the speed of a ball that hits its top or its underside. Chance decides whether the ball
goes on or comes back.
================
*/
void bar_top2(void)
{
    if (yball2 < CENTRELINE_Y) {
        yvball /= 4;
        if ((rand() & 1) == 0) {
            yvball = -yvball;
        }
    } else {
        yvball /= 4;
        if ((rand() & 1) == 0) {
            yvball = -yvball;
        }
    }
}

/*
================
ClrRun

Sends the players of a team who run to the ball back to their places, but not Player1 and Player2
================
*/
void ClrRun(short Team, short Player1, short Player2)
{
    short j;
    short Player;    // our name

    for (j = 1; j < 11; j++) {
        Player = position_swap_table[Team][j];
        if (Player != Player1 && Player != Player2 && sprite[Player].action == ACTION_PLAYER_RUNNING_TO_BALL) {
            NewAction(Player, ACTION_PLAYER_TACTICAL);
        }
    }
}

/*
================
ClrHelpRun

Sends the players of a team who run to help another back to their places, but not Player1 and Player2
================
*/
void ClrHelpRun(short Team, short Player1, short Player2)
{
    short j;
    short Player;    // our name

    for (j = 1; j < 11; j++) {
        Player = position_swap_table[Team][j];
        if (Player != Player1 && Player != Player2 && sprite[Player].action == ACTION_PLAYER_RUNNING_TO_HELP) {
            NewAction(Player, ACTION_PLAYER_TACTICAL);
        }
    }
}

/*
================
ClrKtimers

Lets everybody but Player touch the ball again, except for player 0, who is left out
================
*/
void ClrKtimers(short Player)
{
    short j;

    for (j = 1; j < 32; j++) {
        if (j != Player) {
            sprite[j].ktimer = 0;
        }
    }
}

/*
================
ClrAutoRun

Does nothing, and nobody calls it
================
*/
void ClrAutoRun(short Player, short From, short To)
{
}

/*
================
predict_ball_pos

Works out where the ball will be in a short, a middle and a longer time if it goes on like this, while it is in play
================
*/
void predict_ball_pos(void)
{
    if (game_status < STATUS_WAIT_FOR_THROW) {
        predicted_xpos_close = sprite[35].xpos + (xvball / 10000);
        predicted_xpos = sprite[35].xpos + (xvball / 3000);
        predicted_xpos_far = sprite[35].xpos + (xvball / 750);
        predicted_ypos_close = sprite[35].ypos + (yvball / 10000);
        predicted_ypos = sprite[35].ypos + (yvball / 3000);
        predicted_ypos_far = sprite[35].ypos + (yvball / 750);
    }
}

/*
================
CentreBall

Stops the ball and puts it in front of a player, at the distance centre
================
*/
void CentreBall(short player, short centre)
{
    zero_the_ball();
    AngleToCoords(sprite[player].dir, centre, 256);
    sprite[35].xpos = sprite[player].xpos + MoveX;
    sprite[35].ypos = sprite[player].ypos - MoveY;
}

/*
================
check_for_boards

The boards beside the pitch are ridges, 32 wide and 104 high in the middle: a low ball is lifted onto them and then pushed
away, back to the pitch on the near side and out on the other. Nobody calls this.
================
*/
void check_for_boards(void)
{
    long temp;
    long temp2;
    long temp3;

    if ((((yball2 > BOARD_Y1 && yball2 < BOARD_Y2) || (yball2 > BOARD_Y3 && yball2 < BOARD_Y4))
            && xball2 < CENTRELINE_X)
            || (((yball2 > BOARD_Y1 && yball2 < BOARD_Y2B) || (yball2 > BOARD_Y3B && yball2 < BOARD_Y4))
                && xball2 > CENTRELINE_X && zball < 120)) {
        temp2 = ball_speed * 3;
        temp2 -= 2;
        temp2 *= 2048;
        temp = ball_speed * 3;
        temp *= 4096;

        if (xball2 <= BOARD_LEFT && xball2 >= BOARD_LEFT - 16) {
            temp3 = BOARD_LEFT - xball2;
            temp3 *= (65536 * 13 / 2);
            if (zball_temp < temp3) {
                zball_temp = temp3;
                xvball += temp;
                zvball += temp2;
            }
        }
        if (xball2 <= BOARD_LEFT - 16 && xball2 >= BOARD_LEFT - 32) {
            temp3 = xball2 - (BOARD_LEFT - 32);
            temp3 *= (65536 * 13 / 2);
            if (zball_temp < temp3) {
                zball_temp = temp3;
                xvball -= temp;
                zvball += temp2;
            }
        }
        if (xball2 >= BOARD_RIGHT && xball2 <= BOARD_RIGHT + 16) {
            temp3 = xball2 - BOARD_RIGHT;
            temp3 *= (65536 * 13 / 2);
            if (zball_temp < temp3) {
                zball_temp = temp3;
                xvball -= temp;
                zvball += temp2;
            }
        }
        if (xball2 >= BOARD_RIGHT + 16 && xball2 <= BOARD_RIGHT + 32) {
            temp3 = (BOARD_RIGHT + 32) - xball2;
            temp3 *= (65536 * 13 / 2);
            if (zball_temp < temp3) {
                zball_temp = temp3;
                xvball += temp;
                zvball += temp2;
            }
        }
    }

    if (((xball2 > BOARD_X1 && xball2 < BOARD_X2) || (xball2 > BOARD_X3 && xball2 < BOARD_X4)) && zball < 120) {
        temp2 = ball_speed * 3;
        temp2 -= 2;
        temp2 *= 2048;
        temp = ball_speed * 3;
        temp *= 4096;

        if (yball2 <= BOARD_TOP && yball2 >= BOARD_TOP - 16) {
            temp3 = BOARD_TOP - yball2;
            temp3 *= (65536 * 13 / 2);
            if (zball_temp < temp3) {
                zball_temp = temp3;
                yvball += temp;
                zvball += temp2;
            }
        }
        if (yball2 <= BOARD_TOP - 16 && yball2 >= BOARD_TOP - 32) {
            temp3 = yball2 - (BOARD_TOP - 32);
            temp3 *= (65536 * 13 / 2);
            if (zball_temp < temp3) {
                zball_temp = temp3;
                yvball -= temp;
                zvball += temp2;
            }
        }
        if (yball2 >= BOARD_BOTTOM && yball2 <= BOARD_BOTTOM + 16) {
            temp3 = yball2 - BOARD_BOTTOM;
            temp3 *= (65536 * 13 / 2);
            if (zball_temp < temp3) {
                zball_temp = temp3;
                yvball -= temp;
                zvball += temp2;
            }
        }
        if (yball2 >= BOARD_BOTTOM + 16 && yball2 <= BOARD_BOTTOM + 32) {
            temp3 = (BOARD_BOTTOM + 32) - yball2;
            temp3 *= (65536 * 13 / 2);
            if (zball_temp < temp3) {
                zball_temp = temp3;
                yvball += temp;
                zvball += temp2;
            }
        }
    }
}

/*
================
check_for_flags

A low ball that hits one of the flags in the corners comes back with a sixth of its speed
================
*/
void check_for_flags(void)
{
    if (yvball < 0) {
        if (yball2 <= GOALLINE_TOP + 1 && yball2 >= GOALLINE_TOP - 1 && zball < 120
                && xball2 <= TOUCHLINE_LEFT + 1 && xball2 >= TOUCHLINE_LEFT - 1) {
            yvball = -(yvball / 6);
            xvball = -(xvball / 6);
            find_ball_dir();
            IngameSFX(14, -1);
            struck++;
        } else if (yball2 <= GOALLINE_TOP + 1 && yball2 >= GOALLINE_TOP - 1 && zball < 120
                && xball2 <= TOUCHLINE_RIGHT + 1 && xball2 >= TOUCHLINE_RIGHT - 1) {
            yvball = -(yvball / 6);
            xvball = -(xvball / 6);
            find_ball_dir();
            IngameSFX(14, -1);
            struck++;
        }
    } else {
        if (yball2 <= GOALLINE_BOTTOM + 1 && yball2 >= GOALLINE_BOTTOM - 1 && zball < 120
                && xball2 <= TOUCHLINE_LEFT + 1 && xball2 >= TOUCHLINE_LEFT - 1) {
            yvball = -(yvball / 6);
            xvball = -(xvball / 6);
            find_ball_dir();
            IngameSFX(14, -1);
            struck++;
        } else if (yball2 <= GOALLINE_BOTTOM + 1 && yball2 >= GOALLINE_BOTTOM - 1 && zball < 120
                && xball2 <= TOUCHLINE_RIGHT + 1 && xball2 >= TOUCHLINE_RIGHT - 1) {
            yvball = -(yvball / 6);
            xvball = -(xvball / 6);
            find_ball_dir();
            IngameSFX(14, -1);
            struck++;
        }
    }
}

/*
================
hit_back_net

Does nothing, and nobody calls it
================
*/
void hit_back_net(void)
{
}

/*
================
hit_top_net

Does nothing, and nobody calls it
================
*/
void hit_top_net(void)
{
}

/*
================
hit_top_net_in

Does nothing, and nobody calls it
================
*/
void hit_top_net_in(void)
{
}

/*
================
hit_side_net

Does nothing, and nobody calls it
================
*/
void hit_side_net(void)
{
}

/*
================
hit_side_net_in

Does nothing, and nobody calls it
================
*/
void hit_side_net_in(void)
{
}
