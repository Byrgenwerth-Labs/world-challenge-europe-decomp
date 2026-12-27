// sound.c -- loading and playing sound effects and music

#include "common.h"

#define SAMPLES_START 0x5010    // in sound memory; Sony's library needs what is in front of it
#define SAMPLE_HEADER 64        // bytes in front of the sound itself

static void IOPSPUEndTransferCallback(void *ignore);
static int LoadSoundDataFileIntoSRAM(char *fname, int spu_addr);
static void LoadSFXVags(void);
static void LoadMusicVags(void);
static void FreeMusicVags(void);
static void TransferVagToIOPBuffer(VagDataT *vag_data);
static void TransferVagToSPU2Buffer(VagDataT *vag_data, u_int SPU2_addr);
static void BlockRemoteCalls(void);
static void UnblockRemoteCalls(void);
static void ChangeSampleVolumeLR(int Core, int Voice, u_int voll, u_int volr);
static void ChangeSampleVolumeLR_UserVol(int Core, int Voice, u_int voll, u_int volr);
static void PlaySampleVolumeLR(int Core, int Voice, u_int addr, u_int voll, u_int volr);
static void PlaySampleVolume(int Core, int Voice, u_int addr, u_int vol);
static void PlaySample(int Core, int Voice, u_int addr);
static void StopSample(int Core, int Voice);
static void SetSamplePitch(int Core, int Voice, int pitch);
static void MusicPollFunction(void);
static void InitChStatus(void);
static int LimitPan(int PanVol, int RangeLimit);
static int LeftVolume(int Volume, int Pan);
static int RightVolume(int Volume, int Pan);
static void PlayIngameSFXInternal(int core, int voice, int num, int voll, int volr);
static void PlayIngameSFXLR(int num, int voll, int volr);
static void PlayIngameSFX(int num, int vol);
static void PlayIngameSFX_UserVolume(int num, int vol);
static void PlayIngameSFX_ASR(int num, int voll, int volr);
static void ASR_Update(void);
static int RemoteCallsBlocked = 0;
MenuVarsForSoundT MenuVarsForSound;
static int gDataTopAddr;
static int RemoteThreadID;
static int MyThreadID;
static struct ThreadParam MyThread;
static char MyThreadsStack[4096];
static int VSyncCallbackWakesThread;
static int WaitingForEndOfSample;
static u_int MusicSPU2BufferStart;
static VagDataT VagData[5];
static u_int MaxVagDataSize;
static u_int SPU2BufferAddrs[2];
static byte *LoadedVagData;
static int IngameSFXSRAMAddrs[53];
static int BackgroundSRAMAddrs[2];
static int DriftCrowdVolume;
static ChStatusT ChStatus;
static long ChLastCallTime;
int SoundsOkay;
int CrowdSoundLevel;

static const int IngameSFXSizes[53];
static const int IngameSFXPitches[53];
static const char IngameChantLoopFlags[14];

/*
================
IOPSPUEndTransferCallback

guess: Wakes the sound thread when the transfer from the IOP to sound memory ends
================
*/
static void IOPSPUEndTransferCallback(void *ignore)
{
    iWakeupThread(MyThreadID);
}

/*
================
LoadSoundDataFileIntoSRAM

Loads a file into sound memory, in two parts if the whole file won't fit on the IOP.
Returns the file size rounded up to the next multiple of 64 bytes.
================
*/
static int LoadSoundDataFileIntoSRAM(char *fname, int spu_addr)
{
    int file;
    int sfx_size;
    int iop_buffer;
    char full_fname[64];
    byte *sfx_data;
    byte *sfx_data_ptr;
    sceSifDmaData me_cai_del_cielo;
    int half_sfx_size;
    int this_size;
    int id;
    int half;
    int sientete_mi_amor;

    file = OpenFile(fname);
    sfx_size = FileSize(file);
    sfx_size = (sfx_size + 63) & 0xFFFFFFC0;
    CloseFile(file);

    if ((iop_buffer = (int) sceSifAllocIopHeap(sfx_size))) {
        printf("Can alloc %d. Let's do it all in one go!\n", sfx_size);
        printf("Alloced IOP memory 0x%x\n", iop_buffer);

        sprintf(full_fname, "cdrom0:%s", fname);
        while (sceSifLoadIopHeap(full_fname, (void *) iop_buffer) < 0) {
            printf("Can't load PCM file '%s' to iop heap\n", full_fname);
            sceGsSyncV(0);
        }

        sceSdRemote(1, rSdVoiceTrans, 0, SD_TRANS_MODE_WRITE, iop_buffer, spu_addr, sfx_size);
        sceSdRemote(1, rSdVoiceTransStatus, 0, 1);
        sceSifFreeIopHeap((void *) iop_buffer);
    } else {
        printf("Can't alloc %d. Let's do it in two halves!\n", sfx_size);

        half_sfx_size = sfx_size / 2;
        half_sfx_size = (half_sfx_size + 63) & 0xFFFFFFC0;
        while (!(iop_buffer = (int) sceSifAllocIopHeap(half_sfx_size))) {
            printf("Can't alloc heap for even half!\n");
        }

        ReadWholeFile(fname, &sfx_data, MEMORY_MANUAL_FREE);
        this_size = half_sfx_size;
        sfx_data_ptr = sfx_data;

        for (half = 0; half < 2; half++) {
            me_cai_del_cielo.data = sfx_data_ptr;
            me_cai_del_cielo.addr = (void *) iop_buffer;
            me_cai_del_cielo.size = this_size;
            me_cai_del_cielo.mode = 0;

            if (!(id = sceSifSetDma(&me_cai_del_cielo, 1))) {
                printf("Queuing failed\n");
                exit(0);
            }
            printf("Queuing identifier = %d\n", id);

            do {
                sientete_mi_amor = sceSifDmaStat(id);
                printf("sceSifDmaStat returns %d\n", sientete_mi_amor);
            } while (sientete_mi_amor >= 0);

            printf("iop_buffer = 0x%x\n", iop_buffer);
            printf("this_size = %d\n", this_size);

            // BUG: this is the size of the whole file, though the buffer has only half of it
            sceSdRemote(1, rSdVoiceTrans, 0, SD_TRANS_MODE_WRITE, iop_buffer, spu_addr, sfx_size);
            printf("Done.\n");
            sceSdRemote(1, rSdVoiceTransStatus, 0, 1);

            sfx_data_ptr += this_size;
            spu_addr += this_size;
            this_size = sfx_size - this_size;
        }

        FreeMemory(&sfx_data);
        sceSifFreeIopHeap((void *) iop_buffer);
    }
    return sfx_size;
}

