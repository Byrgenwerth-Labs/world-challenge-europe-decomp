// disk.c -- memory card saves and their icons

#include "common.h"

static int ascii2sjis(unsigned char ascii_code);
static short SwapBytes(short x);
static void GetWildCardFileName(char *name, short type);
static void GetFileName(char *name, int filenum, short type);
static void GetDirectoryName(char *name, int filenum, short type);
static void GetIconSysFileName(char *name, int number, short type);
static void GetIconFileName(char *name, int number, short type);
static void CalcTotalSizeOfIconFiles(void);
static int GetFileSizeFromDescription(char *desc);
static int GetNextFilenum(int type);
static short AreWeOkayToSave(void);
static void WarningMessage(short okay);
static void AndTheRest(uint32 size, short file_type);
static int SaveLeagueTableFixturesCallback(NewDisk_CallbackInfoT *cbdata);
static int SaveCupTableFixturesCallback(NewDisk_CallbackInfoT *cbdata);
static int SaveWorldCupGroupTableCallback(NewDisk_CallbackInfoT *cbdata);
static int SaveWorldCupKnockOutTableCallback(NewDisk_CallbackInfoT *cbdata);
static int SaveQualifierLeagueTableCallback(NewDisk_CallbackInfoT *cbdata);
static int SaveQualifierPlayOffTableCallback(NewDisk_CallbackInfoT *cbdata);

static char typechars[] = { 'C', 'U', 'L', 'T', 'X' };    // for each FileTypeT, in the name of its saves
static short IconFileNumbers[5] = { 0, 1, 2, 3, 4 };
static char *IconFileNamesOnDisk[5] = {
    "\\CARDICON\\WORLDQ.ICO;1", "\\CARDICON\\LEAGUE.ICO;1", "\\CARDICON\\WORLD.ICO;1", "\\CARDICON\\CUP.ICO;1",
    "\\CARDICON\\TEAMEDIT.ICO;1"
};
static unsigned short ascii_table[3][2] = {
    { 0x824F, '0' },
    { 0x8260, 'A' },
    { 0x8281, 'a' }
};
static unsigned char WestEuropeAscii[] = {    // the letters from 0xC0 on without their accents
    'A', 'A', 'A', 'A', 'A', 'A', ' ', 'C', 'E', 'E', 'E', 'E', 'I', 'I', 'I', 'I',
    ' ', 'N', 'O', 'O', 'O', 'O', 'O', ' ', ' ', 'U', 'U', 'U', 'U', 'Y', ' ', 'B',
    'a', 'a', 'a', 'a', 'a', 'a', ' ', 'c', 'e', 'e', 'e', 'e', 'i', 'i', 'i', 'i',
    ' ', 'n', 'o', 'o', 'o', 'o', 'o', ' ', ' ', 'u', 'u', 'u', 'u', 'y', ' ', ' '
};
static unsigned short ascii_k_table[] = {
    0x8140, 0x8149, 0x8168, 0x8194, 0x8190, 0x8193, 0x8195, 0x8166, 0x8169, 0x816A, 0x8196,
    0x817B, 0x8143, 0x817C, 0x8144, 0x815E, 0x8146, 0x8147, 0x8171, 0x8181, 0x8172, 0x8148,
    0x8197, 0x816D, 0x818F, 0x816E, 0x814F, 0x8151, 0x8165, 0x816F, 0x8162, 0x8170, 0x8150
};
char SaveTeam[16];
PS2CardDirectoryT PS2CardDirectory;
int CardSaveTotalSize;
int CardSaveSpaceRequired;
PS2CardDirectoryT PS2CardDirectory2;
byte *CardSaveFileBuffer;
static byte *AllocatedCardSaveFileBuffer;
static int CardSaveFileSize;
static int IconFileSizes[5];

/*
================
ascii2sjis

Converts a character to full-width Shift JIS, dropping accents from Western
European letters. Returns zero if the character has no mapping.
================
*/
static int ascii2sjis(unsigned char ascii_code)
{
    int sjis_code = 0;
    unsigned char stmp = 0;
    unsigned char stmp2 = 0;

    if (ascii_code >= 0xC0) {
        ascii_code = WestEuropeAscii[ascii_code - 0xC0];
    }

    // stmp: digits, capitals or small letters. stmp2, for everything else: 1 and the digits and letters in front of it
    if (ascii_code >= ' ' && ascii_code <= '/') {
        stmp2 = 1;
    } else if (ascii_code >= '0' && ascii_code <= '9') {
        stmp = 0;
    } else if (ascii_code >= ':' && ascii_code <= '@') {
        stmp2 = 11;
    } else if (ascii_code >= 'A' && ascii_code <= 'Z') {
        stmp = 1;
    } else if (ascii_code >= '[' && ascii_code <= '`') {
        stmp2 = 37;
    } else if (ascii_code >= 'a' && ascii_code <= 'z') {
        stmp = 2;
    } else if (ascii_code >= '{' && ascii_code <= '~') {
        stmp2 = 63;
    } else {
        printf("bad ASCII code 0x%x\n", ascii_code);
        return 0;
    }

    if (stmp2) {
        sjis_code = ascii_k_table[ascii_code - 0x1F - stmp2];
    } else {
        sjis_code = ascii_table[stmp][0] + ascii_code - ascii_table[stmp][1];
    }
    return sjis_code;
}

/*
================
SwapBytes

Returns the 16-bit value with its two bytes exchanged
================
*/
static short SwapBytes(short x)
{
    return ((x & 0xFF) << 8) + ((x & 0xFF00) >> 8);
}

/*
================
GetWildCardFileName

Writes the search pattern for all memory card saves of the given type
================
*/
static void GetWildCardFileName(char *name, short type)
{
    sprintf(name, "/BESLES-50852%cN\?\?\?", typechars[type]);
}

/*
================
GetFileName

Writes the path to the save data file, which has the same name as its directory
================
*/
static void GetFileName(char *name, int filenum, short type)
{
    sprintf(name, "/BESLES-50852%cN%03d/BESLES-50852%cN%03d",
            typechars[type], filenum, typechars[type], filenum);
}

/*
================
GetDirectoryName

Writes the memory card directory path for a numbered save of the given type
================
*/
static void GetDirectoryName(char *name, int filenum, short type)
{
    sprintf(name, "/BESLES-50852%cN%03d", typechars[type], filenum);
}

/*
================
GetIconSysFileName

Writes the path to the file that describes the save's memory card icon
================
*/
static void GetIconSysFileName(char *name, int number, short type)
{
    sprintf(name, "/BESLES-50852%cN%03d/icon.sys", typechars[type], number);
}

/*
================
GetIconFileName

Writes the path to the save's icon on the memory card
================
*/
static void GetIconFileName(char *name, int number, short type)
{
    sprintf(name, "/BESLES-50852%cN%03d/icon1.ico", typechars[type], number);
}

/*
================
CalcTotalSizeOfIconFiles

Records how much card space each save type needs for its icon, rounded up
to the next whole kilobyte
================
*/
static void CalcTotalSizeOfIconFiles(void)
{
    short count;
    int size;
    int fh;

    for (count = 0; count < 5; count++) {
        fh = OpenFile(IconFileNamesOnDisk[IconFileNumbers[count]]);
        size = FileSize(fh);
        CloseFile(fh);

        size = (size + 1023) / 1024;
        IconFileSizes[count] = size;
        printf("IconFileSizes [%d] = %d\n", count, size);
    }
}

/*
================
InitCardAccess

Starts memory card access and works out the space needed for each save icon
================
*/
void InitCardAccess(void)
{
    int Ret;

    Ret = sceMcInit();
    if (Ret) {
        ExitPrintf("sceMcInit failed: %d\n", Ret);
    } else {
        printf("sceMcInit succeeded!\n");
    }

    CalcTotalSizeOfIconFiles();
}

/*
================
GetFileSizeFromDescription

Reads the size in kilobytes from a save description ending in " KB"
================
*/
static int GetFileSizeFromDescription(char *desc)
{
    int here;

    here = strlen(desc) - 5;
    while (desc[here] >= '0' && desc[here] <= '9') {
        here--;
    }
    return atoi(&desc[here + 1]);
}

