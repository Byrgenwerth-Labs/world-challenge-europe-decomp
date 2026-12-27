// vobuf.c -- circular queue of decoded frames waiting for display

#include "common.h"

/*
================
voBufCreate

Sets up an empty queue using the caller's arrays of frames and tags
================
*/
void voBufCreate(VoBuf *f, VoData *data, VoTag *tag, int size)
{
    int i;

    f->data = data;
    f->tag = tag;
    f->size = size;
    f->count = 0;
    f->write = 0;

    for (i = 0; i < size; i++) {
        f->tag[i].status = 0;
    }
}

/*
================
voBufDelete

Does nothing because the caller owns both arrays
================
*/
void voBufDelete(VoBuf *f)
{
}

/*
================
voBufReset

Discards the queued frames and starts again at the first slot without clearing the tags
================
*/
void voBufReset(VoBuf *f)
{
    f->count = 0;
    f->write = 0;
}

/*
================
voBufIsFull

Returns 1 if there is no room for another frame and 0 otherwise
================
*/
int voBufIsFull(VoBuf *f)
{
    return f->count == f->size;
}

/*
================
voBufIncCount

Queues the frame just written for display
================
*/
void voBufIncCount(VoBuf *f)
{
    DIntr();

    f->tag[f->write].status = 2;
    ++f->count;
    f->write = (f->write + 1) % f->size;

    EIntr();
}

/*
================
voBufGetData

Returns the next free slot or NULL if the queue is full. Call voBufIncCount after filling the slot.
================
*/
VoData *voBufGetData(VoBuf *f)
{
    return voBufIsFull(f) ? NULL : &f->data[f->write];
}

/*
================
voBufIsEmpty

Returns 1 if no frames are waiting for display and 0 otherwise
================
*/
int voBufIsEmpty(VoBuf *f)
{
    return f->count == 0;
}

/*
================
voBufGetTag

Returns the tag of the oldest queued frame or NULL if the queue is empty
================
*/
VoTag *voBufGetTag(VoBuf *f)
{
    return voBufIsEmpty(f) ? NULL : &f->tag[(f->write - f->count + f->size) % f->size];
}

/*
================
voBufDecCount

Removes the oldest frame from the display queue if one is waiting
================
*/
void voBufDecCount(VoBuf *f)
{
    if (f->count > 0) {
        f->count--;
    }
}
