// global98.c -- how players move, dribble, pass and shoot, and who is nearest to the ball

#include "common.h"

short IdealDirL[8][8] = {
    { 0, 1, 7, 2, 6, 3, 5, 4 },
    { 1, 2, 0, 3, 7, 4, 6, 5 },
    { 2, 3, 1, 4, 0, 5, 7, 6 },
    { 3, 2, 4, 1, 5, 0, 6, 7 },
    { 4, 3, 5, 2, 6, 1, 7 },
    { 5, 4, 6, 3, 7, 2, 0, 1 },
    { 6, 5, 7, 4, 0, 3, 1, 2 },
    { 7, 0, 6, 1, 5, 2, 4, 3 }
};
short IdealDirR[8][8] = {
    { 0, 7, 1, 6, 2, 5, 3, 4 },
    { 1, 0, 2, 7, 3, 6, 4, 5 },
    { 2, 1, 3, 4, 0, 5, 7, 6 },
    { 3, 4, 2, 5, 1, 6, 0, 7 },
    { 4, 5, 3, 6, 2, 7, 1 },
    { 5, 6, 4, 7, 3, 0, 2, 1 },
    { 6, 5, 7, 4, 0, 3, 1, 2 },
    { 7, 6, 0, 5, 1, 4, 2, 3 }
};
short ControlChange[2];

/*
================
find_direction

The direction from one point to another, as a part of a circle that is divided into TotAngles (a power of two).
0 is up the pitch, and the numbers go round clockwise.
================
*/
long find_direction(long x1, long y1, long x2, long y2, long TotAngles)
{
    long angle;    // our name

    angle = atan2f(x2 - x1, y1 - y2) / 6.2831855f * TotAngles + 0.5;

    return angle & (TotAngles - 1);
}

/*
================
AngleToCoords

Leaves in MoveX and MoveY the way of the length Dist in the direction InputAngle, which counts in parts of a circle of
TotFrameAngles. MoveY grows up the pitch, against the direction in which places on it are counted.
================
*/
void AngleToCoords(long InputAngle, long Dist, long TotFrameAngles)
{
    float angle;

    angle = InputAngle * 6.2831855f / TotFrameAngles;

    MoveY = cosf(angle) * Dist;
    MoveX = sinf(angle) * Dist;
}

/*
================
FindDirection256

The direction from one point to another, 0 to 255
================
*/
short FindDirection256(short Xfrom, short Yfrom, short Xto, short Yto)
{
    return find_direction(Xfrom, Yfrom, Xto, Yto, 256);
}

/*
================
FindDirection8

The direction from one point to another as one of eight, in the numbers of a circle of 256 parts (0, 32, 64 ...).
Somebody who is there already keeps the direction in which Player looks.
================
*/
short FindDirection8(short Xfrom, short Yfrom, short Xto, short Yto, short Player)
{
    short tempx;
    short tempy;
    short direction;

    tempx = Xto - Xfrom;
    tempy = Yto - Yfrom;
    direction = 0;

    if (abs(tempx) < 4) {
        tempx = 0;
    }
    if (abs(tempy) < 4) {
        tempy = 0;
    }

    if (abs(tempx) + abs(tempy) < 128) {
        // far less to one side than to the other: straight ahead
        if (abs(tempx) * 2 < abs(tempy)) {
            tempx = 0;
        }
        if (abs(tempy) * 2 < abs(tempx)) {
            tempy = 0;
        }
    }

    if (tempx == 0) {
        if (tempy != 0) {
            if (tempy < 0) {
                direction = 0;
            } else {
                direction = 4;
            }
        } else {
            direction = sprite[Player].dir / 32;
        }
    } else if (tempy == 0) {
        if (tempx < 0) {
            direction = 6;
        } else {
            direction = 2;
        }
    } else {
        if (tempx < 0 && tempy < 0) {
            direction = 7;
        }
        if (tempx > 0 && tempy < 0) {
            direction = 1;
        }
        if (tempx > 0 && tempy > 0) {
            direction = 3;
        }
        if (tempx < 0 && tempy > 0) {
            direction = 5;
        }
    }

    return direction * 32;
}

/*
================
ForcedMovement

Moves the player that is being worked on a step in the direction in which Player looks. Speed is the length of the step,
which the game's speed and the player's pace change; the motion that is shown has no part in it.
================
*/
void ForcedMovement(short Player, short Speed, short Acceleration)
{
    AngleToCoords(sprite[Player].dir, Speed, 256);

    sprite_xpos_long += MoveX * SpeedScale * (sprite[Player].Pace + 520) / 600 * 2;
    sprite_ypos_long -= MoveY * SpeedScale * (sprite[Player].Pace + 520) / 600 * 2;
}

/*
================
ForcedMovementWithDirection

Moves the player that is being worked on a step of the length Speed in the direction Dir. While the ball is out of play
the step is the same whatever the game's speed is.
================
*/
void ForcedMovementWithDirection(short Player, short Speed, short Dir, short Acceleration)
{
    if (game_status >= STATUS_WAIT_FOR_THROW) {
        AngleToCoords(Dir, Speed, 256);
        sprite_xpos_long += MoveX * 1080;
        sprite_ypos_long -= MoveY * 1080;
    } else {
        AngleToCoords(Dir, Speed, 256);
        sprite_xpos_long += MoveX * SpeedScale;
        sprite_ypos_long -= MoveY * SpeedScale;
    }
}

/*
================
Movement

Moves the player that is being worked on as far as the motion that is shown goes in this frame, in the direction in which
Player looks. The player's pace and a burst of speed lengthen the step. Speed and Acceleration aren't used.
================
*/
void Movement(short Player, short Speed, short Acceleration)
{
    short extra;

    extra = 0;

    if (sprite[Player].Burst != 0) {
        // a burst counts down: it grows until 100 is left and then fades
        extra = sprite[Player].Burst;
        if (extra > 100) {
            extra = 200 - extra;
        }
        extra *= 2;
    }

    MotionTranslation(Player, sprite[Player].dir, SpeedScale);

    sprite_xpos_long += -TransMoveX * (sprite[Player].Pace + extra + 620) / 600 * 2;
    sprite_ypos_long += -TransMoveY * (sprite[Player].Pace + extra + 620) / 600 * 2;
}

/*
================
MovementSlow

Movement for a player who runs to the ball: slower, but a little faster with each touch from the fifth on
================
*/
void MovementSlow(short Player, short Speed, short Acceleration)
{
    short extra;

    extra = 0;

    if (sprite[Player].Touches > 4) {
        extra = sprite[Player].Touches - 4;
        extra *= 5;
    }

    MotionTranslation(Player, sprite[Player].dir, SpeedScale);

    sprite_xpos_long += -TransMoveX * (sprite[Player].Pace + extra + 420) / 600 * 2;
    sprite_ypos_long += -TransMoveY * (sprite[Player].Pace + extra + 420) / 600 * 2;
}

/*
================
MovementWithDirection

Moves the player that is being worked on as far as the motion that is shown goes in this frame, in the direction Dir.
While the ball is out of play all of them move at the same speed, whatever the game's speed is.
================
*/
void MovementWithDirection(short Player, short Speed, short Dir, short Acceleration)
{
    if (game_status >= STATUS_WAIT_FOR_THROW) {
        MotionTranslation(Player, Dir, 2160);
        sprite_xpos_long -= TransMoveX;
        sprite_ypos_long -= TransMoveY;
    } else {
        MotionTranslation(Player, Dir, SpeedScale);
        sprite_xpos_long -= TransMoveX;
        sprite_ypos_long -= TransMoveY;
    }
}

/*
================
FindDistance

About how far two points are apart: the longer side and half of the shorter one
================
*/
short FindDistance(short X1, short Y1, short X2, short Y2)
{
    short tempx;
    short tempy;

    tempx = abs(X1 - X2);
    tempy = abs(Y1 - Y2);

    if (tempy < tempx) {
        tempy /= 2;
    } else {
        tempx /= 2;
    }

    return tempx + tempy;
}

/*
================
AmIThere

0 if the target is within reach (8 or less away) and the ball is lower than Height, otherwise the distance and one.
Who only wants to know about the place gives a Height that the ball never has.
================
*/
short AmIThere(short MyX, short MyY, short TargX, short TargY, short Height)
{
    short dist;

    dist = FindDistance(MyX, MyY, TargX, TargY);

    if (dist > 8 || zball >= Height) {
        return dist + 1;
    }

    return 0;
}

/*
================
AmIThereJump

AmIThere for somebody who jumps or dives: CheckDist says how far that reaches
================
*/
short AmIThereJump(short MyX, short MyY, short TargX, short TargY, short CheckDist, short Height)
{
    short dist;

    dist = FindDistance(MyX, MyY, TargX, TargY);

    if (dist > CheckDist || zball >= Height) {
        return dist + 1;
    }

    return 0;
}

/*
================
NewAction

Lets a player begin something else. Whatever the old action had counted is forgotten.
================
*/
void NewAction(short Player, short Action)
{
    if (Player >= 0 && Player < 37) {
        sprite[Player].action = Action;
        sprite[Player].frame = 0;
        sprite[Player].timer = 0;
        sprite[Player].timer2 = 0;
        sprite[Player].Info = 0;
        sprite[Player].Struck = 0;
        sprite[Player].zpos = 0;
        sprite[Player].Hit = 0;
    }
}

