// s_mn0.c -- the menu of the memory card: competitions and edited teams are loaded and saved here

#include "common.h"

extern MENU_ITEM EmptyTable[1];
extern short PitchType;
extern short DrawRule;
static void Message(short textnum, short Value);
static short SaveThat(int fnum, short textnum1, short textnum2);
static short Func_ScrollDown(HOTSPOT_ITEM *HS_Ptr);
static short Func_ScrollUp(HOTSPOT_ITEM *HS_Ptr);
static void DoShadedBox(short x, short y, short w, short h, short tabrows);
static short Func_SaveNew(HOTSPOT_ITEM *HS_Ptr);
static short Func_Format(HOTSPOT_ITEM *HS_Ptr);
static short Func_Overwrite(HOTSPOT_ITEM *HS_Ptr);
static short Func_Delete(HOTSPOT_ITEM *HS_Ptr);
static short Func_Done(HOTSPOT_ITEM *HS_Ptr);
static short Func_Slot1(HOTSPOT_ITEM *HS_Ptr);
static short Func_Slot2(HOTSPOT_ITEM *HS_Ptr);
static void OM9CheckCards(short XPos, short YPos, short XSize, short YSize, short FrameNum);
static void GoodbyeFromS_MN0(void);
static void Spec_DisplayFile(short x, short y, short w, short h, short tabrows);
static short Func_HotspotFunction(HOTSPOT_ITEM *HS_Ptr);

static short SaveCompleteMenuOption[] = { MENU_M_MN25, MENU_M_MN10, MENU_M_MN28, MENU_G_MN1 };
static short LoadCompleteMenuOption[] = { MENU_M_MN25, MENU_M_MN10, MENU_M_MN28 };
static short LoadQuitMenuOption[5] = { MENU_A_MN10, MENU_A_MN10, MENU_A_MN10, MENU_A_MN10, MENU_A_MN1 };
static uint32 FileTypeTextColours[5] = { 0 };
static int SaveSeconds[5] = { 2, 4, 4, 4, 4 };
static int LoadSeconds[5] = { 1, 1, 1, 1, 1 };
static funct LoadedFns[5] = { LoadTheWCQ, LoadTheLge, LoadTheWorldCup, LoadTheCp, LoadTheTeams };
static MachineHotspotT SiONoPrompt[] = {
    { 248, 296, 140, 30, 1, 10, 0, 0 },
    { 392, 296, 140, 30, 655, 10, 0, 0 },
    { 0, 0, 0, 0, -1, 10, 0, 0 }
};
LoadSaveFlagT S_MN0_LoadSaveFlag;
FileTypeT S_MN0_FileType;
short S_MN0_ReturnMenu;
static int OurSlot;
static char TopLine[128];
static char MiddleLine[128];
static char BottomLine[128];
static int ScrollBase;
static int OverwriteDelete;
static int ReadCardDirectoryParameter;

/*
================
Message

Shows the text textnum in a box while the memory card is busy. Value, the number of the slot or of the kilobytes, goes into the text when it is above
0.
================
*/
static void Message(short textnum, short Value)
{
    char message[256];

    if (Value > 0) {
        sprintf(message, GetTextAddr(textnum), Value);
    } else {
        sprintf(message, GetTextAddr(textnum));
    }
    DoGraphic(320, 240, I_MessageBlock, ALIGN_CENTRE);
    XDoTextAddr(130, 160, message, ALIGN_CENTRE, 380, 160);
}

/*
================
SaveThat

Saves the competition or the teams into the card in OurSlot, over the file fnum or into a new one when that is -1. textnum1 is the text when it has
worked, textnum2 the one when it hasn't.
================
*/
static short SaveThat(int fnum, short textnum1, short textnum2)
{
    int ret;
    char message[256];

    if (CompetitionFlag == COMPETITION_QUALIFIER) {
        WorldCupQSaved = TRUE;
    } else if (CompetitionFlag == COMPETITION_WORLDCUP) {
        WorldCupSaved = TRUE;
    } else if (CompetitionFlag == COMPETITION_LEAGUE) {
        LeagueSaved = TRUE;
    } else if (CompetitionFlag == COMPETITION_CUP) {
        CupSaved = TRUE;
    }

    HourGlass(1);
    ret = SaveDataToCard(OurSlot, S_MN0_FileType, fnum);
    StopAutomaticTimerBar();
    HourGlass(0);
    if (ret == 0) {
        DoMessageBox(GetTextAddr(textnum1), 0);
        MenuOption = SaveCompleteMenuOption[S_MN0_ReturnMenu];
        return MENU_EXIT;
    }

    sprintf(message, GetTextAddr(textnum2), OurSlot + 1);
    DoMessageBox(message, 0);
    ReadCardDirectory(OurSlot, ReadCardDirectoryParameter, &PS2CardDirectory);
    return MENU_REDRAW;
}

