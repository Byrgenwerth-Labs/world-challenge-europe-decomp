// videodec.c -- MPEG video decoding and input buffering for the intro

#include "common.h"
#include "defs.h"

int printf(const char *format, ...);    // Sony's: here the calls had it in sight, the records show it

static int cpy2area(u_char *pd0, int d0, u_char *pd1, int d1, u_char *ps0, int s0, u_char *ps1, int s1);

/*
================
videoDecCreate

Sets up the MPEG decoder and input buffer using the caller's memory.
Always reports success.
================
*/
int videoDecCreate(VideoDec *vd, u_char *mpegWork, int mpegWorkSize, u_long128 *data, u_long128 *tag,
        int tagSize, TimeStamp *pts, int n_pts)
{
    sceMpegCreate(&vd->mpeg, mpegWork, mpegWorkSize);

    sceMpegAddCallback(&vd->mpeg, sceMpegCbError, mpegError, NULL);
    sceMpegAddCallback(&vd->mpeg, sceMpegCbNodata, mpegNodata, NULL);
    sceMpegAddCallback(&vd->mpeg, sceMpegCbStopDMA, mpegStopDMA, NULL);
    sceMpegAddCallback(&vd->mpeg, sceMpegCbRestartDMA, mpegRestartDMA, NULL);
    sceMpegAddCallback(&vd->mpeg, sceMpegCbTimeStamp, mpegTS, NULL);

    videoDecReset(vd);
    viBufCreate(&vd->vibuf, data, tag, tagSize, pts, n_pts);
    return 1;
}

/*
================
videoDecSetDecodeMode

Sets how the MPEG decoder handles I, P and B pictures
================
*/
void videoDecSetDecodeMode(VideoDec *vd, int ni, int np, int nb)
{
    sceMpegSetDecodeMode(&vd->mpeg, ni, np, nb);
}

/*
================
videoDecSetStream

Registers a callback for one channel of the chosen stream type.
Always reports success.
================
*/
int videoDecSetStream(VideoDec *vd, int strType, int ch, sceMpegCallback cb, void *data)
{
    sceMpegAddStrCallback(&vd->mpeg, strType, ch, cb, data);
    return 1;
}

/*
================
videoDecBeginPut

Shows the caller where to write the next video data.
If the free space wraps around, the second part starts at the beginning of the buffer.
================
*/
void videoDecBeginPut(VideoDec *vd, u_char **ptr0, int *len0, u_char **ptr1, int *len1)
{
    viBufBeginPut(&vd->vibuf, ptr0, len0, ptr1, len1);
}

/*
================
videoDecEndPut

Tells the decoder how many bytes the caller wrote in total across both parts of the input buffer
================
*/
void videoDecEndPut(VideoDec *vd, int size)
{
    viBufEndPut(&vd->vibuf, size);
}

/*
================
videoDecReset

Restores the initial decoder state without discarding buffered video
================
*/
void videoDecReset(VideoDec *vd)
{
    vd->state = 0;
}

/*
================
videoDecDelete

Shuts down the input buffer and MPEG decoder after playback.
Always reports success.
================
*/
int videoDecDelete(VideoDec *vd)
{
    viBufDelete(&vd->vibuf);
    sceMpegDelete(&vd->mpeg);
    return 1;
}

/*
================
videoDecAbort

Requests an early end to playback without waiting for the decoder to stop
================
*/
void videoDecAbort(VideoDec *vd)
{
    vd->state = 1;
}

/*
================
videoDecGetState

Reports the current state of video playback
================
*/
u_int videoDecGetState(VideoDec *vd)
{
    return vd->state;
}

/*
================
videoDecSetState

Changes the playback state and returns the previous one
================
*/
u_int videoDecSetState(VideoDec *vd, u_int state)
{
    u_int old = vd->state;

    vd->state = state;
    return old;
}

/*
================
videoDecPutTs

Queues the presentation and decoding times for a range of bytes in the input buffer.
Returns the result from the global decoder's timestamp queue.
================
*/
int videoDecPutTs(VideoDec *vd, long pts_val, long dts_val, u_char *start, int len)
{
    TimeStamp ts;

    ts.pts = pts_val;
    ts.dts = dts_val;
    ts.pos = start - (u_char *) vd->vibuf.data;
    ts.len = len;
    return viBufPutTs(&videoDec.vibuf, &ts);
}

/*
================
videoDecInputCount

The number of video bytes still queued for decoding
================
*/
int videoDecInputCount(VideoDec *vd)
{
    return viBufCount(&vd->vibuf);
}

/*
================
videoDecInputSpaceCount

The total number of bytes free across both parts of the input buffer
================
*/
int videoDecInputSpaceCount(VideoDec *vd)
{
    u_char *ptr0;
    u_char *ptr1;
    int len0;
    int len1;

    videoDecBeginPut(vd, &ptr0, &len0, &ptr1, &len1);
    return len0 + len1;
}