/*
================
RunToPoint

Lets a player run to a place, one frame at a time; who has arrived looks at the ball.
all_in_position counts those who are still on their way.
================
*/
void RunToPoint(short Player, short TargetX, short TargetY)
{
    spinfo *item;
    short dist;    // our name

    item = &sprite[Player];

    dist = AmIThere(sprite_xpos, sprite_ypos, TargetX, TargetY, 1000);
    if (dist > 8) {
        all_in_position++;
        item->dir = FindDirection256(sprite_xpos, sprite_ypos, TargetX, TargetY);
        AnimationLoop(Player, 13, 1, 0);    // running
        MovementWithDirection(Player, 160, item->dir, 1);
    } else {
        PlayerLookatObject(Player, 35);    // the ball
    }
}

/*
================
JogToPoint

RunToPoint for somebody who has time: the player jogs
================
*/
void JogToPoint(short Player, short TargetX, short TargetY)
{
    spinfo *item;

    item = &sprite[Player];

    if (AmIThere(sprite_xpos, sprite_ypos, TargetX, TargetY, 1000) != 0) {
        all_in_position++;
        item->dir = FindDirection256(sprite_xpos, sprite_ypos, TargetX, TargetY);
        AnimationLoop(Player, 11, 1, 0);    // jogging
        Movement(Player, 1, 1);
    } else {
        PlayerLookatObject(Player, 35);    // the ball
    }
}

/*
================
TurnToPoint

Turns a player towards Direction by 4 of 256 parts of a circle, the shorter way round. A player who is nearly there, or
whose motion hasn't begun, turns at once.
================
*/
void TurnToPoint(short Player, short Direction)
{
    short Step = 4;    // our name

    if (Direction != sprite[Player].dir) {
        if (abs(sprite[Player].dir - Direction) > 256 - Step || abs(sprite[Player].dir - Direction) < Step || sprite[Player].frame == -1) {
            sprite[Player].dir = Direction;
            return;
        }

        if ((sprite[Player].dir < Direction && Direction - sprite[Player].dir < 128)
                || (sprite[Player].dir > Direction && sprite[Player].dir - Direction > 128)) {
            sprite[Player].dir += Step;
        } else {
            sprite[Player].dir -= Step;
        }
        sprite[Player].dir &= 0xFF;
    }
}

/*
================
SpinPlayer

Does nothing, and nobody calls it
================
*/
void SpinPlayer(short Player, short Direction)
{
}

/*
================
DribbleToPoint

Does nothing, and nobody calls it
================
*/
void DribbleToPoint(short Player)
{
}

/*
================
RunToDefend

Does nothing, and nobody calls it
================
*/
void RunToDefend(short Player)
{
}

/*
================
AtBallLogic

What a player of the computer does with the ball. Within 25 yards of the goal it is a pass to somebody who stands better or a
shot, further away sometimes a shot from the side. Otherwise the player turns towards the goal and passes, tries a long ball
with a curl, or dribbles on.
================
*/
void AtBallLogic(short Player)
{
    short temp;
    short temp2;
    short dist;
    short dir;
    short who;    // our name

    if (team == which_way) {
        temp2 = GOALLINE_BOTTOM;
    } else {
        temp2 = GOALLINE_TOP;
    }

    dir = FindDirection256(sprite_xpos, sprite_ypos, CENTRELINE_X, temp2);

    dist = FindDistance(sprite_xpos, sprite_ypos, CENTRELINE_X, temp2);
    dist /= YARD_SCALE;

    if (dist < 25) {
        who = FindBestPlayerToScore(temp2);
        if (who != Player && rand() % 100 <= sprite[Player].Shooting + sprite[Player].Passing / 2) {
            pass_to = who;
            sprite[Player].ktimer = 1;
            NewAction(Player, ACTION_PLAYER_DRIBBLE_PASS);
            if (rand() % 50 < sprite[Player].Passing) {
                NewAction(pass_to, ACTION_PLAYER_RECEIVING);
            }
            return;
        }

        sprite[Player].dir = dir;

        temp = CENTRELINE_X;
        if (sprite_xpos < GOALPOST_RIGHT && sprite_xpos > GOALPOST_LEFT) {
            temp = sprite_xpos;
        }

        if (sprite[Player].dir / 32 == FindDirection256(sprite_xpos, sprite_ypos, temp, temp2) / 32) {
            xvball /= 2;
            yvball /= 2;
            NewAction(Player, ACTION_PLAYER_DRIBBLE_SHOT);
            return;
        }
        if (dist < 6) {
            xvball /= 2;
            yvball /= 2;
            NewAction(Player, ACTION_PLAYER_DRIBBLE_SHOT);
            return;
        }
    } else {
        if ((dir > 50 && dir < 78) || (dir > 182 && dir < 210)) {
            if (rand() % 10 < 3) {
                sprite[Player].dir = dir;
                xvball /= 2;
                yvball /= 2;
                NewAction(Player, ACTION_PLAYER_DRIBBLE_SHOT);
                return;
            }
            if (rand() % 10 < 2) {
                sprite[Player].dir = dir;
                xvball /= 2;
                yvball /= 2;
                NewAction(Player, ACTION_PLAYER_DRIBBLE_SHOT);
                return;
            }
        }
    }

    if (dir > 48 && dir < 80) {
        sprite[Player].dir = dir;
    } else if (dir > 176 && dir < 208) {
        sprite[Player].dir = dir;
    } else {
        temp = FindDirection8(sprite_xpos, sprite_ypos, sprite_xpos, temp2, Player);
        sprite[Player].dir = temp;
    }

    // whoever has come here once passes like the best from now on
    pass_to = FindCompPassTarget(Player);
    sprite[Player].Passing = 100;

    if (pass_to != -1 && rand() % 100 <= sprite[Player].Passing) {
        sprite[Player].ktimer = 1;
        NewAction(Player, ACTION_PLAYER_DRIBBLE_PASS);
        if (rand() % 50 < sprite[Player].Passing) {
            NewAction(pass_to, ACTION_PLAYER_RECEIVING);
        }
        return;
    }

    if (sprite[Player].poss != 0) {
        if (sprite[Player].Touches != 0) {
            if (CurlingLogic(Player) != 0) {
                return;
            }
            DribbleLogic(Player, sprite[Player].dir);
        } else {
            DribbleLogic(Player, sprite[Player].dir);
        }
    }
}

