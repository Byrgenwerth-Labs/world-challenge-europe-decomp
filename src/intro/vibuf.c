// vibuf.c -- the ring buffer that feeds video data to the image processing unit

#include "common.h"
#include "defs.h"

/*
================
IsPtsInRegion

Whether the byte at tgt falls in the time stamp's range, which may wrap around the ring.
The function's name comes from the debug info of another game with this file of Sony's.
================
*/
static inline int IsPtsInRegion(int tgt, int pos, int len, int size)
{
    int distance = (tgt + size - pos) % size;    // our name

    return distance < len;
}

/*
================
getFIFOindex

Returns the index of the 2048-byte block containing the DMA address.
The address just past the last tag wraps to block zero.
================
*/
int getFIFOindex(ViBuf *f, void *addr)
{
    if (addr == DmaAddr(f->tag + f->n + 1)) {
        return 0;
    }
    return ((u_int) addr - (u_int) f->data) / 2048;
}

/*
================
setD3_CHCR

Pauses DMA while changing the channel that reads from the image processing unit
================
*/
void setD3_CHCR(u_int val)
{
    DIntr();
    *D_ENABLEW = *D_ENABLER | 0x10000;
    *D3_CHCR = val;
    *D_ENABLEW = *D_ENABLER & ~0x10000;
    EIntr();
}

/*
================
setD4_CHCR

Pauses DMA while changing the channel that sends data to the image processing unit
================
*/
void setD4_CHCR(u_int val)
{
    DIntr();
    *D_ENABLEW = *D_ENABLER | 0x10000;
    *D4_CHCR = val;
    *D_ENABLEW = *D_ENABLER & ~0x10000;
    EIntr();
}

/*
================
scTag2

Writes a DMA chain tag with the transfer length in 16-byte units
================
*/
void scTag2(QWORD *q, void *addr, u_int id, u_int qwc)
{
    q->l[0] = ((u_long) (u_int) addr << 32) | ((u_long) id << 28) | qwc;
}

/*
================
viBufCreate

Sets up the video buffer and its time stamps in the caller's memory.
The caller supplies one tag per 2048-byte block and one more to link back to the first.
The function reports success even if it cannot create the semaphore.
================
*/
int viBufCreate(ViBuf *f, u_long128 *data, u_long128 *tag, int size, TimeStamp *ts, int n_ts)
{
    struct SemaParam param;

    f->data = data;
    f->tag = UncAddr(tag);
    f->n = size;
    f->buffSize = size * 2048;

    f->ts = ts;
    f->n_ts = n_ts;

    param.initCount = 1;
    param.maxCount = 1;
    f->sema = CreateSema(&param);

    viBufReset(f);
    f->totalBytes = 0;

    return 1;
}

/*
================
viBufReset

Discards buffered video and time stamps and prepares DMA to start at the first block.
The running byte count survives a reset.
================
*/
int viBufReset(ViBuf *f)
{
    int i;

    f->dmaStart = 0;
    f->dmaN = 0;
    f->readBytes = 0;
    f->isActive = 1;

    f->count_ts = 0;
    f->wt_ts = 0;
    for (i = 0; i < f->n_ts; i++) {
        f->ts[i].pts = -1;
        f->ts[i].dts = -1;
        f->ts[i].pos = 0;
        f->ts[i].len = 0;
    }

    // Each block takes 128 quadwords. The last tag links back to the first.
    for (i = 0; i < f->n; i++) {
        scTag2((QWORD *) &f->tag[i], DmaAddr(&f->data[i * 128]), 3, 128);
    }
    scTag2((QWORD *) &f->tag[i], DmaAddr(f->tag), 2, 0);

    *D4_QWC = 0;
    *D4_MADR = (u_int) DmaAddr(f->data);
    *D4_TADR = (u_int) DmaAddr(f->tag);
    setD4_CHCR(0x05);

    return 1;
}