/*
================
LoadSFXVags

Loads the sound effects and sets aside the space after them for music
================
*/
static void LoadSFXVags(void)
{
    int sfx_size;    // our name

    sfx_size = LoadSoundDataFileIntoSRAM("\\SOUND\\000000.VAG;1", SAMPLES_START);
    MusicSPU2BufferStart = SAMPLES_START + sfx_size;
}

/*
================
LoadMusicVags

Loads the song at the address left by LoadSFXVags
================
*/
static void LoadMusicVags(void)
{
    MaxVagDataSize = 0;
    LoadSoundDataFileIntoSRAM("\\SOUND\\SONG.VAG;1", MusicSPU2BufferStart);
    FlushCache(WRITEBACK_DCACHE);
}

/*
================
FreeMusicVags

Does nothing
================
*/
static void FreeMusicVags(void)
{
}

/*
================
TransferVagToIOPBuffer

Ends the game: nothing may call it any more
================
*/
static void TransferVagToIOPBuffer(VagDataT *vag_data)
{
    sceSifDmaData me_cai_del_cielo;    // nothing reads it

    printf("NO NO NO");
    exit(0);
}

/*
================
TransferVagToSPU2Buffer

Ends the game: nothing may call it any more
================
*/
static void TransferVagToSPU2Buffer(VagDataT *vag_data, u_int SPU2_addr)
{
    printf("NO NO NO2\n");
    exit(0);

    // guess: what stood here. Proven is that something did: with nothing behind it, the call of exit() would be a jump
    sceSdRemote(1, rSdVoiceTrans, 0, SD_TRANS_MODE_WRITE, vag_data->VagData, SPU2_addr, vag_data->Size);
}

/*
================
BlockRemoteCalls

Ends the game: nothing may call it any more
================
*/
static void BlockRemoteCalls(void)
{
    printf("NO NO NO3\n");
    exit(0);

    // guess: the conditions and the last line. Proven are the two texts, which stand here in the executable though no code reads them
    if (RemoteCallsBlocked) {
        printf("I think this is going to go wrong!...\n");
    }
    while (WaitingForEndOfSample) {
        printf("Waiting to make sound call...\n");
    }
    RemoteCallsBlocked = 1;
}

/*
================
UnblockRemoteCalls

Ends the game: nothing may call it any more
================
*/
static void UnblockRemoteCalls(void)
{
    printf("NO NO NO3");
    exit(0);

    // guess: what stood here. Proven is that something did: with nothing behind it, the call of exit() would be a jump
    RemoteCallsBlocked = 0;
}

/*
================
ChangeMusicVolume

Applies the player's music volume setting to both speakers
================
*/
void ChangeMusicVolume(void)
{
    switch (MenuVarsForSound.VolumeMusic) {
    case 0:
        ChangeSampleVolumeLR(1, 0, 0, 0);
        break;
    case 1:
        ChangeSampleVolumeLR(1, 0, 25, 25);
        break;
    case 2:
        ChangeSampleVolumeLR(1, 0, 50, 50);
        break;
    case 3:
        ChangeSampleVolumeLR(1, 0, 100, 100);
        break;
    }
}

/*
================
ChangeBellVol

Applies the player's bell volume setting to both speakers
================
*/
void ChangeBellVol(void)
{
    switch (MenuVarsForSound.VolumeBell) {
    case 0:
        ChangeSampleVolumeLR(0, 0, 0, 0);
        break;
    case 1:
        ChangeSampleVolumeLR(0, 0, 25, 25);
        break;
    case 2:
        ChangeSampleVolumeLR(0, 0, 50, 50);
        break;
    case 3:
        ChangeSampleVolumeLR(0, 0, 100, 100);
        break;
    }
}

