// motions.c -- the players' recorded motions and how far each frame moves them on the pitch

#include "common.h"

const int MotionLengths[352] = {
    50, 34, 223, 180, 144, 58, 54, 60, 57, 56, 34, 34, 33, 30, 30, 30, 28, 28, 25, 41, 38, 54, 45, 38, 58, 56, 56,
    58, 71, 67, 59, 51, 77, 50, 55, 85, 86, 61, 87, 77, 72, 85, 90, 86, 68, 81, 64, 82, 60, 60, 86, 61, 112, 57,
    54, 69, 79, 66, 62, 60, 105, 92, 83, 64, 78, 93, 61, 103, 84, 114, 73, 75, 75, 80, 77, 62, 80, 78, 79, 57, 57,
    53, 86, 63, 171, 60, 186, 148, 191, 145, 168, 164, 76, 145, 87, 62, 88, 71, 74, 65, 79, 70, 67, 62, 48, 51, 54,
    60, 39, 39, 100, 92, 68, 67, 73, 71, 88, 57, 131, 145, 126, 120, 224, 309, 312, 168, 224, 172, 166, 139, 177,
    151, 119, 117, 140, 151, 155, 59, 59, 63, 59, 51, 54, 56, 46, 73, 93, 62, 74, 77, 103, 180, 286, 228, 288, 259,
    236, 174, 238, 419, 137, 188, 134, 76, 57, 51, 63, 66, 63, 76, 80, 61, 68, 94, 51, 55, 219, 88, 98, 89, 66, 78,
    30, 33, 31, 30, 31, 33, 30, 33, 29, 73, 72, 46, 114, 106, 68, 66, 90, 51, 46, 71, 62, 471, 211, 284, 235, 457,
    130, 164, 119, 118, 89, 96, 72, 470, 157, 130, 217, 147, 128, 237, 67, 64, 62, 62, 49, 52, 53, 53, 46, 50, 50,
    58, 55, 58, 48, 48, 51, 46, 47, 128, 113, 265, 127, 143, 347, 363, 340, 173, 204, 55, 45, 163, 255, 154, 161,
    138, 154, 169, 124, 64, 70, 94, 103, 188, 103, 109, 108, 85, 162, 189, 185, 183, 197, 197, 182, 192, 193, 173,
    149, 191, 169, 172, 171, 200, 156, 175, 188, 186, 217, 160, 189, 175, 115, 234, 106, 217, 89, 103, 98, 80, 92,
    64, 244, 248, 209, 257, 174, 178, 168, 158, 115, 196, 231, 194, 150, 175, 140, 206, 146, 149, 48, 341, 101,
    257, 196, 127, 175, 202, 213, 83, 53, 52, 129, 160, 187, 71, 92, 53, 54, 47, 69, 52, 89, 49, 49, 43, 225, 332,
    200, 195
};
OSMFrameT *MotionCaptureList[352];
static OSMFrameT *OSMMotions;

/*
================
LoadOSMMotionFiles

Loads all the motions together so MotionCaptureList points to the first frame of each one.
Further calls use the same frames until FreeOSMMotionFiles frees them.
================
*/
void LoadOSMMotionFiles(void)
{
    int File;
    long i;
    long j;

    if (!OSMMotions) {
        File = OpenFile("\\TOPTAIL.MOT;1");
        i = FileSize(File);
        AllocateMemory(&OSMMotions, i, 0xBEAC093F);
        FileRead(File, i, OSMMotions);
        CloseFile(File);

        j = 0;
        for (i = 0; i < 352; i++) {
            MotionCaptureList[i] = &OSMMotions[j];
            j += MotionLengths[i];
        }
    }
}

/*
================
FreeOSMMotionFiles

Frees the frames shared by all the motions. The pointers in MotionCaptureList are invalid until the next load.
================
*/
void FreeOSMMotionFiles(void)
{
    if (OSMMotions) {
        FreeMemory(&OSMMotions);
    }
}

/*
================
ReturnNumMotionFrames

Gives the frame count even before the motions are loaded. MotionNum must be between 0 and 351.
================
*/
int ReturnNumMotionFrames(int MotionNum)
{
    return MotionLengths[MotionNum];
}

/*
================
GetMotionTrans

Gives the step from Frame1 to the next frame in the motion's own coordinates.
The last frame repeats the first step. A frame outside the motion leaves both results unchanged.
================
*/
void GetMotionTrans(long MotionNum1, long Frame1, float *TransX, float *TransY)
{
    OSMFrameT *Motion[2];

    if (MotionNum1 < 0) {
        MotionNum1 = 0;
    }
    if (MotionNum1 > 352) {    // BUG: Motion 352 is one past the end of both tables
        return;
    }
    if (Frame1 < 0) {
        return;
    }
    if (Frame1 > MotionLengths[MotionNum1] - 1) {
        return;
    }

    if (Frame1 >= MotionLengths[MotionNum1] - 1) {
        Motion[0] = MotionCaptureList[MotionNum1];
        Motion[1] = Motion[0] + 1;
    } else {
        Motion[0] = &MotionCaptureList[MotionNum1][Frame1];
        Motion[1] = Motion[0] + 1;
    }

    *TransX = Motion[1]->RootTranslationX * 180.0 - Motion[0]->RootTranslationX * 180.0;
    *TransY = Motion[1]->RootTranslationY * 180.0 - Motion[0]->RootTranslationY * 180.0;
}

/*
================
MotionTranslation

Turns the player's step to face Dir and scales it for the pitch. The current frame must belong to a loaded motion.
The caller subtracts TransMoveX and TransMoveY from the player's position.
================
*/
void MotionTranslation(short Player, short Dir, long Scale)
{
    float TransX;
    float TransY;
    float ang;

    ang = (Dir & 0xFF) * 3.1415927f / 128.0;
    ang -= 1.5707964f;

    GetMotionTrans(sprite[Player].MotionNum, sprite[Player].MotionFrame, &TransX, &TransY);

    TransMoveX = cosf(ang) * TransX - sinf(ang) * TransY;
    TransMoveY = sinf(ang) * TransX + cosf(ang) * TransY;

    TransMoveX *= (float) Scale * 5.0;
    TransMoveY *= (float) Scale * 5.0;
}
