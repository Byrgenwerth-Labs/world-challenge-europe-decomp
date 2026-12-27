// global.c -- the clock of the match, the end of a half, offside, the shootout, and how excited the crowd is

#include "common.h"

/*
================
intelligence_toggle

Counts down everything that runs out during a match, once in each frame: the texts and restarts of the practices, the shaking of the pads, the
announcement of a goal, the cameras of the set pieces, and the players' bursts of speed
================
*/
void intelligence_toggle(void)
{
    short i;
    short step;    // our name

    if (PracticeFlag >= 3) {
        if (SituationText) {
            SituationText--;
        }
        if (spfk_timer && PracticeFlag == 3) {
            SituationTimer = spfk_timer + 100;
        }
        if (corner_timer && PracticeFlag == 4) {
            SituationTimer = corner_timer + 90;
        }
        if (SituationTimer) {
            SituationTimer--;
            if (SituationTimer == 0) {
                switch (PracticeFlag) {
                case 3:    // free kicks
                    SetUpFreekickSituation();
                    break;
                case 4:    // corners
                    SetUpCornerSituation();
                    break;
                }
            }
        }
    } else {
        SituationTimer = 0;
    }

    for (i = 0; i < 2; i++) {
        if (ShockValue[i].Timer[0]) {
            step = ShockValue[i].Value[0];
            step /= ShockValue[i].Timer[0];
            ShockValue[i].Timer[0]--;
            ShockValue[i].Value[0] -= step;
        }
        if (ShockValue[i].Timer[1]) {
            ShockValue[i].Timer[1]--;
        }
    }

    if (backpass_timer > 0) {
        backpass_timer--;
        if (backpass_timer == 0) {
            backpass_team = -1;
        }
    }

    if (goaltannoytimer) {
        goaltannoytimer--;
        if (goaltannoytimer == 0) {
            IngameSFX(40, (kickoff_taker / 16) ^ 1);
        }
    }
    if (push_timer) {
        push_timer--;
    }
    if (shot_timer) {
        shot_timer--;
    }
    if (throw_timer) {
        throw_timer--;
    }
    if (corner_timer) {
        corner_timer--;
        if (corner_timer == 0) {
            SetCameraMode(0);
        }
    }
    if (penalty_timer) {
        penalty_timer--;
        if (penalty_timer == 0 && match_portion < 4) {
            SetCameraMode(0);
        }
        if (penalty_timer) {
            penalty_timer--;
        }
    }
    if (spfk_timer) {
        spfk_timer--;
        if (spfk_timer == 0) {
            SetCameraMode(0);
        }
    }
    if (freekick_timer) {
        freekick_timer--;
    }
    if (goal_timer) {
        goal_timer--;
    }
    if (parry_timer) {
        parry_timer--;
    }

    for (i = 0; i < 32; i++) {
        if (sprite[i].Burst) {
            sprite[i].Burst--;
        }
        if (game_status != STATUS_GAME_IN_PROGRESS) {
            sprite[i].Burst = 0;
        }
    }
}

/*
================
check_sprite_actions

Empty, and nobody calls it
================
*/
short check_sprite_actions(void)
{
}

/*
================
clear_sprite_actions

Sends all players back to their places and lets the two goalkeepers watch the game
================
*/
void clear_sprite_actions(void)
{
    short i;
    short player;    // our name

    // BUG: i has no value yet; 0 is meant, the goalkeepers
    player = position_swap_table[0][i];
    NewAction(player, ACTION_KEEPER_WATCHING_GAME);
    player = position_swap_table[1][i];
    NewAction(player, ACTION_KEEPER_WATCHING_GAME);

    for (i = 1; i < 16; i++) {
        player = position_swap_table[0][i];
        NewAction(player, ACTION_PLAYER_TACTICAL);
        player = position_swap_table[1][i];
        NewAction(player, ACTION_PLAYER_TACTICAL);
    }
}

/*
================
clear_possession

Empty
================
*/
void clear_possession(short player)
{
}

/*
================
clear_most_actions

Empty, and nobody calls it
================
*/
short clear_most_actions(void)
{
}