/*
================
viBufBeginPut

Gives the caller space to write video data, leaving two blocks in reserve.
The second pointer is NULL unless the space wraps around to the start of the buffer.
================
*/
void viBufBeginPut(ViBuf *f, u_char **ptr0, int *len0, u_char **ptr1, int *len1)
{
    int dmaEnd;    // our name
    int freeBytes;    // our name
    int start;    // our name
    int en;

    WaitSema(f->sema);

    dmaEnd = (f->dmaStart + f->dmaN) * 2048;
    freeBytes = (f->n - 2 - f->dmaN) * 2048;

    start = (dmaEnd + f->readBytes) % f->buffSize;
    en = freeBytes - f->readBytes;

    if (f->buffSize - start >= en) {
        *ptr0 = (u_char *) f->data + start;
        *len0 = en;
        *ptr1 = NULL;
        *len1 = 0;
    } else {
        *ptr0 = (u_char *) f->data + start;
        *len0 = f->buffSize - start;
        *ptr1 = (u_char *) f->data;
        *len1 = en - (f->buffSize - start);
    }

    SignalSema(f->sema);
}

/*
================
viBufEndPut

Records the total number of bytes written in the areas supplied by viBufBeginPut
================
*/
void viBufEndPut(ViBuf *f, int size)
{
    WaitSema(f->sema);

    f->readBytes += size;
    f->totalBytes += size;

    SignalSema(f->sema);
}

/*
================
viBufAddDMA

Releases blocks already sent to the decoder and queues any new whole blocks.
Returns zero only when the buffer is inactive.
================
*/
int viBufAddDMA(ViBuf *f)
{
    int i;
    int index;
    int last;    // our name
    int consumed;    // our name
    int read_start;    // our name
    u_int d4chcr;
    int isNewData = 0;
    int read_n;
    int id;    // our name

    WaitSema(f->sema);

    if (!f->isActive) {
        ErrMessage("DMA ADD not active\n");
        SignalSema(f->sema);
        return 0;
    }

    setD4_CHCR(0x05);
    d4chcr = *D4_CHCR;

    index = getFIFOindex(f, (void *) *D4_MADR);
    consumed = (index + f->n - f->dmaStart) % f->n;
    f->dmaStart = (f->dmaStart + consumed) % f->n;
    f->dmaN -= consumed;

    read_start = (f->dmaStart + f->dmaN) % f->n;
    read_n = f->readBytes / 2048;
    f->readBytes %= 2048;

    // Let DMA continue past the old end of the chain.
    if (read_n > 0) {
        last = (f->dmaStart + f->dmaN - 1 + f->n) % f->n;
        scTag2((QWORD *) &f->tag[last], &f->data[last * 128], 3, 128);
        isNewData = 1;
    }

    index = read_start;
    for (i = 0; i < read_n; i++) {
        id = i == read_n - 1 ? 0 : 3;
        scTag2((QWORD *) &f->tag[index], &f->data[index * 128], id, 128);
        index = (index + 1) % f->n;
    }
    f->dmaN += read_n;

    if (f->dmaN) {
        if (isNewData) {
            d4chcr = (d4chcr & 0x0FFFFFFF) | 0x30000000;
        }
        setD4_CHCR(d4chcr | 0x100);
    }

    SignalSema(f->sema);

    return 1;
}

/*
================
viBufStopDMA

Pauses video transfers and saves the decoder position for viBufRestartDMA.
Always returns one.
================
*/
int viBufStopDMA(ViBuf *f)
{
    WaitSema(f->sema);

    f->isActive = 0;

    setD4_CHCR(0x05);

    f->env.d4madr = *D4_MADR;
    f->env.d4tadr = *D4_TADR;
    f->env.d4qwc = *D4_QWC;
    f->env.d4chcr = *D4_CHCR;

    while (*IPU_CTRL & 0xF0) {
        // Let channel 3 drain the decoder's output before stopping it.
    }

    setD3_CHCR(0);
    f->env.d3madr = *D3_MADR;
    f->env.d3qwc = *D3_QWC;
    f->env.d3chcr = *D3_CHCR;

    f->env.ipubp = *IPU_BP;
    f->env.ipuctrl = *IPU_CTRL;

    SignalSema(f->sema);

    return 1;
}