/*
================
CurlingLogic

A player of the computer who is far from the goal tries a long ball to the teammate who is furthest in front at the right.
The ball bends on its way, to one side or the other. Returns 1 if the player plays it.
================
*/
short CurlingLogic(short Player)
{
    short i;
    short who;
    short tempy;
    short tempx;
    short dist;
    short best;
    short them;
    short where;

    best = 10000;
    them = -1;

    if (rand() % 80 < sprite[Player].Passing) {
        return 0;
    }

    if (which_way == team) {
        tempy = GOALLINE_BOTTOM;
    } else {
        tempy = GOALLINE_TOP;
    }

    dist = FindDistance(sprite_xpos, sprite_ypos, CENTRELINE_X, tempy);
    dist /= YARD_SCALE;
    if (dist < 60) {
        return 0;
    }

    // chance chooses one of two values, but `where` is set again right behind it. guess: that these are the two goal lines, for nothing reads the value
    if ((rand() & 3) == 0) {
        where = GOALLINE_BOTTOM;
    } else {
        where = GOALLINE_TOP;
    }

    if (team == which_way) {
        where = GOALLINE_BOTTOM;
    } else {
        where = GOALLINE_TOP;
    }

    where = FindDirection256(sprite_xpos, sprite_ypos, CENTRELINE_X, where);

    for (i = 1; i < 11; i++) {
        who = position_swap_table[team][i];
        if (sprite[who].disabled == 0) {
            tempx = sprite[who].xpos;
            tempy = sprite[who].ypos;
            if (which_way == team) {
                tempy = GOALLINE_BOTTOM - tempy;
            } else {
                tempy = tempy - GOALLINE_TOP;
            }
            tempx = TOUCHLINE_RIGHT - tempx;
            if (tempx + tempy < best) {
                best = tempx + tempy;
                them = who;
            }
        }
    }

    if (them < 0) {
        return 0;
    }

    if (AngleCheck(FindDirection8(sprite_xpos, sprite_ypos, sprite[them].xpos, sprite[them].ypos, Player), where, 40) == -1) {
        return 0;
    }

    if (rand() % 80 < sprite[Player].Passing) {
        return 0;
    }

    dist = FindDistance(sprite_xpos, sprite_ypos, sprite[them].xpos, sprite[them].ypos);
    dist /= 60;
    if (dist > 16) {
        dist = 16;
    }

    if (dist < 6) {
        return 0;
    }

    sprite[Player].dir = FindDirection8(sprite_xpos, sprite_ypos, sprite[them].xpos, sprite[them].ypos, Player);

    NewAction(Player, ACTION_PLAYER_DRIBBLE_SHOT);

    if (rand() % 100 > sprite[Player].Passing) {
        sprite[Player].ATtimer = rand() % dist;
    } else {
        sprite[Player].ATtimer = dist;
    }

    if (rand() % 100 > sprite[Player].Passing) {
        return 1;
    }

    if ((rand() & 1) == 0) {
        sprite[Player].ATdir = (sprite[Player].dir + 128) & 0xFF;

        if (sprite[Player].dir > 64 && sprite[Player].dir < 128) {
            if ((rand() & 1) == 0 && sprite[Player].dir > 96) {
                sprite[Player].ATdir = (sprite[Player].ATdir + 32) & 0xFF;
            } else {
                sprite[Player].ATdir = (sprite[Player].ATdir - 32) & 0xFF;
            }
        }
        if (sprite[Player].dir > 128 && sprite[Player].dir < 192) {
            if ((rand() & 1) == 0 && sprite[Player].dir < 160) {
                sprite[Player].ATdir = (sprite[Player].ATdir - 32) & 0xFF;
            } else {
                sprite[Player].ATdir = (sprite[Player].ATdir + 32) & 0xFF;
            }
        }
        if (sprite[Player].dir > 0 && sprite[Player].dir < 64) {
            if ((rand() & 1) == 0 && sprite[Player].dir < 32) {
                sprite[Player].ATdir = (sprite[Player].ATdir - 32) & 0xFF;
            } else {
                sprite[Player].ATdir = (sprite[Player].ATdir + 32) & 0xFF;
            }
        }
        if (sprite[Player].dir > 192 && sprite[Player].dir < 256) {
            if ((rand() & 1) == 0 && sprite[Player].dir < 224) {
                sprite[Player].ATdir = (sprite[Player].ATdir + 32) & 0xFF;
            } else {
                sprite[Player].ATdir = (sprite[Player].ATdir - 32) & 0xFF;
            }
        }
    } else {
        sprite[Player].ATdir = sprite[Player].dir;
        sprite[Player].ATtimer = 16;

        if (sprite[Player].dir > 64 && sprite[Player].dir < 128) {
            if ((rand() & 1) == 0 && sprite[Player].dir > 96) {
                sprite[Player].ATdir = (sprite[Player].ATdir - 64) & 0xFF;
            } else {
                sprite[Player].ATdir = (sprite[Player].ATdir + 64) & 0xFF;
            }
        }
        if (sprite[Player].dir > 128 && sprite[Player].dir < 192) {
            if ((rand() & 1) == 0 && sprite[Player].dir < 160) {
                sprite[Player].ATdir = (sprite[Player].ATdir + 64) & 0xFF;
            } else {
                sprite[Player].ATdir = (sprite[Player].ATdir - 64) & 0xFF;
            }
        }
        if (sprite[Player].dir > 0 && sprite[Player].dir < 64) {
            if ((rand() & 1) == 0 && sprite[Player].dir < 32) {
                sprite[Player].ATdir = (sprite[Player].ATdir + 64) & 0xFF;
            } else {
                sprite[Player].ATdir = (sprite[Player].ATdir - 64) & 0xFF;
            }
        }
        if (sprite[Player].dir > 192 && sprite[Player].dir < 256) {
            if ((rand() & 1) == 0 && sprite[Player].dir < 224) {
                sprite[Player].ATdir = (sprite[Player].ATdir - 64) & 0xFF;
            } else {
                sprite[Player].ATdir = (sprite[Player].ATdir + 64) & 0xFF;
            }
        }
    }

    return 1;
}

/*
================
DribbleLogic

A player of the computer looks for a way with the ball: up to eight directions, the best one first, more of them for a better
player. One in which an opponent is near or the end of the pitch is no good. If there is no way at all, the player passes to
somebody who stands better or shoots.
================
*/
void DribbleLogic(short Player, short Ideal)
{
    short i;
    short j;
    short temp;
    short who;
    short bad;
    short thisdir;
    short rate;
    short temp2;
    short bdir;    // our name

    rate = sprite[Player].Passing + sprite[Player].Tackling + sprite[Player].Shooting;
    rate /= 35;
    rate += 2;
    if (rate > 8) {
        rate = 8;
    }

    for (j = 0; j < rate; j++) {
        if (sprite_xpos < CENTRELINE_X) {
            thisdir = IdealDirL[Ideal / 32][j] * 32;
        } else {
            thisdir = IdealDirR[Ideal / 32][j] * 32;
        }

        for (bad = 0, i = 1; i < 11; i++) {
            who = position_swap_table[team ^ 1][i];
            bdir = (sprite[who].bdir + 128) & 0xFF;
            temp = abs(bdir - thisdir);
            if (temp > 128) {
                temp = 256 - temp;
            }
            if (temp <= 32) {
                if (sprite[who].bdist <= 160) {
                    bad = 1;
                    break;
                }
            }
        }

        if (bad != 0) {
            sprite[Player].dir = thisdir;
            pass_to = FindCompPassTarget(Player);
            if (pass_to != -1 && sprite[Player].Touches != 0) {
                pass_to = who;    // BUG: this is the opponent who stands in the way, not the teammate that was found
                sprite[Player].ktimer = 1;
                NewAction(Player, ACTION_PLAYER_DRIBBLE_PASS);
                if (rand() % 50 < sprite[Player].Passing) {
                    NewAction(pass_to, ACTION_PLAYER_RECEIVING);
                }
            }
        }

        if ((thisdir == 32 || thisdir == 96) && sprite_xpos > TOUCHLINE_RIGHT - 150) {
            bad = 1;
        }
        if ((thisdir == 160 || thisdir == 224) && sprite_xpos < TOUCHLINE_LEFT + 150) {
            bad = 1;
        }
        if ((thisdir == 32 || thisdir == 224) && sprite_ypos < GOALLINE_TOP + 150) {
            bad = 1;
        }
        if ((thisdir == 96 || thisdir == 160) && sprite_ypos > GOALLINE_BOTTOM - 150) {
            bad = 1;
        }

        if (thisdir == 64 && sprite_xpos > TOUCHLINE_RIGHT - 225) {
            bad = 1;
        }
        if (thisdir == 192 && sprite_xpos < TOUCHLINE_LEFT + 225) {
            bad = 1;
        }
        if (thisdir == 128 && sprite_ypos > GOALLINE_BOTTOM - 225) {
            bad = 1;
        }
        if (thisdir == 0 && sprite_ypos < GOALLINE_TOP + 225) {
            bad = 1;
        }

        if (bad == 0) {
            sprite[Player].dir = thisdir;
            DribbleVelocity(thisdir, Player);
            set_offside_flags(Player);
            sprite[Player].Touches++;
            sprite[Player].ktimer = Control[team];
            return;
        }
    }

    sprite[Player].dir = Ideal;

    if (team == which_way) {
        temp2 = GOALLINE_BOTTOM;
    } else {
        temp2 = GOALLINE_TOP;
    }

    // distance and direction of the goal as in AtBallLogic(), but nobody reads them here
    temp = FindDistance(sprite_xpos, sprite_ypos, CENTRELINE_X, temp2);
    temp /= YARD_SCALE;
    thisdir = FindDirection256(sprite_xpos, sprite_ypos, CENTRELINE_X, temp2);

    who = FindBestPlayerToScore(temp2);
    if (who != Player && rand() % 100 <= sprite[Player].Shooting + sprite[Player].Passing / 2) {
        pass_to = who;
        sprite[Player].ktimer = 1;
        NewAction(Player, ACTION_PLAYER_DRIBBLE_PASS);
        if (rand() % 50 < sprite[Player].Passing) {
            NewAction(pass_to, ACTION_PLAYER_RECEIVING);
        }
        return;
    }

    xvball /= 2;
    yvball /= 2;
    NewAction(Player, ACTION_PLAYER_DRIBBLE_SHOT);
}

/*
================
FindBestPlayerToScore

The player of the team at work who stands best for a shot at the goal line Where: near, and straight in front of the goal
================
*/
short FindBestPlayerToScore(short Where)
{
    short i;
    short who;
    short best;
    short quality;
    short temp;
    short dir;

    best = 0;
    quality = 10000;

    for (i = 0; i < 11; i++) {
        who = position_swap_table[team][i];

        temp = FindDistance(sprite[who].xpos, sprite[who].ypos, CENTRELINE_X, Where);
        dir = FindDirection256(sprite[who].xpos, sprite[who].ypos, CENTRELINE_X, Where);

        if (dir > 64 && dir < 192) {
            dir = abs(128 - dir);
            dir *= 4;
        } else {
            if (dir > 64) {
                dir -= 255;
            }
            dir = abs(dir);
            dir *= 4;
        }

        dir += temp;

        if (dir < quality) {
            quality = dir;
            best = who;
        }
    }

    return best;
}