/*
================
Func_SaveNew
================
*/
static short Func_SaveNew(HOTSPOT_ITEM *HS_Ptr)
{
    Message(461, OurSlot + 1);
    StartAutomaticTimerBar(SaveSeconds[S_MN0_FileType]);
    return SaveThat(-1, 1140, 435);
}

/*
================
Func_Format

Formats the memory card after asking, and saves into it at once
================
*/
static short Func_Format(HOTSPOT_ITEM *HS_Ptr)
{
    int ret;
    char message[256];

    sprintf(message, GetTextAddr(444), OurSlot + 1);
    if (DoHotspotBox(message, 0, SiONoPrompt) == 0) {
        return MENU_REDRAW;
    }

    Message(442, OurSlot + 1);
    HourGlass(1);
    StartAutomaticTimerBar(4);
    ret = FormatThisMemoryCardOrDie(OurSlot);
    StopAutomaticTimerBar();
    HourGlass(0);
    if (ret == 0) {
        DoMessageBox(GetTextAddr(1141), 0);
        Message(461, OurSlot + 1);
        StartAutomaticTimerBar(SaveSeconds[S_MN0_FileType]);
        return SaveThat(-1, 1140, 435);
    }

    sprintf(message, GetTextAddr(441), OurSlot + 1);
    DoMessageBox(message, 0);
    ReadCardDirectory(OurSlot, ReadCardDirectoryParameter, &PS2CardDirectory);
    return MENU_REDRAW;
}

/*
================
Func_ScrollDown

The menu has room for three files
================
*/
static short Func_ScrollDown(HOTSPOT_ITEM *HS_Ptr)
{
    if (ScrollBase + 3 < PS2CardDirectory.NumberOfFiles) {
        ScrollBase++;
        return MENU_REDRAW;
    }
    return MENU_NOEXIT;
}

/*
================
Func_ScrollUp
================
*/
static short Func_ScrollUp(HOTSPOT_ITEM *HS_Ptr)
{
    if (ScrollBase > 0) {
        ScrollBase--;
        return MENU_REDRAW;
    }
    return MENU_NOEXIT;
}

/*
================
Func_Overwrite

A file that is chosen will be overwritten from now on, not deleted
================
*/
static short Func_Overwrite(HOTSPOT_ITEM *HS_Ptr)
{
    if (OverwriteDelete == TRUE) {
        OverwriteDelete = FALSE;
        return MENU_REDRAW;
    }
    return MENU_NOEXIT;
}

/*
================
Func_Delete

A file that is chosen will be deleted from now on, not overwritten
================
*/
static short Func_Delete(HOTSPOT_ITEM *HS_Ptr)
{
    if (OverwriteDelete == FALSE) {
        OverwriteDelete = TRUE;
        return MENU_REDRAW;
    }
    return MENU_NOEXIT;
}

