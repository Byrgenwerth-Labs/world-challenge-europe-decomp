// read.c -- feeds the intro's video and sound packets to their decoders

#include "common.h"
#include "defs.h"

static int copy2area(u_char *pd0, int d0, u_char *pd1, int d1, u_char *ps0, int s0, u_char *ps1, int s1);

/*
================
videoCallback

Queues a video packet and its timestamps. Returns 1 if the packet was
copied, even if the timestamp buffer was full, and 0 otherwise.
================
*/
int videoCallback(sceMpeg *mp, sceMpegCbDataStr *str, void *data)
{
    ReadBuf *rb = data;    // our name
    u_char *ps0 = str->data;
    u_char *ps1 = rb->data;    // our name
    int s0 = str->len < rb->data + rb->size - ps0 ? str->len : rb->data + rb->size - ps0;
    int s1 = str->len - s0;
    u_char *pd0;
    u_char *pd1;
    int d0;
    int d1;
    int len;
    u_char *pd0Unc;    // our name
    u_char *pd1Unc;    // our name

    videoDecBeginPut(&videoDec, &pd0, &d0, &pd1, &d1);
    pd0Unc = UncAddr(pd0);
    pd1Unc = UncAddr(pd1);
    len = copy2area(pd0Unc, d0, pd1Unc, d1, ps0, s0, ps1, s1);

    if (len > 0) {
        if (!videoDecPutTs(&videoDec, str->pts, str->dts, pd0, len)) {
            ErrMessage("pts buffer overflow\n");
        }
    }
    videoDecEndPut(&videoDec, len);

    return len > 0;
}

/*
================
pcmCallback

Skips the first four bytes of a PCM packet, even when they straddle the
end of the read buffer. Returns 1 if the audio decoder took the rest,
or 0 if nothing was copied.
================
*/
int pcmCallback(sceMpeg *mp, sceMpegCbDataStr *str, void *data)
{
    ReadBuf *rb = data;
    u_char *ps0 = str->data;
    int s0;
    int s1;
    u_char *pd0;
    u_char *pd1;
    int d0;
    int d1;
    int len;
    int ret;

    ps0 += 4;
    if (ps0 >= rb->data + rb->size) {
        ps0 -= rb->size;
    }
    len = str->len - 4;

    s0 = len < rb->data + rb->size - ps0 ? len : rb->data + rb->size - ps0;
    s1 = len - s0;

    audioDecBeginPut(&audioDec, &pd0, &d0, &pd1, &d1);
    ret = copy2area(pd0, d0, pd1, d1, ps0, s0, rb->data, s1);
    audioDecEndPut(&audioDec, ret);

    return ret > 0;
}

/*
================
copy2area

Copies a packet between buffers that can each wrap once. Returns the
number of bytes copied, or 0 without copying if the packet won't fit.
================
*/
static int copy2area(u_char *pd0, int d0, u_char *pd1, int d1, u_char *ps0, int s0, u_char *ps1, int s1)
{
    if (d0 + d1 < s0 + s1) {
        return 0;
    }

    if (s0 >= d0) {
        memcpy(pd0, ps0, d0);
        memcpy(pd1, ps0 + d0, s0 - d0);
        memcpy(pd1 + s0 - d0, ps1, s1);
    } else if (s1 >= d0 - s0) {
        memcpy(pd0, ps0, s0);
        memcpy(pd0 + s0, ps1, d0 - s0);
        memcpy(pd1, ps1 + d0 - s0, s1 - (d0 - s0));
    } else {
        memcpy(pd0, ps0, s0);
        memcpy(pd0 + s0, ps1, s1);
    }

    return s0 + s1;
}