/*
================
Shot

A player shoots at the goal: into the corner that is nearer to the direction in which the player looks, if the goal is near and
the direction about right, otherwise just hard. A bad shooter often misses this chance.
================
*/
void Shot(short player)
{
    short temp;
    short temp2;
    short twist;
    short anglel;
    short angler;
    short anglereal;
    short attempt;    // our name

    if ((rand() & 1) == 0) {
        twist = -rand() % 10;
    } else {
        twist = rand() % 10;
    }

    if (team == which_way) {
        temp2 = GOALLINE_BOTTOM;
    } else {
        temp2 = GOALLINE_TOP;
    }

    temp = FindDistance(sprite_xpos, sprite_ypos, CENTRELINE_X, temp2);
    temp /= YARD_SCALE;

    attempt = LogAttempt(player, 35);
    LogBackpass(player);

    if (rand() % 100 > sprite[player].Shooting) {
        temp = 100;
    }

    if (attempt != 0) {
        sprite[player].ktimer = sprite[player].Shooting / 20 + 12;
    } else {
        sprite[player].ktimer = 16;
    }

    if (temp < 25) {
        temp = CENTRELINE_X;
        if (sprite_xpos < GOALPOST_RIGHT && sprite_xpos > GOALPOST_LEFT) {
            temp = sprite_xpos;
        }

        if (sprite[player].dir / 32 == FindDirection256(sprite_xpos, sprite_ypos, temp, temp2) / 32
                && sprite[player].dir != 64 && sprite[player].dir != 192) {
            anglel = FindDirection256(sprite_xpos, sprite_ypos, GOALPOST_LEFT, temp2);
            angler = FindDirection256(sprite_xpos, sprite_ypos, GOALPOST_RIGHT, temp2);
            anglereal = sprite[player].dir;

            anglel = abs(anglel - anglereal);
            if (anglel > 128) {
                anglel = 256 - anglel;
            }
            angler = abs(angler - anglereal);
            if (angler > 128) {
                angler = 256 - angler;
            }

            if (angler < anglel && angler <= 16) {
                temp = FindDirection256(sprite_xpos, sprite_ypos, GOALPOST_RIGHT - rand() % 64, temp2);
            } else if (anglel < angler && anglel <= 16) {
                temp = FindDirection256(sprite_xpos, sprite_ypos, GOALPOST_LEFT + rand() % 64, temp2);
            } else {
                temp = anglereal;
            }

            ShotKick(temp, player);
        } else {
            StandardKick(sprite[player].dir, player);
        }

        ShotCurlLogic(player);
    } else {
        StandardKick((twist + sprite[player].dir) & 0xFF, player);
    }

    set_offside_flags(player);
    sprite[player].Struck = 1;
}

/*
================
Shooting

Shot for a player who only begins with the movement here. Nobody calls it.
================
*/
void Shooting(short player)
{
    short temp;
    short temp2;
    short twist;
    short anglel;
    short angler;
    short anglereal;
    short attempt;    // our name

    if ((rand() & 1) == 0) {
        twist = -rand() % 10;
    } else {
        twist = rand() % 10;
    }

    if (team == which_way) {
        temp2 = GOALLINE_BOTTOM;
    } else {
        temp2 = GOALLINE_TOP;
    }

    temp = FindDistance(sprite_xpos, sprite_ypos, CENTRELINE_X, temp2);
    temp /= YARD_SCALE;

    attempt = LogAttempt(player, 35);
    LogBackpass(player);

    if (rand() % 100 > sprite[player].Shooting) {
        temp = 100;
    }

    if (attempt != 0) {
        sprite[player].ktimer = sprite[player].Shooting / 20 + 12;
    } else {
        sprite[player].ktimer = 16;
    }

    NewAction(player, ACTION_PLAYER_DRIBBLE_SHOT);

    if (temp < 25) {
        temp = CENTRELINE_X;
        if (sprite_xpos < GOALPOST_RIGHT && sprite_xpos > GOALPOST_LEFT) {
            temp = sprite_xpos;
        }

        if (sprite[player].dir / 32 == FindDirection256(sprite_xpos, sprite_ypos, temp, temp2) / 32
                && sprite[player].dir != 64 && sprite[player].dir != 192) {
            anglel = FindDirection256(sprite_xpos, sprite_ypos, GOALPOST_LEFT, temp2);
            angler = FindDirection256(sprite_xpos, sprite_ypos, GOALPOST_RIGHT, temp2);
            anglereal = sprite[player].dir;

            anglel = abs(anglel - anglereal);
            if (anglel > 128) {
                anglel = 256 - anglel;
            }
            angler = abs(angler - anglereal);
            if (angler > 128) {
                angler = 256 - angler;
            }

            if (angler < anglel && angler <= 16) {
                temp = FindDirection256(sprite_xpos, sprite_ypos, GOALPOST_RIGHT - rand() % 64, temp2);
            } else if (anglel < angler && anglel <= 16) {
                temp = FindDirection256(sprite_xpos, sprite_ypos, GOALPOST_LEFT + rand() % 64, temp2);
            } else {
                temp = anglereal;
            }

            ShotKick(temp, player);
        } else {
            StandardKick(sprite[player].dir, player);
        }

        ShotCurlLogic(player);
    } else {
        StandardKick((twist + sprite[player].dir) & 0xFF, player);
    }

    set_offside_flags(player);
}

/*
================
ShotCurlLogic

Lets a shot of the computer bend towards the goal: ATdir is the direction in which it bends, ATtimer for how long. The better
the player shoots, the more often the right time is taken.
================
*/
void ShotCurlLogic(short Player)
{
    short anglel;
    short angler;
    short anglereal;
    short angle_temp;
    short where;
    short temp;

    if (sprite[Player].ATtimer != 0) {
        return;
    }

    if (team == which_way) {
        where = GOALLINE_BOTTOM;
    } else {
        where = GOALLINE_TOP;
    }

    anglel = FindDirection256(sprite_xpos, sprite_ypos, GOALPOST_LEFT, where);
    angler = FindDirection256(sprite_xpos, sprite_ypos, GOALPOST_RIGHT, where);
    anglereal = FindDirection256(0, 0, xvball / 4096, yvball / 4096);

    if (anglereal >= 64 && anglereal <= 192) {
        if (anglereal > anglel) {
            sprite[Player].ATdir = anglereal -= 64;
        } else if (anglereal < angler) {
            sprite[Player].ATdir = anglereal += 64;
        } else if ((rand() & 1) == 0) {
            sprite[Player].ATdir = anglereal -= 64;
        } else {
            sprite[Player].ATdir = anglereal += 64;
        }
    } else {
        angle_temp = anglereal;
        if (anglereal > 192) {
            angle_temp = anglereal - 255;
        }

        if (angle_temp > angler) {
            sprite[Player].ATdir = anglereal -= 64;
        } else if (angle_temp < anglel) {
            sprite[Player].ATdir = anglereal += 64;
        } else if ((rand() & 1) == 0) {
            sprite[Player].ATdir = anglereal -= 64;
        } else {
            sprite[Player].ATdir = anglereal += 64;
        }
    }

    if (rand() % 100 < sprite[Player].Shooting) {
        sprite[Player].ATtimer = 16;
        if (anglereal > 48 && anglereal < 80) {
            temp = 64 - anglereal;
            sprite[Player].ATtimer = abs(temp);
            if (anglereal < 64) {
                sprite[Player].ATdir = 32;
            } else {
                sprite[Player].ATdir = 96;
            }
        } else if (anglereal > 176 && anglereal < 208) {
            temp = 64 - anglereal;    // BUG: 192 - anglereal was meant
            sprite[Player].ATtimer = abs(temp);
            if (anglereal < 192) {
                sprite[Player].ATdir = 160;
            } else {
                sprite[Player].ATdir = 224;
            }
        }
    } else {
        sprite[Player].ATtimer = rand() % 16;
    }

    sprite[Player].ATdir &= 0xFF;

    if (sprite[Player].ATtimer > sprite[Player].ktimer) {
        sprite[Player].ATtimer = sprite[Player].ktimer;
    }
}

/*
================
StandardKick

A clearance or a shot at full strength, along a low arc
================
*/
void StandardKick(short Dir, short Player)
{
    lastkick = Player;
    player_last_touch = Player;

    AngleToCoords(Dir, 180, 256);
    xvball = MoveX * 4096;
    yvball = -MoveY * 4096;
    zvball = 272 * 256;
    zvball *= 10;

    curl_timer = 0;
    curl_z = 0;
    curl_y = 0;
    curl_x = 0;

    sprite[Player].Struck = 1;
    find_ball_dir();
    IngameSFX(2, -1);
}

/*
================
PenaltyDinkKick

A penalty that is only lifted over the goalkeeper
================
*/
void PenaltyDinkKick(short Dir, short Player)
{
    lastkick = Player;
    player_last_touch = Player;

    AngleToCoords(Dir, 100, 256);
    xvball = MoveX * 4096;
    yvball = -MoveY * 4096;
    zvball = 384 * 256;
    zvball *= 10;

    curl_timer = 0;
    curl_z = 0;
    curl_y = 0;
    curl_x = 0;

    sprite[Player].Struck = 1;
    find_ball_dir();
    IngameSFX(2, -1);
}

/*
================
PenaltySquare

A penalty that is laid off to the side instead of being shot
================
*/
void PenaltySquare(short Dir, short Player)
{
    lastkick = Player;
    player_last_touch = Player;

    AngleToCoords(Dir, 50, 256);
    xvball = MoveX * 4096;
    yvball = -MoveY * 4096;
    zvball = 256 * 256;
    zvball *= 10;

    curl_timer = 0;
    curl_z = 0;
    curl_y = 0;
    curl_x = 0;

    sprite[Player].Struck = 1;
    penalty_timer = 8;
    find_ball_dir();
    IngameSFX(6, -1);
}

