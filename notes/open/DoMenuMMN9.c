// DoMenuMMN9 (menus/m_mn9.c, 1740 bytes): 35 of 435 instructions differ, only by the layout of the loop's two conditions

/*
OPEN: everything agrees but the loop. The original (0x175D64 to 0x175D84, 0x1760C0 to
0x1760D8) enters the loop behind the test of BackScreen (`b 0x175D84` on line 224), tests BackScreen at the top of the loop (`beq` out of it, line 224) and only Quit at its end (`bne` back, line
338, the closing brace). Ours tests both at the end. The records have a block that begins with the test of BackScreen and ends with the loop.
Tried: while (Quit != 1) with `if (BackScreen == 1) { break; }` or a goto in front of the body (35, the same code), both orders (27), `== 0` for one or both (23 to 40), do ... while (Quit != 1)
with a break at the top (67), for (;;) (78), `if (BackScreen != 1) { ... } else { break; }` (67; then the addresses of the locals aren't kept in the frame as in the original), & for && (27),
while (BackScreen != 1) with `if (Quit == 1) { break; }`, a continue or a goto at the end (82).
*/
/*
================
DoMenuMMN9

Runs the controller selection screen, showing the two teams, both pads and their vibration state until the player confirms or goes back. Leaves the
next menu in MenuOption and returns 0.
================
*/
short DoMenuMMN9(void)
{
    short MouseX, MouseY;
    long Buttons;
    int port1;
    int port2;
    short i;

    DoBackground(B_Control_Select);

    ImAnimating = 0;
    GetEnterInfo();
    for (i = 0; i < 2; i++) {
        Controls[0].Icon = I_BlankIcon;    // BUG: clears slot 0 twice instead of Controls[i].Icon
        Controls[i].x = 320;
        Controls[i].Movement = 0;
    }

    InitControllerConnectionCheck();
    DelayFirstDraw(25);

    Var1[0] = 506;
    if (Vibration[0] == 1) {
        Var2[0] = I_TOP1;
    } else {
        Var2[0] = I_TOP2;
    }
    if (Vibration[1] == 1) {
        Var2[1] = I_BOT1;
    } else {
        Var2[1] = I_BOT2;
    }

    if (CompetitionFlag != COMPETITION_PRACTICE) {
        if (KOTeam[0] < 204) {
            DoGraphic(2, 66, I_LFLAG0000 + KOTeam[0], ALIGN_TOPLEFT);
        } else {
            DoGraphic(2, 66, I_ANCOLEFTFLAG, ALIGN_TOPLEFT);
        }
        if (KOTeam[1] < 204) {
            DoGraphic(322, 66, I_RFLAG0000 + KOTeam[1], ALIGN_TOPLEFT);
        } else {
            DoGraphic(322, 66, I_ANCORITEFLAG, ALIGN_TOPLEFT);
        }
    } else {
        DoGraphic(2, 66, I_ANCOLEFTFLAG, ALIGN_TOPLEFT);
        DoGraphic(322, 66, I_ANCORITEFLAG, ALIGN_TOPLEFT);
    }

    DoFont(3);
    DoColour(1, FCOL_White);
    DoTextAddr(179, 234, KOTeamBuffer[0].Name, ALIGN_CENTRE);
    DoTextAddr(461, 234, KOTeamBuffer[1].Name, ALIGN_CENTRE);
    DoFont(2);

    DoGraphic(60, 449, I_NTriangle, ALIGN_TOP);
    DoGraphic(580, 449, I_NCircle, ALIGN_TOP);

    DoFont(3);
    DoText(320, 13, 1428, ALIGN_CENTRE);
    DoFont(2);
    DoColour(1, FCOL_White);

    BGComplete();
    FinishedDrawing();

    DoGraphic(238, 449, I_NSquare, ALIGN_TOPLEFT);
    DoText(286, 470, Var1[0], ALIGN_LEFT);
    FinishedDrawing();

    Quit = 0;
    BackScreen = 0;
    while (Quit != 1 && BackScreen != 1) {
        UpdateScreen();

        DoMouse(&MouseX, &MouseY, &Buttons);
        Buttons = DoAllMouseButtons();
        ControllerConnectionCheck(&port1, &port2);

        Var1[0] = 506;
        if (Vibration[0] == 1) {
            Var2[0] = I_TOP1;
        } else {
            Var2[0] = I_TOP2;
        }
        if (Vibration[1] == 1) {
            Var2[1] = I_BOT1;
        } else {
            Var2[1] = I_BOT2;
        }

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

        CheckHS(MouseX, MouseY, Buttons);
        GetControllerMovement();

        for (i = 0; i < 2; i++) {
            if (Controls[i].Movement == 2) {
                Controls[i].x += 14;
                if (Controls[i].x >= Controls[i].Destination) {
                    ImAnimating = 0;
                    Controls[i].x = Controls[i].Destination;
                    Controls[i].Movement = 0;
                    if (Controls[i].Destination == 320) {
                        Controls[i].Icon = I_Joystick;
                        Controls[i].Device = 0;
                    }
                }
            } else if (Controls[i].Movement == 1) {
                Controls[i].x -= 14;
                if (Controls[i].x <= Controls[i].Destination) {
                    ImAnimating = 0;
                    Controls[i].x = Controls[i].Destination;
                    Controls[i].Movement = 0;
                    if (Controls[i].Destination == 320) {
                        Controls[i].Icon = I_Joystick;
                        Controls[i].Device = 0;
                    }
                }
            }
        }

        DoBGRestore(0, 0, 640, 480, ALIGN_TOPLEFT);

        for (i = 0; i < 2; i++) {
            DoGraphic(Controls[i].x, 296 + i * 70, Controls[i].Icon, ALIGN_CENTRE);
            if ((Controls[0].x == 160 || Controls[0].x == 480) && Actuators[0] == 1) {
                DoGraphic(320, 293, Var2[0], ALIGN_CENTRE);
            }
            if ((Controls[1].x == 160 || Controls[1].x == 480) && Actuators[1] == 1) {
                DoGraphic(320, 363, Var2[1], ALIGN_CENTRE);
            }
        }

        DoColour(1, FCOL_Black);
        DoGraphic(238, 449, I_NSquare, ALIGN_TOPLEFT);
        DoText(286, 470, Var1[0], ALIGN_LEFT);
        DoColour(1, FCOL_White);
        FinishedDrawing();
    }

    if (Quit == 1) {
        GotoMatch();
    } else if (BackScreen == 1) {
        if (CompetitionFlag == COMPETITION_PRACTICE) {
            MenuOption = MENU_M_MN21;
        } else {
            MenuOption = MENU_A_MN4;
        }
    }

    return 0;
}
