// ps2cam.c -- the cameras of the match: where they stand, what they look at, and how large the picture is

#include "common.h"

static int SquareRoot0(int a);
static int rsin(int a);
static int rcos(int a);
static void ApplyUserZoom(void);
static void ApplyCameraAngles(long lang1, long lang2, long dist, Point3DT *Camera, Point3DT *Target);
static long LimitRange(long Val, long Min, long Max);
static void ReturnTargetPos(Point3DT *CamPos, short TargetType, short TargetNo);
static void FudgeTargetForTeamPanel(CurrentCameraViewT *pView);
static void CameraView_EastWing(CurrentCameraViewT *CamPtr);
static void CameraView_TeamPanel(CurrentCameraViewT *CamPtr);
static void CameraView_Penalty(CurrentCameraViewT *CamPtr);
static void CameraView_Corner(CurrentCameraViewT *CamPtr);
static void CameraView_Freekick(CurrentCameraViewT *CamPtr);
static void LimitCamView(long r, Point3DT *CamPos);

static float CamDriftSpeed = 1.0f;
static float Zoomlevel = 5.8f;
float RepZoomlevel = 5.8f;
long RepCamHeight;
CurrentCameraViewT CurrentCameraView;
int StandToScissor;
static float BackZoom;
static short CameraMode;

/*
================
SquareRoot0
================
*/
static int SquareRoot0(int a)
{
    return sqrtf(a);
}

/*
================
rsin

The sine of an angle, 4096 being the full circle and also the result for 1.
================
*/
static int rsin(int a)
{
    return sinf(a / 4096.0f * 3.1415927f * 2.0f) * 4096.0f;
}

/*
================
rcos

The cosine of an angle, 4096 being the full circle and also the result for 1.
================
*/
static int rcos(int a)
{
    return cosf(a / 4096.0f * 3.1415927f * 2.0f) * 4096.0f;
}

/*
================
SetCameraMode
================
*/
void SetCameraMode(short Mode)
{
    CameraMode = Mode;
}

/*
================
ProcessViewPoint

Moves the camera to where it belongs in this frame. The ball gets its height first, because the camera follows a sprite.
================
*/
void ProcessViewPoint(void)
{
    CurrentCameraViewT *CamPtr;

    CamPtr = &CurrentCameraView;

    sprite[35].zpos = zball;

    ChooseCameraView(CamPtr);
    ApplyCameraView(CamPtr);
}

/*
================
ApplyUserZoom

The buttons for the zoom of either pad move the lens of the view from the side.
================
*/
static void ApplyUserZoom(void)
{
    if (zoom_buttons[0] > 0 || zoom_buttons[1] > 0) {
        if (Zoomlevel < 7.0) {
            Zoomlevel += 0.05;
            BackZoom = Zoomlevel;
        }
    }

    if (zoom_buttons[0] < 0 || zoom_buttons[1] < 0) {
        if (Zoomlevel > 2.5) {
            Zoomlevel -= 0.05;
            BackZoom = Zoomlevel;
        }
    }
}

/*
================
ChooseCameraView

Finds the view for the camera's mode and places the camera with it. A replay always has the mode 0, the view from the side.
================
*/
void ChooseCameraView(CurrentCameraViewT *CamPtr)
{
    short view;
    short mode;

    if (ReplayOn) {
        mode = 0;
    } else {
        mode = CameraMode;
    }

    StandToScissor = -1;

    view = CurrentCameraView.CurrentView;

    switch (mode) {
    case 0:
    case 3:
    default:
        ApplyUserZoom();
        break;

    case 1:
        view = 100;
        break;

    case 2:
        break;

    case 4:
        view = 102;
        break;

    case 5:
        view = 103;
        break;

    case 6:
        view = 104;
        break;
    }

    switch (view) {
    case 1:
        CameraView_EastWing(CamPtr);
        break;

    case 100:
        CameraView_TeamPanel(CamPtr);
        break;

    case 102:
        CameraView_Penalty(CamPtr);
        break;

    case 103:
        CameraView_Corner(CamPtr);
        break;

    case 104:
        CameraView_Freekick(CamPtr);
        break;

    case 101:
        break;
    }
}

/*
================
ApplyCameraView

Turns the camera's place and the point that it looks at into two angles, and hands them on for the drawing.
================
*/
void ApplyCameraView(CurrentCameraViewT *CamPtr)
{
    float ang1;
    float ang2;
    float xdist;
    float ydist;
    float zdist;
    float dist;    // our name

    xdist = CamPtr->Camera.X - CamPtr->Target.X;
    ydist = CamPtr->Camera.Y - CamPtr->Target.Y;
    zdist = CamPtr->Camera.Z - CamPtr->Target.Z;

    dist = sqrtf(xdist * xdist + ydist * ydist);

    ang2 = atan2f(dist, zdist);
    ang1 = atan2f(xdist, ydist);

    ApplyViewPoint(CamPtr->Camera.X, CamPtr->Camera.Y, CamPtr->Camera.Z, ang1, ang2, CamPtr->CameraDetails.lLensWidth / 4096.0f);
}