/*
================
set_sprite_actions

Gives all 32 players the same action
================
*/
void set_sprite_actions(short action)
{
    short count;

    for (count = 0; count < 32; count++) {
        NewAction(count, action);
    }
}

/*
================
ball_to_point

Sends the ball towards a place, the faster the further away that is. Nobody calls it.
================
*/
void ball_to_point(short targetx, short targety, long zvel, short power)
{
    targetx -= sprite[35].xpos;
    if (targetx < 0) {
        xvball = -abs(targetx) * power;
    } else {
        xvball = targetx * power;
    }

    targety -= sprite[35].ypos;
    if (targety < 0) {
        yvball = -abs(targety) * power;
    } else {
        yvball = targety * power;
    }
    zvball = zvel * 10;
}

/*
================
EndOfHalf

Ends a half: the referee blows his whistle, everybody leaves the pitch, and after the last one the team that has won celebrates
================
*/
void EndOfHalf(void)
{
    short count;

    IngameSFX(18, -1);
    sprite[32].action = EXTRA_REFEREE_IS_WHISTLING;
    sprite[32].saction = EXTRA_REFEREE_LEAVING;
    sprite[32].Info = 3;
    game_status = STATUS_ALL_LEAVE_PITCH;
    game_timer = 0;    // set a second time below, so the compiler keeps only that
    ball_with_keeper = 0;
    ball_with_player = 0;
    scroll_target = 35;
    sprite[33].action = EXTRA_LINESMAN_LEAVING;
    sprite[34].action = EXTRA_LINESMAN_LEAVING;
    game_timer = 0;
    ball_status = 0;
    set_sprite_actions(ACTION_PLAYER_LEAVING);

    celebrating = 0;
    if (gamegoals[0] < gamegoals[1] && (match_portion == 1 || match_portion == 3)) {
        IngameSFX(26, 1);
        IngameSFX(32, 0);
        for (count = 16; count < 32; count++) {
            sprite[count].action = ACTION_PLAYER_CELEBRATION;
            if (!sprite[count].disabled) {
                goal_scorer = count;
            }
            sprite[count].Info = 1;
        }
    } else if (gamegoals[0] > gamegoals[1] && (match_portion == 1 || match_portion == 3)) {
        IngameSFX(26, 0);
        IngameSFX(32, 1);
        for (count = 0; count < 16; count++) {
            sprite[count].action = ACTION_PLAYER_CELEBRATION;
            if (!sprite[count].disabled) {
                goal_scorer = count;
            }
            sprite[count].Info = 1;
        }
    }

    all_in_position++;
    clock_initialised = 0;
    controlled_player[0] = 255;
    controlled_player[1] = 255;
}

/*
================
reset_clock

Sets the clock to the start of a half, game_length seconds long. At the kickoff of the match the time that has been played is cleared as well.
================
*/
void reset_clock(short game_length)
{
    clock_counter = 0;
    if (match_portion == 0) {
        game_counter = 0;
    }
    clock_max = game_length * 50;
    injury_time_flag = 0;
    injury_time = 0;
    clock_initialised = 0;
}

