// disp.c -- showing the intro film one field at a time

#include "common.h"
#include "defs.h"

// volatile: vblankHandler, an interrupt handler, reads it; startDisplay stores it before vblankCount, in the order of the lines
volatile int isCountVblank = 0;
// volatile: vblankHandler, an interrupt handler, counts it; the slot of the call behind its store stays empty
volatile int vblankCount = 0;
int isFrameEnd = 0;
// volatile: vblankHandler, an interrupt handler, changes it and loads it again for each use
volatile int oddeven = 0;
// volatile: vblankHandler, an interrupt handler, sets it and loads it in the next instruction
volatile int handler_error = 0;

/*
================
clearGsMem

Fills the film's display buffers with one colour before playback starts
================
*/
void clearGsMem(int r, int g, int b, int disp_width, int disp_height)
{
    u_long giftag_clear[2] = { SCE_GIF_SET_TAG(0, 1, 0, 0, 0, 1), SCE_GIF_PACKED_AD };
    sceGifPacket packet;
    u_long128 *packetBase = memalign(16, 6 * sizeof(u_long128));
    sceDmaChan *dmaGif = sceDmaGetChan(SCE_DMA_GIF);

    *(u_long128 *) &FMVdb.giftag0 = 0;
    FMVdb.giftag0.NLOOP = 8;
    FMVdb.giftag0.EOP = 1;
    FMVdb.giftag0.NREG = 1;
    FMVdb.giftag0.REGS0 = SCE_GIF_PACKED_AD;

    // Round the field and frame heights up to whole rows of GS pages.
    sceGsSetDefDrawEnv(&FMVdb.draw0, SCE_GS_PSMCT32, disp_width,
            ((disp_height / 2 + 31) / 32 + (disp_height + 31) / 32) * 64, 0, 0);
    *(u_long *) &FMVdb.draw0.xyoffset1 = SCE_GS_SET_XYOFFSET(0, 0);

    FlushCache(WRITEBACK_DCACHE);
    sceGsSyncPath(0, 0);
    sceGsPutDrawEnv(&FMVdb.giftag0);

    sceGifPkInit(&packet, packetBase);
    sceGifPkReset(&packet);
    sceGifPkEnd(&packet, 0, 0, 0);

    sceGifPkOpenGifTag(&packet, *(u_long128 *) giftag_clear);
    sceGifPkAddGsAD(&packet, SCE_GS_PRIM, SCE_GS_SET_PRIM(6, 0, 0, 0, 0, 0, 0, 0, 0));
    sceGifPkAddGsAD(&packet, SCE_GS_RGBAQ, SCE_GS_SET_RGBAQ(r, g, b, 0, 0));
    sceGifPkAddGsAD(&packet, SCE_GS_XYZ2, SCE_GS_SET_XYZ(0, 0, 0));
    sceGifPkAddGsAD(&packet, SCE_GS_XYZ2, SCE_GS_SET_XYZ(720 << 4, 2880 << 4, 0));
    sceGifPkCloseGifTag(&packet);
    sceGifPkTerminate(&packet);

    FlushCache(WRITEBACK_DCACHE);
    sceGsSyncPath(0, 0);
    sceDmaSend(dmaGif, packet.pBase);
    sceGsSyncPath(0, 0);
    free(packetBase);
}

