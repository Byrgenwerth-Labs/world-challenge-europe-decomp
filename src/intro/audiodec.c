// audiodec.c -- buffering and playback of the intro movie's sound

#include "common.h"

int printf(const char *format, ...);    // Sony's: here the calls had it in sight, the records show it

static void iopGetArea(int *pd0, int *d0, int *pd1, int *d1, AudioDec *ad, int pos);
static int sendToIOP2area(int pd0, int d0, int pd1, int d1, u_char *ps0, int s0, u_char *ps1, int s1);
static int sendToIOP(int dst, u_char *src, int size);
static void changeMasterVolume(u_int val);
static void changeInputVolume(u_int val);

static char _0_buf[2048];

/*
================
audioDecCreate

Uses the caller's buffer for incoming audio and reserves space on the IOP for playback and silence.
Returns false if either allocation fails. If the second fails, the first stays allocated.
================
*/
int audioDecCreate(AudioDec *ad, u_char *buff, int buffSize, int iopBuffSize)
{
    ad->state = 0;
    ad->hdrCount = 0;
    ad->data = buff;
    ad->put = 0;
    ad->count = 0;
    ad->size = buffSize;
    ad->totalBytes = 0;
    ad->totalBytesSent = 0;

    ad->iopBuffSize = iopBuffSize;
    ad->iopLastPos = 0;
    ad->iopPausePos = 0;

    ad->iopBuff = (int) sceSifAllocSysMemory(0, iopBuffSize, NULL);
    if (!ad->iopBuff) {
        printf("Cannot allocate IOP memory\n");
        return FALSE;
    }
    printf("IOP memory 0x%08x(size:%d) is allocated\n", ad->iopBuff, iopBuffSize);

    ad->iopZero = (int) sceSifAllocSysMemory(0, sizeof(_0_buf), NULL);
    if (!ad->iopZero) {
        printf("Cannot allocate IOP memory\n");
        return FALSE;
    }
    printf("IOP memory 0x%08x(size:%d) is allocated\n", ad->iopZero, sizeof(_0_buf));

    memset(_0_buf, 0, sizeof(_0_buf));
    sendToIOP(ad->iopZero, (u_char *) _0_buf, sizeof(_0_buf));

    changeMasterVolume(0x3FFF);
    return TRUE;
}

/*
================
audioDecDelete

Frees the two IOP buffers and mutes the master volume. Always reports success.
================
*/
int audioDecDelete(AudioDec *ad)
{
    sceSifFreeIopHeap((void *) ad->iopBuff);
    sceSifFreeIopHeap((void *) ad->iopZero);
    changeMasterVolume(0);
    return TRUE;
}

/*
================
audioDecPause

Silences the movie and saves the playback position for audioDecResume
================
*/
void audioDecPause(AudioDec *ad)
{
    int ret;

    ad->state = 3;
    changeInputVolume(0);

    ret = sceSdRemote(1, rSdBlockTrans, 0, SD_TRANS_MODE_STOP, 0, 0) & 0x00FFFFFF;
    ad->iopPausePos = ret - ad->iopBuff;

    sceSdRemote(1, rSdVoiceTrans, 0, SD_TRANS_MODE_WRITE, ad->iopZero, 0x4000, sizeof(_0_buf));
}

/*
================
audioDecResume

Plays from the saved position using only whole 1024-byte blocks of the IOP buffer
================
*/
void audioDecResume(AudioDec *ad)
{
    changeInputVolume(0x7FFF);
    sceSdRemote(1, rSdBlockTrans, 0, SD_TRANS_MODE_WRITE_FROM | SD_BLOCK_LOOP, ad->iopBuff, ad->iopBuffSize / 1024 * 1024,
            ad->iopBuff + ad->iopPausePos);
    ad->state = 2;
}

/*
================
audioDecStart

Starts playback at the beginning of the buffer or where the movie was paused
================
*/
void audioDecStart(AudioDec *ad)
{
    audioDecResume(ad);
}

/*
================
audioDecReset

Stops playback and discards the queued audio so the same buffers can take a new stream
================
*/
void audioDecReset(AudioDec *ad)
{
    audioDecPause(ad);

    ad->state = 0;
    ad->hdrCount = 0;
    ad->put = 0;
    ad->count = 0;
    ad->totalBytes = 0;
    ad->totalBytesSent = 0;
    ad->iopLastPos = 0;
    ad->iopPausePos = 0;
}