/*
================
ChangeSampleVolumeLR

Sets the left and right volumes of a voice as percentages of full volume
================
*/
static void ChangeSampleVolumeLR(int Core, int Voice, u_int voll, u_int volr)
{
    voll = voll * 0x3FFF / 100;
    volr = volr * 0x3FFF / 100;

    sceSdRemote(1, rSdSetParam, Core | (Voice << 1) | SD_VP_VOLL, voll);
    sceSdRemote(1, rSdSetParam, Core | (Voice << 1) | SD_VP_VOLR, volr);
}

/*
================
ChangeSampleVolumeLR_UserVol

Sets the left and right volumes of a voice from percentages, scaled by the
player's sound effects volume setting
================
*/
static void ChangeSampleVolumeLR_UserVol(int Core, int Voice, u_int voll, u_int volr)
{
    voll = voll * 0x3FFF / 100;
    volr = volr * 0x3FFF / 100;

    switch (MenuVarsForSound.VolumeSfx) {
    case 0:
        volr = 0;
        voll = 0;
        break;
    case 1:
        volr >>= 2;
        voll >>= 2;
        break;
    case 2:
        volr >>= 1;
        voll >>= 1;
        break;
    }

    sceSdRemote(1, rSdSetParam, Core | (Voice << 1) | SD_VP_VOLL, voll);
    sceSdRemote(1, rSdSetParam, Core | (Voice << 1) | SD_VP_VOLR, volr);
}

/*
================
PlaySampleVolumeLR

Starts a sample at the given address in sound memory with separate volume
percentages for the left and right speakers
================
*/
static void PlaySampleVolumeLR(int Core, int Voice, u_int addr, u_int voll, u_int volr)
{
    sceSdRemote(1, rSdSetAddr, Core | (Voice << 1) | SD_VA_SSA, addr);
    ChangeSampleVolumeLR(Core, Voice, voll, volr);
    sceSdRemote(1, rSdSetSwitch, Core | SD_S_KON, 1 << Voice);
}

/*
================
PlaySampleVolume

Plays a sample at the same percentage of full volume on both speakers
================
*/
static void PlaySampleVolume(int Core, int Voice, u_int addr, u_int vol)
{
    PlaySampleVolumeLR(Core, Voice, addr, vol, vol);
}

/*
================
PlaySample

Plays a sample at full volume on both speakers
================
*/
static void PlaySample(int Core, int Voice, u_int addr)
{
    PlaySampleVolume(Core, Voice, addr, 100);
}

/*
================
StopSample

Stops the sample playing on the selected voice
================
*/
static void StopSample(int Core, int Voice)
{
    sceSdRemote(1, rSdSetSwitch, Core | SD_S_KOFF, 1 << Voice);
}

/*
================
SetSamplePitch

Sets the playback pitch of one voice on the selected sound core
================
*/
static void SetSamplePitch(int Core, int Voice, int pitch)
{
    sceSdRemote(1, rSdSetParam, Core | SD_VP_PITCH | (Voice << 1), pitch);
}

/*
================
InitSoundStuff

Starts the sound system and restores the default volumes for effects, music and the menu bell
================
*/
void InitSoundStuff(void)
{
    int thread_id;    // our name

    MenuVarsForSound.VolumeSfx = 2;
    MenuVarsForSound.VolumeMusic = 2;
    MenuVarsForSound.VolumeBell = 1;

    sceSdRemoteInit();
    sceSifInitIopHeap();

    sceSdRemote(1, rSdInit, 0);

    // Both cores use full master volume. The player's settings apply to individual voices.
    sceSdRemote(1, rSdSetParam, 0 | SD_P_MVOLL, 0x3FFF);
    sceSdRemote(1, rSdSetParam, 1 | SD_P_MVOLL, 0x3FFF);
    sceSdRemote(1, rSdSetParam, 0 | SD_P_MVOLR, 0x3FFF);
    sceSdRemote(1, rSdSetParam, 1 | SD_P_MVOLR, 0x3FFF);

    thread_id = GetThreadId();
    ChangeThreadPriority(thread_id, 20);

    RemoteThreadID = sceSdRemoteCallbackInit(10);
    printf("RemoteThreadID = %d\n", RemoteThreadID);
}

/*
================
MusicPollFunction

Ends the game: nothing may call it any more
================
*/
static void MusicPollFunction(void)
{
    printf("NO NO NO MusicPollFunction\n");
    exit(0);

    // guess: what stood here. Proven is that something did: with nothing behind it, the call of exit() would be a jump
    if (VSyncCallbackWakesThread) {
        iWakeupThread(MyThreadID);
    }
}

