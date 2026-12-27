// ps2input.c -- controller input, vibration and the pop-up menu during a match

#include "common.h"

static void GetMissingControllersMessage(int port1, int port2);
static short NewJoy(short Control);

static short ShockingOnOff[] = { 1, 1 };
short leftright;
short updown;
MenuStatusT MenuStatus;
short InputType[2];
short joystickold[2];
int ReplayJoyNo;
short joy[2];

/*
================
ReturnShocking

Returns the saved vibration setting. Zero lets Shocking apply this side's effects and 1 ends the update.
================
*/
short ReturnShocking(short plr)
{
    return ShockingOnOff[plr];
}

/*
================
SetShocking

Saves the pad's vibration setting from the controller menu. Any nonzero value counts as 1.
================
*/
void SetShocking(short state, short plr)
{
    if (state) {
        ShockingOnOff[plr] = 1;
    } else {
        ShockingOnOff[plr] = 0;
    }
}

/*
================
ProcessInput

Reads both pads and adjusts the directions for the camera view. joystickold keeps the directions before the adjustment.
When the computer plays both sides, either pad can still open the match menu.
================
*/
void ProcessInput(short tempcam)
{
    int i;

    PadRead();

    if (!GamePausedFlag) {
        for (i = 0; i < 2; i++) {
            DoInput(i);
        }
    }

    if (InputType[0] == 0 && InputType[1] == 0) {
        DoJoystick(0, 0);
        DoJoystick(1, 1);
    }

    for (i = 0; i < 2; i++) {
        joystickold[i] = joystick[i];
        if (joystick[i] != -1) {
            joystick[i] = (joystick[i] + GetCameraControlModifier()) % 8;
        }
    }
}