/*
================
audioDecBeginPut

Gives the caller up to two areas to fill in order. While the header is incomplete,
the first area takes the remaining header bytes and the second takes audio.
After that, a second area is needed only when the free space wraps around.
================
*/
void audioDecBeginPut(AudioDec *ad, u_char **ptr0, int *len0, u_char **ptr1, int *len1)
{
    int len;

    if (ad->state == 0) {
        *ptr0 = (u_char *) &ad->sshd + ad->hdrCount;
        *len0 = sizeof(ad->sshd) + sizeof(ad->ssbd) - ad->hdrCount;
        *ptr1 = ad->data;
        *len1 = ad->size;
        return;
    }

    len = ad->size - ad->count;
    if (ad->size - ad->put >= len) {
        *ptr0 = ad->data + ad->put;
        *len0 = len;
        *ptr1 = NULL;
        *len1 = 0;
    } else {
        *ptr0 = ad->data + ad->put;
        *len0 = ad->size - ad->put;
        *ptr1 = ad->data;
        *len1 = len - (ad->size - ad->put);
    }
}

/*
================
audioDecEndPut

Takes the total number of bytes written into the areas from audioDecBeginPut.
Only the bytes after the stream header count as queued audio.
================
*/
void audioDecEndPut(AudioDec *ad, int size)
{
    if (ad->state == 0) {
        int hdr_add = sizeof(ad->sshd) + sizeof(ad->ssbd) - ad->hdrCount < size ?
                sizeof(ad->sshd) + sizeof(ad->ssbd) - ad->hdrCount : size;

        ad->hdrCount += hdr_add;

        if (ad->hdrCount >= sizeof(ad->sshd) + sizeof(ad->ssbd)) {
            ad->state = 1;

            printf("-------- audio information --------------------\n");
            printf("[%c%c%c%c]\n"
                    "header size:                            %d\n"
                    "type(0:PCM big, 1:PCM little, 2:ADPCM): %d\n"
                    "sampling rate:                          %dHz\n"
                    "channels:                               %d\n"
                    "interleave size:                        %d\n"
                    "interleave start block address:         %d\n"
                    "interleave end block address:           %d\n",
                    ad->sshd.id[0], ad->sshd.id[1], ad->sshd.id[2], ad->sshd.id[3],
                    ad->sshd.size, ad->sshd.type, ad->sshd.rate, ad->sshd.ch,
                    ad->sshd.interSize, ad->sshd.loopStart, ad->sshd.loopEnd);
            printf("[%c%c%c%c]\n"
                    "data size:                              %d\n",
                    ad->ssbd.id[0], ad->ssbd.id[1], ad->ssbd.id[2], ad->ssbd.id[3],
                    ad->ssbd.size);
        }

        size -= hdr_add;
    }
    ad->put = (ad->put + size) % ad->size;
    ad->count += size;
    ad->totalBytes += size;
}

/*
================
audioDecIsPreset

True once the IOP has received a full buffer of audio for the movie
================
*/
int audioDecIsPreset(AudioDec *ad)
{
    return ad->totalBytesSent >= ad->iopBuffSize;
}

/*
================
audioDecSendToIOP

Fills the IOP buffer before playback and replaces audio as it plays.
Returns the number of bytes sent, or zero while waiting for the header,
while paused or when there is less than one block to transfer.
================
*/
int audioDecSendToIOP(AudioDec *ad)
{
    int pd0;
    int pd1;
    int d0;
    int d1;
    u_char *ps0;
    int s0;
    int s1;
    int count_sent = 0;
    int ret;    // our name
    int pos;    // our name
    int len;    // our name

    switch (ad->state) {
    case 0:
        return 0;

    case 1:
        // Before playback, the whole buffer is available for the first fill.
        pd0 = ad->iopBuff + ad->totalBytesSent % ad->iopBuffSize;
        d0 = ad->iopBuffSize - ad->totalBytesSent;
        pd1 = 0;
        d1 = 0;
        break;

    case 2:
        // During playback, only reuse space the sound hardware has passed.
        ret = sceSdRemote(1, rSdBlockTransStatus, 0) & 0x00FFFFFF;
        iopGetArea(&pd0, &d0, &pd1, &d1, ad, ret - ad->iopBuff);
        break;

    case 3:
        return 0;
    }

    // The oldest queued byte can be on either side of the write position.
    pos = (ad->put - ad->count + ad->size) % ad->size;
    ps0 = ad->data + pos;

    len = ad->count / 1024 * 1024;
    s0 = len < ad->size - pos ? len : ad->size - pos;
    s1 = len - s0;

    if (d0 + d1 >= 1024 && s0 + s1 >= 1024) {
        count_sent = sendToIOP2area(pd0, d0, pd1, d1, ps0, s0, ad->data, s1);
    }

    ad->count -= count_sent;
    ad->totalBytesSent += count_sent;
    ad->iopLastPos = (ad->iopLastPos + count_sent) % ad->iopBuffSize;

    return count_sent;
}

