// strfile.c -- file access for the intro movie

#include "common.h"

int isStrFileInit = 0;

/*
================
strFileOpen

Opens the movie and records its size in bytes. An explicit cdrom0: prefix selects
disc streaming and the path after it must be writable. Returns 1 on success or 0
if the file cannot be found, opened or positioned.
================
*/
int strFileOpen(StrFile *file, char *filename)
{
    char *body;
    char fn[256];
    char devname[64];
    int pos;    // our name

    body = index(filename, ':');

    if (body) {
        int dlen;

        dlen = body - filename;
        strncpy(devname, filename, dlen);
        devname[dlen] = '\0';
        body++;

        if (strcmp(devname, "cdrom0") == 0) {
            int i;
            int len = strlen(body);
            char *tail;

            file->isOnCD = 1;

            for (i = 0; i < len; i++) {
                if (body[i] == '/') {
                    body[i] = '\\';
                }
                body[i] = toupper(body[i]);
            }

            tail = index(filename, ';') ? "" : ";1";
            sprintf(fn, "%s%s", body, tail);
        } else {
            file->isOnCD = 0;
            sprintf(fn, "%s:%s", devname, body);
        }
    } else {
        // without a device it is a file on the disc that is read like any other
        strcpy(devname, "cdrom0");
        file->isOnCD = 0;
        sprintf(fn, "%s:%s", devname, filename);
    }

    printf("file: %s\n", fn);

    if (file->isOnCD) {
        sceCdRMode mode;

        if (!isStrFileInit) {
            sceCdInit(SCECdINIT);
            sceCdMmode(1);
            sceCdDiskReady(0);

            isStrFileInit = 1;
        }

        file->iopBuf = sceSifAllocSysMemory(0, 80 * 2048 + 16, NULL);
        sceCdStInit(80, 5, (((u_int) file->iopBuf + 15) >> 4) << 4);

        if (!sceCdSearchFile(&file->fp, fn)) {
            printf("Cannot open '%s'(sceCdSearchFile)\n", fn);
            return 0;
        }

        file->size = file->fp.size;
        mode.trycount = 0;
        mode.spindlctrl = 0;
        mode.datapattern = SCECdSecS2048;
        sceCdStStart(file->fp.lsn, &mode);
    } else {
        file->fd = sceOpen(fn, SCE_RDONLY);
        if (file->fd < 0) {
            printf("Cannot open '%s'(sceOpen)\n", fn);
            return 0;
        }

        file->size = sceLseek(file->fd, 0, SCE_SEEK_END);
        if (file->size < 0) {
            printf("sceLseek() fails (%s): %d\n", fn, file->size);
            sceClose(file->fd);
            return 0;
        }

        pos = sceLseek(file->fd, 0, SCE_SEEK_SET);
        if (pos < 0) {
            printf("sceLseek() fails (%s)\n", fn);
            sceClose(file->fd);
            return 0;
        }
    }
    return 1;
}

/*
================
strFileClose

Closes the movie and releases the buffer used for disc streaming. Always returns 1.
================
*/
int strFileClose(StrFile *file)
{
    if (file->isOnCD) {
        sceCdStStop();
        sceSifFreeIopHeap(file->iopBuf);
    } else {
        sceClose(file->fd);
    }
    return 1;
}

/*
================
strFileRead

Reads up to size bytes of the movie and returns the byte count or a file read error.
Disc streaming rounds the request down to whole 2048-byte sectors.
================
*/
int strFileRead(StrFile *file, void *buff, int size)
{
    int count;

    if (file->isOnCD) {
        u_int err;    // nothing reads it

        count = sceCdStRead(size >> 11, buff, STMBLK, &err) << 11;
    } else {
        count = sceRead(file->fd, buff, size);
    }
    return count;
}