/*
================
ReadCardDirectory

Lists the saves on the card and records how much space they use. A negative
filetype lists every kind of save. The space totals include all kinds even
when the menu only shows one.
================
*/
void ReadCardDirectory(short slot, short filetype, PS2CardDirectoryT *dir)
{
    char search_name[64];
    char load_name[64];
    int type;
    static sceMcTblGetDir table;
    CardFileT *file;
    int ret;
    int card_type;
    int free;
    int fd;    // our name

    dir->Status = CARD_NONE;
    dir->NumberOfFiles = 0;
    dir->UsedClusters = 0;
    dir->LargestFileSize = 0;

    CardSaveSpaceRequired = CardSaveTotalSize;

    ret = sceMcGetInfo(slot, 0, &card_type, &free, NULL);
    printf("\nfrees cluster %d", free);
    if (ret) {
        printf("sceMcGetInfo failed: %d.\n", ret);
        return;
    }

    sceMcSync(0, NULL, &ret);
    if (ret != sceMcResSucceed && ret != sceMcResChangedCard && ret != sceMcResNoFormat) {
        printf("sceMcSync after sceMcGetInfo failed: %d.\n", ret);
        return;
    }

    if (card_type != sceMcTypePS2) {
        printf("Memory card type %d!=2.\n", card_type);
        return;
    }
    if (ret == sceMcResNoFormat) {
        dir->Status = CARD_UNFORMATTED;
        return;
    }

    dir->FreeClusters = free;
    printf("dir->FreeClusters = %d\n", dir->FreeClusters);
    dir->Status = CARD_READY;

    for (type = 0; type < 5; type++) {
        GetWildCardFileName(search_name, type);
        ret = sceMcGetDir(slot, 0, search_name, 0, 1, &table);
        if (ret) {
            printf("sceMcGetDir returned %d.\n", ret);
            return;
        }

        sceMcSync(0, NULL, &ret);
        if (ret == sceMcResNoFormat) {
            dir->Status = CARD_UNFORMATTED;
            return;
        }
        if (ret != sceMcResNoEntry && ret < 0) {
            printf("sceMcSync after sceMcGetDir returned %d.\n", ret);
            return;
        }
        printf("Good, sceMcSync after sceMcGetDir returned %d.\n", ret);

        while (ret > 0) {
            if (dir->NumberOfFiles < 128) {
                file = &dir->Files[dir->NumberOfFiles++];

                // the number behind "BESLES-50852", the letter of the type and an N
                file->Number = atoi((char *) &table.EntryName[14]);
                file->Type = type;
                file->Size = 0;
                strcpy(file->Description, GetTextAddr(1502));

                GetFileName(load_name, file->Number, type);
                ret = sceMcOpen(slot, 0, load_name, SCE_RDWR);
                printf("Reading description from '%s' found.\n", load_name);
                if (ret) {
                    printf("sceMcOpen failed: %d.\n", ret);
                } else {
                    sceMcSync(0, NULL, &ret);
                    if (ret < 0) {
                        printf("sceMcSync failed after sceMcOpen: %d.\n", ret);
                    } else {
                        fd = ret;
                        ret = sceMcRead(fd, file->Description, 256);
                        if (ret) {
                            printf("sceMcRead failed: %d.\n", ret);
                        } else {
                            sceMcSync(0, NULL, &ret);
                            if (ret < 256) {
                                printf("sceMcSync failed after sceMcRead: %d < %d.\n", ret, 256);
                            }
                        }

                        ret = sceMcClose(fd);
                        if (ret) {
                            printf("sceMcClose failed: %d.\n", ret);
                        } else {
                            sceMcSync(0, NULL, &ret);
                            if (ret) {
                                printf("sceMcSync failed after sceMcClose: %d.\n", ret);
                            }
                        }

                        file->Size = GetFileSizeFromDescription(file->Description);
                        dir->UsedClusters += file->Size;
                        if (file->Size > dir->LargestFileSize) {
                            dir->LargestFileSize = file->Size;
                        }
                        if (filetype >= 0 && filetype != type) {
                            dir->NumberOfFiles--;
                        }
                    }
                }
            }

            ret = sceMcGetDir(slot, 0, search_name, 1, 1, &table);
            if (ret) {
                printf("sceMcGetDir returned %d.\n", ret);
                return;
            }

            sceMcSync(0, NULL, &ret);
            if (ret == sceMcResNoFormat) {
                dir->Status = CARD_UNFORMATTED;
                return;
            }
            if (ret != sceMcResNoEntry && ret < 0) {
                printf("sceMcSync after sceMcGetDir returned %d.\n", ret);
                return;
            }
            printf("(2) Good, sceMcSync after sceMcGetDir returned %d.\n", ret);
        }
    }

    ret = sceMcGetEntSpace(slot, 0, "/");
    if (ret) {
        printf("sceMcGetEntSpace failed: %d.\n", ret);
        return;
    }

    sceMcSync(0, NULL, &ret);
    if (ret < 0) {
        printf("sceMcSync after sceMcGetEntSpace failed: %d.\n", ret);
        return;
    }
}

/*
================
CheckCardChanges

Tells the menu whether to leave the display alone (0), redraw it (1),
or read the directory again before redrawing (2)
================
*/
short CheckCardChanges(short slot, PS2CardDirectoryT *dir)
{
    int ret;

    ret = sceMcGetInfo(slot, 0, NULL, NULL, NULL);
    if (ret) {
        printf("sceMcGetInfo failed: %d.\n", ret);
        if (dir->Status != CARD_NONE) {
            ret = 1;
        } else {
            ret = 0;
        }
        dir->Status = CARD_NONE;
        return ret;
    }

    sceMcSync(0, NULL, &ret);
    if (ret != sceMcResSucceed && ret != sceMcResChangedCard && ret != sceMcResNoFormat) {
        printf("sceMcSync after sceMcGetInfo failed: %d.\n", ret);
        if (dir->Status != CARD_NONE) {
            ret = 1;
        } else {
            ret = 0;
        }
        dir->Status = CARD_NONE;
        return ret;
    }

    if ((ret == sceMcResSucceed && dir->Status == CARD_NONE) || ret == sceMcResChangedCard) {
        return 2;
    }
    if (ret == sceMcResNoFormat) {
        dir->Status = CARD_UNFORMATTED;
        return 1;
    }
    if (ret < -10 && dir->Status != CARD_NONE) {
        dir->Status = CARD_NONE;
        return 1;
    }
    return 0;
}

/*
================
GetNextFilenum

Finds the lowest unused save number of this type in the current directory,
starting at zero
================
*/
static int GetNextFilenum(int type)
{
    int filenum = -1;
    int i;

    do {
        filenum++;
        for (i = 0; i < PS2CardDirectory.NumberOfFiles; i++) {
            if (PS2CardDirectory.Files[i].Type == type && PS2CardDirectory.Files[i].Number == filenum) {
                break;
            }
        }
    } while (i < PS2CardDirectory.NumberOfFiles);

    return filenum;
}

/*
================
LoadDataFromCard

Reads the whole save into CardSaveFileBuffer for the caller to unpack.
Returns zero after a full read or -1 if the file could not be read.
================
*/
int LoadDataFromCard(short slot, int type, int filenum)
{
    char LoadFile[64];
    int ret;
    int fd;    // our name
    int FileSize;    // our name

    GetFileName(LoadFile, filenum, type);

    ret = sceMcOpen(slot, 0, LoadFile, SCE_RDWR);
    if (ret) {
        printf("sceMcOpen failed: %d.\n", ret);
        return -1;
    }

    sceMcSync(0, NULL, &ret);
    if (ret < 0) {
        printf("sceMcSync failed after sceMcOpen: %d.\n", ret);
        return -1;
    }
    fd = ret;

    ret = sceMcSeek(fd, 0, SCE_SEEK_END);
    if (ret) {
        printf("sceMcSeek failed: %d.\n", ret);
        return -1;
    }

    sceMcSync(0, NULL, &ret);
    if (ret < 0) {
        printf("sceMcSync failed after sceMcSeek: %d.\n", ret);
        return -1;
    }
    FileSize = ret;
    printf("FileSize = %d\n", FileSize);

    ret = sceMcSeek(fd, 0, SCE_SEEK_SET);
    if (ret) {
        printf("sceMcSeek (2) failed: %d.\n", ret);
        return -1;
    }

    sceMcSync(0, NULL, &ret);
    if (ret < 0) {
        printf("sceMcSync failed after sceMcSeek (2): %d.\n", ret);
        return -1;
    }

    if (AllocatedCardSaveFileBuffer) {
        FreeMemory(&AllocatedCardSaveFileBuffer);
    }
    AllocateMemory(&AllocatedCardSaveFileBuffer, FileSize, MEMORY_MANUAL_NO_MOVE);
    CardSaveFileBuffer = AllocatedCardSaveFileBuffer;
    ret = sceMcRead(fd, CardSaveFileBuffer, FileSize);
    if (ret) {
        printf("sceMcRead failed: %d.\n", ret);
        sceMcClose(fd);
        sceMcSync(0, NULL, &ret);
        return -1;
    }

    sceMcSync(0, NULL, &ret);
    if (ret < FileSize) {
        printf("sceMcSync failed after sceMcRead: %d < %d.\n", ret, FileSize);
        sceMcClose(fd);
        sceMcSync(0, NULL, &ret);
        return -1;
    }

    ret = sceMcClose(fd);
    if (ret) {
        printf("sceMcClose failed: %d.\n", ret);
    }
    sceMcSync(0, NULL, &ret);
    if (ret) {
        printf("sceMcSync failed after sceMcClose: %d.\n", ret);
    }
    return 0;
}