/*
================
videoDecFlush

Appends the MPEG end marker and makes the last block available to the decoder.
Returns one on success or zero if there is too little room for the marker.
================
*/
int videoDecFlush(VideoDec *vd)
{
    u_char *pd0;
    u_char *pd1;
    u_char seq_end_code[4] = { 0x00, 0x00, 0x01, 0xB7 };
    int d0;
    int d1;
    int size;    // our name
    u_char *pd0Unc;    // our name
    u_char *pd1Unc;    // our name

    videoDecBeginPut(vd, &pd0, &d0, &pd1, &d1);

    if (d0 + d1 < 4) {
        return 0;
    }

    pd0Unc = UncAddr(pd0);
    pd1Unc = UncAddr(pd1);
    size = cpy2area(pd0Unc, d0, pd1Unc, d1, seq_end_code, sizeof(seq_end_code), NULL, 0);
    videoDecEndPut(&videoDec, size);
    viBufFlush(&vd->vibuf);

    if (vd->state == 0) {
        vd->state = 2;
    }

    return 1;
}

/*
================
videoDecIsFlushed

Reports whether both the video input buffer and the MPEG reference picture buffer are empty
================
*/
int videoDecIsFlushed(VideoDec *vd)
{
    return videoDecInputCount(vd) == 0 && sceMpegIsRefBuffEmpty(&vd->mpeg);
}

/*
================
videoDecMain

Decodes the intro and waits for the display to take the last picture before marking playback complete
================
*/
void videoDecMain(VideoDec *vd)
{
    viBufReset(&vd->vibuf);
    voBufReset(&voBuf);

    decBs0(vd);

    while (voBuf.count) {
    }

    videoDecSetState(vd, 3);
}

/*
================
decBs0

Decodes the intro one picture at a time, waiting for room in the display buffer.
Playback continues after a picture error.
Returns -1 if playback is aborted or 1 at the end of the stream.
================
*/
int decBs0(VideoDec *vd)
{
    VoData *voData;
    int ret;    // our name
    int status = 1;

    while (!sceMpegIsEnd(&vd->mpeg)) {
        if (videoDecGetState(vd) == 1) {
            status = -1;
            printf("decode thread: aborted\n");
            break;
        }

        while (!(voData = voBufGetData(&voBuf))) {
            switchThread();
        }

        ret = sceMpegGetPicture(&vd->mpeg, (sceIpuRGB32 *) voData->v, sizeof(voData->v) / sizeof(sceIpuRGB32));
        if (ret < 0) {
            ErrMessage("sceMpegGetPicture() decode error");
        }

        if (vd->mpeg.frameCount == 0) {
            int i;
            int image_w;
            int image_h;

            image_w = vd->mpeg.width;
            image_h = vd->mpeg.height;

            for (i = 0; i < voBuf.size; i++) {
                setImageTag(voBuf.tag[i].v[0], voBuf.data[i].v, 0, image_w, image_h);
                setImageTag(voBuf.tag[i].v[1], voBuf.data[i].v, 1, image_w, image_h);
            }
        }

        voBufIncCount(&voBuf);
        switchThread();
    }

    sceMpegReset(&vd->mpeg);
    return status;
}

/*
================
mpegError

Prints the decoder's error message and always returns 1
================
*/
int mpegError(sceMpeg *mp, sceMpegCbDataError *cberror, void *anyData)
{
    printf("%s\n", cberror->errMessage);
    return 1;
}

/*
================
mpegNodata

Yields so the input buffer can refill, then queues any new video data for DMA.
Always reports success.
================
*/
int mpegNodata(sceMpeg *mp, sceMpegCbData *cbdata, void *anyData)
{
    switchThread();
    viBufAddDMA(&videoDec.vibuf);
    return 1;
}

/*
================
mpegStopDMA

Pauses the transfer of video data to the decoder and always reports success
================
*/
int mpegStopDMA(sceMpeg *mp, sceMpegCbData *cbdata, void *anyData)
{
    viBufStopDMA(&videoDec.vibuf);
    return 1;
}

/*
================
mpegRestartDMA

Resumes the transfer of video data to the decoder and always reports success
================
*/
int mpegRestartDMA(sceMpeg *mp, sceMpegCbData *cbdata, void *anyData)
{
    viBufRestartDMA(&videoDec.vibuf);
    return 1;
}

/*
================
mpegTS

Passes the presentation and decoding times from the video input buffer to the MPEG decoder.
Always reports success.
================
*/
int mpegTS(sceMpeg *mp, sceMpegCbDataTimeStamp *cbts, void *anyData)
{
    TimeStamp ts;

    viBufGetTs(&videoDec.vibuf, &ts);
    cbts->pts = ts.pts;
    cbts->dts = ts.dts;
    return 1;
}

/*
================
cpy2area

Copies video data between buffers that can each wrap around once.
Returns the number of bytes copied or zero without copying if the data will not fit.
================
*/
static int cpy2area(u_char *pd0, int d0, u_char *pd1, int d1, u_char *ps0, int s0, u_char *ps1, int s1)
{
    if (d0 + d1 < s0 + s1) {
        return 0;
    }

    if (d0 <= s0) {
        memcpy(pd0, ps0, d0);
        memcpy(pd1, ps0 + d0, s0 - d0);
        memcpy(pd1 + s0 - d0, ps1, s1);
    } else {
        if (d0 - s0 <= s1) {
            memcpy(pd0, ps0, s0);
            memcpy(pd0 + s0, ps1, d0 - s0);
            memcpy(pd1, ps1 + d0 - s0, s1 - (d0 - s0));
        } else {
            memcpy(pd0, ps0, s0);
            memcpy(pd0 + s0, ps1, s1);
        }
    }

    return s0 + s1;
}