/*
================
ComienzaLaMusica

Loads the menu bell and starts the menu music at the chosen volume.
The music setting must be between 0 and 3.
================
*/
void ComienzaLaMusica(void)
{
    int i;
    int vol;
    int thread_id;    // our name

    thread_id = GetThreadId();
    ChangeThreadPriority(thread_id, 20);

    for (i = 0; i < 24; i++) {
        SetSamplePitch(0, i, 2048);
        SetSamplePitch(1, i, 2048);
    }

    LoadSFXVags();
    LoadMusicVags();

    switch (MenuVarsForSound.VolumeMusic) {
    case 0:
        vol = 0;
        break;
    case 1:
        vol = 25;
        break;
    case 2:
        vol = 50;
        break;
    case 3:
        vol = 100;
        break;
    }
    PlaySampleVolume(1, 0, MusicSPU2BufferStart + SAMPLE_HEADER, vol);
}

/*
================
ParaLaMusica

Stops the menu music and bell, leaving both in sound memory
================
*/
void ParaLaMusica(void)
{
    StopSample(1, 0);
    StopSample(0, 0);
    FreeMusicVags();
}

/*
================
PlayMenuBeep

Plays the menu bell at the player's chosen volume
================
*/
void PlayMenuBeep(void)
{
    switch (MenuVarsForSound.VolumeBell) {
    case 0:
        PlaySampleVolume(0, 0, SAMPLES_START + SAMPLE_HEADER, 0);
        break;
    case 1:
        PlaySampleVolume(0, 0, SAMPLES_START + SAMPLE_HEADER, 25);
        break;
    case 2:
        PlaySampleVolume(0, 0, SAMPLES_START + SAMPLE_HEADER, 50);
        break;
    case 3:
        PlaySampleVolume(0, 0, SAMPLES_START + SAMPLE_HEADER, 100);
        break;
    }
}

static const int IngameSFXSizes[53] = {
    42880, 81984, 35696, 39760, 12288, 46512, 51088, 44528, 45040, 23872, 35040, 27728, 21888, 86080, 512, 3232,
    1376, 3376, 5664, 3056, 6880, 5808, 11984, 1136, 3632, 5664, 16096, 1408, 5168, 4048, 5584, 11008, 40688,
    16832, 16176, 25584, 25584, 16672, 49680, 40064, 47712, 24720, 9056, 26464, 19760, 17776, 39472, 896, 32144,
    10624, 38016, 24608
};

static const int IngameSFXPitches[53] = {
    1882, 1882, 1882, 1882, 1882, 1882, 1882, 1882, 1882, 1882, 1882, 1882, 1882, 1882, 3763, 3763, 3763, 3763,
    3763, 3763, 3763, 3763, 3763, 3763, 3763, 3763, 3763, 3763, 3763, 3763, 3763, 3763, 3763, 512, 512, 512, 512,
    512, 512, 512, 512, 512, 1882, 512, 512, 512, 512, 512, 941, 941, 941
};

static const char IngameChantLoopFlags[14] = { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };

/*
================
LoadInGameSFX

Replaces the menu sounds with the match effects and two different crowd recordings chosen at random
================
*/
void LoadInGameSFX(void)
{
    int i;
    int sram_addr;
    char fname[64];
    int last_picked;
    int picked;
    int size;    // our name

    LoadSoundDataFileIntoSRAM("\\SOUND\\SFX.DAT;1", SAMPLES_START);
    sram_addr = SAMPLES_START;

    for (i = 0; i < 53; i++) {
        IngameSFXSRAMAddrs[i] = sram_addr + SAMPLE_HEADER;
        sram_addr += IngameSFXSizes[i];
    }

    last_picked = -1;
    for (i = 0; i < 2; i++) {
        do {
            picked = rand() % 4;
        } while (picked == last_picked);

        sprintf(fname, "\\SOUND\\PACKEDC%d.VAG;1", picked + 1);
        last_picked = picked;

        BackgroundSRAMAddrs[i] = sram_addr + SAMPLE_HEADER;
        size = LoadSoundDataFileIntoSRAM(fname, sram_addr);
        sram_addr += size;
    }

    DriftCrowdVolume = 0;
}

/*
================
InitChStatus

Marks the crowd as ready for a new chant and starts timing from the current tick
================
*/
static void InitChStatus(void)
{
    ChStatus.Status = 0;
    ChLastCallTime = InterruptCounter;
}

/*
================
InitCrowdSFX

Starts a different crowd recording in each speaker unless the player is practising.
The sound effects volume setting must be between 0 and 3.
================
*/
void InitCrowdSFX(void)
{
    short vol;

    if (GetEnterInfo()->PlayOptions.PracticeType == NO_PRACTICE) {
        SetSamplePitch(1, 0, 1882);
        SetSamplePitch(1, 1, 1882);

        switch (MenuVarsForSound.VolumeSfx) {
        case 0:
            vol = 0;
            break;
        case 1:
            vol = 25;
            break;
        case 2:
            vol = 50;
            break;
        case 3:
            vol = 100;
            break;
        }

        PlaySampleVolumeLR(1, 0, BackgroundSRAMAddrs[0], vol, 0);
        PlaySampleVolumeLR(1, 1, BackgroundSRAMAddrs[1], 0, vol);
        InitChStatus();
    }
}