/*
================
setImageTag

Builds the commands to draw one field. Only field zero uploads the picture.
The pixels must stay in memory until that transfer finishes.
================
*/
void setImageTag(u_int *tags, void *image, int index, int image_w, int image_h)
{
    u_int dbp;    // our name: where the picture goes in the graphics memory
    u_int dbw;    // our name: that buffer's width, in 64 pixels
    u_int dpsm;    // our name: and its format
    u_int dsax;    // our name: the place in it
    u_int dsay;    // our name
    u_int rrw;    // our name: the size of a block
    u_int rrh;    // our name
    u_int xdir;    // our name: 0: to the graphics memory
    int mbx = image_w >> 4;
    int mby = image_h >> 4;
    int i;
    int j;
    Rect tex;
    Rect poly;
    sceGifPacket packet;
    u_long giftag[2] = { SCE_GIF_SET_TAG(0, 0, 0, 0, 0, 1), SCE_GIF_PACKED_AD };
    u_long giftag_eop[2] = { SCE_GIF_SET_TAG(0, 1, 0, 0, 0, 1), SCE_GIF_PACKED_AD };
    u_long *tag;

    sceGifPkInit(&packet, UncAddr(tags));
    sceGifPkReset(&packet);

    if (index == 0) {
        dbp = 0x1B00;
        dbw = 12;
        dpsm = SCE_GS_PSMCT32;

        dsax = 0;
        dsay = 0;

        rrw = 16;
        rrh = 16;

        xdir = 0;

        sceGifPkCnt(&packet, 0, 0, 0);
        sceGifPkOpenGifTag(&packet, *(u_long128 *) giftag);
        sceGifPkAddGsAD(&packet, SCE_GS_BITBLTBUF, SCE_GS_SET_BITBLTBUF(0, 0, 0, dbp, dbw, dpsm));
        sceGifPkAddGsAD(&packet, SCE_GS_TRXREG, SCE_GS_SET_TRXREG(rrw, rrh));
        sceGifPkCloseGifTag(&packet);

        // The decoder supplies 16 by 16 blocks down each column, 64 quadwords per block.
        for (i = 0; i < mbx; i++) {
            for (j = 0; j < mby; j++) {
                sceGifPkCnt(&packet, 0, 0, 0);
                sceGifPkOpenGifTag(&packet, *(u_long128 *) giftag);
                sceGifPkAddGsAD(&packet, SCE_GS_TRXPOS, SCE_GS_SET_TRXPOS(0, 0, i * 16 + dsax, j * 16 + dsay, 0));
                sceGifPkAddGsAD(&packet, SCE_GS_TRXDIR, SCE_GS_SET_TRXDIR(xdir));
                sceGifPkCloseGifTag(&packet);

                tag = sceGifPkReserve(&packet, 4);
                tag[0] = SCE_GIF_SET_TAG(64, 0, 0, 0, 2, 0);
                tag[1] = 0;
                sceGifPkRef(&packet, DmaAddr(image), 64, 0, 0, 0);
                image = (sceIpuRGB32 *) image + 1;
            }
        }
    }

    // Coordinates are in sixteenths. Start at the centre of the first texel.
    tex.x = 8;
    tex.y = 8;
    tex.w = image_w << 4;
    tex.h = image_h << 4;

    poly.x = (2048 - 640 / 2) << 4;
    poly.y = (2048 - 256 / 2) << 4;
    poly.w = 640 << 4;
    poly.h = 256 << 4;

    sceGifPkEnd(&packet, 0, 0, 0);
    sceGifPkOpenGifTag(&packet, *(u_long128 *) giftag_eop);
    sceGifPkAddGsAD(&packet, SCE_GS_TEXFLUSH, 0);
    sceGifPkAddGsAD(&packet, SCE_GS_TEX1_1, SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0));
    sceGifPkAddGsAD(&packet, SCE_GS_TEX0_1, SCE_GS_SET_TEX0(0x1B00, 12, SCE_GS_PSMCT32, 10, 10, 0, 1, 0, 0, 0, 0, 0));
    sceGifPkAddGsAD(&packet, SCE_GS_PRIM, SCE_GS_SET_PRIM(6, 0, 1, 0, 0, 0, 1, 0, 0));
    sceGifPkAddGsAD(&packet, SCE_GS_UV, SCE_GS_SET_UV(tex.x, tex.y));
    sceGifPkAddGsAD(&packet, SCE_GS_XYZ2, SCE_GS_SET_XYZ(poly.x, poly.y, 0));
    sceGifPkAddGsAD(&packet, SCE_GS_UV, SCE_GS_SET_UV(tex.x + tex.w, tex.y + tex.h));
    sceGifPkAddGsAD(&packet, SCE_GS_XYZ2, SCE_GS_SET_XYZ(poly.x + poly.w, poly.y + poly.h, 0));
    sceGifPkCloseGifTag(&packet);
    sceGifPkTerminate(&packet);
}

/*
================
vblankHandler

Sends the next field of the oldest queued frame at vertical blank.
Returns zero even if the graphics unit is busy or the queue is empty.
================
*/
int vblankHandler(int val)
{
    sceDmaChan *dmaGif_loadimage = sceDmaGetChan(SCE_DMA_GIF);

    oddeven = (*GS_CSR >> 13) & 1;

    if (isCountVblank) {
        VoTag *tag;

        vblankCount++;

        handler_error = sceGsSyncPath(1, 0);
        if (!handler_error) {
            tag = voBufGetTag(&voBuf);
            if (!tag) {
                frd++;
                ExitHandler();
                return 0;
            }

            sceGsSetHalfOffset((oddeven & 1) ? UncAddr(&FMVdb.draw1) : UncAddr(&FMVdb.draw0),
                    2048, 2048, oddeven ^ 1);

            // The status counts how many fields of this frame are still to be sent.
            if (oddeven == 0 && tag->status == 2) {
                sceGsSwapDBuff(&FMVdb, 0);
                sceGsSyncPath(0, 0);
                sceDmaSend(dmaGif_loadimage, tag->v[0]);
                tag->status = 1;
            } else if (oddeven == 1 && tag->status == 1) {
                sceGsSwapDBuff(&FMVdb, 1);
                sceGsSyncPath(0, 0);
                sceDmaSend(dmaGif_loadimage, tag->v[1]);
                tag->status = 0;
                isFrameEnd = 1;
            }
        }
    }

    ExitHandler();
    return 0;
}

/*
================
handler_endimage

Releases a film frame for reuse once the second field has been sent.
Returns zero for either field.
================
*/
int handler_endimage(int val)
{
    if (isFrameEnd) {
        voBufDecCount(&voBuf);
        isFrameEnd = 0;
    }
    ExitHandler();
    return 0;
}

/*
================
startDisplay

Waits for the opposite field so playback can start on the field requested by waitEven
================
*/
void startDisplay(int waitEven)
{
    while (sceGsSyncV(0) == waitEven) {
    }

    frd = 0;
    isCountVblank = 1;
    vblankCount = 0;
}

/*
================
endDisplay

Stops the vertical blank handler from sending more film frames
================
*/
void endDisplay(void)
{
    isCountVblank = 0;
    frd = 0;
}