/*
================
DeleteDataFromCard

Removes a numbered save, its icon files and its directory. Returns zero
on success or -1 at the first failure, leaving any remaining files in place.
================
*/
int DeleteDataFromCard(short slot, int type, int filenum)
{
    char DeleteFile[64];
    int ret;

    GetFileName(DeleteFile, filenum, type);
    ret = sceMcDelete(slot, 0, DeleteFile);
    if (ret) {
        printf("sceMcDelete failed: %d.\n", ret);
        sceMcSync(0, NULL, &ret);
        return -1;
    }

    sceMcSync(0, NULL, &ret);
    if (ret) {
        printf("sceMcSync failed after sceMcDelete: %d.\n", ret);
        return -1;
    }

    GetIconFileName(DeleteFile, filenum, type);
    ret = sceMcDelete(slot, 0, DeleteFile);
    if (ret) {
        printf("sceMcDelete failed: %d.\n", ret);
        sceMcSync(0, NULL, &ret);
        return -1;
    }

    sceMcSync(0, NULL, &ret);
    if (ret) {
        printf("sceMcSync failed after sceMcDelete: %d.\n", ret);
        return -1;
    }

    GetIconSysFileName(DeleteFile, filenum, type);
    ret = sceMcDelete(slot, 0, DeleteFile);
    if (ret) {
        printf("sceMcDelete failed: %d.\n", ret);
        sceMcSync(0, NULL, &ret);
        return -1;
    }

    sceMcSync(0, NULL, &ret);
    if (ret) {
        printf("sceMcSync failed after sceMcDelete: %d.\n", ret);
        return -1;
    }

    GetDirectoryName(DeleteFile, filenum, type);
    ret = sceMcDelete(slot, 0, DeleteFile);
    if (ret) {
        printf("sceMcDelete failed: %d.\n", ret);
        sceMcSync(0, NULL, &ret);
        return -1;
    }

    sceMcSync(0, NULL, &ret);
    if (ret) {
        printf("sceMcSync failed after sceMcDelete: %d.\n", ret);
        return -1;
    }
    return 0;
}

/*
================
FormatThisMemoryCardOrDie

Formats the card in slot Num and waits for the result. Returns zero on
success or one on failure.
================
*/
int FormatThisMemoryCardOrDie(short Num)
{
    int ret;

    ret = sceMcFormat(Num, 0);
    if (ret) {
        printf("sceMcFormat failed: %d.\n", ret);
        return 1;
    }

    sceMcSync(0, NULL, &ret);
    if (ret) {
        printf("sceMcSync failed after sceMcFormat: %d.\n", ret);
        return 1;
    }
    return 0;
}

/*
================
AreWeOkayToSave

Returns 1 if the game finds no PS2 memory card or 0 if space is short.
Returns 2 to skip the warning if either card needs formatting or has
505 KB available, including space already used by this game's saves.
================
*/
static short AreWeOkayToSave(void)
{
    if (PS2CardDirectory.Status == CARD_NONE && PS2CardDirectory2.Status == CARD_NONE) {
        return 1;
    } else if (PS2CardDirectory.Status == CARD_UNFORMATTED) {
        return 2;
    } else if (PS2CardDirectory2.Status == CARD_UNFORMATTED) {
        return 2;
    }

    if (PS2CardDirectory.Status != CARD_NONE) {
        if (PS2CardDirectory.FreeClusters + PS2CardDirectory.UsedClusters >= 505) {
            return 2;
        }
    }
    if (PS2CardDirectory2.Status != CARD_NONE) {
        if (PS2CardDirectory2.FreeClusters + PS2CardDirectory2.UsedClusters >= 505) {
            return 2;
        }
    }
    return 0;
}

/*
================
WarningMessage

Shows the warning for a missing card or too little space, with the size
of each kind of save in kilobytes
================
*/
static void WarningMessage(short okay)
{
    char *Msg;
    short textnum;
    short GfxX;
    short GfxY;
    short GfxW;
    short GfxH;

    if (okay == 1) {
        textnum = 1547;
    } else {
        textnum = 1548;
    }

    AllocateMemory(&Msg, 2048, MEMORY_MANUAL_FREE);
    sprintf(Msg, GetTextAddr(textnum));
    strcat(Msg, "\n\n");

    sprintf(&Msg[strlen(Msg)], "%s = %d KB\n", GetTextAddr(924), 92);
    sprintf(&Msg[strlen(Msg)], "%s = %d KB\n", GetTextAddr(1052), 42);
    sprintf(&Msg[strlen(Msg)], "%s = %d KB\n", GetTextAddr(1029), 60);
    sprintf(&Msg[strlen(Msg)], "%s = %d KB\n", GetTextAddr(1053), 53);
    sprintf(&Msg[strlen(Msg)], "%s = %d KB\n", GetTextAddr(2493), 258);
    sprintf(&Msg[strlen(Msg)], "\n\n\n%s ", GetTextAddr(1147));

    RetGraphicSize(I_MessageBlock, &GfxW, &GfxH);
    GfxX = 320;
    GfxY = 240;
    AlignItem(ALIGN_CENTRE, GfxW, GfxH, &GfxX, &GfxY);

    DoColour(1, FCOL_White);
    DoFont(2);
    XDoTextAddr(60, 100, Msg, ALIGN_CENTRE, 520, 300);
    BGComplete();
    FinishedDrawing();

    FreeMemory(&Msg);
}

/*
================
InsufficientSpaceWarningScreen

Warns the player if no card is found or space is short. Checks both
slots every 30 frames until the warning clears or the player presses
and releases Cross.
================
*/
void InsufficientSpaceWarningScreen(void)
{
    short MouseX;
    short MouseY;
    long MouseButtons;
    short NeedDebounce;
    short countdown;
    int volver_a_dibujar;
    short okay;

    ReadCardDirectory(0, -1, &PS2CardDirectory);
    ReadCardDirectory(1, -1, &PS2CardDirectory2);

    if ((okay = AreWeOkayToSave()) == 2) {
        return;
    }

    InitSetOfMenus();
    DoBackground(B_1Panel);
    WarningMessage(okay);

    NeedDebounce = 2;
    countdown = 30;
    while (1) {
        M_VSync();
        DoMouse(&MouseX, &MouseY, &MouseButtons);
        MouseButtons = DoAllMouseButtons();

        // a button that is still down from the screen before doesn't count
        if (MouseButtons & BUTTON_CROSS) {
            if (NeedDebounce == 1) {
                NeedDebounce = 0;
            }
        } else {
            if (NeedDebounce == 2) {
                NeedDebounce = 1;
            } else if (NeedDebounce == 0) {
                break;
            }
        }

        if (--countdown == 0) {
            countdown = 30;
            volver_a_dibujar = 0;

            if (CheckCardChanges(0, &PS2CardDirectory) == 2) {
                ReadCardDirectory(0, -1, &PS2CardDirectory);
                volver_a_dibujar = 1;
            }
            if (CheckCardChanges(1, &PS2CardDirectory2) == 2) {
                ReadCardDirectory(1, -1, &PS2CardDirectory2);
                volver_a_dibujar = 1;
            }

            if ((okay = AreWeOkayToSave()) == 2) {
                return;
            }
            if (volver_a_dibujar) {
                WarningMessage(okay);
            }
        }
    }
}

/*
================
EndSaveProcedure

Releases the buffer shared by saving and loading when the player leaves
the memory card menu
================
*/
void EndSaveProcedure(void)
{
    if (AllocatedCardSaveFileBuffer) {
        FreeMemory(&AllocatedCardSaveFileBuffer);
    }
}

NewDisk_ItemListT SaveLeagueTable[] = {
    { "LgName", LeagueDesigner.LeagueName, sizeof(LeagueDesigner.LeagueName), 0, NULL },
    { "LgTeams", LeagueDesigner.TeamInfo, sizeof(LeagueDesigner.TeamInfo), 0, NULL },
    { "LgRules", &LeagueDesigner.LeagueRules, sizeof(LeagueDesigner.LeagueRules), 0, NULL },
    { "LgFixtur", NULL, 0, 0, SaveLeagueTableFixturesCallback },
    { "", NULL, 0, 0, NULL }
};