/*
================
StopCrowdSFX

Silences every voice on both sound cores, including the other match effects
================
*/
void StopCrowdSFX(void)
{
    int i;

    for (i = 0; i < 24; i++) {
        StopSample(0, i);
        StopSample(1, i);
    }
}

/*
================
LimitPan

Returns the pan limited to RangeLimit on either side of centre
================
*/
static int LimitPan(int PanVol, int RangeLimit)
{
    if (PanVol < -RangeLimit) {
        return -RangeLimit;
    } else if (PanVol > RangeLimit) {
        return RangeLimit;
    } else {
        return PanVol;
    }
}

/*
================
LeftVolume

Returns the left speaker's volume as the sound pans right, reaching silence at 100
================
*/
static int LeftVolume(int Volume, int Pan)
{
    if (Pan <= 0) {
        return Volume;
    }
    return Volume * (100 - Pan) / 100;
}

/*
================
RightVolume

Returns the right speaker's volume as the sound pans left, reaching silence at -100
================
*/
static int RightVolume(int Volume, int Pan)
{
    if (Pan >= 0) {
        return Volume;
    }
    Pan = -Pan;
    return Volume * (100 - Pan) / 100;
}

/*
================
PlayIngameSFXInternal

Plays a match effect at its preset pitch on the chosen voice.
The left and right volumes are percentages of full volume.
================
*/
static void PlayIngameSFXInternal(int core, int voice, int num, int voll, int volr)
{
    int addr;    // our name

    SetSamplePitch(core, voice, IngameSFXPitches[num]);
    addr = IngameSFXSRAMAddrs[num];
    PlaySampleVolumeLR(core, voice, addr, voll, volr);
}

/*
================
PlayIngameSFXLR

Plays a match effect at separate left and right volumes, cycling through the 24 voices on core 0
================
*/
static void PlayIngameSFXLR(int num, int voll, int volr)
{
    static int voice = 0;

    PlayIngameSFXInternal(0, voice, num, voll, volr);
    voice = (voice + 1) % 24;
}

/*
================
PlayIngameSFX

Plays a match effect at the same volume in both speakers
================
*/
static void PlayIngameSFX(int num, int vol)
{
    PlayIngameSFXLR(num, vol, vol);
}

/*
================
PlayIngameSFX_UserVolume

Plays a match effect at a quarter, half or all of the requested volume.
When the player turns effects off, the sample takes up no voice.
================
*/
static void PlayIngameSFX_UserVolume(int num, int vol)
{
    switch (MenuVarsForSound.VolumeSfx) {
    case 0:
        break;
    case 1:
        PlayIngameSFXLR(num, vol / 4, vol / 4);
        break;
    case 2:
        PlayIngameSFXLR(num, vol / 2, vol / 2);
        break;
    case 3:
        PlayIngameSFXLR(num, vol, vol);
        break;
    }
}

/*
================
PlayIngameSFX_ASR

Starts a looping chant in silence. ASR_Update fades it in and out using the
left and right volumes given here.
================
*/
static void PlayIngameSFX_ASR(int num, int voll, int volr)
{
    ChStatusT *info;

    PlayIngameSFXInternal(1, 2, num, 0, 0);
    info = &ChStatus;
    info->Status = 1;
    info->VolumeL = voll;
    info->VolumeR = volr;
    info->Timer = 0;
}

/*
================
ASR_Update

Fades the chant in over 100 ticks, holds it for 450 and fades it out over 250.
Call it even between chants to keep track of the time since the last update.
================
*/
static void ASR_Update(void)
{
    ChStatusT *info;
    long ThisCallTime = InterruptCounter;
    float Vol;

    info = &ChStatus;
    info->Timer += ThisCallTime - ChLastCallTime;

    switch (info->Status) {
    case 0:
        break;

    case 1:
        if (info->Timer < 100) {
            Vol = info->Timer / 100.0f;
            Vol *= 0.85;

            if (Vol > 1.0) {
                Vol = 1.0;
            } else if (Vol < 0.0) {
                Vol = 0.0;
            }
            ChangeSampleVolumeLR_UserVol(1, 2, info->VolumeL * Vol, info->VolumeR * Vol);
        } else {
            printf("Holding chant\n");
            info->Status = 2;
            info->Timer = 0;

            Vol = 1.0;
            Vol *= 0.85;

            if (Vol > 1.0) {
                Vol = 1.0;
            } else if (Vol < 0.0) {
                Vol = 0.0;
            }
            ChangeSampleVolumeLR_UserVol(1, 2, info->VolumeL * Vol, info->VolumeR * Vol);
        }
        break;

    case 2:
        if (info->Timer >= 450) {
            printf("Fading down chant\n");
            info->Status = 3;
            info->Timer = 0;
        }
        break;

    case 3:
        if (info->Timer >= 250) {
            printf("Stopping chant\n");
            info->Status = 0;
            StopSample(1, 2);
            break;
        }

        Vol = (250 - info->Timer) / 250.0f;
        Vol *= 0.85;

        if (Vol > 1.0) {
            Vol = 1.0;
        } else if (Vol < 0.0) {
            Vol = 0.0;
        }
        ChangeSampleVolumeLR_UserVol(1, 2, info->VolumeL * Vol, info->VolumeR * Vol);
        break;

    default:
        ExitPrintf("ASR_Update(): unknown status");
    }

    ChLastCallTime = ThisCallTime;
}

