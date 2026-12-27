// panmess.c -- messages at the bottom of the match screen

#include "common.h"

/*
================
InfoBar

Shows a match event or a change of settings at the bottom of the screen.
The bar ignores new messages while it is in use.
When it is free, an unknown Type brings back the previous text.
================
*/
void InfoBar(short Type, short Val1, short Val2)
{
    EnterGameInfoT *Enter = GetEnterInfo();

    if (PM2001BottomPanelActive) {
        return;
    }

    // guess: what the negative numbers stand for. No caller uses one
    // or which of 1, 3, 11 and 12 take player names.
    switch (Type) {
    case -6:
        sprintf(PM2001BottomPanelStr, "%s", GetTextAddr(1332));
        break;

    case -5:
        if (EnableScanner) {
            sprintf(PM2001BottomPanelStr, "%s %s", GetTextAddr(1234), GetTextAddr(1240));
        } else {
            sprintf(PM2001BottomPanelStr, "%s %s", GetTextAddr(1234), GetTextAddr(1241));
        }
        break;

    case -4:
        if (EnablePlayerNames) {
            sprintf(PM2001BottomPanelStr, "%s %s", GetTextAddr(1235), GetTextAddr(1240));
        } else {
            sprintf(PM2001BottomPanelStr, "%s %s", GetTextAddr(1235), GetTextAddr(1241));
        }
        break;

    case -3:
        if (EnableFastPlay) {
            sprintf(PM2001BottomPanelStr, "%s %s", GetTextAddr(828), GetTextAddr(1240));
        } else {
            sprintf(PM2001BottomPanelStr, "%s %s", GetTextAddr(828), GetTextAddr(1241));
        }
        break;

    case -1:
        sprintf(PM2001BottomPanelStr, "%d x %d", Val1, Val2);
        break;

    case 0:    // corner
    case 1:
    case 3:
    case 4:    // booking due after a goal
    case 10:    // goal kick
    case 13:    // keeper carries the ball outside the penalty area
    case 14:    // pushing
    case 16:    // foul in a tackle or collision
        sprintf(PM2001BottomPanelStr, "%s", GetTextAddr(1640 + Type));
        break;

    case 15:    // injured player can carry on
        sprintf(PM2001BottomPanelStr, "%s %s", GetTextAddr(1655), sprite[Val1].Surname);
        break;
    case 2:    // offside
        sprintf(PM2001BottomPanelStr, "%s %s", GetTextAddr(1642), sprite[Val1].Surname);
        break;
    case 5:    // injured player must come off
        sprintf(PM2001BottomPanelStr, "%s %s", GetTextAddr(1645), sprite[Val1].Surname);
        break;
    case 6:    // yellow card
        sprintf(PM2001BottomPanelStr, "%s %s", GetTextAddr(1646), sprite[Val1].Surname);
        break;
    case 7:    // red card
        sprintf(PM2001BottomPanelStr, "%s %s", GetTextAddr(1647), sprite[Val1].Surname);
        break;

    case 8:    // goal
        sprintf(PM2001BottomPanelStr, "%s %s %d mins", GetTextAddr(1648), sprite[Val1].Surname, Val2);
        break;
    case 9:    // own goal
        sprintf(PM2001BottomPanelStr, "%s %s %d mins", GetTextAddr(1649), sprite[Val1].Surname, Val2);
        break;

    case 11:
    case 12:
        if (Val1 >= 0) {
            sprintf(PM2001BottomPanelStr, "%s : %s %s : %s", GetTextAddr(1640 + Type), sprite[Val2].Surname,
                    GetTextAddr(1641 + Type), sprite[Val1].Surname);
        } else {
            sprintf(PM2001BottomPanelStr, "%s : %s", GetTextAddr(1640 + Type), sprite[Val2].Surname);
        }
        break;

    case 17:    // change of tactics
        sprintf(PM2001BottomPanelStr, "%s %s", Enter->TeamInfo[Val2].Name,
                GameTacticBuffer[Val2][team_tactic[Val2]].Name);
        break;
    }

    PM2001BottomPanelActive = 1;
    PM2001BottomPanelTimer = InterruptCounter;
}