/*
================
GetCameraControlModifier

By how many eighths of a turn the directions of the pads are turned, so that they fit the view
================
*/
int GetCameraControlModifier(void)
{
    return CurrentCameraView.ControlModifier;
}

/*
================
InitCameraView

Starts a match with the view from the side. The first picture is there at once, and from then on the camera follows slowly.
================
*/
void InitCameraView(void)
{
    CurrentCameraViewT *CamPtr;

    CamPtr = &CurrentCameraView;

    CamPtr->CameraDetails.lLensWidth = 4096;
    CamPtr->lTargetSpeed = 16;
    CamPtr->lZoomSpeed = 44;
    CamPtr->StoreView = 0;
    CamPtr->CurrentView = 1;
    CamPtr->Target.X = CENTRELINE_X;
    CamPtr->Target.Y = CENTRELINE_Y;
    CamPtr->Target.Z = 10.0f;
    CamPtr->ControlModifier = 6;
    Zoomlevel = 5.5f;
    RepZoomlevel = 5.5f;
    BackZoom = 5.5f;
    CamPtr->UserZoom = 7782;
    CamPtr->CameraDetails.ldist = 200;
    CamPtr->CameraDetails.lang1 = 1024;
    CamPtr->CameraDetails.lang2 = 1024;

    CamDriftSpeed = 1.0f;
    CamPtr->TargetType = 0;
    ChooseCameraView(CamPtr);
    CamDriftSpeed = 16.0f;

    RepCamHeight = 200;
}

/*
================
ApplyCameraAngles

Places the camera around the point that it looks at, from two angles (4096 is the full circle) and the distance. Nothing calls it.
================
*/
static void ApplyCameraAngles(long lang1, long lang2, long dist, Point3DT *Camera, Point3DT *Target)
{
    long coffsx;
    long coffsy;
    long coffsz;    // our name

    coffsx = rsin(lang1);
    coffsy = rcos(lang1);
    coffsz = 4096;

    coffsx *= rsin(lang2);
    coffsy *= rsin(lang2);
    coffsz *= rcos(lang2);

    coffsx /= 4096;
    coffsy /= 4096;
    coffsz /= 4096;

    coffsx *= dist;
    coffsy *= dist;
    coffsz *= dist;

    Camera->X = Target->X - coffsx / 4096;
    Camera->Y = Target->Y - coffsy / 4096;
    Camera->Z = Target->Z - coffsz / 4096;
}

/*
================
LimitRange
================
*/
static long LimitRange(long Val, long Min, long Max)
{
    if (Val < Min) {
        Val = Min;
    }
    if (Val > Max) {
        Val = Max;
    }
    return Val;
}

/*
================
ReturnTargetPos

The point that the camera looks at: the player with the ball, or else the sprite scroll_target. TargetType and TargetNo aren't used.
The picture moves there by a part of the way in each frame, one CamDriftSpeed-th.
================
*/
static void ReturnTargetPos(Point3DT *CamPos, short TargetType, short TargetNo)
{
    static float OldCamx = 0.0f;
    static float OldCamy = 0.0f;
    float tempx;
    float tempy;

    if (scroll_target < 0 || scroll_target > 36) {
        printf("scroll_target %d\n", scroll_target);
        exit(0);
    }

    if (ball_with_player) {
        CamPos->X = sprite[ball_with_player - 1].xpos;
        CamPos->Y = sprite[ball_with_player - 1].ypos;
        CamPos->Z = sprite[ball_with_player - 1].zpos * STEVE_Z_SCALE;
    } else if (ball_with_keeper) {
        CamPos->X = sprite[ball_with_keeper - 1].xpos;
        CamPos->Y = sprite[ball_with_keeper - 1].ypos;
        CamPos->Z = sprite[ball_with_keeper - 1].zpos * STEVE_Z_SCALE;
    } else if (scroll_target == 36) {
        CamPos->X = CENTRELINE_X;
        CamPos->Z = 0.0f;
        if (sprite[36].ypos < CENTRELINE_Y) {
            CamPos->Y = sprite[scroll_target].ypos + 56;
        } else {
            CamPos->Y = sprite[scroll_target].ypos - 56;
        }
    } else {
        CamPos->X = sprite[scroll_target].xpos;
        CamPos->Y = sprite[scroll_target].ypos;
        CamPos->Z = sprite[scroll_target].zpos * STEVE_Z_SCALE * 0.25f;
    }

    if (CamDriftSpeed <= 1.0) {
        CamDriftSpeed = 1.0f;
    }

    if (StopStevesLogic == 0) {
        tempx = CamPos->X - OldCamx;
        tempy = CamPos->Y - OldCamy;
        CamPos->X = OldCamx + tempx / CamDriftSpeed;
        CamPos->Y = OldCamy + tempy / CamDriftSpeed;
        OldCamx = CamPos->X;
        OldCamy = CamPos->Y;
    } else {
        tempx = CamPos->X - OldCamx;
        tempy = CamPos->Y - OldCamy;
        CamPos->X = OldCamx + tempx / CamDriftSpeed;
        CamPos->Y = OldCamy + tempy / CamDriftSpeed;
    }
}

