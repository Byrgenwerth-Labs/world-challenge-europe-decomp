// readbuf.c -- circular buffer for the intro movie's MPEG data

#include "common.h"

/*
================
readBufCreate

Sets up an empty buffer using the storage in ReadBuf
================
*/
void readBufCreate(ReadBuf *b)
{
    b->put = b->count = 0;
    b->size = sizeof(b->data);
}

/*
================
readBufDelete

Does nothing because the buffer has no separate storage to free
================
*/
void readBufDelete(ReadBuf *b)
{
}

/*
================
readBufBeginPut

Returns the total number of free bytes, which may wrap around the end of the buffer.
Sets *ptr to the next write position only if there is room.
================
*/
int readBufBeginPut(ReadBuf *b, u_char **ptr)
{
    int size = b->size - b->count;

    if (size) {
        *ptr = &b->data[b->put];
    }
    return size;
}

/*
================
readBufEndPut

Makes the newly written bytes available to the reader and returns how many fit
================
*/
int readBufEndPut(ReadBuf *b, int size)
{
    int size_ok = size < b->size - b->count ? size : b->size - b->count;

    b->put = (b->put + size_ok) % b->size;
    b->count += size_ok;
    return size_ok;
}

/*
================
readBufBeginGet

Returns the total number of unread bytes, which may wrap around the end of the buffer.
Sets *ptr to the first unread byte only if there is data.
================
*/
int readBufBeginGet(ReadBuf *b, u_char **ptr)
{
    if (b->count) {
        *ptr = &b->data[(b->put - b->count + b->size) % b->size];
    }
    return b->count;
}

/*
================
readBufEndGet

Frees space for the next write and returns how many bytes the reader consumed
================
*/
int readBufEndGet(ReadBuf *b, int size)
{
    int size_ok = size < b->count ? size : b->count;

    b->count -= size_ok;
    return size_ok;
}