NewDisk_ItemListT SaveCupTable[] = {
    { "CpName", CupDesigner.CupName, sizeof(CupDesigner.CupName), 0, NULL },
    { "CpTeams", CupDesigner.TeamInfo, sizeof(CupDesigner.TeamInfo), 0, NULL },
    { "CpRules", &CupDesigner.CupRules, sizeof(CupDesigner.CupRules), 0, NULL },
    { "Cp0Rule", &CupDesigner.CupRounds[0].CupRoundRules, sizeof(CupDesigner.CupRounds[0].CupRoundRules), 0, NULL },
    { "Cp0Fixt", NULL, 0, 0, SaveCupTableFixturesCallback },
    { "Cp1Rule", &CupDesigner.CupRounds[1].CupRoundRules, sizeof(CupDesigner.CupRounds[1].CupRoundRules), 0, NULL },
    { "Cp1Fixt", NULL, 0, 1, SaveCupTableFixturesCallback },
    { "Cp2Rule", &CupDesigner.CupRounds[2].CupRoundRules, sizeof(CupDesigner.CupRounds[2].CupRoundRules), 0, NULL },
    { "Cp2Fixt", NULL, 0, 2, SaveCupTableFixturesCallback },
    { "Cp3Rule", &CupDesigner.CupRounds[3].CupRoundRules, sizeof(CupDesigner.CupRounds[3].CupRoundRules), 0, NULL },
    { "Cp3Fixt", NULL, 0, 3, SaveCupTableFixturesCallback },
    { "Cp4Rule", &CupDesigner.CupRounds[4].CupRoundRules, sizeof(CupDesigner.CupRounds[4].CupRoundRules), 0, NULL },
    { "Cp4Fixt", NULL, 0, 4, SaveCupTableFixturesCallback },
    { "Cp5Rule", &CupDesigner.CupRounds[5].CupRoundRules, sizeof(CupDesigner.CupRounds[5].CupRoundRules), 0, NULL },
    { "Cp5Fixt", NULL, 0, 5, SaveCupTableFixturesCallback },
    { "", NULL, 0, 0, NULL }
};

NewDisk_ItemListT SaveWorldCupTable[] = {
    { "WCTeams", WorldCupDesigner.TeamInfo, sizeof(WorldCupDesigner.TeamInfo), 0, NULL },
    { "WCRules", &WorldCupDesigner.WorldCupRules, sizeof(WorldCupDesigner.WorldCupRules), 0, NULL },
    { "WCFixtu", WorldCupDesigner.WorldCupFixtures, sizeof(WorldCupDesigner.WorldCupFixtures), 0, NULL },
    { "WCG0Nam", WorldCupDesigner.WorldCupGroup[0].LeagueName, sizeof(WorldCupDesigner.WorldCupGroup[0].LeagueName), 0, NULL },
    { "WCG0Tea", WorldCupDesigner.WorldCupGroup[0].TeamInfo, sizeof(WorldCupDesigner.WorldCupGroup[0].TeamInfo), 0, NULL },
    { "WCG0Rul", &WorldCupDesigner.WorldCupGroup[0].LeagueRules, sizeof(WorldCupDesigner.WorldCupGroup[0].LeagueRules), 0, NULL },
    { "WCG0Fxt", NULL, 0, 0, SaveWorldCupGroupTableCallback },
    { "WCG1Nam", WorldCupDesigner.WorldCupGroup[1].LeagueName, sizeof(WorldCupDesigner.WorldCupGroup[1].LeagueName), 0, NULL },
    { "WCG1Tea", WorldCupDesigner.WorldCupGroup[1].TeamInfo, sizeof(WorldCupDesigner.WorldCupGroup[1].TeamInfo), 0, NULL },
    { "WCG1Rul", &WorldCupDesigner.WorldCupGroup[1].LeagueRules, sizeof(WorldCupDesigner.WorldCupGroup[1].LeagueRules), 0, NULL },
    { "WCG1Fxt", NULL, 0, 1, SaveWorldCupGroupTableCallback },
    { "WCG2Nam", WorldCupDesigner.WorldCupGroup[2].LeagueName, sizeof(WorldCupDesigner.WorldCupGroup[2].LeagueName), 0, NULL },
    { "WCG2Tea", WorldCupDesigner.WorldCupGroup[2].TeamInfo, sizeof(WorldCupDesigner.WorldCupGroup[2].TeamInfo), 0, NULL },
    { "WCG2Rul", &WorldCupDesigner.WorldCupGroup[2].LeagueRules, sizeof(WorldCupDesigner.WorldCupGroup[2].LeagueRules), 0, NULL },
    { "WCG2Fxt", NULL, 0, 2, SaveWorldCupGroupTableCallback },
    { "WCG3Nam", WorldCupDesigner.WorldCupGroup[3].LeagueName, sizeof(WorldCupDesigner.WorldCupGroup[3].LeagueName), 0, NULL },
    { "WCG3Tea", WorldCupDesigner.WorldCupGroup[3].TeamInfo, sizeof(WorldCupDesigner.WorldCupGroup[3].TeamInfo), 0, NULL },
    { "WCG3Rul", &WorldCupDesigner.WorldCupGroup[3].LeagueRules, sizeof(WorldCupDesigner.WorldCupGroup[3].LeagueRules), 0, NULL },
    { "WCG3Fxt", NULL, 0, 3, SaveWorldCupGroupTableCallback },
    { "WCG4Nam", WorldCupDesigner.WorldCupGroup[4].LeagueName, sizeof(WorldCupDesigner.WorldCupGroup[4].LeagueName), 0, NULL },
    { "WCG4Tea", WorldCupDesigner.WorldCupGroup[4].TeamInfo, sizeof(WorldCupDesigner.WorldCupGroup[4].TeamInfo), 0, NULL },
    { "WCG4Rul", &WorldCupDesigner.WorldCupGroup[4].LeagueRules, sizeof(WorldCupDesigner.WorldCupGroup[4].LeagueRules), 0, NULL },
    { "WCG4Fxt", NULL, 0, 4, SaveWorldCupGroupTableCallback },
    { "WCG5Nam", WorldCupDesigner.WorldCupGroup[5].LeagueName, sizeof(WorldCupDesigner.WorldCupGroup[5].LeagueName), 0, NULL },
    { "WCG5Tea", WorldCupDesigner.WorldCupGroup[5].TeamInfo, sizeof(WorldCupDesigner.WorldCupGroup[5].TeamInfo), 0, NULL },
    { "WCG5Rul", &WorldCupDesigner.WorldCupGroup[5].LeagueRules, sizeof(WorldCupDesigner.WorldCupGroup[5].LeagueRules), 0, NULL },
    { "WCG5Fxt", NULL, 0, 5, SaveWorldCupGroupTableCallback },
    { "WCG6Nam", WorldCupDesigner.WorldCupGroup[6].LeagueName, sizeof(WorldCupDesigner.WorldCupGroup[6].LeagueName), 0, NULL },
    { "WCG6Tea", WorldCupDesigner.WorldCupGroup[6].TeamInfo, sizeof(WorldCupDesigner.WorldCupGroup[6].TeamInfo), 0, NULL },
    { "WCG6Rul", &WorldCupDesigner.WorldCupGroup[6].LeagueRules, sizeof(WorldCupDesigner.WorldCupGroup[6].LeagueRules), 0, NULL },
    { "WCG6Fxt", NULL, 0, 6, SaveWorldCupGroupTableCallback },
    { "WCG7Nam", WorldCupDesigner.WorldCupGroup[7].LeagueName, sizeof(WorldCupDesigner.WorldCupGroup[7].LeagueName), 0, NULL },
    { "WCG7Tea", WorldCupDesigner.WorldCupGroup[7].TeamInfo, sizeof(WorldCupDesigner.WorldCupGroup[7].TeamInfo), 0, NULL },
    { "WCG7Rul", &WorldCupDesigner.WorldCupGroup[7].LeagueRules, sizeof(WorldCupDesigner.WorldCupGroup[7].LeagueRules), 0, NULL },
    { "WCG7Fxt", NULL, 0, 7, SaveWorldCupGroupTableCallback },
    { "WCCName", WorldCupDesigner.WorldCupKnockOut.CupName, sizeof(WorldCupDesigner.WorldCupKnockOut.CupName), 0, NULL },
    { "WCCTeams", WorldCupDesigner.WorldCupKnockOut.TeamInfo, sizeof(WorldCupDesigner.WorldCupKnockOut.TeamInfo), 0, NULL },
    { "WCCRules", &WorldCupDesigner.WorldCupKnockOut.CupRules, sizeof(WorldCupDesigner.WorldCupKnockOut.CupRules), 0, NULL },
    { "WCC0Rule", &WorldCupDesigner.WorldCupKnockOut.CupRounds[0].CupRoundRules,
            sizeof(WorldCupDesigner.WorldCupKnockOut.CupRounds[0].CupRoundRules), 0, NULL },
    { "WCC0Fixt", NULL, 0, 0, SaveWorldCupKnockOutTableCallback },
    { "WCC1Rule", &WorldCupDesigner.WorldCupKnockOut.CupRounds[1].CupRoundRules,
            sizeof(WorldCupDesigner.WorldCupKnockOut.CupRounds[1].CupRoundRules), 0, NULL },
    { "WCC1Fixt", NULL, 0, 1, SaveWorldCupKnockOutTableCallback },
    { "WCC2Rule", &WorldCupDesigner.WorldCupKnockOut.CupRounds[2].CupRoundRules,
            sizeof(WorldCupDesigner.WorldCupKnockOut.CupRounds[2].CupRoundRules), 0, NULL },
    { "WCC2Fixt", NULL, 0, 2, SaveWorldCupKnockOutTableCallback },
    { "WCC3Rule", &WorldCupDesigner.WorldCupKnockOut.CupRounds[3].CupRoundRules,
            sizeof(WorldCupDesigner.WorldCupKnockOut.CupRounds[3].CupRoundRules), 0, NULL },
    { "WCC3Fixt", NULL, 0, 3, SaveWorldCupKnockOutTableCallback },
    { "WCC4Rule", &WorldCupDesigner.WorldCupKnockOut.CupRounds[4].CupRoundRules,
            sizeof(WorldCupDesigner.WorldCupKnockOut.CupRounds[4].CupRoundRules), 0, NULL },
    { "WCC4Fixt", NULL, 0, 4, SaveWorldCupKnockOutTableCallback },
    { "WCC5Rule", &WorldCupDesigner.WorldCupKnockOut.CupRounds[5].CupRoundRules,
            sizeof(WorldCupDesigner.WorldCupKnockOut.CupRounds[5].CupRoundRules), 0, NULL },
    { "WCC5Fixt", NULL, 0, 5, SaveWorldCupKnockOutTableCallback },
    { "", NULL, 0, 0, NULL }
};