/*
================
Global_clock

Lets the clock of the match run on, and ends the half when the injury time is over and the ball is in the middle of the pitch, or by chance
elsewhere. For each minute it keeps for the statistics at which end of the pitch the ball was more. The clock stands still during set pieces and
substitutions.
================
*/
void Global_clock(void)
{
    long time;
    static long backtime = -1;
    static short possession_check = 0;
    ExitGameInfoT *Info;    // our name

    time = GetTimeSeconds() / 60;
    if (game_status == STATUS_ACTIVATE_SUBSTITUTION_ON || game_status == STATUS_ACTIVATE_SUBSTITUTION_OFF
            || game_status == STATUS_ACTIVATE_SUBSTITUTION) {
        return;
    }

    frame_count++;
    if (clock_initialised == 0 || match_portion == 4) {
        return;
    }
    if (penalty_timer) {
        return;
    }
    if (spfk_timer) {
        return;
    }
    if (corner_timer) {
        return;
    }

    if ((game_status == STATUS_GAME_IN_PROGRESS || game_status == STATUS_WAIT_FOR_GOAL) && injury_time_flag
            && ((sprite[35].ypos < CENTRELINE_Y + 200 && sprite[35].ypos > CENTRELINE_Y - 200) || rand() % 200 == 0)) {
        EndOfHalf();
    } else {
        if (clock_counter >= clock_max) {
            injury_time--;
            backtime = -1;
            if (injury_time <= 0) {
                injury_time_flag = 1;
            }
        } else {
            if (time != backtime) {
                if (backtime >= 0) {
                    Info = GetExitInfo();
                    Info->TimeLine[backtime] = possession_check;
                }
                backtime = time;
                possession_check = 50;
            }

            if (which_way == 0) {
                if (sprite[35].ypos > PENALTY_AREA_BOTTOM - 200) {
                    possession_check++;
                } else if (sprite[35].ypos < PENALTY_AREA_TOP + 200) {
                    possession_check--;
                }
            } else {
                if (sprite[35].ypos > PENALTY_AREA_BOTTOM - 200) {
                    possession_check--;
                } else if (sprite[35].ypos < PENALTY_AREA_TOP + 200) {
                    possession_check++;
                }
            }

            if (possession_check < 0) {
                possession_check = 0;
            }
            if (possession_check > 100) {
                possession_check = 100;
            }
            clock_counter++;
            game_counter++;
        }

        if (game_status == STATUS_GAME_IN_PROGRESS) {
            AddFatigue();
            in_play_clock++;
        }
    }
}

/*
================
set_offside_flags

Marks the team mates of the player on the ball who stand offside when he plays it, and clears the marks of the other team
================
*/
void set_offside_flags(short player)
{
    short count;
    short loop;
    short tempteam;

    tempteam = player / 16;
    possession = tempteam;
    if (game_status == STATUS_GAME_IN_PROGRESS && PracticeFlag == 0) {
        for (loop = 1; loop < 11; loop++) {
            count = position_swap_table[tempteam][loop];
            sprite[count].offside = 0;
            if (count != player) {
                if (team != which_way) {
                    if (sprite[count].ypos < last_defender[team ^ 1] && !sprite[count].disabled
                            && sprite[count].ypos < CENTRELINE_Y && yvball < 0) {
                        sprite[count].offside = 1;
                    }
                } else {
                    if (sprite[count].ypos > last_defender[team ^ 1] && !sprite[count].disabled
                            && sprite[count].ypos > CENTRELINE_Y && yvball > 0) {
                        sprite[count].offside = 1;
                    }
                }
            }
        }

        for (loop = 1; loop < 11; loop++) {
            count = position_swap_table[tempteam ^ 1][loop];
            sprite[count].offside = 0;
        }
    }
}

/*
================
clear_offside_flags

Clears the offside marks of all players
================
*/
void clear_offside_flags(void)
{
    short count;

    for (count = 0; count < 32; count++) {
        sprite[count].offside = 0;
    }
}

/*
================
check_offside_flags

Stops the game for offside when a marked player gets the ball. If it was close, the linesman sometimes doesn't see it.
================
*/
void check_offside_flags(short player)
{
    short tempteam;
    short dist;    // our name

    tempteam = player / 16;
    if (game_status == STATUS_GAME_IN_PROGRESS && offside && PracticeFlag == 0) {
        if (tempteam == which_way && sprite[35].ypos <= CENTRELINE_Y) {
            return;
        }
        if (tempteam != which_way && sprite[35].ypos >= CENTRELINE_Y) {
            return;
        }

        if (sprite[player].offside) {
            if (tempteam != which_way) {
                if (sprite[player].ypos >= CENTRELINE_Y) {
                    return;
                }
                sprite[player].offside = 1;
            } else {
                if (sprite[player].ypos <= CENTRELINE_Y) {
                    return;
                }
                sprite[player].offside = 1;
            }

            dist = abs(sprite[player].ypos - last_defender[tempteam ^ 1]);
            if (dist < YARD_SCALE) {
                if (rand() % 100 > linesman_sight) {
                    return;
                }
            }

            fouling_player = player;
            game_status = STATUS_WAIT_FOR_OFFSIDE;
            game_timer = 0;
            offside_x = xball;
            offside_y = yball;
            offside_team = tempteam;
            Offsides_team[offside_team]++;
            if (sprite[player].ypos > CENTRELINE_Y) {
                sprite[33].action = EXTRA_LINESMAN1_IS_FLAGGING;
            } else {
                sprite[34].action = EXTRA_LINESMAN2_IS_FLAGGING;
            }
        }
    }
}