static MENU_ITEM JustOneButtonTableNew[] = {
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_ICON_IMM, { { 240, 0, ALIGN_LEFT, 0 } }, (void *) I_SButIn, Func_SaveNew },
    { M_TEXT_IMM, { { 270, 0, ALIGN_LEFT, 0 } }, (void *) 1135, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static MENU_ITEM JustOneButtonTableDelete[] = {
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var1[3], NULL },
    { M_ICON_IMM, { { 240, 0, ALIGN_LEFT, 0 } }, (void *) I_SButIn, Func_Delete },
    { M_TEXT_IMM, { { 270, 0, ALIGN_LEFT, 0 } }, (void *) 342, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static MENU_ITEM JustOneButtonTableFormat[] = {
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_ICON_IMM, { { 240, 0, ALIGN_LEFT, 0 } }, (void *) I_SButIn, Func_Format },
    { M_TEXT_IMM, { { 270, 0, ALIGN_LEFT, 0 } }, (void *) 1142, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static MENU_ITEM TwoButtonsTable[] = {
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var1[2], NULL },
    { M_ICON_IMM, { { 95, 0, ALIGN_LEFT, 0 } }, (void *) I_SButIn, Func_Overwrite },
    { M_TEXT_IMM, { { 125, 0, ALIGN_LEFT, 0 } }, (void *) 1134, NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var1[3], NULL },
    { M_ICON_IMM, { { 335, 0, ALIGN_LEFT, 0 } }, (void *) I_SButIn, Func_Delete },
    { M_TEXT_IMM, { { 365, 0, ALIGN_LEFT, 0 } }, (void *) 342, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static MENU_ITEM ThreeButtonsTable[] = {
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var1[2], NULL },
    { M_ICON_IMM, { { 65, 0, ALIGN_LEFT, 0 } }, (void *) I_SButIn, Func_Overwrite },
    { M_TEXT_IMM, { { 95, 0, ALIGN_LEFT, 0 } }, (void *) 1134, NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var1[3], NULL },
    { M_ICON_IMM, { { 240, 0, ALIGN_LEFT, 0 } }, (void *) I_SButIn, Func_Delete },
    { M_TEXT_IMM, { { 270, 0, ALIGN_LEFT, 0 } }, (void *) 342, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_ICON_IMM, { { 365, 0, ALIGN_LEFT, 0 } }, (void *) I_SButIn, Func_SaveNew },
    { M_TEXT_IMM, { { 395, 0, ALIGN_LEFT, 0 } }, (void *) 1135, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static MENU_ITEM ScrollTable[] = {
    { M_ICON_IMM, { { 319, 414, ALIGN_TOPLEFT, 0 } }, (void *) I_R2, NULL },
    { M_ICON_IMM, { { 321, 414, ALIGN_TOPRIGHT, 0 } }, (void *) I_R1, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

/*
================
Init_S_MN0

Reads the state of the chosen slot into the texts of the menu, and offers the buttons that this state allows: save as a new file, overwrite, delete or
format.
================
*/
void Init_S_MN0(void)
{
    static int NoFilesFoundMessage[NUM_FILE_TYPES] = { 498, 430, 499, 431, 500 };
    static int LoadTitles[NUM_FILE_TYPES] = { 1168, 1170, 987, 1169, 263 };
    static int SaveTitles[NUM_FILE_TYPES] = { 501, 503, 504, 502, 264 };

    if (IsItNewMenu()) {
        OurSlot = -1;
        ScrollBase = 0;
        OverwriteDelete = FALSE;

        if (S_MN0_LoadSaveFlag == S_MN0_LOAD) {
            ReadCardDirectoryParameter = S_MN0_FileType;
            Var4[0] = LoadTitles[S_MN0_FileType];
        } else {
            Var4[0] = SaveTitles[S_MN0_FileType];
            ReadCardDirectoryParameter = -1;
        }

        EmployButton(BUTTON_TRIANGLE, Func_Done);
        EmployButton(BUTTON_R1, Func_ScrollUp);
        EmployButton(BUTTON_R2, Func_ScrollDown);
    }

    Var1[0] = Var1[1] = FCOL_White;
    if (OurSlot >= 0) {
        Var1[OurSlot] = FCOL_Highlight;

        if (ScrollBase > PS2CardDirectory.NumberOfFiles - 3) {
            ScrollBase = PS2CardDirectory.NumberOfFiles - 3;
        }
        if (ScrollBase < 0) {
            ScrollBase = 0;
        }
    }

    if (OurSlot < 0) {
        Var2[0] = 1117;
    } else if (PS2CardDirectory.Status == CARD_NONE) {
        Var2[0] = OurSlot + 1118;
    } else if (PS2CardDirectory.Status == CARD_UNFORMATTED) {
        Var2[0] = OurSlot + 1120;
    } else if (S_MN0_LoadSaveFlag == S_MN0_LOAD) {
        if (PS2CardDirectory.NumberOfFiles) {
            Var2[0] = 1115;
        } else {
            Var2[0] = NoFilesFoundMessage[S_MN0_FileType];
        }
    } else if (S_MN0_LoadSaveFlag == S_MN0_SAVE) {
        if (OverwriteDelete == FALSE) {
            Var2[0] = 457;
        } else if (OverwriteDelete == TRUE) {
            Var2[0] = 1098;
        }
        if (PS2CardDirectory.NumberOfFiles == 0) {
            Var2[0] = -1;
        }
    } else {
        Var2[0] = -1;
    }

    TopLine[0] = MiddleLine[0] = BottomLine[0] = '\0';
    TablePtr1 = TablePtr2 = EmptyTable;
    SetMenuTableRows(0);

    if (OurSlot >= 0) {
        if (PS2CardDirectory.Status == CARD_READY) {
            sprintf(TopLine, "%s: %d KB", GetTextAddr(1116), PS2CardDirectory.FreeClusters - 2);
            sprintf(MiddleLine, "%s: %d KB", GetTextAddr(1113), PS2CardDirectory.UsedClusters);

            if (S_MN0_LoadSaveFlag == S_MN0_SAVE) {
                if (PS2CardDirectory.FreeClusters >= CardSaveSpaceRequired) {
                    if (PS2CardDirectory.NumberOfFiles) {
                        TablePtr1 = ThreeButtonsTable;
                    } else {
                        TablePtr1 = JustOneButtonTableNew;
                    }
                } else if (PS2CardDirectory.FreeClusters + PS2CardDirectory.LargestFileSize >= CardSaveSpaceRequired) {
                    TablePtr1 = TwoButtonsTable;
                    Var2[0] = 1122;
                } else {
                    if (PS2CardDirectory.NumberOfFiles) {
                        TablePtr1 = JustOneButtonTableDelete;
                        OverwriteDelete = TRUE;
                    }
                    if (PS2CardDirectory.FreeClusters + PS2CardDirectory.UsedClusters >= CardSaveSpaceRequired) {
                        Var2[0] = 1124;
                    } else {
                        Var2[0] = 2497;
                    }
                }
            }

            if (PS2CardDirectory.NumberOfFiles > 3) {
                TablePtr2 = ScrollTable;
                SetMenuTableRows(3);
            } else {
                SetMenuTableRows(PS2CardDirectory.NumberOfFiles);
            }
        } else if (PS2CardDirectory.Status == CARD_UNFORMATTED && S_MN0_LoadSaveFlag == S_MN0_SAVE) {
            TablePtr1 = JustOneButtonTableFormat;
        }
    }

    if (S_MN0_LoadSaveFlag == S_MN0_SAVE) {
        sprintf(BottomLine, "%s: %d KB", GetTextAddr(1114), CardSaveSpaceRequired);
    }

    if (OverwriteDelete) {
        Var1[3] = FCOL_Highlight;
        Var1[2] = FCOL_White;
    } else {
        Var1[2] = FCOL_Highlight;
        Var1[3] = FCOL_White;
    }
}

/*
================
DoShadedBox
================
*/
static void DoShadedBox(short x, short y, short w, short h, short tabrows)
{
    DoColour(2, 0);
    DoTransFill(x, y, w, h, 50);
    DoBox(x, y, w, h);
}

/*
================
Func_Done

Back to the menu that this one was called from
================
*/
static short Func_Done(HOTSPOT_ITEM *HS_Ptr)
{
    if (S_MN0_LoadSaveFlag == S_MN0_SAVE) {
        MenuOption = SaveCompleteMenuOption[S_MN0_ReturnMenu];
    } else {
        MenuOption = LoadQuitMenuOption[S_MN0_FileType];
    }
    return MENU_EXIT;
}

/*
================
Func_Slot1

Reads what is on the card in the first slot
================
*/
static short Func_Slot1(HOTSPOT_ITEM *HS_Ptr)
{
    if (OurSlot == 0) {
        return MENU_NOEXIT;
    }
    OurSlot = 0;
    ReadCardDirectory(0, ReadCardDirectoryParameter, &PS2CardDirectory);
    ScrollBase = 0;
    return MENU_REDRAW;
}

/*
================
Func_Slot2

Reads what is on the card in the second slot
================
*/
static short Func_Slot2(HOTSPOT_ITEM *HS_Ptr)
{
    if (OurSlot == 1) {
        return MENU_NOEXIT;
    }
    OurSlot = 1;
    ReadCardDirectory(1, ReadCardDirectoryParameter, &PS2CardDirectory);
    ScrollBase = 0;
    return MENU_REDRAW;
}

/*
================
OM9CheckCards

Reads the card again, and starts the menu anew, when somebody has changed it. It does that at every second of its pictures.
================
*/
static void OM9CheckCards(short XPos, short YPos, short XSize, short YSize, short FrameNum)
{
    short ret;

    if (FrameNum != 2) {
        return;
    }
    if (OurSlot < 0) {
        return;
    }

    ret = CheckCardChanges(OurSlot, &PS2CardDirectory);
    if (ret == 2) {
        ReadCardDirectory(OurSlot, ReadCardDirectoryParameter, &PS2CardDirectory);
    }
    if (ret) {
        ForceReturnValue(MENU_REDRAW);
    }
}

static SPECIAL_ANIMATION LoadGameAnim = { 1, 30, OM9CheckCards };

/*
================
GoodbyeFromS_MN0
================
*/
static void GoodbyeFromS_MN0(void)
{
    EndSaveProcedure();
}

/*
================
Spec_DisplayFile

Draws a file of the card: its button and its description, in the colour of its kind
================
*/
static void Spec_DisplayFile(short x, short y, short w, short h, short tabrows)
{
    printf("tabrows = %d\n", tabrows);
    DoGraphic(x, y + 11, I_SButIn, ALIGN_TOPLEFT);
    DoColour(1, FileTypeTextColours[PS2CardDirectory.Files[ScrollBase + tabrows].Type]);
    XDoTextAddr(x + 29, y + 4, PS2CardDirectory.Files[ScrollBase + tabrows].Description, ALIGN_TOPLEFT, w - 37, h - 4);
}

/*
================
Func_HotspotFunction

A file of the card was chosen. It is loaded, deleted or overwritten, as the menu was called and as OverwriteDelete says. What was loaded goes on in
the menu of its competition.
================
*/
static short Func_HotspotFunction(HOTSPOT_ITEM *HS_Ptr)
{
    int ret;
    char message[256];
    CardFileT *file = &PS2CardDirectory.Files[ScrollBase + HS_Ptr->HS_TabRowNum];
    short cupround, tempslot;
    short Slot;
    int Fixture;    // our name: the next match, then the one in front of it

    if (S_MN0_LoadSaveFlag == S_MN0_LOAD) {
        Message(297, -1);
        HourGlass(1);
        StartAutomaticTimerBar(LoadSeconds[S_MN0_FileType]);
        ret = LoadDataFromCard(OurSlot, S_MN0_FileType, file->Number);
        StopAutomaticTimerBar();
        HourGlass(0);

        if (ret == 0) {
            LoadedFns[S_MN0_FileType]();
            DoMessageBox(GetTextAddr(1112), 0);

            if (S_MN0_FileType == FILE_TYPE_CUP) {
                if (GetNumberOfTeamsInCup(&CupDesigner) >= 16) {
                    MenuOption = MENU_M_MN10;
                } else {
                    MenuOption = MENU_M_MN28;
                }
                CupRoundViewing = GetStartRound_Cup(&CupDesigner);
                return MENU_EXIT;
            } else if (S_MN0_FileType == FILE_TYPE_WORLD_CUP) {
                CreateFixtureListWorldCup(&WorldCupDesigner);
                ProcessFixtureList_WC(&WorldCupDesigner);
                Fixture = IsThereAFixture_WorldCup(&WorldCupDesigner);
                if (Fixture) {
                    Fixture--;
                }
                Slot = Fixture;

                if (IsGameKnockOut_WC(&WorldCupDesigner, Slot) == 0) {
                    MenuOption = MENU_M_MN25;
                } else {
                    GetNextFixtureRoundSlot_Cup(&WorldCupDesigner.WorldCupKnockOut, &cupround, &tempslot);
                    if (cupround == 2) {
                        CupRoundViewing = 2;
                        MenuOption = MENU_M_MN10;
                    } else {
                        CupRoundViewing = 3;
                        MenuOption = MENU_M_MN28;
                    }
                }
                return MENU_EXIT;
            } else if (S_MN0_FileType == FILE_TYPE_TEAMS) {
                MenuOption = MENU_A_MN1;
                return MENU_EXIT;
            }
            MenuOption = LoadCompleteMenuOption[0];
            return MENU_EXIT;
        }

        sprintf(message, GetTextAddr(436), OurSlot + 1);
        DoMessageBox(message, 0);
        ReadCardDirectory(OurSlot, ReadCardDirectoryParameter, &PS2CardDirectory);
        return MENU_REDRAW;
    }

    if (OverwriteDelete) {
        if (DoHotspotBox(GetTextAddr(1127), 0, SiONoPrompt)) {
            Message(1099, OurSlot + 1);
            HourGlass(1);
            StartAutomaticTimerBar(1);
            ret = DeleteDataFromCard(OurSlot, file->Type, file->Number);    // the original had no prototype of it in sight
            StopAutomaticTimerBar();
            HourGlass(0);

            if (ret == 0) {
                DoMessageBox(GetTextAddr(1126), 0);
                ReadCardDirectory(OurSlot, ReadCardDirectoryParameter, &PS2CardDirectory);
                return MENU_REDRAW;
            }
            sprintf(message, GetTextAddr(1129), OurSlot + 1);
            DoMessageBox(message, 0);
            ReadCardDirectory(OurSlot, ReadCardDirectoryParameter, &PS2CardDirectory);
            return MENU_REDRAW;
        }
    } else {
        if (PS2CardDirectory.FreeClusters + file->Size < CardSaveSpaceRequired) {
            sprintf(message, GetTextAddr(445), OurSlot + 1, CardSaveSpaceRequired - PS2CardDirectory.FreeClusters - 2);
            DoMessageBox(message, 0);
            ReadCardDirectory(OurSlot, ReadCardDirectoryParameter, &PS2CardDirectory);
            return MENU_REDRAW;
        }

        if (DoHotspotBox(GetTextAddr(1128), 0, SiONoPrompt)) {
            Message(432, OurSlot + 1);
            HourGlass(1);
            StartAutomaticTimerBar(SaveSeconds[S_MN0_FileType] + 1);
            ret = DeleteDataFromCard(OurSlot, file->Type, file->Number);    // the original had no prototype of it in sight
            HourGlass(0);

            if (ret == 0) {
                if (file->Type == S_MN0_FileType) {
                    return SaveThat(file->Number, 1132, 437);
                } else {
                    return SaveThat(-1, 1132, 437);
                }
            }
            sprintf(message, GetTextAddr(437), OurSlot + 1);
            DoMessageBox(message, 0);
            ReadCardDirectory(OurSlot, ReadCardDirectoryParameter, &PS2CardDirectory);
            return MENU_REDRAW;
        }
    }
    return MENU_NOEXIT;
}

static MENU_ITEM MesaDeMuerte[] = {
    { M_SPECIAL, { { 0, 0, 440, 44 } }, Spec_DisplayFile, Func_HotspotFunction },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

MENU_ITEM Menu_S_MN0[] = {
    { M_INIT, { { 0, 0, 0, 0 } }, Init_S_MN0, NULL },
    { M_BACKGROUND_IMM, { { 0, 0, 0, 0 } }, (void *) B_1Panel, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 3, NULL },
    { M_TEXT_SPTR, { { 320, 13, ALIGN_CENTRE, 0 } }, Var4, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_COMPLETE, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, Var1, NULL },
    { M_ICON_IMM, { { 30, 410, ALIGN_TOPLEFT, 0 } }, (void *) I_SButIn, Func_Slot1 },
    { M_TEXT_IMM, { { 58, 424, ALIGN_LEFT, 0 } }, (void *) 450, NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var1[1], NULL },
    { M_ICON_IMM, { { 392, 410, ALIGN_TOPLEFT, 0 } }, (void *) I_SButIn, Func_Slot2 },
    { M_TEXT_IMM, { { 421, 424, ALIGN_LEFT, 0 } }, (void *) 451, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_RECTALIGN_IMM, { { 0, 0, 0, 0 } }, (void *) 5, NULL },
    { M_RECTTEXT_SPTR, { { 62, 170, 520, 50 } }, Var2, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_RECTALIGN_IMM, { { 0, 0, 0, 0 } }, (void *) 5, NULL },
    { M_RECTTEXT_CPTR, { { 64, 94, 520, 40 } }, TopLine, NULL },
    { M_TEXT_CPTR, { { 64, 134, ALIGN_LEFT, 0 } }, MiddleLine, NULL },
    { M_TEXT_CPTR, { { 64, 154, ALIGN_LEFT, 0 } }, BottomLine, NULL },
    { M_TABLE, { { 100, 204, 0, 48 } }, MesaDeMuerte, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_TABLE_PTR, { { 0, 385, 1, 0 } }, &TablePtr1, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_TABLE_PTR, { { 0, 0, 1, 0 } }, &TablePtr2, NULL },
    { M_ANIMATION, { { 160, 300, 320, 12 } }, &LoadGameAnim, NULL },
    { M_ICON_IMM, { { 60, 449, ALIGN_TOP, 0 } }, (void *) I_NTriangle, NULL },
    { M_END, { { 320, 452, ALIGN_CENTRE, 0 } }, GoodbyeFromS_MN0, Func_NoExit }
};
