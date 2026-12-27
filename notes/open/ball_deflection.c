// ball_deflection (gamecode/ko4_ball.c, 2184 bytes): 2 of 546 instructions differ, one register on line 1567
//
// OPEN: `possession = i / 16;` (the original's line 1567) puts the address into $a2 in the original, into $a1 here. The rest is right, so what is missing is something
// small in front of it: lines 1555 to 1567 have a gap of six lines.
// Tried without effect or worse: other types and conversions for the value, a local for `i / 16`, a switch, the conditional operator, `possession` declared in the
// block, unread values before, in and behind the condition, assignments to itself, the locals in another order.
// `None` is a local that isn't recorded: with -1 for the first use 5 differ, for the second 19, for both more.
// The original calls ClrKtimers without a prototype, so that it returns an int, and the records have a block for it. include/functions.h leaves the prototype out
// for this call, the only one in the game. With it 3 more instructions differ (line 1611).
/*
================
ball_deflection

Finds out who touches the ball. For a player it notes the touch, the team that has the ball and the marks for good and bad
passes, and lets the player run on with it; a fast ball jumps off instead, and that may be a handball.
The referee and the linesmen (32 to 34) only stand in its way. Whoever has just kicked can't touch it until ktimer is 0.
================
*/
void ball_deflection(void)
{
    static short last;
    short None = -1;    // our name
    short i;

    for (i = 0; i < 32; i++) {
        if (sprite[i].disabled == 0) {
            sprite[i].poss = 0;
            if (game_status == STATUS_GAME_IN_PROGRESS) {
                if (sprite[i].ATtimer != 0) {
                    sprite[i].ATtimer--;
                }
            }
            if (sprite[i].ktimer != 0) {
                sprite[i].ktimer--;
            }
            if (sprite[i].tackle_timer != 0) {
                sprite[i].tackle_timer--;
            }
            if (sprite[i].ktimer == 0
                    && (AmIThere(sprite[i].xpos, sprite[i].ypos, sprite[35].xpos, sprite[35].ypos, 80) == 0
                        || (sprite[i].action == ACTION_PLAYER_SPFK_WALL
                            && AmIThereJump(sprite[i].xpos, sprite[i].ypos, sprite[35].xpos, sprite[35].ypos, 16, 120) == 0))) {
                if (sprite[i].action == ACTION_PLAYER_SPFK_WALL) {
                    possession = i / 16;
                }
                if (player_last_touch != i && lastkick != i) {
                    sprite[i].Touches = 0;
                    NewRandom = rand() % 100;
                    if (player_last_touch / 16 == i / 16) {
                        strung[player_last_touch / 16]++;
                        strung[(i / 16) ^ 1] = 0;
                        if (gamegoals[player_last_touch / 16] > gamegoals[(i / 16) ^ 1] && game_status == STATUS_GAME_IN_PROGRESS) {
                            IngameSFX(36, player_last_touch / 16);
                        } else {
                            strung[i / 16] = 0;
                        }
                        AddToExcitement(100);
                        sprite[player_last_touch].MOM += 2;
                    } else {
                        sprite[i].MOM++;
                    }
                    if (possession != i / 16) {
                        sprite[player_last_touch].MOM -= 2;
                    }
                }

                if (i != position_swap_table[0][0] && i != position_swap_table[1][0] && i != player_last_touch) {
                    backpass_timer = 0;
                    backpass_team = None;
                }

                if (last != i && game_status == STATUS_GAME_IN_PROGRESS) {
                    if (i != position_swap_table[0][0] && i != position_swap_table[1][0]) {
                        Posession[i / 16]++;
                    }
                    last = i;
                }

                check_offside_flags(i);
                sprite[i].poss = 1;
                last_team[i / 16] = i;
                ClrKtimers(i);

                if ((ball_speed < 2 || sprite[i].action == ACTION_PLAYER_RECEIVING)
                        && i != position_swap_table[0][0] && i != position_swap_table[1][0]) {
                    zero_the_ball();
                }

                if (ball_speed >= 11 && sprite[i].action != ACTION_PLAYER_RECEIVING && i != player_last_touch) {
                    IngameSFX(11, -1);
                    xvball /= 2;
                    xvball = -xvball;
                    yvball /= 2;
                    yvball = -yvball;
                    if (zball >= 40 && zball <= 80 && PracticeFlag == 0) {
                        if (rand() % 100 < 2 && PracticeFlag == 0) {
                            if (game_status == STATUS_GAME_IN_PROGRESS && i != position_swap_table[0][0] && i != position_swap_table[1][0]) {
                                NewAction(i, ACTION_PLAYER_HANDBALL);
                                InfoBar(13, 0, 0);
                                freekick_x = sprite[i].xpos;
                                freekick_y = sprite[i].ypos;
                                victim_player = last_team[(i / 16) ^ 1];
                                game_status = STATUS_WAIT_FOR_FOUL;
                                game_timer = 0;
                                fouling_team = i / 16;
                                fouling_player = i;
                                IngameSFX(17, -1);
                                SetUpSoccerFever(fouling_team ^ 1, freekick_x, freekick_y);
                            }
                        }
                    }
                }

                player_last_touch = i;

                if (sprite[i].action != ACTION_PLAYER_SLIDE_TACKLE && sprite[i].action != ACTION_PLAYER_SLIDE_SHOT
                        && sprite[i].action != ACTION_PLAYER_FALLEN_BACKWARDS && sprite[i].action != ACTION_PLAYER_FALLEN_FORWARDS) {
                    if ((i == *position_swap_table[i / 16] && ball_with_keeper == i + 1)
                            || i != *position_swap_table[i / 16]) {
                        controlled_player[i / 16] = i;
                        ClrRun(i / 16, i, -1);
                    }
                    if ((sprite[i].action < ACTION_PLAYER_RUNNING_TO_BALL || sprite[i].action == ACTION_PLAYER_RECEIVING)
                            && game_status == STATUS_GAME_IN_PROGRESS) {
                        NewAction(i, ACTION_PLAYER_RUNNING_TO_BALL);
                    }
                }
            } else {
                if (last == i) {
                    last = None;
                }
            }
        }
    }

    if (ball_with_keeper == position_swap_table[0][0] + 1 && InputType[0] != 0) {
        controlled_player[0] = ball_with_keeper - 1;
        ClrRun(0, ball_with_keeper - 1, -1);
        ClrHelpRun(0, -1, -1);
    }
    if (ball_with_keeper == position_swap_table[1][0] + 1 && InputType[1] != 0) {
        controlled_player[1] = ball_with_keeper - 1;
        ClrRun(1, ball_with_keeper - 1, -1);
        ClrHelpRun(1, -1, -1);
    }

    for (i = 32; i < 35; i++) {
        if (sprite[i].ktimer != 0) {
            sprite[i].ktimer--;
        }
        if (sprite[i].ktimer == 0) {
            if (AmIThere(sprite[i].xpos, sprite[i].ypos, sprite[35].xpos, sprite[35].ypos, 160) == 0) {
                IngameSFX(11, -1);
                sprite[i].ktimer = 50;
                xvball /= 2;
                xvball = -xvball;
                yvball /= 2;
                yvball = -yvball;
            }
        }
    }

    if (player_last_touch != indirect && indirect >= 0) {
        indirect = -1;
    }
}