/*
================
viBufRestartDMA

Resumes video transfers at the bit where the decoder stopped.
This includes data already fetched but still waiting to be decoded.
Always returns one.
================
*/
int viBufRestartDMA(ViBuf *f)
{
    int bp;
    int fp;
    int ifc;
    u_int d4madr_next;
    u_int d4qwc_next;
    u_int d4tadr_next;
    u_int d4chcr_next;
    int index;
    int index_next;
    int id;

    WaitSema(f->sema);

    // Back up by the quadwords still in the decoder and its input FIFO.
    bp = f->env.ipubp & 0x7F;
    fp = (f->env.ipubp >> 16) & 3;
    ifc = (f->env.ipubp >> 8) & 0xF;
    d4madr_next = f->env.d4madr - (fp + ifc) * 16;
    d4qwc_next = f->env.d4qwc + (fp + ifc);
    d4tadr_next = f->env.d4tadr;
    d4chcr_next = f->env.d4chcr | 0x100;

    if (d4madr_next < (u_int) f->data) {
        // Send the tail of the ring before picking up the first tag again.
        d4qwc_next = ((u_int) f->data - d4madr_next) / 16;
        d4madr_next += f->n * 2048;
        d4tadr_next = (u_int) DmaAddr(f->tag);
        id = (f->env.d4madr == (u_int) f->data ||
                f->env.d4madr == (u_int) f->data + f->n * 2048) ? 0 : 3;
        d4chcr_next = (f->env.d4chcr & 0x0FFFFFFF) | (id << 28) | 0x100;

        if ((f->n - f->dmaStart) % f->n < 0 || (f->n - f->dmaStart) % f->n >= f->dmaN) {
            f->dmaStart = f->n - 1;
            f->dmaN++;
        }
    } else if ((index = getFIFOindex(f, (void *) f->env.d4madr)) !=
            (index_next = getFIFOindex(f, (void *) d4madr_next))) {
        // Backing up crossed a block boundary. Resume the chain at the old block.
        d4tadr_next = (u_int) DmaAddr(&f->tag[index]);
        d4qwc_next = ((u_int) f->data + index * 2048 - d4madr_next) / 16;
        id = ((u_int) f->data + (f->env.d4madr - (u_int) f->data) % (f->n * 2048) ==
                (u_int) f->data + (f->dmaStart + f->dmaN) % f->n * 2048) ? 0 : 3;
        d4chcr_next = (f->env.d4chcr & 0x0FFFFFFF) | (id << 28) | 0x100;

        if ((index_next + f->n - f->dmaStart) % f->n < 0 ||
                (index_next + f->n - f->dmaStart) % f->n >= f->dmaN) {
            f->dmaStart = index_next;
            f->dmaN++;
        }
    }

    if (f->env.d3madr && f->env.d3qwc) {
        *D3_MADR = f->env.d3madr;
        *D3_QWC = f->env.d3qwc;
        setD3_CHCR(f->env.d3chcr | 0x100);
    }

    if (f->dmaN) {
        while ((int) *IPU_CTRL < 0) {
            // Wait until the decoder can accept the bit position.
        }
        *IPU_CMD = bp;
        while ((int) *IPU_CTRL < 0) {
            // Wait for the command to finish before supplying more input.
        }
    }

    *D4_MADR = d4madr_next;
    *D4_TADR = d4tadr_next;
    *D4_QWC = d4qwc_next;
    if (f->dmaN) {
        setD4_CHCR(d4chcr_next);
    }

    *IPU_CTRL = f->env.ipuctrl;

    f->isActive = 1;

    SignalSema(f->sema);

    return 1;
}

/*
================
viBufDelete

Stops input to the decoder and deletes the semaphore, leaving the memory with the caller.
Always returns one.
================
*/
int viBufDelete(ViBuf *f)
{
    setD4_CHCR(0x05);
    *D4_QWC = 0;
    *D4_MADR = 0;
    *D4_TADR = 0;

    DeleteSema(f->sema);
    return 1;
}

/*
================
viBufIsActive

Whether viBufAddDMA can run, regardless of how much data is waiting
================
*/
int viBufIsActive(ViBuf *f)
{
    int ret;

    WaitSema(f->sema);

    ret = f->isActive;

    SignalSema(f->sema);

    return ret;
}

/*
================
viBufCount

The number of bytes in the buffer, including whole blocks queued for DMA and any partial block
================
*/
int viBufCount(ViBuf *f)
{
    int ret;

    WaitSema(f->sema);

    ret = f->dmaN * 2048 + f->readBytes;

    SignalSema(f->sema);

    return ret;
}