/*
================
CrowdSFX

Pans the crowd with the ball and lets the noise rise faster than it dies away.
If the crowd is still excited when the timer runs out, it starts a chant.
Practice has no crowd.
================
*/
void CrowdSFX(void)
{
    int Pan;
    int Vol;

    if (GetEnterInfo()->PlayOptions.PracticeType == NO_PRACTICE) {
        Pan = (sprite[35].xpos - CENTRELINE_X) * 70 / (PITCH_WIDTH / 2);
        Pan = LimitPan(Pan, 70);

        if (Excitement > DriftCrowdVolume) {
            DriftCrowdVolume += 20;
        }
        if (Excitement < DriftCrowdVolume) {
            DriftCrowdVolume -= 3;
        }

        Vol = DriftCrowdVolume / 20;
        if (Vol > 100) {
            Vol = 100;
        }
        if (Vol < 10) {
            Vol = 10;
        }

        switch (MenuVarsForSound.VolumeSfx) {
        case 0:
            Vol = 0;
            break;
        case 1:
            Vol /= 4;
            break;
        case 2:
            Vol /= 2;
            break;
        }

        if (Excitement) {
            Excitement--;
        }
        SetUpMinFever(possession, xball, yball);
        if (Excitement < 0) {
            Excitement = 0;
        }

        ChangeSampleVolumeLR(1, 0, LeftVolume(Vol, Pan), 0);
        ChangeSampleVolumeLR(1, 1, 0, RightVolume(Vol, Pan));

        if (ChStatus.Status == 0) {
            if (ExcitementTimer) {
                ExcitementTimer--;

                if (ExcitementTimer == 0 && Excitement > 500) {
                    int Chant = rand() % 14;    // our name

                    printf("Chosen chant %d\n", Chant);
                    Pan = rand() % 80 - 40;

                    if (IngameChantLoopFlags[Chant]) {
                        PlayIngameSFX_ASR(Chant, LeftVolume(Vol, Pan), RightVolume(Vol, Pan));
                    } else {
                        PlayIngameSFXLR(Chant, LeftVolume(Vol, Pan), RightVolume(Vol, Pan));
                    }
                }
            }
        }
        ASR_Update();
    }
}

