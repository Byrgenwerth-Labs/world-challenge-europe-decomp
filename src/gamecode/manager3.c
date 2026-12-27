// manager3.c -- the computer as a team's manager. One function is left of it; the others are empty

#include "common.h"

short RunPositions[2][6];
short RunZones[2][6][5];
short Positions[2][6];
short Zones[2][6][5];
short TeamSize[2];

/*
================
find_player_with_ball
================
*/
void find_player_with_ball(void)
{
}

/*
================
update_defence_tactics
================
*/
void update_defence_tactics(void)
{
}

/*
================
update_attack_tactics

With the offside rule, attackers who stand beyond both the last defender and the ball run back to that line
================
*/
void update_attack_tactics(void)
{
    short i;
    short player;
    short last;

    last = last_defender[possession ^ 1];
    if (possession == which_way) {
        if (last < yball) {
            last = yball - 16;
        }
    } else {
        if (yball < last) {
            last = yball + 16;
        }
    }

    if ((game_status == 0 || game_status == 18 || game_status == 17) && offside != 0 && PracticeFlag == 0) {
        for (i = 1; i < 11; i++) {
            if (possession == which_way) {
                player = position_swap_table[possession][i];
                if (last < sprite[player].ypos) {
                    sprite[player].targety = last;
                }
            } else {
                player = position_swap_table[possession][i];
                if (sprite[player].ypos < last) {
                    sprite[player].targety = last;
                }
            }
        }
    }
}

/*
================
any_changes
================
*/
void any_changes(short team)
{
}

/*
================
find_keeper_from_within
================
*/
void find_keeper_from_within(short victims)
{
}

/*
================
computer_manager_replacement

BUG: it returns nothing, although it promises a short. Nobody calls it.
================
*/
short computer_manager_replacement(short subbers, short victim)
{
}

/*
================
ManToManMarking
================
*/
void ManToManMarking(void)
{
}

/*
================
ManagerTactics

The game still calls it, when a match starts and for each move of the players
================
*/
void ManagerTactics(void)
{
}