/*
================
ModifyZoomDist

Gives the zoom back as it is
================
*/
long ModifyZoomDist(long CurrentZoom)
{
    return CurrentZoom;
}

/*
================
FudgeTargetForTeamPanel

While a team's panel is shown, the picture moves so that the panel hides less of it.
================
*/
static void FudgeTargetForTeamPanel(CurrentCameraViewT *pView)
{
    if (teampanel_mode != -1) {
        pView->Target.Y += 56.0f * 4096.0f / pView->CameraDetails.lLensWidth;
    }
}

/*
================
CameraView_EastWing

The view of the match: from the stand on the right, at the height of the ball's place along the pitch.
A replay has a height and a zoom of its own, RepCamHeight and RepZoomlevel. When the referee shows a card, the picture is always the same size.
================
*/
static void CameraView_EastWing(CurrentCameraViewT *CamPtr)
{
    Point3DT TargetPos;
    float ZoomDist;
    long dist;    // our name

    ReturnTargetPos(&TargetPos, CamPtr->TargetType, CamPtr->TargetNo);
    LimitCamView(100, &TargetPos);

    CamPtr->Camera.X = STADIUM_RIGHT - 44;

    CamPtr->Camera.Y = LimitRange(CamPtr->Target.Y, CENTRELINE_Y - PITCH_LENGTH * 0.8, CENTRELINE_Y + PITCH_LENGTH * 0.8);

    if (RepCamHeight < 50) {
        RepCamHeight = 50;
    }
    if (RepCamHeight > 1000) {
        RepCamHeight = 1000;
    }
    if (RepZoomlevel > 11.0) {
        RepZoomlevel = 11.0f;
    }
    if (RepZoomlevel < 3.0) {
        RepZoomlevel = 3.0f;
    }

    if (ReplayOn) {
        CamPtr->Camera.Z = RepCamHeight;
    } else {
        CamPtr->Camera.Z = 537.6f;
    }

    dist = (CamPtr->Camera.X - TargetPos.X) * (CamPtr->Camera.X - TargetPos.X) + (CamPtr->Camera.Y - TargetPos.Y) * (CamPtr->Camera.Y - TargetPos.Y);
    CamPtr->CameraDetails.ldist = SquareRoot0(dist + (TargetPos.Z - CamPtr->Camera.Z) * (TargetPos.Z - CamPtr->Camera.Z));
    CamPtr->Target = TargetPos;

    if (ReplayOn) {
        ZoomDist = RepZoomlevel * 1200.0f / 2000.0f;
    } else {
        ZoomDist = CamPtr->CameraDetails.ldist * Zoomlevel / 2000.0f;
    }

    if (referee_action == EXTRA_REFEREE_IS_YELLOW || referee_action == EXTRA_REFEREE_IS_RED) {
        ZoomDist = 5.0f;
    }

    CamPtr->CameraDetails.lLensWidth = ZoomDist * 4096.0f;

    FudgeTargetForTeamPanel(CamPtr);

    StandToScissor = 3;

    CamPtr->ControlModifier = 6;
}

/*
================
CameraView_TeamPanel

The view with the panels of the teams, low and close to the players
================
*/
static void CameraView_TeamPanel(CurrentCameraViewT *CamPtr)
{
    Point3DT TargetPos;

    ReturnTargetPos(&TargetPos, CamPtr->TargetType, CamPtr->TargetNo);
    LimitCamView(0, &TargetPos);

    TargetPos.Y += 35.0f;
    TargetPos.Z = 15.0f;

    CamPtr->Target = TargetPos;

    CamPtr->Camera.X = TargetPos.X + 284.0f;
    CamPtr->Camera.Y = TargetPos.Y;
    CamPtr->Camera.Z = 50.0f;

    CamPtr->CameraDetails.lLensWidth = 6553;

    CamPtr->ControlModifier = 6;
}

