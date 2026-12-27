// m_mn9.c -- the menu in which the two pads are moved to the teams, and their vibration is switched on and off

#include "common.h"

extern short PitchType;
extern short DrawRule;
extern short SetExtraTime;
short Func_Done(void);
short Func_Back(void);
static void GetControllerMovement(void);
static void UpdateScreen(void);
static void GotoMatch(void);

static short Vibration[] = { 1, 1 };    // for each pad, 1 when it shakes
HotspotsT Hotspot[] = {
    { 60, 449, 40, 44, Func_Back },
    { 580, 449, 40, 44, Func_Done }
};
short TeamsCanControl[2];
static short Quit;             // 1 when the match may begin
static short BackScreen;       // 1 when the player goes back
ControlsT Controls[2];          // the pads as the menu draws them: x is 160 at the first team, 480 at the second and 320 between them
static short ImAnimating;       // 1 while a pad moves to its new place

/*
================
Func_Done

Ends the menu, but only when a pad is at one of the teams
================
*/
short Func_Done(void)
{
    if (Controls[0].x == 160 || Controls[1].x == 160 || Controls[0].x == 480 || Controls[1].x == 480) {
        Quit = 1;
    }
    return 0;
}

/*
================
Func_Back

Goes back to the menu before
================
*/
short Func_Back(void)
{
    BackScreen = 1;
    return 0;
}

/*
================
Func_Vibration

Switches the vibration of the first pad on or off
================
*/
void Func_Vibration(void)
{
    if (Vibration[0] == 1) {
        Vibration[0] = 0;
    } else {
        Vibration[0] = 1;
    }
    SetShocking(Vibration[0], 0);
}

/*
================
Func_Vibration2

Switches the vibration of the second pad on or off
================
*/
void Func_Vibration2(void)
{
    if (Vibration[1] == 1) {
        Vibration[1] = 0;
    } else {
        Vibration[1] = 1;
    }
    SetShocking(Vibration[1], 1);
}

/*
================
Func_BallControl

The next of the three levels of ball control, for both teams. Nothing calls it.
================
*/
short Func_BallControl(void)
{
    BallControl[0]++;
    if (BallControl[0] > 2) {
        BallControl[0] = 0;
    }
    BallControl[1] = BallControl[0];
    return 0;
}

/*
================
CheckHS

Looks at the pads' buttons: triangle goes back, circle goes on, and square switches the vibration of the pad on which it is pressed, once
until it is released
================
*/
void CheckHS(short MouseX, short MouseY, long Buttons)
{
    static long Bounce = 0;
    short ok = 1;

    if (paddata & SCE_PADRup) {
        Func_Back();
    } else if (paddata & SCE_PADRleft) {
        ok = 0;
        Bounce++;
        if (Bounce == 1) {
            Func_Vibration();
        }
    } else if (paddata2 & SCE_PADRleft) {
        ok = 0;
        Bounce++;
        if (Bounce == 1) {
            Func_Vibration2();
        }
    } else if (paddata & SCE_PADRright) {
        Func_Done();
    }

    if (ok) {
        Bounce = 0;
    }
}