/*
================
PowerStandardKick

A penalty of full strength; Power comes on top of it
================
*/
void PowerStandardKick(short Dir, short Player, short Power)
{
    lastkick = Player;
    player_last_touch = Player;

    AngleToCoords(Dir, Power + 180, 256);
    xvball = MoveX * 4096;
    yvball = -MoveY * 4096;
    zvball = 272 * 256;
    zvball *= 10;

    curl_timer = 0;
    curl_z = 0;
    curl_y = 0;
    curl_x = 0;

    sprite[Player].Struck = 1;
    find_ball_dir();
    IngameSFX(2, -1);
}

/*
================
ShotKick

A flat shot, harder with the player's skill at shooting
================
*/
void ShotKick(short Dir, short Player)
{
    lastkick = Player;
    player_last_touch = Player;

    AngleToCoords(Dir, (sprite[Player].Shooting - 30) / 5 + 180, 256);
    xvball = MoveX * 4096;
    yvball = -MoveY * 4096;
    zvball = 208 * 256;
    zvball *= 10;

    curl_timer = 0;
    curl_z = 0;
    curl_y = 0;
    curl_x = 0;

    sprite[Player].Struck = 1;
    sprite[Player].ktimer = 16;
    find_ball_dir();
    IngameSFX(1, -1);
}

/*
================
PassKick

A firm pass along the ground
================
*/
void PassKick(short Dir, short Player)
{
    lastkick = Player;
    player_last_touch = Player;

    AngleToCoords(Dir, 160, 256);
    xvball = MoveX * 4096;
    yvball = -MoveY * 4096;
    zvball = 160 * 256;
    zvball *= 10;

    curl_timer = 0;
    curl_z = 0;
    curl_y = 0;
    curl_x = 0;

    sprite[Player].Struck = 1;
    find_ball_dir();
    IngameSFX(6, -1);
}

/*
================
WeakPassKick

A short pass along the ground
================
*/
void WeakPassKick(short Dir, short Player)
{
    lastkick = Player;
    player_last_touch = Player;

    AngleToCoords(Dir, 90, 256);
    xvball = MoveX * 4096;
    yvball = -MoveY * 4096;
    zvball = 160 * 256;
    zvball *= 10;

    curl_timer = 0;
    curl_z = 0;
    curl_y = 0;
    curl_x = 0;

    sprite[Player].Struck = 1;
    find_ball_dir();
    IngameSFX(6, -1);
}

/*
================
ChipKick

A high ball over the opponents: a chip or a cross
================
*/
void ChipKick(short Dir, short Player)
{
    lastkick = Player;
    player_last_touch = Player;

    AngleToCoords(Dir, 130, 256);
    xvball = MoveX * 4096;
    yvball = -MoveY * 4096;
    zvball = 512 * 256;
    zvball *= 10;

    curl_timer = 0;
    curl_z = 0;
    curl_y = 0;
    curl_x = 0;

    sprite[Player].Struck = 1;
    find_ball_dir();
    IngameSFX(6, -1);
}

/*
================
CrossKick

A high ball that goes further than ChipKick. Nobody calls it.
================
*/
void CrossKick(short Dir, short Player)
{
    lastkick = Player;
    player_last_touch = Player;

    AngleToCoords(Dir, 160, 256);
    xvball = MoveX * 4096;
    yvball = -MoveY * 4096;
    zvball = 512 * 256;
    zvball *= 10;

    curl_timer = 0;
    curl_z = 0;
    curl_y = 0;
    curl_x = 0;

    sprite[Player].Struck = 1;
    find_ball_dir();
    IngameSFX(6, -1);
}

/*
================
DinkKick

A short ball that is lifted over a leg
================
*/
void DinkKick(short Dir, short Player)
{
    lastkick = Player;
    player_last_touch = Player;

    AngleToCoords(Dir, 65, 256);
    xvball = MoveX * 4096;
    yvball = -MoveY * 4096;
    zvball = 384 * 256;
    zvball *= 10;

    curl_timer = 0;
    curl_z = 0;
    curl_y = 0;
    curl_x = 0;

    sprite[Player].Struck = 1;
    find_ball_dir();
    IngameSFX(6, -1);
}

/*
================
HeadKick

A header in the direction Dir. A ball that comes from the side goes a little astray. Close to the goal the header is harder,
and a player who is better at shooting than at tackling heads it down, the others up.
================
*/
void HeadKick(short Dir, short Player)
{
    short temp;
    short where;
    short dist;

    lastkick = Player;
    player_last_touch = Player;

    if (team == which_way) {
        where = GOALLINE_BOTTOM;
    } else {
        where = GOALLINE_TOP;
    }

    dist = FindDistance(sprite_xpos, sprite_ypos, CENTRELINE_X, where);

    if (Dir > ball_dir) {
        temp = Dir - ball_dir;
    } else {
        temp = ball_dir - Dir;
    }

    if (temp > 128) {
        temp = 256 - temp;
    }

    if (temp >= 64) {
        temp = 0;
    }

    if (temp != 0) {
        if (ball_dir > 0 && ball_dir < 128) {
            if (Dir >= 64 && Dir <= 196) {
                Dir -= rand() % temp;
            } else {
                Dir += rand() % temp;
            }
        } else {
            if (Dir < 64 || Dir > 196) {
                Dir -= rand() % temp;
            } else {
                Dir += rand() % temp;
            }
        }
    }

    Dir &= 0xFF;

    if (dist < YARD_SCALE * 20) {
        AngleToCoords(Dir, ball_speed * 7 + 130, 256);
    } else {
        AngleToCoords(Dir, ball_speed * 3 + 130, 256);
    }

    xvball = MoveX * 4096;
    yvball = -MoveY * 4096;

    if (sprite[Player].Shooting > sprite[Player].Tackling) {
        zvball = 64 * 256 - (rand() % 100) * 256;
    } else {
        zvball = 384 * 256;
    }
    zvball *= 10;

    curl_timer = 0;
    curl_z = 0;
    curl_y = 0;
    curl_x = 0;

    last_team[team] = Player;
    sprite[Player].Struck = 1;
    find_ball_dir();
    IngameSFX(9, -1);
}

/*
================
OverHeadKick

A kick of the ball over the own head in the direction Dir, otherwise like HeadKick
================
*/
void OverHeadKick(short Dir, short Player)
{
    short temp;

    lastkick = Player;
    player_last_touch = Player;

    if (Dir > ball_dir) {
        temp = Dir - ball_dir;
    } else {
        temp = ball_dir - Dir;
    }

    if (temp > 128) {
        temp = 256 - temp;
    }

    if (temp >= 64) {
        temp = 0;
    }

    if (temp != 0) {
        if (ball_dir > 0 && ball_dir < 128) {
            if (Dir >= 64 && Dir <= 196) {
                Dir -= rand() % temp;
            } else {
                Dir += rand() % temp;
            }
        } else {
            if (Dir < 64 || Dir > 196) {
                Dir -= rand() % temp;
            } else {
                Dir += rand() % temp;
            }
        }
    }

    AngleToCoords(Dir & 0xFF, ball_speed * 5 + 160, 256);

    xvball = MoveX * 4096;
    yvball = -MoveY * 4096;

    if (sprite[Player].Shooting > sprite[Player].Tackling) {
        zvball = -((rand() % 100) * 256);
    } else {
        zvball = 512 * 256 - (rand() % 100) * 256;
    }
    zvball *= 10;

    curl_timer = 0;
    curl_z = 0;
    curl_y = 0;
    curl_x = 0;

    sprite[Player].Struck = 1;
    find_ball_dir();
    last_team[team] = Player;
    IngameSFX(1, -1);
}

/*
================
DribbleVelocity

A player pushes the ball ahead while dribbling. The first touches are the shortest ones.
================
*/
void DribbleVelocity(short Dir, short Player)
{
    short velocity;
    short temp;

    velocity = 70;
    temp = sprite[Player].Touches;
    if (temp > 5) {
        temp = 5;
    }
    temp = 5 - temp;
    velocity -= temp * 2;

    lastkick = Player;
    if (sprite[Player].ktimer == 0) {
        IngameSFX(6, -1);
    }
    player_last_touch = Player;

    AngleToCoords(Dir, velocity * SpeedScale / 1080, 256);
    xvball = MoveX * 4096;
    yvball = -MoveY * 4096;
    zvball = 16 * 256;
    zvball *= 10;
    find_ball_dir();

    if (zball < 40) {
        LogBackpass(Player);
    }
}

/*
================
PushVelocity

A player who is bumped into loses the ball: it rolls away slowly, up to 23 of 256 parts of a circle beside Dir
================
*/
void PushVelocity(short Dir, short Player)
{
    short velocity;

    velocity = 23;

    if (rand() % 100 < 50) {
        Dir = (Dir + rand() % 24) & 0xFF;
    } else {
        Dir = (Dir - rand() % 24) & 0xFF;
    }

    lastkick = Player;
    if (sprite[Player].ktimer == 0) {
        IngameSFX(6, -1);
    }
    player_last_touch = Player;

    AngleToCoords(Dir, velocity * SpeedScale / 1080, 256);
    xvball = MoveX * 4096;
    yvball = -MoveY * 4096;
    zvball = 80 * 256;
    zvball *= 10;
    find_ball_dir();
}

/*
================
SlideToPoint

Does nothing, and nobody calls it
================
*/
void SlideToPoint(short Player, short TargetX, short TargetY)
{
}

/*
================
FindIdealDirection

Always answers 0. player_throwing calls it and doesn't use the answer.
================
*/
short FindIdealDirection(short Player, short Mode, short Team)
{
    return 0;
}

