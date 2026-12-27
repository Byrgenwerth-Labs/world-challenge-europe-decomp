// DisplayBallLine (ko/polyman.c, 1268 bytes): 5 of 317 instructions differ. The first is at 0x12C8A8
//
// OPEN: the first word of the second GIF tag is stored two instructions later in the original, behind the load of the address of SPRDoubleBuffers.
// The records have NumLines in $s0, the register of SkipLines, here it is in $v1. Tried: NumLines set at five other places, as a copy of SkipLines,
// in two steps, and left out (all 5), in front of sceVu0MulMatrix (77). The second test of i != LastFrame is the original's (0x12CA1C, line 3256).
/*
================
DisplayBallLine

Draws a yellow trail from the start of the replay up to the frame before the one on screen.
In live play it looks back up to 100 frames and leaves out the newest one.
================
*/
static void DisplayBallLine(void)
{
    static QWdata gif_tag[2];
    static sceDmaTag dma_tag[2];
    QWdata *p_gif_tag;
    sceDmaTag *p_dma_tag;
    static sceVu0IVECTOR c01 = { 180, 180, 0, 127 };
    sceVu0FVECTOR BallFrameTranslation;
    int i;
    sceVu0FMATRIX world_screen;
    sceVu0IVECTOR BallScreen[2];
    sceVu0IVECTOR line_view;
    int LastFrame;
    int SkipLines;
    int NumLines;
    int dbs;
    int tcd;
    QWdata *bufptr;

    if (!ReplayHeader.OnceThrough) {
        return;
    }

    // CurrentFrame is the next slot to record. LastFrame is where the trail stops.
    if (ReplayOn) {
        LastFrame = (ReplayHeader.CurrentFrame + ReplayFrame) % ReplayHeader.OnceThrough;
    } else {
        LastFrame = (ReplayHeader.CurrentFrame + 400 - 1) % 400;
    }

    if (ReplayOn) {
        i = ReplayHeader.CurrentFrame % ReplayHeader.OnceThrough;
    } else if (ReplayHeader.CurrentFrame >= ReplayHeader.OnceThrough) {
        if (ReplayHeader.CurrentFrame < 100) {
            i = 0;
        } else {
            i = ReplayHeader.CurrentFrame - 100;
        }
    } else {
        i = (ReplayHeader.CurrentFrame + 400 - 100) % ReplayHeader.OnceThrough;
    }

    if (i == LastFrame) {
        return;
    }

    // Count the slots outside the trail, from LastFrame around to i.
    if (i < LastFrame) {
        SkipLines = i + 400 - LastFrame;
    } else {
        SkipLines = i - LastFrame;
    }

    sceVu0MulMatrix(world_screen, view_screen, world_view);
    BallFrameTranslation[3] = 1.0f;
    NumLines = 400 - SkipLines;

    p_gif_tag = (QWdata *) ((u_int) gif_tag | 0x20000000);
    p_dma_tag = (sceDmaTag *) ((u_int) dma_tag | 0x20000000);

    p_gif_tag[0].ul128 = 0;
    p_gif_tag[0].ui32[0] = 0x70000001;
    p_gif_tag[1].ul64[0] = SCE_GIF_SET_TAG(NumLines, 1, 1,
            SCE_GS_SET_PRIM(4, 0, 0, 0, 0, 0, 0, 0, 0), 0, 3);
    p_gif_tag[1].ul64[1] = 0x551;    // one colour and two vertices per frame

    // Each half of the scratchpad holds 170 pairs of vertices with their colours.
    for (dbs = 0; dbs < 2; dbs++) {
        *(u_long *) &p_dma_tag[dbs] = 170 * 3 | ((u_long) SPRDoubleBuffers[dbs] << 32) | 0x8000000000000000UL;
    }

    sceDmaSend(dmaGif, gif_tag);

    dbs = 0;
    tcd = 170;
    bufptr = SPRDoubleBuffers[dbs];

    BallScreen[1][0] = 0;
    BallScreen[1][1] = 0;

    while (i != LastFrame) {
        BallScreen[0][0] = BallScreen[1][0];
        BallScreen[0][1] = BallScreen[1][1];

        BallFrameTranslation[0] = (Replay[i].BallSpriteReplay.xpos - CENTRELINE_X) * 8;
        BallFrameTranslation[1] = Replay[i].BallHeight * 2.24;
        BallFrameTranslation[2] = (Replay[i].BallSpriteReplay.ypos - CENTRELINE_Y) * 8;
        sceVu0RotTransPers(BallScreen[1], world_screen, BallFrameTranslation, 0);
        sceVu0RotTransPers(line_view, world_view, BallFrameTranslation, 0);

        // A clipped pair still takes its place in the strip.
        if (line_view[2] < 1 ||
                BallScreen[1][0] < (2048 - 320) * 16 ||
                BallScreen[1][0] >= (2048 + 320) * 16 ||
                BallScreen[1][1] < (2048 - 128) * 16 ||
                BallScreen[1][1] >= (2048 + 128) * 16) {
            BallScreen[1][3] = 0x8000;
        } else {
            BallScreen[1][3] = 0;
        }

        if (i != LastFrame) {
            i = (i + 1) % 400;
        }

        bufptr++->ul128 = *(u_long128 *) c01;

        // Join the lower left to the upper right when both coordinates increase or neither does.
        if ((BallScreen[0][0] >= BallScreen[1][0]) != (BallScreen[0][1] < BallScreen[1][1])) {
            bufptr->ui32[0] = BallScreen[1][0];
            bufptr->ui32[1] = BallScreen[1][1] + 16;
            bufptr->ui32[2] = BallScreen[1][2];
            bufptr++->ui32[3] = BallScreen[1][3];
            bufptr->ui32[0] = BallScreen[1][0] + 32;
            bufptr->ui32[1] = BallScreen[1][1];
            bufptr->ui32[2] = BallScreen[1][2];
            bufptr++->ui32[3] = BallScreen[1][3];
        } else {
            bufptr->ui32[0] = BallScreen[1][0] + 32;
            bufptr->ui32[1] = BallScreen[1][1] + 16;
            bufptr->ui32[2] = BallScreen[1][2];
            bufptr++->ui32[3] = BallScreen[1][3];
            bufptr->ui32[0] = BallScreen[1][0];
            bufptr->ui32[1] = BallScreen[1][1];
            bufptr->ui32[2] = BallScreen[1][2];
            bufptr++->ui32[3] = BallScreen[1][3];
        }

        if (--tcd <= 0) {
            tcd = 170;

            while (dmaGif->chcr.STR == 1) {
                continue;
            }
            sceDmaSend(dmaGif, &dma_tag[dbs]);

            dbs = !dbs;
            bufptr = SPRDoubleBuffers[dbs];
        }
    }

    if (tcd < 170) {
        *(u_long *) &p_dma_tag[dbs] = (170 - tcd) * 3 | ((u_long) SPRDoubleBuffers[dbs] << 32) | 0x8000000000000000UL;

        while (dmaGif->chcr.STR == 1) {
            continue;
        }
        sceDmaSend(dmaGif, &dma_tag[dbs]);
    }
}
