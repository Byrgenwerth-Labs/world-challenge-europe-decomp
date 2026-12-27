// fmv.c -- playback of the opening film

#include "common.h"
#include "defs.h"

static void usage(void);
static u_int movie(char *name);
static int readMpeg(VideoDec *vd, ReadBuf *rb, StrFile *file);
static int isAudioOK(void);
static void initAll(char *bsfilename);
static void termAll(void);
static void defMain(void);

int isWithAudio = 1;
char *commandname = NULL;
char *VERSION = "1.2";
VoBuf voBuf;
static VoData voBufData[2];
static VoTag voBufTag[2];
static u_long128 viBufTag[257];
static u_char mpegWork[1868288];
static char defStack[2048];
ReadBuf readBuf;
static u_char audioBuff[49152];
static u_long128 viBufData[32768];
static char videoDecStack[16384];
static TimeStamp timeStamp[512];
static u_long128 controller_dma_buf[16];
int videoDecTh;
int defaultTh;
StrFile infile;
VideoDec videoDec;
AudioDec audioDec;
int frd;
u_int controller_val;
sceGsDBuff FMVdb;

/*
================
DoIntro

Plays the opening film for the selected language and restores the game's sound.
The caller sets up the menus again afterwards.
================
*/
int DoIntro(void)
{
    char *name = "\\SAMPLE.PSS;1";
    char *name2 = "\\OTHER.PSS;1";

    JustStartedProgramFlag = 1;
    DestroySetOfMenus();
    UninitSoundStuff();
    ChangeThreadPriority(GetThreadId(), 1);

    sceGsResetGraph(0, SCE_GS_INTERLACE, SCE_GS_PAL, SCE_GS_FRAME);
    clearGsMem(0, 0, 0, 640, 512);
    sceGsSetDefDBuff(&FMVdb, SCE_GS_PSMCT32, 640, 256, 0, 0, SCE_GS_CLEAR);
    FlushCache(WRITEBACK_DCACHE);

    if (Language == 0) {
        movie(name);
    } else {
        movie(name2);
    }
    InitSoundStuff();
    return 0;
}

/*
================
movie

Plays one film and returns the buttons held on the last pad reading
================
*/
static u_int movie(char *name)
{
    static int count = 0;

    printf("========================== decode MPEG2 ============= %d ===========\n", count++);
    initAll(name);
    readMpeg(&videoDec, &readBuf, &infile);
    termAll();
    return controller_val;
}

/*
================
readMpeg

Feeds the decoders and starts the picture and sound together once both have enough data.
Once the decoder passes frame ten, a press of Circle, Cross or Square skips the film.
Returns 1 even when the player skips the film.
================
*/
static int readMpeg(VideoDec *vd, ReadBuf *rb, StrFile *file)
{
    u_char *put_ptr;
    u_char *get_ptr;
    int putsize;
    int getsize;
    int readrest = file->size;     // bytes left to read from the file
    int writerest = file->size;    // bytes left to feed to the decoders
    int count;
    int proceed;
    int isStarted = 0;
    u_int button_old = 0;
    int isPaused = 0;    // our name. Nothing sets it
    u_int pushed;
    u_char cdata[32];

    // The decoder sets state 3 when it finishes and the picture queue is empty.
    while (isPaused || (writerest > 4 && videoDecGetState(vd) != 3)) {
        if (scePadRead(0, 0, cdata) > 0) {
            controller_val = ((cdata[2] << 8) | cdata[3]) ^ 0xFFFF;
        } else {
            controller_val = 0;
        }
        pushed = (button_old ^ controller_val) & controller_val & (SCE_PADRright | SCE_PADRdown | SCE_PADRleft);
        button_old = controller_val;
        if (pushed && vd->mpeg.frameCount > 10) {
            videoDecAbort(&videoDec);
        }

        putsize = readBufBeginPut(rb, &put_ptr);
        if (readrest > 0 && putsize >= 0x10000) {
            count = strFileRead(file, put_ptr, 0x10000);
            readBufEndPut(rb, count);
            readrest -= count;
        }

        switchThread();

        getsize = readBufBeginGet(rb, &get_ptr);
        if (getsize > 0) {
            proceed = sceMpegDemuxPssRing(&vd->mpeg, get_ptr, getsize, rb->data, rb->size);
            readBufEndGet(rb, proceed);
            writerest -= proceed;
        }
        proceedAudio();

        if (!isStarted && voBufIsFull(&voBuf) && isAudioOK()) {
            startDisplay(1);
            if (isWithAudio) {
                audioDecStart(&audioDec);
            }
            isStarted = 1;
        }
    }

    while (!videoDecFlush(vd)) {
        switchThread();
    }
    while (!videoDecIsFlushed(vd) && videoDecGetState(vd) != 3) {
        switchThread();
    }

    endDisplay();
    if (isWithAudio) {
        audioDecReset(&audioDec);
    }
    return 1;
}