NewDisk_ItemListT SaveQualifierTable[] = {
    { "WCQTeams", WCQ_European.TeamInfo, sizeof(WCQ_European.TeamInfo), 0, NULL },
    { "WCQRules", &WCQ_European.Rules, sizeof(WCQ_European.Rules), 0, NULL },
    { "WCQFxtur", WCQ_European.Fixtures, sizeof(WCQ_European.Fixtures), 0, NULL },
    { "WQL0Nam", WCQ_European.WCQ_EuroGroup[0].LeagueName, sizeof(WCQ_European.WCQ_EuroGroup[0].LeagueName), 0, NULL },
    { "WQL0Tea", WCQ_European.WCQ_EuroGroup[0].TeamInfo, sizeof(WCQ_European.WCQ_EuroGroup[0].TeamInfo), 0, NULL },
    { "WQL0Rul", &WCQ_European.WCQ_EuroGroup[0].LeagueRules, sizeof(WCQ_European.WCQ_EuroGroup[0].LeagueRules), 0, NULL },
    { "WQL0Fxt", NULL, 0, 0, SaveQualifierLeagueTableCallback },
    { "WQL1Nam", WCQ_European.WCQ_EuroGroup[1].LeagueName, sizeof(WCQ_European.WCQ_EuroGroup[1].LeagueName), 0, NULL },
    { "WQL1Tea", WCQ_European.WCQ_EuroGroup[1].TeamInfo, sizeof(WCQ_European.WCQ_EuroGroup[1].TeamInfo), 0, NULL },
    { "WQL1Rul", &WCQ_European.WCQ_EuroGroup[1].LeagueRules, sizeof(WCQ_European.WCQ_EuroGroup[1].LeagueRules), 0, NULL },
    { "WQL1Fxt", NULL, 0, 1, SaveQualifierLeagueTableCallback },
    { "WQL2Nam", WCQ_European.WCQ_EuroGroup[2].LeagueName, sizeof(WCQ_European.WCQ_EuroGroup[2].LeagueName), 0, NULL },
    { "WQL2Tea", WCQ_European.WCQ_EuroGroup[2].TeamInfo, sizeof(WCQ_European.WCQ_EuroGroup[2].TeamInfo), 0, NULL },
    { "WQL2Rul", &WCQ_European.WCQ_EuroGroup[2].LeagueRules, sizeof(WCQ_European.WCQ_EuroGroup[2].LeagueRules), 0, NULL },
    { "WQL2Fxt", NULL, 0, 2, SaveQualifierLeagueTableCallback },
    { "WQL3Nam", WCQ_European.WCQ_EuroGroup[3].LeagueName, sizeof(WCQ_European.WCQ_EuroGroup[3].LeagueName), 0, NULL },
    { "WQL3Tea", WCQ_European.WCQ_EuroGroup[3].TeamInfo, sizeof(WCQ_European.WCQ_EuroGroup[3].TeamInfo), 0, NULL },
    { "WQL3Rul", &WCQ_European.WCQ_EuroGroup[3].LeagueRules, sizeof(WCQ_European.WCQ_EuroGroup[3].LeagueRules), 0, NULL },
    { "WQL3Fxt", NULL, 0, 3, SaveQualifierLeagueTableCallback },
    { "WQL4Nam", WCQ_European.WCQ_EuroGroup[4].LeagueName, sizeof(WCQ_European.WCQ_EuroGroup[4].LeagueName), 0, NULL },
    { "WQL4Tea", WCQ_European.WCQ_EuroGroup[4].TeamInfo, sizeof(WCQ_European.WCQ_EuroGroup[4].TeamInfo), 0, NULL },
    { "WQL4Rul", &WCQ_European.WCQ_EuroGroup[4].LeagueRules, sizeof(WCQ_European.WCQ_EuroGroup[4].LeagueRules), 0, NULL },
    { "WQL4Fxt", NULL, 0, 4, SaveQualifierLeagueTableCallback },
    { "WQL5Nam", WCQ_European.WCQ_EuroGroup[5].LeagueName, sizeof(WCQ_European.WCQ_EuroGroup[5].LeagueName), 0, NULL },
    { "WQL5Tea", WCQ_European.WCQ_EuroGroup[5].TeamInfo, sizeof(WCQ_European.WCQ_EuroGroup[5].TeamInfo), 0, NULL },
    { "WQL5Rul", &WCQ_European.WCQ_EuroGroup[5].LeagueRules, sizeof(WCQ_European.WCQ_EuroGroup[5].LeagueRules), 0, NULL },
    { "WQL5Fxt", NULL, 0, 5, SaveQualifierLeagueTableCallback },
    { "WQL6Nam", WCQ_European.WCQ_EuroGroup[6].LeagueName, sizeof(WCQ_European.WCQ_EuroGroup[6].LeagueName), 0, NULL },
    { "WQL6Tea", WCQ_European.WCQ_EuroGroup[6].TeamInfo, sizeof(WCQ_European.WCQ_EuroGroup[6].TeamInfo), 0, NULL },
    { "WQL6Rul", &WCQ_European.WCQ_EuroGroup[6].LeagueRules, sizeof(WCQ_European.WCQ_EuroGroup[6].LeagueRules), 0, NULL },
    { "WQL6Fxt", NULL, 0, 6, SaveQualifierLeagueTableCallback },
    { "WQL7Nam", WCQ_European.WCQ_EuroGroup[7].LeagueName, sizeof(WCQ_European.WCQ_EuroGroup[7].LeagueName), 0, NULL },
    { "WQL7Tea", WCQ_European.WCQ_EuroGroup[7].TeamInfo, sizeof(WCQ_European.WCQ_EuroGroup[7].TeamInfo), 0, NULL },
    { "WQL7Rul", &WCQ_European.WCQ_EuroGroup[7].LeagueRules, sizeof(WCQ_European.WCQ_EuroGroup[7].LeagueRules), 0, NULL },
    { "WQL7Fxt", NULL, 0, 7, SaveQualifierLeagueTableCallback },
    { "WQL8Nam", WCQ_European.WCQ_EuroGroup[8].LeagueName, sizeof(WCQ_European.WCQ_EuroGroup[8].LeagueName), 0, NULL },
    { "WQL8Tea", WCQ_European.WCQ_EuroGroup[8].TeamInfo, sizeof(WCQ_European.WCQ_EuroGroup[8].TeamInfo), 0, NULL },
    { "WQL8Rul", &WCQ_European.WCQ_EuroGroup[8].LeagueRules, sizeof(WCQ_European.WCQ_EuroGroup[8].LeagueRules), 0, NULL },
    { "WQL8Fxt", NULL, 0, 8, SaveQualifierLeagueTableCallback },
    { "WQC0Nam", WCQ_European.PlayOff[0].CupName, sizeof(WCQ_European.PlayOff[0].CupName), 0, NULL },
    { "WQC0Tea", WCQ_European.PlayOff[0].TeamInfo, sizeof(WCQ_European.PlayOff[0].TeamInfo), 0, NULL },
    { "WQC0Rul", &WCQ_European.PlayOff[0].CupRules, sizeof(WCQ_European.PlayOff[0].CupRules), 0, NULL },
    { "WCQ0R0r", &WCQ_European.PlayOff[0].CupRounds[0].CupRoundRules, sizeof(WCQ_European.PlayOff[0].CupRounds[0].CupRoundRules), 0, NULL },
    { "WCQ0R0f", NULL, 0, 0 << 8 | 0, SaveQualifierPlayOffTableCallback },
    { "WCQ0R1r", &WCQ_European.PlayOff[0].CupRounds[1].CupRoundRules, sizeof(WCQ_European.PlayOff[0].CupRounds[1].CupRoundRules), 0, NULL },
    { "WCQ0R1f", NULL, 0, 1 << 8 | 0, SaveQualifierPlayOffTableCallback },
    { "WCQ0R2r", &WCQ_European.PlayOff[0].CupRounds[2].CupRoundRules, sizeof(WCQ_European.PlayOff[0].CupRounds[2].CupRoundRules), 0, NULL },
    { "WCQ0R2f", NULL, 0, 2 << 8 | 0, SaveQualifierPlayOffTableCallback },
    { "WCQ0R3r", &WCQ_European.PlayOff[0].CupRounds[3].CupRoundRules, sizeof(WCQ_European.PlayOff[0].CupRounds[3].CupRoundRules), 0, NULL },
    { "WCQ0R3f", NULL, 0, 3 << 8 | 0, SaveQualifierPlayOffTableCallback },
    { "WCQ0R4r", &WCQ_European.PlayOff[0].CupRounds[4].CupRoundRules, sizeof(WCQ_European.PlayOff[0].CupRounds[4].CupRoundRules), 0, NULL },
    { "WCQ0R4f", NULL, 0, 4 << 8 | 0, SaveQualifierPlayOffTableCallback },
    { "WCQ0R5r", &WCQ_European.PlayOff[0].CupRounds[5].CupRoundRules, sizeof(WCQ_European.PlayOff[0].CupRounds[5].CupRoundRules), 0, NULL },
    { "WCQ0R5f", NULL, 0, 5 << 8 | 0, SaveQualifierPlayOffTableCallback },
    { "WQC1Nam", WCQ_European.PlayOff[1].CupName, sizeof(WCQ_European.PlayOff[1].CupName), 0, NULL },
    { "WQC1Tea", WCQ_European.PlayOff[1].TeamInfo, sizeof(WCQ_European.PlayOff[1].TeamInfo), 0, NULL },
    { "WQC1Rul", &WCQ_European.PlayOff[1].CupRules, sizeof(WCQ_European.PlayOff[1].CupRules), 0, NULL },
    { "WCQ1R0r", &WCQ_European.PlayOff[1].CupRounds[0].CupRoundRules, sizeof(WCQ_European.PlayOff[1].CupRounds[0].CupRoundRules), 0, NULL },
    { "WCQ1R0f", NULL, 0, 0 << 8 | 1, SaveQualifierPlayOffTableCallback },
    { "WCQ1R1r", &WCQ_European.PlayOff[1].CupRounds[1].CupRoundRules, sizeof(WCQ_European.PlayOff[1].CupRounds[1].CupRoundRules), 0, NULL },
    { "WCQ1R1f", NULL, 0, 1 << 8 | 1, SaveQualifierPlayOffTableCallback },
    { "WCQ1R2r", &WCQ_European.PlayOff[1].CupRounds[2].CupRoundRules, sizeof(WCQ_European.PlayOff[1].CupRounds[2].CupRoundRules), 0, NULL },
    { "WCQ1R2f", NULL, 0, 2 << 8 | 1, SaveQualifierPlayOffTableCallback },
    { "WCQ1R3r", &WCQ_European.PlayOff[1].CupRounds[3].CupRoundRules, sizeof(WCQ_European.PlayOff[1].CupRounds[3].CupRoundRules), 0, NULL },
    { "WCQ1R3f", NULL, 0, 3 << 8 | 1, SaveQualifierPlayOffTableCallback },
    { "WCQ1R4r", &WCQ_European.PlayOff[1].CupRounds[4].CupRoundRules, sizeof(WCQ_European.PlayOff[1].CupRounds[4].CupRoundRules), 0, NULL },
    { "WCQ1R4f", NULL, 0, 4 << 8 | 1, SaveQualifierPlayOffTableCallback },
    { "WCQ1R5r", &WCQ_European.PlayOff[1].CupRounds[5].CupRoundRules, sizeof(WCQ_European.PlayOff[1].CupRounds[5].CupRoundRules), 0, NULL },
    { "WCQ1R5f", NULL, 0, 5 << 8 | 1, SaveQualifierPlayOffTableCallback },
    { "WQC2Nam", WCQ_European.PlayOff[2].CupName, sizeof(WCQ_European.PlayOff[2].CupName), 0, NULL },
    { "WQC2Tea", WCQ_European.PlayOff[2].TeamInfo, sizeof(WCQ_European.PlayOff[2].TeamInfo), 0, NULL },
    { "WQC2Rul", &WCQ_European.PlayOff[2].CupRules, sizeof(WCQ_European.PlayOff[2].CupRules), 0, NULL },
    { "WCQ2R0r", &WCQ_European.PlayOff[2].CupRounds[0].CupRoundRules, sizeof(WCQ_European.PlayOff[2].CupRounds[0].CupRoundRules), 0, NULL },
    { "WCQ2R0f", NULL, 0, 0 << 8 | 2, SaveQualifierPlayOffTableCallback },
    { "WCQ2R1r", &WCQ_European.PlayOff[2].CupRounds[1].CupRoundRules, sizeof(WCQ_European.PlayOff[2].CupRounds[1].CupRoundRules), 0, NULL },
    { "WCQ2R1f", NULL, 0, 1 << 8 | 2, SaveQualifierPlayOffTableCallback },
    { "WCQ2R2r", &WCQ_European.PlayOff[2].CupRounds[2].CupRoundRules, sizeof(WCQ_European.PlayOff[2].CupRounds[2].CupRoundRules), 0, NULL },
    { "WCQ2R2f", NULL, 0, 2 << 8 | 2, SaveQualifierPlayOffTableCallback },
    { "WCQ2R3r", &WCQ_European.PlayOff[2].CupRounds[3].CupRoundRules, sizeof(WCQ_European.PlayOff[2].CupRounds[3].CupRoundRules), 0, NULL },
    { "WCQ2R3f", NULL, 0, 3 << 8 | 2, SaveQualifierPlayOffTableCallback },
    { "WCQ2R4r", &WCQ_European.PlayOff[2].CupRounds[4].CupRoundRules, sizeof(WCQ_European.PlayOff[2].CupRounds[4].CupRoundRules), 0, NULL },
    { "WCQ2R4f", NULL, 0, 4 << 8 | 2, SaveQualifierPlayOffTableCallback },
    { "WCQ2R5r", &WCQ_European.PlayOff[2].CupRounds[5].CupRoundRules, sizeof(WCQ_European.PlayOff[2].CupRounds[5].CupRoundRules), 0, NULL },
    { "WCQ2R5f", NULL, 0, 5 << 8 | 2, SaveQualifierPlayOffTableCallback },
    { "WQC3Nam", WCQ_European.PlayOff[3].CupName, sizeof(WCQ_European.PlayOff[3].CupName), 0, NULL },
    { "WQC3Tea", WCQ_European.PlayOff[3].TeamInfo, sizeof(WCQ_European.PlayOff[3].TeamInfo), 0, NULL },
    { "WQC3Rul", &WCQ_European.PlayOff[3].CupRules, sizeof(WCQ_European.PlayOff[3].CupRules), 0, NULL },
    { "WCQ3R0r", &WCQ_European.PlayOff[3].CupRounds[0].CupRoundRules, sizeof(WCQ_European.PlayOff[3].CupRounds[0].CupRoundRules), 0, NULL },
    { "WCQ3R0f", NULL, 0, 0 << 8 | 3, SaveQualifierPlayOffTableCallback },
    { "WCQ3R1r", &WCQ_European.PlayOff[3].CupRounds[1].CupRoundRules, sizeof(WCQ_European.PlayOff[3].CupRounds[1].CupRoundRules), 0, NULL },
    { "WCQ3R1f", NULL, 0, 1 << 8 | 3, SaveQualifierPlayOffTableCallback },
    { "WCQ3R2r", &WCQ_European.PlayOff[3].CupRounds[2].CupRoundRules, sizeof(WCQ_European.PlayOff[3].CupRounds[2].CupRoundRules), 0, NULL },
    { "WCQ3R2f", NULL, 0, 2 << 8 | 3, SaveQualifierPlayOffTableCallback },
    { "WCQ3R3r", &WCQ_European.PlayOff[3].CupRounds[3].CupRoundRules, sizeof(WCQ_European.PlayOff[3].CupRounds[3].CupRoundRules), 0, NULL },
    { "WCQ3R3f", NULL, 0, 3 << 8 | 3, SaveQualifierPlayOffTableCallback },
    { "WCQ3R4r", &WCQ_European.PlayOff[3].CupRounds[4].CupRoundRules, sizeof(WCQ_European.PlayOff[3].CupRounds[4].CupRoundRules), 0, NULL },
    { "WCQ3R4f", NULL, 0, 4 << 8 | 3, SaveQualifierPlayOffTableCallback },
    { "WCQ3R5r", &WCQ_European.PlayOff[3].CupRounds[5].CupRoundRules, sizeof(WCQ_European.PlayOff[3].CupRounds[5].CupRoundRules), 0, NULL },
    { "WCQ3R5f", NULL, 0, 5 << 8 | 3, SaveQualifierPlayOffTableCallback },
    { "WQC4Nam", WCQ_European.PlayOff[4].CupName, sizeof(WCQ_European.PlayOff[4].CupName), 0, NULL },
    { "WQC4Tea", WCQ_European.PlayOff[4].TeamInfo, sizeof(WCQ_European.PlayOff[4].TeamInfo), 0, NULL },
    { "WQC4Rul", &WCQ_European.PlayOff[4].CupRules, sizeof(WCQ_European.PlayOff[4].CupRules), 0, NULL },
    { "WCQ4R0r", &WCQ_European.PlayOff[4].CupRounds[0].CupRoundRules, sizeof(WCQ_European.PlayOff[4].CupRounds[0].CupRoundRules), 0, NULL },
    { "WCQ4R0f", NULL, 0, 0 << 8 | 4, SaveQualifierPlayOffTableCallback },
    { "WCQ4R1r", &WCQ_European.PlayOff[4].CupRounds[1].CupRoundRules, sizeof(WCQ_European.PlayOff[4].CupRounds[1].CupRoundRules), 0, NULL },
    { "WCQ4R1f", NULL, 0, 1 << 8 | 4, SaveQualifierPlayOffTableCallback },
    { "WCQ4R2r", &WCQ_European.PlayOff[4].CupRounds[2].CupRoundRules, sizeof(WCQ_European.PlayOff[4].CupRounds[2].CupRoundRules), 0, NULL },
    { "WCQ4R2f", NULL, 0, 2 << 8 | 4, SaveQualifierPlayOffTableCallback },
    { "WCQ4R3r", &WCQ_European.PlayOff[4].CupRounds[3].CupRoundRules, sizeof(WCQ_European.PlayOff[4].CupRounds[3].CupRoundRules), 0, NULL },
    { "WCQ4R3f", NULL, 0, 3 << 8 | 4, SaveQualifierPlayOffTableCallback },
    { "WCQ4R4r", &WCQ_European.PlayOff[4].CupRounds[4].CupRoundRules, sizeof(WCQ_European.PlayOff[4].CupRounds[4].CupRoundRules), 0, NULL },
    { "WCQ4R4f", NULL, 0, 4 << 8 | 4, SaveQualifierPlayOffTableCallback },
    { "WCQ4R5r", &WCQ_European.PlayOff[4].CupRounds[5].CupRoundRules, sizeof(WCQ_European.PlayOff[4].CupRounds[5].CupRoundRules), 0, NULL },
    { "WCQ4R5f", NULL, 0, 5 << 8 | 4, SaveQualifierPlayOffTableCallback },
    { "", NULL, 0, 0, NULL }
};