/*
================
FindGoalDistance

Does nothing, and nobody calls it
================
*/
void FindGoalDistance(short Player, short Team)
{
}

/*
================
SafeToStop

Always answers 0; nobody asks
================
*/
short SafeToStop(short Player)
{
    return 0;
}

/*
================
SafeToDribble

Always answers 0; nobody asks
================
*/
short SafeToDribble(short Player, short Direction, short CheckDist)
{
    return 0;
}

/*
================
NearestOrdering

Works out how far each player is from the ball and in which direction, and lets those who waited for it go back to their
places when it has gone by. Then it decides for each team whom the person or the computer controls: the player who is
nearest to the ball, but not a new one in every frame (ControlChange), and the second one runs to help.
================
*/
void NearestOrdering(void)
{
    short i;
    short j;
    short closest;
    short closest2;
    short temp;
    short dist;
    short dist2;
    short player;
    short d;    // our name

    for (i = 0; i < 2; i++) {
        closest = -1;
        closest2 = -1;
        dist = 10000;
        dist2 = 10000;

        for (j = 0; j < 11; j++) {
            player = position_swap_table[i][j];
            temp = FindDistance(sprite[player].xpos, sprite[player].ypos, sprite[35].xpos, sprite[35].ypos);

            if (sprite[player].action == ACTION_PLAYER_RECEIVING
                    && (sprite[player].bdist < temp || (ball_speed < 5 && throw_timer == 0 && penalty_timer == 0))) {
                NewAction(player, ACTION_PLAYER_TACTICAL);
            } else if (sprite[player].action == ACTION_PLAYER_SPFK_WALL
                    && game_status == STATUS_GAME_IN_PROGRESS
                    && (sprite[player].bdist < temp || ball_speed < 5) && spfk_timer == 0) {
                NewAction(player, ACTION_PLAYER_TACTICAL);
            } else if (sprite[player].action == ACTION_PLAYER_CORNER_DEFEND
                    && game_status != STATUS_ACTIVATE_CORNER
                    && (sprite[player].bdist < temp || ball_speed < 5 || corner_timer == 0)) {
                NewAction(player, ACTION_PLAYER_TACTICAL);
            } else if (sprite[player].action == ACTION_PLAYER_CORNER_ATTACK
                    && game_status != STATUS_ACTIVATE_CORNER
                    && (sprite[player].bdist < temp || ball_speed < 5 || corner_timer == 0)) {
                NewAction(player, ACTION_PLAYER_TACTICAL);
            }

            sprite[player].bdist = temp;
            sprite[player].bdir = FindDirection256(sprite[player].xpos, sprite[player].ypos, sprite[35].xpos, sprite[35].ypos);

            if (j != 0) {
                if (sprite[player].action == ACTION_PLAYER_RECEIVING && throw_timer == 0) {
                    continue;
                }
                if (sprite[player].action == ACTION_PLAYER_RECEIVING && throw_timer != 0) {
                    controlled_player[i] = player;
                    ControlChange[i] = 8;
                    ClrRun(i, player, -1);
                    ClrHelpRun(i, -1, -1);
                    NewAction(player, ACTION_PLAYER_RUNNING_TO_BALL);
                    continue;
                }

                if (sprite[player].action == ACTION_THROWING
                        || sprite[player].action == ACTION_PLAYER_SPFK_WALL
                        || sprite[player].action == ACTION_PLAYER_WAITING_FOR_TOUCH) {
                    continue;
                }

                if (temp < dist) {
                    dist2 = dist;
                    closest2 = closest;
                    dist = temp;
                    closest = player;
                    closestplayer[i] = closest;
                } else if (temp < dist2) {
                    dist2 = temp;
                    closest2 = player;
                }
            }
        }

        if (game_status != STATUS_GAME_IN_PROGRESS || ball_with_keeper != 0) {
            ControlChange[i] = 0;
            continue;
        }

        if (throw_timer != 0 && i == player_last_touch / 16) {
            continue;
        }

        if (ControlChange[i] != 0) {
            ControlChange[i]--;
            if (ControlChange[i] != 0 && penalty_timer == 0) {
                continue;
            }
        }

        if (controlled_player[i] == position_swap_table[i][0] && game_status == STATUS_GAME_IN_PROGRESS
                && sprite[controlled_player[i]].bdist < 96) {
            continue;
        }

        if (ball_speed != 0) {
            if (closest != controlled_player[i] && controlled_player[i] < 33 && controlled_player[i] >= 0) {
                AngleToCoords(sprite[controlled_player[i]].dir, 16, 256);
                sprite[controlled_player[i]].xpos += MoveX;
                sprite[controlled_player[i]].ypos -= MoveY;

                // guess: that this was a plain copy. Proven is that InputType[i] was read here, and nothing reads the result
                temp = InputType[i];

                d = FindDistance(sprite[controlled_player[i]].xpos, sprite[controlled_player[i]].ypos,
                        sprite[35].xpos, sprite[35].ypos);
                if (d > sprite[controlled_player[i]].bdist) {
                    d = sprite[controlled_player[i]].bdist;
                }

                if (d - dist > 8 || (InputType[i] != 0 && FakeJoystick(i) == -1)) {
                    if (sprite[closest].action < ACTION_PLAYER_RUNNING_TO_BALL) {
                        NewAction(closest, ACTION_PLAYER_RUNNING_TO_BALL);
                    }
                    if (InputType[i] == 0) {
                        ControlChange[i] = 0;
                    } else {
                        ControlChange[i] = 8;
                    }
                    controlled_player[i] = closest;
                    ClrRun(i, closest, -1);
                }
            }

            if (sprite[closest2].action != ACTION_PLAYER_RUNNING_TO_HELP && (possession == i || InputType[i] == 0)) {
                if (sprite[closest2].action < ACTION_PLAYER_RUNNING_TO_BALL) {
                    NewAction(closest2, ACTION_PLAYER_RUNNING_TO_HELP);
                    ClrHelpRun(i, closest2, -1);
                }
            }

            if (controlled_player[i] < 32) {
                if (sprite[controlled_player[i]].action == ACTION_PLAYER_SLIDE_TACKLE
                        || sprite[controlled_player[i]].action == ACTION_PLAYER_SLIDE_SHOT
                        || sprite[controlled_player[i]].action == ACTION_PLAYER_FALLEN_BACKWARDS
                        || sprite[controlled_player[i]].action == ACTION_PLAYER_FALLEN_FORWARDS) {
                    if (closest != controlled_player[i]
                            && sprite[closest].action != ACTION_PLAYER_SLIDE_TACKLE
                            && sprite[closest].action != ACTION_PLAYER_SLIDE_SHOT
                            && sprite[closest].action != ACTION_PLAYER_FALLEN_BACKWARDS
                            && sprite[closest].action != ACTION_PLAYER_FALLEN_FORWARDS) {
                        controlled_player[i] = closest;
                    } else if (closest2 != controlled_player[i]
                            && sprite[closest2].action != ACTION_PLAYER_SLIDE_TACKLE
                            && sprite[closest2].action != ACTION_PLAYER_SLIDE_SHOT
                            && sprite[closest2].action != ACTION_PLAYER_FALLEN_BACKWARDS
                            && sprite[closest2].action != ACTION_PLAYER_FALLEN_FORWARDS) {
                        controlled_player[i] = closest2;
                    }
                }
            }
        } else {
            if (controlled_player[i] < 32) {
                dist = sprite[controlled_player[i]].bdist;
            }

            if (closest != controlled_player[i]) {
                if (sprite[closest].action < ACTION_PLAYER_RUNNING_TO_BALL) {
                    NewAction(closest, ACTION_PLAYER_RUNNING_TO_BALL);
                }
                ClrRun(i, controlled_player[i], closest);
                ClrHelpRun(i, -1, -1);
            } else if (dist > 96 && closest2 != closest) {
                if (sprite[closest2].action < ACTION_PLAYER_RUNNING_TO_BALL) {
                    NewAction(closest2, ACTION_PLAYER_RUNNING_TO_BALL);
                }
                ClrRun(i, controlled_player[i], closest2);
                ClrHelpRun(i, -1, -1);
            }

            if (controlled_player[i] < 32) {
                if (sprite[controlled_player[i]].action == ACTION_PLAYER_SLIDE_TACKLE
                        || sprite[controlled_player[i]].action == ACTION_PLAYER_SLIDE_SHOT
                        || sprite[controlled_player[i]].action == ACTION_PLAYER_FALLEN_BACKWARDS
                        || sprite[controlled_player[i]].action == ACTION_PLAYER_FALLEN_FORWARDS) {
                    if (closest != controlled_player[i]
                            && sprite[closest].action != ACTION_PLAYER_SLIDE_TACKLE
                            && sprite[closest].action != ACTION_PLAYER_SLIDE_SHOT
                            && sprite[closest].action != ACTION_PLAYER_FALLEN_BACKWARDS
                            && sprite[closest].action != ACTION_PLAYER_FALLEN_FORWARDS) {
                        controlled_player[i] = closest;
                    } else if (closest2 != controlled_player[i]
                            && sprite[closest2].action != ACTION_PLAYER_SLIDE_TACKLE
                            && sprite[closest2].action != ACTION_PLAYER_SLIDE_SHOT
                            && sprite[closest2].action != ACTION_PLAYER_FALLEN_BACKWARDS
                            && sprite[closest2].action != ACTION_PLAYER_FALLEN_FORWARDS) {
                        controlled_player[i] = closest2;
                    }
                }
            }
        }

        if (game_status == STATUS_GAME_IN_PROGRESS && controlled_player[i] == 255) {
            controlled_player[i] = closest;
            if (sprite[closest].action < ACTION_PLAYER_RUNNING_TO_BALL) {
                NewAction(closest, ACTION_PLAYER_RUNNING_TO_BALL);
            }
            ClrRun(i, controlled_player[i], closest);
            ClrHelpRun(i, -1, -1);
        }
    }
}