/*
================
IngameSFX

Plays the sounds of the ball, the referee and the crowd as play unfolds.
The strength of a shot and how close it comes to goal affect the crowd's reaction.
================
*/
void IngameSFX(short SFXType, short TheTeam)
{
    short temp;
    short temp2;

    if (SFXType > 40) {
        return;
    }

    // Events 0 to 18 use the samples in order after the fourteen chants.
    switch (SFXType) {
    case 0:
        temp = abs(zvball / 12288);
        temp /= 10;
        if (temp > 10) {
            temp = 10;
        }
        if (temp > 0) {
            PlayIngameSFX_UserVolume(14, temp * 10);
        }
        break;

    case 1:
        temp = ball_speed / 2;
        if (temp > 10) {
            temp = 10;
        }
        if (temp > 0) {
            PlayIngameSFX_UserVolume(15, temp * 10);
        }
        break;

    case 4:
        temp = ball_speed;
        if (temp > 10) {
            temp = 10;
        }
        if (temp > 0) {
            PlayIngameSFX_UserVolume(18, temp * 10);
        }
        break;

    case 3:
        temp = ball_speed;
        if (temp > 10) {
            temp = 10;
        }
        if (temp > 0) {
            PlayIngameSFX_UserVolume(17, temp * 10);
        }
        break;

    case 2:
        temp = ball_speed;
        if (temp > 10) {
            temp = 10;
        }
        if (temp > 0) {
            PlayIngameSFX_UserVolume(16, temp * 10);
        }
        break;

    case 6:
        temp = ball_speed;
        if (temp > 10) {
            temp = 10;
        }
        if (temp > 0) {
            PlayIngameSFX_UserVolume(20, temp * 10);
        }
        break;

    case 7:
        temp = ball_speed;
        if (temp > 10) {
            temp = 10;
        }
        if (temp > 0) {
            PlayIngameSFX_UserVolume(21, temp * 10);
        }
        break;

    case 10:
        temp = ball_speed;
        if (temp > 10) {
            temp = 10;
        }
        if (temp > 0) {
            PlayIngameSFX_UserVolume(24, temp * 10);
        }
        break;

    case 5:
        temp = ball_speed;
        if (temp > 10) {
            temp = 10;
        }
        if (temp > 0) {
            PlayIngameSFX_UserVolume(19, temp * 10);
        }
        break;

    case 9:
        temp = ball_speed / 2;
        if (temp > 10) {
            temp = 10;
        }
        if (temp > 0) {
            PlayIngameSFX_UserVolume(23, temp * 10);
        }
        break;

    case 8:
        temp = rand() % 3 + 5;
        if (temp > 10) {
            temp = 10;
        }
        if (temp > 0) {
            PlayIngameSFX_UserVolume(22, temp * 10);
        }
        break;

    case 16:
        AddToExcitement(250);
        PlayIngameSFX_UserVolume(30, 50);
        break;

    case 17:
        AddToExcitement(250);
        PlayIngameSFX_UserVolume(31, 50);
        break;

    case 18:
        AddToExcitement(250);
        PlayIngameSFX_UserVolume(32, 50);
        break;

    case 11:
        temp = rand() % 3 + 3;
        if (temp > 10) {
            temp = 10;
        }
        if (temp > 0) {
            PlayIngameSFX_UserVolume(25, temp * 10);
        }
        break;

    case 15:
        temp = rand() % 3 + 3;
        if (temp > 10) {
            temp = 10;
        }
        if (temp > 0) {
            PlayIngameSFX_UserVolume(29, temp * 10);
        }
        break;

    case 12:
        temp = rand() % 3 + 3;
        if (temp > 10) {
            temp = 10;
        }
        if (temp > 0) {
            PlayIngameSFX_UserVolume(26, temp * 10);
        }
        break;

    case 14:
        temp = ball_speed;
        if (temp > 10) {
            temp = 10;
        }
        if (temp > 0) {
            PlayIngameSFX_UserVolume(28, temp * 10);
        }
        break;

    case 13:
        temp = ball_speed / 2;
        if (temp > 10) {
            temp = 10;
        }
        if (temp > 0) {
            PlayIngameSFX_UserVolume(27, temp * 10);
        }
        break;

    case 19:
        temp = 4;
        if (PracticeFlag) {
            temp = 0;
        }
        if ((rand() & 1) == 0) {
            PlayIngameSFX_UserVolume(33, temp * 10);
        } else {
            PlayIngameSFX_UserVolume(34, temp * 10);
        }
        break;

    case 27:
        temp = 9;
        temp = CrowdEffect(TheTeam, temp);
        if (PracticeFlag) {
            temp = 0;
        }

        // The shootout sounds like the rest of the match
        if (match_portion == 4) {
            PlayIngameSFX_UserVolume(41, temp);
        } else {
            PlayIngameSFX_UserVolume(41, temp);
        }
        break;

    case 29:
        temp2 = rand() % 3;
        temp = ball_speed + 2;
        AddToExcitement(temp * 100);

        if (temp > 10) {
            temp = 10;
        }
        temp = CrowdEffect(TheTeam, temp);
        if (PracticeFlag) {
            temp = 0;
        }

        if (temp2 == 0) {
            PlayIngameSFX_UserVolume(43, temp);
        } else if (temp2 == 1) {
            PlayIngameSFX_UserVolume(44, temp);
        } else {
            PlayIngameSFX_UserVolume(45, temp);
        }
        break;

    case 30:
        temp = 8;
        AddToExcitement(1200);
        temp = CrowdEffect(TheTeam, temp);
        if (PracticeFlag) {
            temp = 0;
        }
        PlayIngameSFX_UserVolume(41, temp);
        PlayIngameSFX_UserVolume(38, temp);
        break;

    case 35:
        temp = 8;
        if (PracticeFlag) {
            temp = 0;
        }
        PlayIngameSFX_UserVolume(48, temp * 10);
        break;

    case 26:
        temp = 8;
        temp = CrowdEffect(TheTeam, temp);
        if (PracticeFlag) {
            temp = 0;
        }
        PlayIngameSFX_UserVolume(38, temp);
        PlayIngameSFX_UserVolume(40, temp);
        break;

    case 21:
        temp2 = rand() % 3;

        // The further the ball is wide of the goal or above it, the quieter the crowd
        if (xball < GOALPOST_LEFT) {
            temp = GOALPOST_LEFT - xball;
            temp /= 32;
            if (temp > 10) {
                temp = 10;
            }
            temp = 10 - temp;
        } else if (xball > GOALPOST_RIGHT) {
            temp = xball - GOALPOST_RIGHT;
            temp /= 32;
            if (temp > 10) {
                temp = 10;
            }
            temp = 10 - temp;
        } else {
            temp = zball - 160;
            temp /= 32;
            if (temp < 0) {
                temp = 0;
            }
            if (temp > 10) {
                temp = 10;
            }
            temp = 10 - temp;
        }

        AddToExcitement(temp * 150);
        temp = CrowdEffect(TheTeam, temp);
        if (PracticeFlag) {
            temp = 0;
        }

        if (temp2 == 0) {
            PlayIngameSFX_UserVolume(35, temp);
        } else if (temp2 == 1) {
            PlayIngameSFX_UserVolume(36, temp);
        } else {
            PlayIngameSFX_UserVolume(37, temp);
        }
        break;

    case 22:
        temp2 = rand() % 3;

        if (xball < GOALPOST_LEFT) {
            temp = GOALPOST_LEFT - xball;
            temp /= 32;
            if (temp > 8) {
                temp = 8;
            }
            temp = 8 - temp;
        } else if (xball > GOALPOST_RIGHT) {
            temp = xball - GOALPOST_RIGHT;
            temp /= 32;
            if (temp > 8) {
                temp = 8;
            }
            temp = 8 - temp;
        } else {
            temp = zball - 160;
            temp /= 32;
            if (temp < 0) {
                temp = 0;
            }
            if (temp > 7) {
                temp = 7;
            }
            temp = 7 - temp;
        }

        temp = CrowdEffect(TheTeam, temp);
        if (PracticeFlag) {
            temp = 0;
        }

        if (temp2 == 0) {
            PlayIngameSFX_UserVolume(35, temp);
        } else if (temp2 == 1) {
            PlayIngameSFX_UserVolume(36, temp);
        } else {
            PlayIngameSFX_UserVolume(37, temp);
        }
        break;

    case 24:
        temp2 = rand() % 3;
        temp = 10;
        temp = CrowdEffect(TheTeam, temp);
        if (PracticeFlag) {
            temp = 0;
        }

        if (temp2 == 0) {
            PlayIngameSFX_UserVolume(38, temp);
            PlayIngameSFX_UserVolume(41, temp);
        } else if (temp2 == 1) {
            PlayIngameSFX_UserVolume(39, temp);
            PlayIngameSFX_UserVolume(41, temp);
        } else {
            PlayIngameSFX_UserVolume(40, temp);
            PlayIngameSFX_UserVolume(41, temp);
        }
        break;

    case 34:
        temp = 8;
        temp = CrowdEffect(TheTeam, temp);
        if (PracticeFlag) {
            temp = 0;
        }
        PlayIngameSFX_UserVolume(41, temp);
        break;

    case 33:
        PlayIngameSFX_UserVolume(47, 40);
        break;

    case 38:
        PlayIngameSFX_UserVolume(51, 70);
        break;

    case 39:
        PlayIngameSFX_UserVolume(52, 60);
        break;

    case 32:
        temp = 9;
        temp = CrowdEffect(TheTeam, temp);
        if (PracticeFlag) {
            temp = 0;
        }
        PlayIngameSFX_UserVolume(46, temp);
        break;

    case 37:
        temp = 6;
        temp = CrowdEffect(TheTeam, temp);
        if (PracticeFlag) {
            temp = 0;
        }
        PlayIngameSFX_UserVolume(50, temp);
        break;

    case 36:
        temp = strung[0] + strung[1];
        temp /= 2;
        if (temp > 10) {
            temp = 10;
        }
        temp = CrowdEffect(TheTeam, temp);
        if (PracticeFlag) {
            temp = 0;
        }
        PlayIngameSFX_UserVolume(49, temp);
        break;

    case 40:
        // BUG: temp has no value yet
        temp = CrowdEffect(TheTeam, temp);
        if (PracticeFlag) {
            temp = 0;
        }
        PlayIngameSFX_UserVolume(49, temp);
        break;
    }
}