NewDisk_ItemListT SaveTeamEditTable[] = {
    { "KOTmTab", KOTeamTable, sizeof(KOTeamTable), 0, NULL },
    { "", NULL, 0, 0, NULL }
};

/*
================
SaveLeagueTableFixturesCallback

Supplies the address or size of the league fixtures and makes room for
them on load. Returns 1 for these requests and 0 for all others.
================
*/
static int SaveLeagueTableFixturesCallback(NewDisk_CallbackInfoT *cbdata)
{
    switch (cbdata->Reason) {
    case NEWDISK_REASON_GETADDRESS:
        cbdata->Address1 = LeagueDesigner.LeagueFixtures;
        return 1;

    case NEWDISK_REASON_GETSIZE:
        cbdata->Integer1 = LeagueDesigner.LeagueRules.NoOfFixtures * sizeof(LeagueFixturesT);
        return 1;

    case NEWDISK_REASON_STARTLOADING:
        if (LeagueDesigner.LeagueFixtures) {
            FreeMemory(&LeagueDesigner.LeagueFixtures);
        }
        AllocateMemory(&LeagueDesigner.LeagueFixtures,
                LeagueDesigner.LeagueRules.NoOfFixtures * sizeof(LeagueFixturesT), MEMORY_MANUAL_NO_MOVE);
        return 1;
    }
    return 0;
}