/*
================
switchThread

Gives the next ready thread at priority 1 a turn
================
*/
void switchThread(void)
{
    RotateThreadReadyQueue(1);
}

/*
================
isAudioOK

True when the sound buffer is ready for playback or sound is turned off
================
*/
static int isAudioOK(void)
{
    return isWithAudio ? audioDecIsPreset(&audioDec) : 1;
}

/*
================
initAll

Sets up the decoders, playback threads and display interrupts for one film.
Keeps trying until the film file opens.
================
*/
static void initAll(char *bsfilename)
{
    struct ThreadParam th_param;

    *D_CTRL |= 3;
    *D_STAT = 1 << DMAC_GIF;

    readBufCreate(&readBuf);

    sceMpegInit();
    videoDecCreate(&videoDec, mpegWork, sizeof(mpegWork), viBufData, viBufTag, 256, timeStamp, 512);

    sceSdRemoteInit();
    sceSdRemote(1, rSdInit, 0);
    audioDecCreate(&audioDec, audioBuff, sizeof(audioBuff), 0x6000);

    videoDecSetStream(&videoDec, sceMpegStrM2V, 0, videoCallback, &readBuf);
    if (isWithAudio) {
        videoDecSetStream(&videoDec, sceMpegStrPCM, 0, pcmCallback, &readBuf);
    }
    voBufCreate(&voBuf, UncAddr(voBufData), voBufTag, 2);

    th_param.entry = defMain;
    th_param.stack = defStack;
    th_param.stackSize = sizeof(defStack);
    th_param.initPriority = 1;
    th_param.gpReg = &_gp;
    th_param.option = 0;
    defaultTh = CreateThread(&th_param);
    StartThread(defaultTh, NULL);

    th_param.entry = videoDecMain;
    th_param.stack = videoDecStack;
    th_param.stackSize = sizeof(videoDecStack);
    th_param.initPriority = 1;
    th_param.gpReg = &_gp;
    th_param.option = 0;
    videoDecTh = CreateThread(&th_param);
    StartThread(videoDecTh, &videoDec);

    while (!strFileOpen(&infile, bsfilename)) {
        printf("Can't Open file %s\n", bsfilename);
    }

    videoDec.hid_vblank = AddIntcHandler(INTC_VBLANK_S, vblankHandler, 0);
    EnableIntc(INTC_VBLANK_S);

    videoDec.hid_endimage = AddDmacHandler(DMAC_GIF, handler_endimage, 0);
    EnableDmac(DMAC_GIF);
}

/*
================
termAll

Closes the film and releases the resources set aside for playback
================
*/
static void termAll(void)
{
    readBufDelete(&readBuf);
    voBufDelete(&voBuf);

    TerminateThread(videoDecTh);
    DeleteThread(videoDecTh);

    TerminateThread(defaultTh);
    DeleteThread(defaultTh);

    DisableDmac(DMAC_GIF);
    RemoveDmacHandler(DMAC_GIF, videoDec.hid_endimage);

    DisableIntc(INTC_VBLANK_S);
    RemoveIntcHandler(INTC_VBLANK_S, videoDec.hid_vblank);

    videoDecDelete(&videoDec);
    audioDecDelete(&audioDec);
    strFileClose(&infile);
}

/*
================
defMain

The default thread gives up each turn until playback shuts down
================
*/
static void defMain(void)
{
    while (1) {
        switchThread();
    }
}

/*
================
ErrMessage

Prints a playback error and leaves the caller to decide whether to continue
================
*/
void ErrMessage(char *message)
{
    printf("[ Error ] %s\n", message);
}

/*
================
usage

Lists the film player's command line options and shows how to name a film on the host or on disc
================
*/
static void usage(void)
{
    printf("usage: run %s [options] pss_file         (version %s)\n"
            "    < options >\n"
            "        -noaudio               decode video only\n"
            "        -help\n\n"
            "    < pss_file >\n\n"
            "        = from HD =\n"
            "        dir/file.pss           -> host0:dir/file.pss\n"
            "        host0:dir/file.pss     -> host0:dir/file.pss\n\n"
            "        = from CD/DVD =\n"
            "        cdrom0:\\dir\\file.pss;1 -> cdrom0:\\DIR\\FILE.PSS;1\n"
            "        cdrom0:/dir/file.pss;1 -> cdrom0:\\DIR\\FILE.PSS;1\n"
            "        cdrom0:/dir/file.pss   -> cdrom0:\\DIR\\FILE.PSS;1\n\n"
            "    < operations >\n"
            "\tcircle:  repeat\n"
            "\tcross:   quit\n"
            "\tsquare:  pause\n",
            commandname, VERSION);
}

/*
================
proceedAudio

Feeds the film's buffered sound to the IOP before playback starts and while the film plays
================
*/
void proceedAudio(void)
{
    audioDecSendToIOP(&audioDec);
}