/*
================
GetControllerMovement

Lets a pad begin to move to the left or right when its player presses that way. Beside a team it only goes when a person may play
the team and no other pad is there. Only one pad moves at a time.
================
*/
static void GetControllerMovement(void)
{
    short Device;
    short Icon;
    short Movement;
    short Slot;
    short HasTeamAlreadyGotPlayer;
    short i;

    Movement = -1;
    Slot = -1;

    if (paddata & (SCE_PADLleft | SCE_PADLright)) {
        Device = 256;
        Slot = 0;
        Icon = I_Joystick;
    } else if (paddata2 & (SCE_PADLleft | SCE_PADLright)) {
        Device = 257;
        Slot = 1;
        Icon = I_Joystick;
    }

    if ((paddata & SCE_PADLleft) || (paddata2 & SCE_PADLleft)) {
        Movement = 1;
    } else if ((paddata & SCE_PADLright) || (paddata2 & SCE_PADLright)) {
        Movement = 2;
    }

    if (ImAnimating != 0) {
        return;
    }
    if (Movement == -1) {
        return;
    }
    if (Slot == -1) {
        return;
    }

    ImAnimating = 1;
    Controls[Slot].Icon = Icon;
    Controls[Slot].Device = Device;
    Controls[Slot].Movement = Movement;

    if (Movement == 2) {
        if (Controls[Slot].x > 319) {
            HasTeamAlreadyGotPlayer = 0;
            for (i = 0; i < 2; i++) {
                if (Controls[i].x == 480) {
                    HasTeamAlreadyGotPlayer = 1;
                }
            }
            if (HasTeamAlreadyGotPlayer == 0 && TeamsCanControl[1] != 0) {
                Controls[Slot].Destination = 480;
            } else {
                Controls[Slot].Destination = Controls[Slot].x;
            }
        } else {
            Controls[Slot].Destination = 320;
        }
    } else if (Movement == 1) {
        if (Controls[Slot].x <= 320) {
            HasTeamAlreadyGotPlayer = 0;
            for (i = 0; i < 2; i++) {
                if (Controls[i].x == 160) {
                    HasTeamAlreadyGotPlayer = 1;
                }
            }
            if (HasTeamAlreadyGotPlayer == 0 && TeamsCanControl[0] != 0) {
                Controls[Slot].Destination = 160;
            } else {
                Controls[Slot].Destination = Controls[Slot].x;
            }
        } else {
            Controls[Slot].Destination = 320;
        }
    }
}

/*
================
UpdateScreen
================
*/
static void UpdateScreen(void)
{
    M_VSync();
}

/*
================
GotoMatch

Hands the pads to the match and chooses what follows: the match itself in training, otherwise the menu with the toss
================
*/
static void GotoMatch(void)
{
    static MachineHotspotT YesOrNoPrompt[3] = {
        { 248, 296, 140, 30, 656, ALIGN_CENTRE, 0, 0 },
        { 392, 296, 140, 30, 655, ALIGN_CENTRE, 0, 0 },
        { 0, 0, 0, 0, -1, ALIGN_CENTRE, 0, 0 }
    };    // nothing reads it
    EnterGameInfoT *Info;

    Info = GetEnterInfo();
    Info->PlayOptions.HumanControl[0] = 0;
    Info->PlayOptions.HumanControl[1] = 0;

    if (Controls[0].x == 160) {
        Info->PlayOptions.HumanControl[0] = Controls[0].Device;
    } else if (Controls[1].x == 160) {
        Info->PlayOptions.HumanControl[0] = Controls[1].Device;
    } else {
        Info->PlayOptions.HumanControl[0] = 0;
    }

    if (Controls[0].x == 480) {
        Info->PlayOptions.HumanControl[1] = Controls[0].Device;
    } else if (Controls[1].x == 480) {
        Info->PlayOptions.HumanControl[1] = Controls[1].Device;
    } else {
        Info->PlayOptions.HumanControl[1] = 0;
    }

    HumanControlMethod[0] = Info->PlayOptions.HumanControl[0];
    HumanControlMethod[1] = Info->PlayOptions.HumanControl[1];

    if (CompetitionFlag == COMPETITION_PRACTICE) {
        MenuOption = MENU_MATCH;
    } else {
        MenuOption = MENU_A_MN3;
    }
}

/*
================
DelayFirstDraw

Waits for a number of pictures until the pads have answered, and enters which of them are there
================
*/
void DelayFirstDraw(short Frames)
{
    short i;
    int port1;
    int port2;

    for (i = 0; i < Frames; i++) {
        ControllerConnectionCheck(&port1, &port2);
        if (port1 == 0) {
            Controls[0].Icon = I_BlankIcon;
            Controls[0].Device = 0;
            Controls[0].x = 320;
            Controls[0].Movement = 0;
        } else {
            Controls[0].Icon = I_Joystick;
            Controls[0].Device = 256;
        }
        if (port2 == 0) {
            Controls[1].Icon = I_BlankIcon;
            Controls[1].Device = 0;
            Controls[1].x = 320;
            Controls[1].Movement = 0;
        } else {
            Controls[1].Icon = I_Joystick;
            Controls[1].Device = 257;
        }
        M_VSync();
    }
}