/*
================
iopGetArea

Finds room for whole blocks in the IOP buffer, leaving one block clear before
the playback position. The second area starts at the beginning if the space wraps.
================
*/
static void iopGetArea(int *pd0, int *d0, int *pd1, int *d1, AudioDec *ad, int pos)
{
    int len;

    len = (pos + ad->iopBuffSize - ad->iopLastPos - 1024) % ad->iopBuffSize;
    len = len / 1024 * 1024;

    if (ad->iopBuffSize - ad->iopLastPos >= len) {
        *pd0 = ad->iopBuff + ad->iopLastPos;
        *d0 = len;
        *pd1 = 0;
        *d1 = 0;
    } else {
        *pd0 = ad->iopBuff + ad->iopLastPos;
        *d0 = ad->iopBuffSize - ad->iopLastPos;
        *pd1 = ad->iopBuff;
        *d1 = len - (ad->iopBuffSize - ad->iopLastPos);
    }
}

/*
================
sendToIOP2area

Sends as much queued audio as fits, in order, even when either buffer wraps.
Returns the number of bytes the caller can take off the queue.
================
*/
static int sendToIOP2area(int pd0, int d0, int pd1, int d1, u_char *ps0, int s0, u_char *ps1, int s1)
{
    if (d0 + d1 < s0 + s1) {
        int diff = s0 + s1 - (d0 + d1);

        if (diff >= s1) {
            s0 -= diff - s1;
            s1 = 0;
        } else {
            s1 -= diff;
        }
    }

    if (s0 >= d0) {
        sendToIOP(pd0, ps0, d0);
        sendToIOP(pd1, ps0 + d0, s0 - d0);
        sendToIOP(pd1 + s0 - d0, ps1, s1);
    } else if (s1 >= d0 - s0) {
        sendToIOP(pd0, ps0, s0);
        sendToIOP(pd0 + s0, ps1, d0 - s0);
        sendToIOP(pd1, ps1 + d0 - s0, s1 - (d0 - s0));
    } else {
        sendToIOP(pd0, ps0, s0);
        sendToIOP(pd0 + s0, ps1, s1);
    }

    return s0 + s1;
}

/*
================
sendToIOP

Waits for the DMA transfer to finish so the caller can reuse the source buffer.
Returns the number of bytes sent, or zero for a nonpositive size.
================
*/
static int sendToIOP(int dst, u_char *src, int size)
{
    sceSifDmaData transData;
    int did;

    if (size <= 0) {
        return 0;
    }

    transData.data = (u_int) src;
    transData.addr = dst;
    transData.size = size;
    transData.mode = 0;
    FlushCache(WRITEBACK_DCACHE);

    did = sceSifSetDma(&transData, 1);
    while (sceSifDmaStat(did) >= 0) {    // below 0 it is over
    }

    return size;
}

/*
================
changeMasterVolume

Sets the same master volume for the left and right channels on both sound cores
================
*/
static void changeMasterVolume(u_int val)
{
    int i;

    for (i = 0; i < 2; i++) {
        sceSdRemote(1, rSdSetParam, i | SD_P_MVOLL, val);
        sceSdRemote(1, rSdSetParam, i | SD_P_MVOLR, val);
    }
}

/*
================
changeInputVolume

Sets the volume of both movie audio channels for pause and resume
================
*/
static void changeInputVolume(u_int val)
{
    sceSdRemote(1, rSdSetParam, SD_P_BVOLL, val);
    sceSdRemote(1, rSdSetParam, SD_P_BVOLR, val);
}