/*
================
viBufFlush

Counts the final partial block as full so the next DMA transfer includes it.
The unused bytes in the block are left untouched.
================
*/
void viBufFlush(ViBuf *f)
{
    WaitSema(f->sema);

    f->readBytes = (f->readBytes + 2047) / 2048 * 2048;

    SignalSema(f->sema);
}

/*
================
viBufModifyPts

Trims the oldest time stamps where new video data covers their first bytes.
Discards entries with no bytes left and always returns zero.
================
*/
int viBufModifyPts(ViBuf *f, TimeStamp *new_ts)
{
    TimeStamp *ts;
    int rd = (f->wt_ts - f->count_ts + f->n_ts) % f->n_ts;
    int datasize = f->n * 2048;
    int loop = 1;

    if (f->count_ts > 0) {
        while (loop) {
            ts = &f->ts[rd];

            if (!ts->len || !new_ts->len) {
                break;
            }

            if (IsPtsInRegion(ts->pos, new_ts->pos, new_ts->len, datasize)) {
                int len = ts->len < new_ts->pos + new_ts->len - ts->pos ?
                        ts->len : new_ts->pos + new_ts->len - ts->pos;

                ts->pos = (ts->pos + len) % datasize;
                ts->len -= len;

                if (ts->len == 0) {
                    if (ts->pts >= 0) {
                        ts->pts = -1;
                        ts->dts = -1;
                        ts->pos = 0;
                        ts->len = 0;
                    }
                    f->count_ts = f->count_ts - 1 < 0 ? 0 : f->count_ts - 1;
                }
            } else {
                loop = 0;
            }

            rd = (rd + 1) % f->n_ts;
        }
    }

    return 0;
}

/*
================
viBufPutTs

Queues the presentation and decoding times for a range of video data.
If both times are negative, the range only trims older time stamps.
Returns zero if the queue is full and one otherwise.
================
*/
int viBufPutTs(ViBuf *f, TimeStamp *ts)
{
    int ret = 0;

    WaitSema(f->sema);

    if (f->count_ts < f->n_ts) {
        viBufModifyPts(f, ts);

        if (ts->pts >= 0 || ts->dts >= 0) {
            f->ts[f->wt_ts].pts = ts->pts;
            f->ts[f->wt_ts].dts = ts->dts;
            f->ts[f->wt_ts].pos = ts->pos;
            f->ts[f->wt_ts].len = ts->len;

            f->count_ts++;
            f->wt_ts = (f->wt_ts + 1) % f->n_ts;
        }
        ret = 1;
    }

    SignalSema(f->sema);

    return ret;
}

/*
================
viBufGetTs

Takes the first time stamp that covers the byte the decoder is reading.
If none covers it, both times are set to -1.
Always returns one.
================
*/
int viBufGetTs(ViBuf *f, TimeStamp *ts)
{
    u_int d4madr = *D4_MADR;
    u_int ipubp = *IPU_BP;
    int bp;
    int fp = (ipubp >> 16) & 3;
    int ifc = (ipubp >> 8) & 0xF;
    u_int d4madr_next;
    u_int stop;    // our name
    int datasize;
    int isEnd = 0;
    int tscount;
    int wt;
    int i;

    WaitSema(f->sema);

    // DMA is ahead by the quadwords still in the decoder and its input FIFO.
    bp = f->env.ipubp & 0x7F;    // guess: ipubp was meant. This is the value of the last viBufStopDMA()
    d4madr_next = d4madr - (fp + ifc) * 16;
    datasize = f->n * 2048;

    ts->pts = -1;
    ts->dts = -1;

    stop = (d4madr_next + (bp >> 3) + datasize - (u_int) f->data) % datasize;

    tscount = f->count_ts;
    wt = f->wt_ts;

    for (i = 0; i < tscount && !isEnd; i++) {
        int rd = (wt - tscount + f->n_ts + i) % f->n_ts;    // our name

        if (IsPtsInRegion(stop, f->ts[rd].pos, f->ts[rd].len, datasize)) {
            ts->pts = f->ts[rd].pts;
            ts->dts = f->ts[rd].dts;
            f->ts[rd].pts = -1;
            f->ts[rd].dts = -1;

            isEnd = 1;
            f->count_ts -= f->count_ts > 1 ? 1 : f->count_ts;
        }
    }

    SignalSema(f->sema);

    return 1;
}