/*
================
CameraView_Penalty

The view of a penalty: from behind the player who takes it, over the penalty spot. The pad's up is the way to the goal.
================
*/
static void CameraView_Penalty(CurrentCameraViewT *CamPtr)
{
    Point3DT TargetPos;
    int yoffs;

    ReturnTargetPos(&TargetPos, CamPtr->TargetType, CamPtr->TargetNo);
    LimitCamView(0, &TargetPos);

    if (TargetPos.Y > CENTRELINE_Y) {
        TargetPos.X = CENTRELINE_X;
        TargetPos.Y = PENALTY_SPOT_BOTTOM;
        TargetPos.Z = 30.0f;

        CamPtr->ControlModifier = 4;

        yoffs = -1;
    } else {
        TargetPos.X = CENTRELINE_X;
        TargetPos.Y = PENALTY_SPOT_TOP;
        TargetPos.Z = 30.0f;

        yoffs = 1;

        CamPtr->ControlModifier = 0;
    }

    CamPtr->Target = TargetPos;

    CamPtr->Camera.X = TargetPos.X;
    CamPtr->Camera.Y = TargetPos.Y + yoffs * 248;
    CamPtr->Camera.Z = TargetPos.Z + 106.0f + 33.0f;

    CamPtr->CameraDetails.lLensWidth = 6553;
}

/*
================
CameraView_Corner

The view of a corner: from the side, over the penalty area. For a corner from the far side the camera stands over the middle of the pitch.
================
*/
static void CameraView_Corner(CurrentCameraViewT *CamPtr)
{
    Point3DT TargetPos;
    int fudge;

    ReturnTargetPos(&TargetPos, CamPtr->TargetType, CamPtr->TargetNo);
    LimitCamView(0, &TargetPos);

    if (TargetPos.Y > CENTRELINE_Y) {
        TargetPos.Y = GOALLINE_BOTTOM - YARD_SCALE * 5;
    } else {
        TargetPos.Y = GOALLINE_TOP + YARD_SCALE * 5;
    }
    if (TargetPos.X > CENTRELINE_X) {
        TargetPos.X = TOUCHLINE_RIGHT - YARD_SCALE * 5;
        fudge = -1;
    } else {
        TargetPos.X = TOUCHLINE_LEFT + YARD_SCALE * 40;
        fudge = -4;
    }

    TargetPos.Z = 30.0f;

    CamPtr->Target = TargetPos;

    CamPtr->Camera.X = TargetPos.X + 248.0f;
    CamPtr->Camera.Y = TargetPos.Y;
    CamPtr->Camera.Z = fudge + 136.0f;

    CamPtr->CameraDetails.lLensWidth = 5324;

    CamPtr->ControlModifier = 6;
}

/*
================
CameraView_Freekick

The view of a free kick: from behind the ball, in line with the goal that is nearer. ControlModifier turns the pad's directions with the camera.
================
*/
static void CameraView_Freekick(CurrentCameraViewT *CamPtr)
{
    Point3DT TargetPos;
    Point3DT goal;
    float angle;

    ReturnTargetPos(&TargetPos, CamPtr->TargetType, CamPtr->TargetNo);
    LimitCamView(0, &TargetPos);

    if (TargetPos.Y > CENTRELINE_Y) {
        goal.X = CENTRELINE_X;
        goal.Y = GOALLINE_BOTTOM + 10;
        goal.Z = 0.0f;
    } else {
        goal.X = CENTRELINE_X;
        goal.Y = GOALLINE_TOP - 10;
        goal.Z = 0.0f;
    }

    angle = atan2(TargetPos.X - goal.X, TargetPos.Y - goal.Y);

    CamPtr->Target = TargetPos;

    CamPtr->Camera.X = TargetPos.X + sin(angle) * 320.0;
    CamPtr->Camera.Y = TargetPos.Y + cos(angle) * 320.0;
    CamPtr->Camera.Z = TargetPos.Z + 142.0f;

    CamPtr->CameraDetails.lLensWidth = 5324;

    CamPtr->ControlModifier = floor(-(angle * 8.0f / (2 * 3.1415927f)) + 0.5);
}

/*
================
LimitCamView

Keeps the point that the camera looks at within the pitch, at least r away from its lines
================
*/
static void LimitCamView(long r, Point3DT *CamPos)
{
    CamPos->X = LimitRange(CamPos->X, TOUCHLINE_LEFT + r, PITCH_WIDTH + TOUCHLINE_LEFT - r);
    CamPos->Y = LimitRange(CamPos->Y, GOALLINE_TOP + r, PITCH_LENGTH + GOALLINE_TOP - r);
    CamPos->Z = LimitRange(CamPos->Z, 0, 3200);
}
