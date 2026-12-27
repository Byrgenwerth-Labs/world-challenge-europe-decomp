// ps2ware.c -- what goes on around the players in a match: the crowd's pictures, the goal nets, the time and the bar with news at the bottom

#include "common.h"

short EnableFastPlay = 0;
short EnableScanner = 0;
short EnablePlayerNames = 0;
short NumberToggle = 0;
short EnableHiLightGoals = 0;
short EnableHiLightAttempts = 0;
short MiniScannerSize = 0;
short PM2001BottomPanelCameraView = -1;
short CrowdFrame = 0;
short PM2001BottomPanelActive;
char PM2001BottomPanelStr[256];
long PM2001BottomPanelTimer;
short AnimateCrowd;
short GamePausedFlag;

/*
================
ProcessGameLogic

Hides the bottom info bar when its time is up, advances the crowd animation when active, and steps the goal net wobble
================
*/
void ProcessGameLogic(void)
{
    static short CrowdFrameTimer = 0;
    static short CrowdFrameAnim[7] = { 1, 2, 3, 4, 5, 6, 7 };

    if (PM2001BottomPanelActive != 0 && PM2001BottomPanelTimer + 232 < InterruptCounter) {
        PM2001BottomPanelActive = 0;
        PM2001BottomPanelCameraView = -1;
    }

    if (AnimateCrowd != 0) {
        CrowdFrameTimer = (CrowdFrameTimer + 1) % 42;

        if (CrowdFrameTimer % 6 == 0) {
            CrowdFrame = CrowdFrameAnim[CrowdFrameTimer / 6];
        }
    } else {
        CrowdFrame = 0;
    }
    if (NetWobble.Damping < 0.01) {
        NetWobble.Damping = 0.0f;
        NetWobble.Angle = 0.0f;
    }

    NetWobble.Damping *= 0.99;
    NetWobble.Angle += 0.15707964f;
    if (NetWobble.Angle > 3.1415927f) {
        NetWobble.Angle -= 6.2831855f;
    }
}

/*
================
FirstInitGameEnvironment

Sets up the match renderer, sound effects, skid marks, scanner and controller checks when a match starts
================
*/
void FirstInitGameEnvironment(void)
{
    InitWatch();
    ClearPollFunctions();
    ReinitWatch(1);
    LoadInGameSFX();
    StopStevesLogic = 0;
    InitSkidMarksList();
    AnimateCrowd = 0;
    EnableScanner = 1;
    InitControllerConnectionCheck();
    InitCrowdSFX();
}

/*
================
LastDestroyGameEnvironment

Tears down the match renderer, crowd sound and replay buffer when a match ends, and restores the menu system if it is not running
================
*/
void LastDestroyGameEnvironment(void)
{
    StopCrowdSFX();
    UninitWatch();
    DestroyReplay();

    if (MenuSystemOperational == 0) {
        InitSetOfMenus();
    }
}

/*
================
UpdateMatchDisplay

Draws one frame of the match
================
*/
void UpdateMatchDisplay(void)
{
    UpdateWatchDisplay();
}

/*
================
PS2PaletteAdjustment16

Swaps entries 8 to 15 with 16 to 23 in each of n 32-colour blocks of a 16-bit palette for the PS2's CLUT layout
================
*/
void PS2PaletteAdjustment16(short *pal, int n)
{
    int j;
    short temp[8];

    for (j = 0; j < n; j++) {
        memcpy(temp, &pal[j * 32 + 8], sizeof(temp));
        memcpy(&pal[j * 32 + 8], &pal[j * 32 + 16], sizeof(temp));
        memcpy(&pal[j * 32 + 16], temp, sizeof(temp));
    }
}

/*
================
PS2PaletteAdjustment32

Swaps entries 8 to 15 with 16 to 23 in each 32-colour block of a 256-colour 32-bit palette for the PS2's CLUT layout
================
*/
void PS2PaletteAdjustment32(uint32 *tru_pal)
{
    int j;
    uint32 temp[8];

    for (j = 0; j < 8; j++) {
        memcpy(temp, &tru_pal[j * 32 + 8], sizeof(temp));
        memcpy(&tru_pal[j * 32 + 8], &tru_pal[j * 32 + 16], sizeof(temp));
        memcpy(&tru_pal[j * 32 + 16], temp, sizeof(temp));
    }
}