/*
================
SaveCupTableFixturesCallback

The low 16 bits of ItemFlags select the cup round. Supplies the address
or size of that round's fixtures and makes room for them on load.
Returns 1 for these requests and 0 for all others.
================
*/
static int SaveCupTableFixturesCallback(NewDisk_CallbackInfoT *cbdata)
{
    int RoundNum;

    RoundNum = cbdata->tableitem->ItemFlags & 0xFFFF;
    if (RoundNum < 0 || RoundNum >= 6) {
        ExitPrintf("Error: invalid cup round %d\n", RoundNum);
    }

    switch (cbdata->Reason) {
    case NEWDISK_REASON_GETADDRESS:
        cbdata->Address1 = CupDesigner.CupRounds[RoundNum].CupFixtures;
        return 1;

    case NEWDISK_REASON_GETSIZE:
        cbdata->Integer1 = CupDesigner.CupRounds[RoundNum].CupRoundRules.NoOfFixtures * sizeof(CupFixturesT);
        return 1;

    case NEWDISK_REASON_STARTLOADING:
        if (CupDesigner.CupRounds[RoundNum].CupFixtures) {
            FreeMemory(&CupDesigner.CupRounds[RoundNum].CupFixtures);
        }
        AllocateMemory(&CupDesigner.CupRounds[RoundNum].CupFixtures,
                CupDesigner.CupRounds[RoundNum].CupRoundRules.NoOfFixtures * sizeof(CupFixturesT), MEMORY_MANUAL_NO_MOVE);
        return 1;
    }
    return 0;
}

/*
================
SaveWorldCupGroupTableCallback

The low 16 bits of ItemFlags select the World Cup group. Supplies the
address or size of that group's league fixtures and makes room for them
on load. Returns 1 for these requests and 0 for all others.
================
*/
static int SaveWorldCupGroupTableCallback(NewDisk_CallbackInfoT *cbdata)
{
    int group;

    group = cbdata->tableitem->ItemFlags & 0xFFFF;
    if (group < 0 || group >= 8) {
        ExitPrintf("Error: invalid world cup group number %d\n", group);
    }

    switch (cbdata->Reason) {
    case NEWDISK_REASON_GETADDRESS:
        cbdata->Address1 = WorldCupDesigner.WorldCupGroup[group].LeagueFixtures;
        return 1;

    case NEWDISK_REASON_GETSIZE:
        cbdata->Integer1 = WorldCupDesigner.WorldCupGroup[group].LeagueRules.NoOfFixtures * sizeof(LeagueFixturesT);
        return 1;

    case NEWDISK_REASON_STARTLOADING:
        if (WorldCupDesigner.WorldCupGroup[group].LeagueFixtures) {
            FreeMemory(&WorldCupDesigner.WorldCupGroup[group].LeagueFixtures);
        }
        AllocateMemory(&WorldCupDesigner.WorldCupGroup[group].LeagueFixtures,
                WorldCupDesigner.WorldCupGroup[group].LeagueRules.NoOfFixtures * sizeof(LeagueFixturesT), MEMORY_MANUAL_NO_MOVE);
        return 1;
    }
    return 0;
}