/*
================
DoJoystick

Uses the last reading of pad JoyNo for side Control. Start toggles the match menu and the shoulder buttons move the replay camera.
Button presses add to the flags that DoInput clears for each new reading.
================
*/
void DoJoystick(short Control, short JoyNo)
{
    short ResetDebounce;
    static short Debounce[2];
    u_int paddatan;
    static short GetDir[3][3] = {
        { 7,  0, 1 },
        { 6, -1, 2 },
        { 5,  4, 3 }
    };

    if (JoyNo >= 2) {
        joystick[Control] = -1;
        return;
    }

    if (JoyNo == 0) {
        paddatan = paddata;
    } else {
        paddatan = paddata2;
    }

    joymode[Control] = 0;

    if (paddatan & SCE_PADLleft) {
        leftright = 0;
    } else if (paddatan & SCE_PADLright) {
        leftright = 2;
    } else {
        leftright = 1;
    }

    if (paddatan & SCE_PADLup) {
        updown = 0;
    } else if (paddatan & SCE_PADLdown) {
        updown = 2;
    } else {
        updown = 1;
    }

    joy[Control] = GetDir[updown][leftright];
    joystickold[Control] = joy[Control];
    joystick[Control] = joy[Control];

    if (paddatan & SCE_PADRdown) {
        fire_button[Control] |= 1;
    }
    if (paddatan & SCE_PADRright) {
        fire_button[Control] |= 2;
    }
    if (paddatan & SCE_PADRleft) {
        fire_button[Control] |= 4;
    }
    if (paddatan & SCE_PADRup) {
        fire_button[Control] |= 8;
    }

    if (paddatan & (SCE_PADL1 | SCE_PADR1)) {
        if (game_status == STATUS_GAME_IN_PROGRESS) {
            controlled_player[Control] = closestplayer[Control];
        }
    }

    // Start, Select and the menu share one counter per side.
    ResetDebounce = 1;
    if (paddatan & SCE_PADstart) {
        if (ReplayOn) {
            StopReplay = 1;
        }

        ResetDebounce = 0;
        Debounce[Control]++;
        if (Debounce[Control] == 1) {
            MenuStatus.MenuActive = 1 - MenuStatus.MenuActive;
            MenuStatus.SpinSpeed = 0.0001f;
            MenuStatus.SpinAng = 0.0f;
            MenuStatus.SpinStatus = 1;
            MenuStatus.Items = 6;
            MenuStatus.Selected = 4;
        }
    }

    if (paddatan & SCE_PADselect) {
        ResetDebounce = 0;
        Debounce[Control]++;
        if (Debounce[Control] == 1) {
            if (InputType[Control]) {
                sub_buttons[Control] |= 1;
            }
        }
    }

    if (MenuStatus.MenuActive) {
        if (NewJoy(Control) == 7 || NewJoy(Control) == 0 || NewJoy(Control) == 1) {
            ResetDebounce = 0;
            Debounce[Control]++;
            if (Debounce[Control] == 1 || Debounce[Control] % 30 == 0) {
                MenuStatus.Selected--;
                if (MenuStatus.Selected < 0) {
                    MenuStatus.Selected = MenuStatus.Items - 1;
                }
            }
        }

        if (NewJoy(Control) == 5 || NewJoy(Control) == 4 || NewJoy(Control) == 3) {
            ResetDebounce = 0;
            Debounce[Control]++;
            if (Debounce[Control] == 1 || Debounce[Control] % 30 == 0) {
                MenuStatus.Selected++;
                if (MenuStatus.Selected > MenuStatus.Items - 1) {
                    MenuStatus.Selected = 0;
                }
            }
        }

        // Cross must be the only face button pressed to choose an item.
        if (fire_button[Control] == 1) {
            if (MenuStatus.YesNo == 2) {    // Hidden score menu
                ResetDebounce = 0;
                Debounce[Control]++;
                if (Debounce[Control] == 1) {
                    switch (MenuStatus.Selected) {
                    case 0:
                        gamegoals[0] = 0;
                        gamegoals[1] = 0;
                        IngameSFX(33, -1);
                        break;
                    case 1:
                        gamegoals[0] = 2;
                        gamegoals[1] = 0;
                        IngameSFX(33, -1);
                        break;
                    case 2:
                        gamegoals[0] = 0;
                        gamegoals[1] = 2;
                        IngameSFX(33, -1);
                        break;
                    case 3:
                        InitPopUpMenu();
                        MenuStatus.quit = 3;
                        break;
                    }
                }
            } else if (MenuStatus.YesNo == 1) {    // Confirmation before leaving the match
                ResetDebounce = 0;
                Debounce[Control]++;
                if (Debounce[Control] == 1) {
                    switch (MenuStatus.Selected) {
                    case 0:
                        MenuStatus.quit = 1;
                        break;
                    case 1:
                        MenuStatus.quit = 2;
                        break;
                    }
                }
            } else {
                MenuStatus.quit = 0;
                switch (MenuStatus.Selected) {
                case 0:
                    MenuStatus.MenuActive = 0;
                    if (ReplayOn) {
                        StopReplay = 1;
                    } else {
                        ReplayFrame = 0;
                        StartReplay = 1;
                        ReplayJoyNo = JoyNo;
                    }
                    break;
                case 1:
                    if (CurrentCameraView.CurrentView > 4) {
                        CurrentCameraView.CurrentView = 0;
                    }
                    if (fire_button[Control]) {
                        zoom_buttons[Control]--;
                    }
                    break;
                case 2:
                    if (CurrentCameraView.CurrentView < 0) {
                        CurrentCameraView.CurrentView = 3;
                    }
                    if (fire_button[Control]) {
                        zoom_buttons[Control]++;
                    }
                    break;
                case 3:
                    ResetDebounce = 0;
                    Debounce[Control]++;
                    if (Debounce[Control] == 1 || Debounce[Control] % 30 == 0) {
                        EnableScanner = 1 - EnableScanner;
                    }
                    break;
                case 4:
                    MenuStatus.quit = 3;
                    break;
                case 5:
                    MenuStatus.YesNo = 1;
                    MenuStatus.Selected = 0;
                    MenuStatus.Items = 2;
                    Debounce[Control]++;
                    ResetDebounce = 0;
                    break;
                }
            }
        }
    }

    if (ReplayOn) {
        if (paddatan & SCE_PADL1) {
            RepCamHeight -= 5;
        }
        if (paddatan & SCE_PADR1) {
            RepCamHeight += 5;
        }

        if (paddatan & SCE_PADL2) {
            RepZoomlevel -= 0.05;
        }
        if (paddatan & SCE_PADR2) {
            RepZoomlevel += 0.05;
        }
    }

    if (MissingControllers) {
        StopStevesLogic = 1;
    } else {
        StopStevesLogic = MenuStatus.MenuActive;
    }

    if (ResetDebounce) {
        Debounce[Control] = 0;
    }

    // Carry out a pending choice once the face buttons on this pad are up.
    if (!fire_button[Control]) {
        switch (MenuStatus.quit) {
        case 1:
            MenuStatus.quit = 0;
            MenuStatus.MenuActive = 0;
            MenuStatus.YesNo = 0;
            MenuStatus.Items = 6;
            break;
        case 2:
            MenuStatus.quit = 0;
            match_portion = 5;
            exit_game = 1;
            MenuStatus.MenuActive = 0;
            MenuStatus.YesNo = 0;
            MenuStatus.Items = 6;
            break;
        case 3:
            MenuStatus.quit = 0;
            MenuStatus.MenuActive = 0;
            break;
        }
    }

    // Both pads contribute to the same button sequence for the hidden score menu.
    {
        static u_int Combo[8] = {
            SCE_PADL1, SCE_PADL2, SCE_PADR1, SCE_PADR2,
            SCE_PADRleft, SCE_PADRleft, SCE_PADRup, SCE_PADRleft
        };
        static short PressedCount = 0;
        static u_int lastpress;

        if (paddatan) {
            if (paddatan != lastpress) {
                if (paddatan & Combo[PressedCount]) {
                    PressedCount++;
                    printf("%d\n", PressedCount);

                    if (PressedCount == 8) {
                        printf("******************\n");
                        printf("** HACK ENABLED **\n");
                        printf("******************\n");
                        PressedCount = 0;

                        MenuStatus.MenuActive = 1 - MenuStatus.MenuActive;
                        MenuStatus.SpinSpeed = 0.0001f;
                        MenuStatus.SpinAng = 0.0f;
                        MenuStatus.SpinStatus = 1;
                        MenuStatus.Items = 4;
                        MenuStatus.Selected = 0;
                        MenuStatus.YesNo = 2;
                    }
                } else {
                    PressedCount = 0;
                }
                lastpress = paddatan;
            }
        } else {
            lastpress = 0;
        }
    }
}