/*
================
CollisionDetection

1 if Player, 10 steps further on, would run into the opponent whom the other team controls, unless that one is busy with
something else
================
*/
short CollisionDetection(short Player)
{
    short x1;    // our name
    short x2;    // our name
    short y1;    // our name
    short y2;    // our name

    AngleToCoords(sprite[Player].dir, 10, 256);

    x2 = sprite_xpos + 5;
    y2 = sprite_ypos + 5;
    x1 = sprite_xpos - 5;
    y1 = sprite_ypos - 5;
    x1 += MoveX;
    x2 += MoveX;
    y1 -= MoveY;
    y2 -= MoveY;

    if (sprite[controlled_player[team ^ 1]].xpos >= x1 && sprite[controlled_player[team ^ 1]].xpos <= x2
            && sprite[controlled_player[team ^ 1]].ypos >= y1 && sprite[controlled_player[team ^ 1]].ypos <= y2
            && (sprite[controlled_player[team ^ 1]].action <= ACTION_PLAYER_DOUBLE_DRIBBLE
            || sprite[controlled_player[team ^ 1]].action == ACTION_PLAYER_STUMBLE)) {
        return 1;
    }

    return 0;
}

/*
================
CheckForShortPass

Always answers 0; nobody asks
================
*/
short CheckForShortPass(short Player)
{
    return 0;
}

/*
================
CheckForCross

Always answers 0; nobody asks
================
*/
short CheckForCross(short Player)
{
    return 0;
}

/*
================
CheckForAttackingPass

Always answers 0; nobody asks
================
*/
short CheckForAttackingPass(short Player)
{
    return 0;
}

/*
================
CheckForPass

Always answers 0; nobody asks
================
*/
short CheckForPass(short Player, short Mode)
{
    return 0;
}

/*
================
CheckForHeader

Always answers 0; nobody asks
================
*/
short CheckForHeader(short Player)
{
    return 0;
}

/*
================
CheckForForwardPass

Always answers 0; nobody asks
================
*/
short CheckForForwardPass(short Player, short Mode)
{
    return 0;
}

/*
================
CheckForSpacePass

Always answers 0; nobody asks
================
*/
short CheckForSpacePass(short Player, short Mode)
{
    return 0;
}

/*
================
CheckForHighSpacePass

Always answers 0; nobody asks
================
*/
short CheckForHighSpacePass(short Player)
{
    return 0;
}

/*
================
CheckForHighPass

Always answers 0; nobody asks
================
*/
short CheckForHighPass(short Player)
{
    return 0;
}

/*
================
CheckAttackingPass

Always answers 0; nobody asks
================
*/
short CheckAttackingPass(short Player, short Mate)
{
    return 0;
}

/*
================
CheckPassClear

Always answers 0; nobody asks
================
*/
short CheckPassClear(short Player, short Mate)
{
    return 0;
}

/*
================
CheckSpacePassClear

Always answers 0; nobody asks
================
*/
short CheckSpacePassClear(short Player, short Mate)
{
    return 0;
}

/*
================
CheckHighSpacePassClear

Always answers 0; nobody asks
================
*/
short CheckHighSpacePassClear(short Player, short Mate)
{
    return 0;
}

/*
================
CheckHighPassClear

Always answers 0; nobody asks
================
*/
short CheckHighPassClear(short Player, short Mate)
{
    return 0;
}

/*
================
SetUpCross

Does nothing, and nobody calls it
================
*/
void SetUpCross(short Player, short Pass, short Passx, short Passy)
{
}

/*
================
SetUpPass

Does nothing, and nobody calls it
================
*/
void SetUpPass(short Player, short Pass, short Passx, short Passy)
{
}

/*
================
SetUpAttackSpacePass

Does nothing, and nobody calls it
================
*/
void SetUpAttackSpacePass(short Player, short Pass)
{
}

/*
================
SetUpSpacePass

Does nothing, and nobody calls it
================
*/
void SetUpSpacePass(short Player, short Pass)
{
}

/*
================
SetUpHighPass

Does nothing, and nobody calls it
================
*/
void SetUpHighPass(short Player, short Pass)
{
}

/*
================
SetUpHighSpacePass

Does nothing, and nobody calls it
================
*/
void SetUpHighSpacePass(short Player, short Pass)
{
}

/*
================
ShootToPoint

Does nothing, and nobody calls it
================
*/
void ShootToPoint(short Player, short Mode)
{
}