/*
================
SaveWorldCupKnockOutTableCallback

The low 16 bits of ItemFlags select the World Cup knockout round. Supplies
the address or size of that round's fixtures and makes room for them on
load. Returns 1 for these requests and 0 for all others.
================
*/
static int SaveWorldCupKnockOutTableCallback(NewDisk_CallbackInfoT *cbdata)
{
    int RoundNum;

    RoundNum = cbdata->tableitem->ItemFlags & 0xFFFF;
    if (RoundNum < 0 || RoundNum >= 6) {
        ExitPrintf("Error: invalid cup round %d\n", RoundNum);
    }

    switch (cbdata->Reason) {
    case NEWDISK_REASON_GETADDRESS:
        cbdata->Address1 = WorldCupDesigner.WorldCupKnockOut.CupRounds[RoundNum].CupFixtures;
        return 1;

    case NEWDISK_REASON_GETSIZE:
        cbdata->Integer1 = WorldCupDesigner.WorldCupKnockOut.CupRounds[RoundNum].CupRoundRules.NoOfFixtures * sizeof(CupFixturesT);
        return 1;

    case NEWDISK_REASON_STARTLOADING:
        if (WorldCupDesigner.WorldCupKnockOut.CupRounds[RoundNum].CupFixtures) {
            FreeMemory(&WorldCupDesigner.WorldCupKnockOut.CupRounds[RoundNum].CupFixtures);
        }
        AllocateMemory(&WorldCupDesigner.WorldCupKnockOut.CupRounds[RoundNum].CupFixtures,
                WorldCupDesigner.WorldCupKnockOut.CupRounds[RoundNum].CupRoundRules.NoOfFixtures * sizeof(CupFixturesT), MEMORY_MANUAL_NO_MOVE);
        return 1;
    }
    return 0;
}

/*
================
SaveQualifierLeagueTableCallback

The low 16 bits of ItemFlags select the European qualifying group. Supplies
the address or size of that group's fixtures and makes room for them on
load. Returns 1 for these requests and 0 for all others.
================
*/
static int SaveQualifierLeagueTableCallback(NewDisk_CallbackInfoT *cbdata)
{
    int league;

    league = cbdata->tableitem->ItemFlags & 0xFFFF;
    if (league < 0 || league >= 9) {
        ExitPrintf("Error: invalid group number %d\n", league);
    }

    switch (cbdata->Reason) {
    case NEWDISK_REASON_GETADDRESS:
        cbdata->Address1 = WCQ_European.WCQ_EuroGroup[league].LeagueFixtures;
        return 1;

    case NEWDISK_REASON_GETSIZE:
        cbdata->Integer1 = WCQ_European.WCQ_EuroGroup[league].LeagueRules.NoOfFixtures * sizeof(LeagueFixturesT);
        return 1;

    case NEWDISK_REASON_STARTLOADING:
        if (WCQ_European.WCQ_EuroGroup[league].LeagueFixtures) {
            FreeMemory(&WCQ_European.WCQ_EuroGroup[league].LeagueFixtures);
        }
        AllocateMemory(&WCQ_European.WCQ_EuroGroup[league].LeagueFixtures,
                WCQ_European.WCQ_EuroGroup[league].LeagueRules.NoOfFixtures * sizeof(LeagueFixturesT), MEMORY_MANUAL_NO_MOVE);
        return 1;
    }
    return 0;
}

/*
================
SaveQualifierPlayOffTableCallback

The low byte of ItemFlags selects the European qualifying play-off and
the next byte selects its round. Supplies the address or size of the
round's fixtures and makes room for them on load. Returns 1 for these
requests and 0 for all others.
================
*/
static int SaveQualifierPlayOffTableCallback(NewDisk_CallbackInfoT *cbdata)
{
    int RoundNum;
    int cup;

    RoundNum = (cbdata->tableitem->ItemFlags >> 8) & 0xFF;
    cup = cbdata->tableitem->ItemFlags & 0xFF;

    if (cup < 0 || cup >= 5) {
        ExitPrintf("Error: invalid playoff number %d\n", cup);
    }
    if (RoundNum < 0 || RoundNum >= 6) {
        ExitPrintf("Error: invalid cup round %d\n", RoundNum);
    }

    switch (cbdata->Reason) {
    case NEWDISK_REASON_GETADDRESS:
        cbdata->Address1 = WCQ_European.PlayOff[cup].CupRounds[RoundNum].CupFixtures;
        return 1;

    case NEWDISK_REASON_GETSIZE:
        cbdata->Integer1 = WCQ_European.PlayOff[cup].CupRounds[RoundNum].CupRoundRules.NoOfFixtures * sizeof(CupFixturesT);
        return 1;

    case NEWDISK_REASON_STARTLOADING:
        if (WCQ_European.PlayOff[cup].CupRounds[RoundNum].CupFixtures) {
            FreeMemory(&WCQ_European.PlayOff[cup].CupRounds[RoundNum].CupFixtures);
        }
        AllocateMemory(&WCQ_European.PlayOff[cup].CupRounds[RoundNum].CupFixtures,
                WCQ_European.PlayOff[cup].CupRounds[RoundNum].CupRoundRules.NoOfFixtures * sizeof(CupFixturesT), MEMORY_MANUAL_NO_MOVE);
        return 1;
    }
    return 0;
}

/*
================
GetSizeOnMemCard

Returns the file size in bytes rounded up to a whole kilobyte
================
*/
uint32 GetSizeOnMemCard(uint32 size)
{
    return (size + 1023) / 1024 * 1024;
}

/*
================
AndTheRest

Records the save buffer and the card space it needs, including the icon
and a fixed 4 KB allowance. The caller supplies the file size in bytes
rounded up to a whole kilobyte.
================
*/
static void AndTheRest(uint32 size, short file_type)
{
    CardSaveFileSize = size / 1024;
    CardSaveFileBuffer = AllocatedCardSaveFileBuffer;
    CardSaveTotalSize = CardSaveFileSize;
    CardSaveTotalSize += IconFileSizes[IconFileNumbers[file_type]];
    CardSaveTotalSize += 4;
    CardSaveSpaceRequired = CardSaveTotalSize;
}

/*
================
SaveTheWCQ

Prepares the World Cup qualifying campaign for SaveDataToCard
================
*/
void SaveTheWCQ(void)
{
    uint32 size;

    NewDisk_Save(SaveQualifierTable, &AllocatedCardSaveFileBuffer, &size);
    AndTheRest(size, FILE_TYPE_WCQ);
}

/*
================
SaveTheLge

Prepares the current league for SaveDataToCard
================
*/
void SaveTheLge(void)
{
    uint32 size;

    NewDisk_Save(SaveLeagueTable, &AllocatedCardSaveFileBuffer, &size);
    AndTheRest(size, FILE_TYPE_LEAGUE);
}

/*
================
SaveTheWorldCup

Prepares the World Cup group and knockout stages for SaveDataToCard
================
*/
void SaveTheWorldCup(void)
{
    uint32 size;

    NewDisk_Save(SaveWorldCupTable, &AllocatedCardSaveFileBuffer, &size);
    AndTheRest(size, FILE_TYPE_WORLD_CUP);
}

/*
================
SaveTheCp

Prepares the current cup for SaveDataToCard
================
*/
void SaveTheCp(void)
{
    uint32 size;

    NewDisk_Save(SaveCupTable, &AllocatedCardSaveFileBuffer, &size);
    AndTheRest(size, FILE_TYPE_CUP);
}

/*
================
SaveTheTeams

Prepares the edited teams for SaveDataToCard
================
*/
void SaveTheTeams(void)
{
    uint32 size;

    NewDisk_Save(SaveTeamEditTable, &AllocatedCardSaveFileBuffer, &size);
    AndTheRest(size, FILE_TYPE_TEAMS);
}

/*
================
LoadTheWCQ

Restores the World Cup qualifying campaign from the save read by LoadDataFromCard
================
*/
void LoadTheWCQ(void)
{
    NewDisk_Load(SaveQualifierTable, &AllocatedCardSaveFileBuffer);
}

/*
================
LoadTheLge

Restores the league standings and fixtures from the save read by LoadDataFromCard
================
*/
void LoadTheLge(void)
{
    NewDisk_Load(SaveLeagueTable, &AllocatedCardSaveFileBuffer);
}

/*
================
LoadTheWorldCup

Restores the World Cup group and knockout stages from the save read by LoadDataFromCard
================
*/
void LoadTheWorldCup(void)
{
    NewDisk_Load(SaveWorldCupTable, &AllocatedCardSaveFileBuffer);
}

/*
================
LoadTheCp

Restores the cup and its fixtures from the save read by LoadDataFromCard
================
*/
void LoadTheCp(void)
{
    NewDisk_Load(SaveCupTable, &AllocatedCardSaveFileBuffer);
}

/*
================
LoadTheTeams

Restores the edited teams from the save read by LoadDataFromCard
================
*/
void LoadTheTeams(void)
{
    NewDisk_Load(SaveTeamEditTable, &AllocatedCardSaveFileBuffer);
}