/*
================
DoInput

Reads the pad assigned to this side or leaves the controls at rest if the computer plays it
================
*/
void DoInput(short Control)
{
    joystick[Control] = -1;
    joymode[Control] = 0;
    fire_button[Control] = 0;
    sub_buttons[Control] = 0;
    zoom_buttons[Control] = 0;

    switch (InputType[Control]) {
    default:
        printf("I don't like the look of this InputType [%d] = %d.\n", Control, InputType[Control]);
        break;
    case 0:
        break;
    case 256:
        DoJoystick(Control, 0);
        break;
    case 257:
        DoJoystick(Control, 1);
        break;
    }
}

/*
================
GetMissingControllersMessage

Prepares the same warning for the bottom panel whether one pad or both are missing
================
*/
static void GetMissingControllersMessage(int port1, int port2)
{
    strcpy(PM2001BottomPanelStr, GetTextAddr(2018));
}

/*
================
WatchGameControllerChecking

Stops play and shows a warning until every pad assigned to a team is connected.
Updates vibration even while the warning is on screen.
================
*/
void WatchGameControllerChecking(void)
{
    int port1;
    int port2;
    int i;

    ControllerConnectionCheck(&port1, &port2);

    // An empty port counts as connected if neither team uses it.
    for (i = 0; i < 2; i++) {
        if (InputType[i] == 256) {
            break;
        }
    }
    if (i >= 2) {
        port1 = 1;
    }

    for (i = 0; i < 2; i++) {
        if (InputType[i] == 257) {
            break;
        }
    }
    if (i >= 2) {
        port2 = 1;
    }

    if (!port1 || !port2) {
        PM2001BottomPanelActive = StopStevesLogic = MissingControllers = 1;
        GetMissingControllersMessage(port1, port2);
    } else if (MissingControllers) {
        PM2001BottomPanelActive = StopStevesLogic = MissingControllers = 0;
        GetMissingControllersMessage(port1, port2);
    }

    Shocking();
}

/*
================
JoyStuff

Asks the toss menu to redraw the choice of ends when the winner changes direction to up or down.
Any face button on the winner's pad takes the players to kick-off. Otherwise the caller's menu result stands.
================
*/
short JoyStuff(short ret)
{
    static short last;

    if (MenuOption == MENU_A_MN3) {
        ProcessInput(0);
        if (InputType[Toss] == 0) {
            return ret;
        }

        ProcessInput(0);
        if (fire_button[Toss]) {
            MenuOption = MENU_KICKOFF;
            return MENU_EXIT;
        }
        if (joystick[Toss] == 0 && last != joystick[Toss]) {
            last = joystick[Toss];
            return MENU_REDRAW;
        }
        if (joystick[Toss] == 4 && last != joystick[Toss]) {
            last = joystick[Toss];
            return MENU_REDRAW;
        }

        last = joystick[Toss];
    }
    return ret;
}

/*
================
Shocking

Clears both pads' motor settings and applies vibration in team order.
If the first team has a pad and its setting is 1, both pads stay still.
================
*/
void Shocking(void)
{
    int i;
    int pad;

    large_left_motor[0] = 0;
    large_left_motor[1] = 0;
    small_right_motor[0] = 0;
    small_right_motor[1] = 0;

    for (i = 0; i < 2; i++) {
        if (InputType[i] == 256) {
            pad = 0;
        } else if (InputType[i] == 257) {
            pad = 1;
        } else {
            continue;
        }

        // The menu saves the setting by pad, but the match looks it up by side.
        if (ReturnShocking(i)) {
            return;
        }

        if (ShockValue[i].Timer[0]) {
            large_left_motor[pad] = ShockValue[i].Value[0];
        }
        if (ShockValue[i].Timer[1]) {
            small_right_motor[pad] = 1;
        }
    }
}

/*
================
NewJoy

Gives the pop-up menu one of eight directions, numbered clockwise from 0 for up.
The D-pad gives -1 at rest. In 256-step mode each group of 32 steps counts as one direction.
================
*/
static short NewJoy(short Control)
{
    if (joymode[Control]) {
        return joy[Control] / 32;
    }
    return joy[Control];
}

/*
================
InitPopUpMenu

Closes the pop-up menu, cancels any pending quit and restores the six match options
================
*/
void InitPopUpMenu(void)
{
    MenuStatus.quit = 0;
    MenuStatus.Selected = 0;
    MenuStatus.MenuActive = 0;
    MenuStatus.YesNo = 0;
    MenuStatus.Items = 6;
}