/*
================
TheDayTheEarthDidntStandStill

Turns the animated stadium crowd on or off
================
*/
void TheDayTheEarthDidntStandStill(short Flag)
{
    AnimateCrowd = Flag;
}

/*
================
InfoBarCameraView

Shows the bottom info bar for the chosen camera view and starts its timer
================
*/
void InfoBarCameraView(short CurrentView)
{
    PM2001BottomPanelCameraView = CurrentView;
    PM2001BottomPanelActive = 1;
    PM2001BottomPanelTimer = InterruptCounter;
}

// The parts of a match in minutes: two halves and two of extra time
static short Period_Length[] = { 45, 45, 15, 15 };

static short Period_Start[] = { 0, 45, 90, 105 };

/*
================
GetTimeText

Formats the match clock into Text as minutes and seconds (0:00 during a penalty shootout) and returns Text
================
*/
char *GetTimeText(char *Text)
{
    long time;

    if (match_portion != 4) {
        time = clock_counter * Period_Length[match_portion] * 60 / clock_max;
        time += Period_Start[match_portion] * 60;
        sprintf(Text, "%3d:%02d", time / 60, time % 60);
        return Text;
    }

    sprintf(Text, "%3d:%02d", 0, 0);

    return Text;
}

/*
================
GetTimeSeconds

Returns the match clock in seconds
================
*/
int GetTimeSeconds(void)
{
    int time;

    time = clock_counter * Period_Length[match_portion] * 60 / clock_max;
    time += Period_Start[match_portion] * 60;

    return time;
}

/*
================
TriggerGoalNets

Starts a goal net wobble at full strength
================
*/
void TriggerGoalNets(void)
{
    WobbleNet(1.0f);
}

/*
================
WobbleNet

Computes the hit point and velocity of a goal net wobble from the ball's position and speed, scaled by HowMuch
================
*/
void WobbleNet(float HowMuch)
{
    float xb;
    float yb;
    float zb;
    float xvb;
    float yvb;
    float zvb;

    if (yball2 < CENTRELINE_Y) {
        xb = yball2 - GOALLINE_TOP;
        yb = zball;
        zb = CENTRELINE_X - xball2;
        xvb = (float) yvball / 700000.0;
        yvb = zvball * STEVE_Z_SCALE / 700000.0;
        zvb = (float) (-xvball) / 700000.0;
    } else {
        xb = GOALLINE_BOTTOM - yball2;
        yb = zball;
        zb = xball2 - CENTRELINE_X;
        xvb = (float) (-yvball) / 700000.0;
        yvb = zvball * STEVE_Z_SCALE / 700000.0;
        zvb = (float) xvball / 700000.0;
    }

    xb /= 0.0035f;
    yb /= 0.02f;
    zb /= ((GOALPOST_RIGHT - GOALPOST_LEFT) / 2) / 8000.0f;

    NetWobble.HitPoint[0] = xb;
    NetWobble.HitPoint[1] = yb;
    NetWobble.HitPoint[2] = zb;

    printf("NetWobble.HitPoint (%d,%d,%d)\n", (int) xb, (int) yb, (int) zb);
    printf("xvball = %d\n", xvball);
    printf("yvball = %d\n", yvball);

    printf("zvball*STEVE_Z_SCALE = %d\n", (int) (zvball * STEVE_Z_SCALE));

    NetWobble.Damping = 1.0f;
    NetWobble.Angle = 0.0f;

    NetWobble.Velocity[0] = -HowMuch * xvb;
    NetWobble.Velocity[1] = HowMuch * yvb;
    NetWobble.Velocity[2] = HowMuch * zvb;

    printf("NetWobble.Velocity*1000 (%d,%d,%d)\n", (int) (-xvb * 1000.0f), (int) (yvb * 1000.0f), (int) (zvb * 1000.0f));
}

/*
================
RemoveInfoBar

Hides the bottom info bar
================
*/
void RemoveInfoBar(void)
{
    PM2001BottomPanelActive = 0;
    PM2001BottomPanelTimer = InterruptCounter + 232;
}