/*
================
FakeBallMove

Lets the ball fly on in thought, for up to `distance` frames, to see where the goalkeeper `player` at xpos, ypos can reach it.
prediction_xpos and prediction_ypos are the place where it comes nearest, prediction_height, prediction_distance and
prediction_frames how high and how far away it is there and when.
================
*/
void FakeBallMove(short distance, short xpos, short ypos, short player)
{
    long xvball_temp;
    long yvball_temp;
    long zvball_temp;
    long xball_temp;
    long yball_temp;
    long zball_temp;
    short i;
    short accuratedist;
    long xball_fake;
    long yball_fake;
    long zball_fake;
    short tempx;
    short tempy;
    short nearest;
    short frames;
    short height;
    short curl_timer_fake;
    long curl_x_fake;
    long curl_y_fake;
    long curl_z_fake;
    static long xball_long;
    static long yball_long;
    static long zball_long;    // BUG: these three hide those of the ball and are always 0
    long xball_long_fake;    // our name
    long yball_long_fake;    // our name
    long zball_long_fake;    // our name
    long xvball_fake;    // our name
    long yvball_fake;    // our name
    long zvball_fake;    // our name

    xball_fake = xball;
    yball_fake = yball;
    zball_fake = zball;
    xball_long_fake = xball_long;
    yball_long_fake = yball_long;
    zball_long_fake = zball_long;
    xvball_fake = xvball;
    yvball_fake = yvball;
    zvball_fake = zvball;

    nearest = 10000;
    frames = 0;
    height = 0;

    curl_timer_fake = curl_timer * 4;
    curl_x_fake = curl_x;
    curl_y_fake = curl_y;
    curl_z_fake = curl_z;

    xball_long_fake = (xball_long_fake & 0xFFFF) + xball_fake * 65536;
    yball_long_fake = (yball_long_fake & 0xFFFF) + yball_fake * 65536;
    zball_long_fake = (zball_long_fake & 0xFFFF) + zball_fake * 65536;

    xvball_temp = xvball_fake;
    yvball_temp = yvball_fake;
    zvball_temp = zvball_fake;
    xball_temp = xball_long_fake;
    yball_temp = yball_long_fake;
    zball_temp = zball_long_fake;

    for (i = 0; i < distance; i++) {
        if ((zball_fake == 0 && curl_timer_fake != 0) || ball_with_player != 0) {
            curl_timer_fake = 0;
        }

        if (curl_timer_fake == 0) {
            curl_x_fake = 0;
            curl_y_fake = 0;
            curl_z_fake = 0;
        } else {
            curl_timer_fake--;
        }

        if (curl_timer_fake != 0) {
            curl_timer_fake--;
            xvball_temp += curl_x_fake;
            yvball_temp += curl_y_fake;
            zvball_temp += curl_z_fake;
        }

        if (zball_fake >= 40) {
            xvball_temp += wind_x;
            yvball_temp += wind_y;
        }

        xvball_temp = xvball_temp * air_friction / 1000;
        yvball_temp = yvball_temp * air_friction / 1000;

        zvball_temp -= ball_acceleration;
        zball_temp += zvball_temp;

        if (zball_temp < 0) {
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

        tempx = abs(xpos - (xball_temp / 65536));
        tempy = abs(ypos - (yball_temp / 65536));

        if (tempy < tempx) {
            tempy /= 2;
        } else {
            tempx /= 2;
        }
        accuratedist = tempx + tempy;

        if ((ball_dir > 40 && ball_dir < 88) || (ball_dir > 168 && ball_dir < 216)) {
            if (xvball_temp < 0 && xball_temp / 65536 > sprite_xpos) {
                continue;
            }
            if (xvball_temp > 0 && xball_temp / 65536 < sprite_xpos) {
                continue;
            }
            if (abs(xball_temp / 65536 - sprite_xpos) >= 150) {
                continue;
            }

            if (zball_temp / 65536 < sprite[player].Keeping / 2 + 160) {
                if (accuratedist < nearest) {
                    nearest = accuratedist;
                    frames = i;
                    height = zball_temp / 65536;
                    prediction_xpos = xball_temp / 65536;
                    prediction_ypos = yball_temp / 65536;
                } else {
                    break;
                }
            }
        } else {
            if (abs(yball_temp / 65536 - sprite_ypos) < 10) {
                if (accuratedist < nearest) {
                    nearest = accuratedist;
                    frames = i;
                    height = zball_temp / 65536;
                    prediction_xpos = xball_temp / 65536;
                    prediction_ypos = yball_temp / 65536;
                } else {
                    break;
                }
            }
        }
    }

    prediction_distance = nearest;
    prediction_frames = frames;
    prediction_height = height;
}

/*
================
GetMarkerDistance

Does nothing, and nobody calls it
================
*/
void GetMarkerDistance(void)
{
}

/*
================
CheckForTackle

Does nothing, and nobody calls it
================
*/
void CheckForTackle(short Player, short Target)
{
}

/*
================
PitchCheck

Does nothing, and nobody calls it
================
*/
void PitchCheck(void)
{
}

/*
================
KnockPlayer

Tackler hits Player: Player falls, forwards or backwards as the two stood to each other, and may lose pace or be injured.
Returns 1 if nothing happens because one of them has been hit or has kicked the ball already, 0 if Player falls.
================
*/
short KnockPlayer(short Player, short Tackler)
{
    short temp;    // our name

    if (sprite[Player].Struck != 0) {
        return 1;
    }
    if (sprite[Player].Hit != 0) {
        return 1;
    }
    if (sprite[Tackler].Struck != 0) {
        return 1;
    }

    if (FallDirection(sprite[Player].dir, sprite[Tackler].dir) == ACTION_PLAYER_FALLEN_FORWARDS) {
        NewAction(Player, ACTION_PLAYER_FALLEN_FORWARDS);
    } else {
        NewAction(Player, ACTION_PLAYER_FALLEN_BACKWARDS);
    }

    sprite[Tackler].Struck = 1;
    sprite[Player].Hit = 1;
    sprite[Player].kicked = 16;
    sprite[Player].poss = 0;
    if (ball_with_keeper == Player + 1) {
        ball_with_keeper = 0;
    }
    IngameSFX(12, -1);

    if (rand() % 100 > sprite[Player].Resilience) {
        temp = rand() % 10;
        sprite[Player].Pace -= temp;
        if (sprite[Player].Pace < 10) {
            sprite[Player].Pace = 10;
        }

        // no more injuries for a team that has lost seven players
        if (rand() % 100 < 15 && players_lost[team ^ 1] < 7) {
            sprite[Player].Injured = 1;
        }
    }

    return 0;
}

/*
================
FallDirection

The action of a player who is tackled: a tackler from the front brings the player down backwards, one from behind or from
the side the other way
================
*/
short FallDirection(short Dir_PlayerWithBall, short DirPlayerTackling)
{
    short angle;    // our name

    angle = (DirPlayerTackling - Dir_PlayerWithBall) & 0xFF;

    if (angle < 64 || angle > 192) {
        return ACTION_PLAYER_FALLEN_BACKWARDS;
    }

    return ACTION_PLAYER_FALLEN_FORWARDS;
}

/*
================
SetUpPanic

Does nothing, and nobody calls it
================
*/
void SetUpPanic(short Player, short Ideal)
{
}

/*
================
HeadingDecisions

Does nothing, and nobody calls it
================
*/
void HeadingDecisions(short player)
{
}

/*
================
SetUpHeader

Does nothing, and nobody calls it
================
*/
void SetUpHeader(short Player, short Ideal, short Mode)
{
}

/*
================
PredictBounce

Does nothing, and nobody calls it
================
*/
void PredictBounce(short Range)
{
}

/*
================
CheckForShot

Always answers 0; nobody asks
================
*/
short CheckForShot(short Player)
{
    return 0;
}

/*
================
SetUpSPFKTactics

Does nothing, and nobody calls it
================
*/
void SetUpSPFKTactics(short Player)
{
}

/*
================
SetUpSPFK

Does nothing, and nobody calls it
================
*/
void SetUpSPFK(short Player)
{
}

/*
================
FindNearestToPoint

The player of the team at work whose place in the formation is nearest to a point; 0 if there is none. The goalkeeper,
void_player and those who are busy or out of the game don't count.
================
*/
short FindNearestToPoint(short coord_x, short coord_y, short void_player)
{
    short distance;
    short player;
    short found;
    short p;       // our name
    short dist;    // our name

    found = 0;
    distance = 0x7FFF;

    for (player = 1; player < 11; player++) {
        p = position_swap_table[team][player];
        if (p != void_player) {
            if (sprite[p].action <= ACTION_PLAYER_DOUBLE_DRIBBLE && sprite[p].disabled == 0) {
                dist = FindDistance(sprite[p].targetx, sprite[p].targety, coord_x, coord_y);
                if (dist <= distance) {
                    distance = dist;
                    found = p;
                }
            }
        }
    }

    return found;
}

/*
================
FindFurthestToPoint

The player whose place in the formation is furthest from a point, chosen among the same as in FindNearestToPoint
================
*/
short FindFurthestToPoint(short coord_x, short coord_y, short void_player)
{
    short distance;
    short player;
    short found;
    short p;       // our name
    short dist;    // our name

    found = 0;
    distance = 0;

    for (player = 1; player < 11; player++) {
        p = position_swap_table[team][player];
        if (p != void_player) {
            if (sprite[p].action <= ACTION_PLAYER_DOUBLE_DRIBBLE && sprite[p].disabled == 0) {
                dist = FindDistance(sprite[p].targetx, sprite[p].targety, coord_x, coord_y);
                if (dist > distance) {
                    distance = dist;
                    found = p;
                }
            }
        }
    }

    return found;
}

/*
================
Register_Player

Does nothing, though it is called for each player in every frame
================
*/
void Register_Player(short Player)
{
}

/*
================
AddFatigue

At the end of each minute of the match every player on the pitch may get more tired and lose pace and resilience. The more
stamina and resilience somebody has, the less often that happens.
================
*/
void AddFatigue(void)
{
    short i;
    short j;
    short player;
    EnterGameInfoT *Enter;    // our name
    short Minute;             // our name

    Enter = GetEnterInfo();
    Minute = Enter->PlayOptions.DurationMinutes * 60;

    if (game_counter % Minute == 0) {
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 11; j++) {
                player = position_swap_table[i][j];
                sprite[player].TimeOn++;
                if (rand() % 100 > sprite[player].Stamina) {
                    if (sprite[player].Tiredness < 100) {
                        sprite[player].Tiredness++;
                    }
                    if (sprite[player].Pace > 10) {
                        sprite[player].Pace--;
                    }
                    if (rand() % 100 > sprite[player].Resilience) {
                        if (sprite[player].Resilience > 10) {
                            sprite[player].Resilience--;
                        }
                    }
                }
            }
        }
    }
}

/*
================
NewTouch

Does nothing, and nobody calls it
================
*/
void NewTouch(short Player)
{
}

/*
================
CheckForKeyTackle

Always answers 0; nobody asks
================
*/
short CheckForKeyTackle(short Player)
{
    return 0;
}

/*
================
CheckForKeyInterception

Always answers 0; nobody asks
================
*/
short CheckForKeyInterception(short Player)
{
    return 0;
}

/*
================
CheckForKeyClearance

Always answers 0; nobody asks
================
*/
short CheckForKeyClearance(short Player)
{
    return 0;
}

/*
================
GetStatMutate

Always answers 0; nobody asks
================
*/
short GetStatMutate(short Player, short Stat)
{
    return 0;
}

/*
================
GetRandOf

Always answers 0; nobody asks
================
*/
short GetRandOf(short Stat, short Value)
{
    return 0;
}

/*
================
SetUpShortCorner

Does nothing, and nobody calls it
================
*/
void SetUpShortCorner(short Kicker)
{
}

/*
================
SetUpCornerDefence

Does nothing, and nobody calls it
================
*/
void SetUpCornerDefence(short DefenceTeam)
{
}

/*
================
StayOn

Always answers 0; nobody asks
================
*/
short StayOn(short Player, short Frames)
{
    return 0;
}

/*
================
SetUpNewBackHeel

Does nothing, and nobody calls it
================
*/
void SetUpNewBackHeel(short Player)
{
}

/*
================
ActivateImpetus

Does nothing, though a tackle calls it
================
*/
void ActivateImpetus(short Impetus)
{
}

/*
================
CurlIntelligence

Does nothing, and nobody calls it
================
*/
void CurlIntelligence(short Player, short Xtarget)
{
}

/*
================
FindFeedArea

Does nothing, and nobody calls it
================
*/
void FindFeedArea(short Player, short Team)
{
}

/*
================
ControlCheck

Does nothing, though a goalkeeper on the ground calls it
================
*/
void ControlCheck(short side)
{
}

/*
================
GoalCommentry

Does nothing, and nobody calls it
================
*/
void GoalCommentry(short side, short scorer)
{
}

/*
================
NearMissCommentry

Does nothing, and nobody calls it
================
*/
void NearMissCommentry(void)
{
}

/*
================
StoreGameEvent

Does nothing, and nobody calls it
================
*/
void StoreGameEvent(short Type, short Side, short Player, short Data)
{
}

/*
================
PlayBall

Sets the ball free: the match goes on
================
*/
void PlayBall(void)
{
    game_status = STATUS_GAME_IN_PROGRESS;
    ControlChange[0] = 0;
    ControlChange[1] = 0;
    game_timer = 0;
    ball_status = 0;

    find_ball_dir();
}