/*
================
get_shootout_taker

Gives back the player who takes the next penalty of a shootout. The team's players take turns, the last one first and never the goalkeeper; those
who are off the pitch are left out.
================
*/
short get_shootout_taker(void)
{
    short taker;
    short next;
    short player;
    short p;    // our name

    taker = 0;
    next = penalties_taken / 2;
    do {
        for (player = 10; player > 0; player--) {
            p = position_swap_table[team][player];
            if (!sprite[p].disabled) {
                if (sprite[p].Position != 0) {
                    if (next == 0 && taker == 0) {
                        taker = p;
                    }
                    next--;
                }
            }
        }
    } while (taker == 0);
    return taker;
}

/*
================
PlayerLookatObject

Turns a player to another one, or to the ball, and lets him stand there
================
*/
void PlayerLookatObject(short Player, short Object)
{
    sprite[Player].dir = FindDirection256(sprite[Player].xpos, sprite[Player].ypos, sprite[Object].xpos, sprite[Object].ypos);
    AnimationLoop(Player, 0, 1, 0);
}

/*
================
PlayerLookAtPoint

Empty
================
*/
void PlayerLookAtPoint(short Player, short xpos, short ypos, short Speed)
{
}

/*
================
AddToExcitement

Makes the crowd more excited, up to 2000. After something big it stays so for a while.
================
*/
void AddToExcitement(short Value)
{
    Excitement += Value;
    if (Excitement > 2000) {
        Excitement = 2000;
    }
    if (Value > 100) {
        ExcitementTimer = 60;
    }
}

/*
================
SetUpSoccerFever

Makes the crowd the more excited the nearer a place is to the goal that the team ToWho attacks
================
*/
void SetUpSoccerFever(short ToWho, short WhereX, short WhereY)
{
    short where;
    short temp;

    if (ToWho == which_way) {
        where = GOALLINE_BOTTOM;
    } else {
        where = GOALLINE_TOP;
    }
    temp = FindDistance(WhereX, WhereY, CENTRELINE_X, where) / YARD_SCALE;
    temp = 50 - temp;
    if (temp < 0) {
        temp = 0;
    }
    temp *= 40;
    AddToExcitement(temp);
}

/*
================
SetUpMinFever

Gives back how excited the crowd is at least while the ball is at a place: the more, the nearer it is to the goal that the team ToWho attacks, and
the more of the crowd is on its side
================
*/
short SetUpMinFever(short ToWho, short WhereX, short WhereY)
{
    short where;
    long temp;
    EnterGameInfoT *Info;

    Info = GetEnterInfo();
    if (ToWho == which_way) {
        where = GOALLINE_BOTTOM;
    } else {
        where = GOALLINE_TOP;
    }
    temp = FindDistance(WhereX, WhereY, CENTRELINE_X, where) / YARD_SCALE;
    temp = 50 - temp;
    if (temp < 0) {
        temp = 0;
    }
    temp *= 30;
    if (game_status == STATUS_ACTIVATE_PENALTY) {
        temp /= 20;
    }

    temp *= Info->PlayOptions.Crowd * 10;
    temp /= 100;
    if (ToWho != 0) {
        if (Info->PlayOptions.Mix > 5) {
            where = 100 - Info->PlayOptions.Mix * 10;
            where *= 2;
            temp *= where;
            temp /= 100;
        }
    } else if (Info->PlayOptions.Mix < 5) {
        where = Info->PlayOptions.Mix * 10;
        where *= 2;
        temp *= where;
        temp /= 100;
    }
    return temp;
}