/*
================
CrowdEffect

How loud a reaction of the crowd is, in percent, from its strength Basic, 0 to 10. TheTeam is the side that is glad, or -1.
It sets the size of the crowd and its mix to 5 each time, so what the player chose has no effect on the sound.
================
*/
short CrowdEffect(short TheTeam, short Basic)
{
    EnterGameInfoT *Info;

    Info = GetEnterInfo();
    Basic *= 10;

    Info->PlayOptions.Mix = 5;
    Info->PlayOptions.Crowd = 5;

    Basic *= Info->PlayOptions.Crowd * 10;
    Basic /= 100;

    // guess: the two ifs, after SetUpMinFever(): the smaller side of the crowd is quieter. Proven is that TheTeam was tested here. With a Mix of 5
    // nothing happens
    if (TheTeam == 0 && Info->PlayOptions.Mix < 5) {
        Basic *= Info->PlayOptions.Mix * 20;
        Basic /= 100;
    }
    if (TheTeam == 1 && Info->PlayOptions.Mix > 5) {
        Basic *= (100 - Info->PlayOptions.Mix * 10) * 2;
        Basic /= 100;
    }

    return Basic;
}

/*
================
ProcessIngameSFX

Does nothing. IngameSFX plays each effect as the event happens.
================
*/
void ProcessIngameSFX(void)
{
}

/*
================
UninitIngameSFX

Does nothing. StopCrowdSFX stops the match sounds.
================
*/
void UninitIngameSFX(void)
{
}

/*
================
InitIngameSFX

Does nothing. LoadInGameSFX loads the match sounds.
================
*/
void InitIngameSFX(void)
{
}

/*
================
UninitSoundStuff

Silences all 24 voices on each sound core and leaves the samples in sound memory
================
*/
void UninitSoundStuff(void)
{
    int ch;

    for (ch = 0; ch < 24; ch++) {
        StopSample(1, ch);
        StopSample(0, ch);
    }
}
