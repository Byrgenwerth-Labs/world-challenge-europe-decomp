// menucont.c -- the main loop of the menus: opens the menu that MenuOption names, and with the last one the match begins

#include "common.h"

static short DropDown_Init(DROP_MENU_HEADER *DMHPtr);

short ComeFromJob = 0;
bool IWentToTheBuySellScreenFromDecideMenu = 0;
short ShowDate = 0;
short DoneContract = 0;
static short CutDownDDMenus = 0;
bool PlayingAsBarcelona = 0;
bool PlayingInSpanish = 0;
bool WorldCupQSaved = 1;
bool WorldCupSaved = 1;
bool LeagueSaved = 1;
bool CupSaved = 1;
short DrLowruitsMessageLevelHouse = 0;
short TeamNumbersAllowedPort[6] = { 943, 979, 132, 134, 1046, 1067 };
short DayBackground = B_Busan;    // the next stadium to be shown before a match of the World Cup by day, up to B_ulsan
short NightBackground = B_N1;     // ... and by night, up to B_N10
// for DropDown_Init: the text of an item in the menus at the top, and the menu to which it leads; -1 for none
short MenuOption_TextNumber[][2] = {
    { 89, 32 },
    { 0, -1 },
    { 1015, -1 },
    { 700, 3 },
    { 29, 9 },
    { 497, 14 },
    { 1314, 16 },
    { 445, -1 },
    { 294, -1 },
    { 1216, -1 },
    { 791, 25 },
    { 1014, 34 },
    { 700, 3 },
    { 252, -1 },
    { 136, -1 },
    { 1476, -1 },
    { 791, 25 },
    { 795, -1 },
    { 28, 26 },
    { 888, 40 },
    { 741, -1 },
    { 762, -1 },
    { 764, -1 },
    { 1817, -1 },
    { 1833, 48 },
    { 1834, 49 },
    { 1469, 27 },
    { 157, -1 },
    { 1681, 55 },
    { 1682, 56 },
    { 167, 60 },
    { 79, -1 },
    { 423, 50 },
    { 426, -1 },
    { 427, -1 },
    { 833, -1 },
    { 834, -1 },
    { 1050, 63 },
    { 0 }
};
short MenuOption;      // the menu that comes next, MENU_...; -1 ends the game's menus
short MenuCameFrom;    // the one before
short ViewSquad;
short ViewManager;
short CurrentDivision;
short ViewPlayer;
short DivisionViewing;
short BuyingTeam;
short GameHomeTeam;
short GameAwayTeam;
short GameCompetition;
char Datestring1[40];
char Datestring2[40];
short PlayerMenu_CameFrom;
short DecideWhatToPlay;
short Leg1;
short ExtendedVersion;
short CompetitionFlag;
short FirstTimeEntry;
short SquadMenu_CameFrom;
short FirstTimeInLeague;

/*
================
DoTitleScreen
================
*/
void DoTitleScreen(void)
{
}

/*
================
BuildingPleaseWait

Draws a message in a box at the bottom of the screen
================
*/
void BuildingPleaseWait(void)
{
    DoFont(2);
    DoColour(2, 0);
    DoTransFill(120, 380, 400, 40, 50);
    DoText(320, 400, 749, ALIGN_CENTRE);
    FinishedDrawing();
}

/*
================
LoadSurnames
================
*/
void LoadSurnames(void)
{
}

/*
================
DecideMenu
================
*/
void DecideMenu(void)
{
}

/*
================
DoMenu

Runs a menu until the player leaves it
================
*/
void DoMenu(MENU_ITEM *Menu)
{
    SetNewMenu(Menu);
    MenuControlFn();
}

/*
================
MenuSystem

Prepares the menus, shows the film at the start, and runs the menus until the end of the game
================
*/
void MenuSystem(void)
{
    short i;

    StoreOriginalTeams();

    for (i = 0; i < 204; i++) {
        EditedTeams[i] = TEAM_NONE;
    }

    InsufficientSpaceWarningScreen();
    DoIntro();

    MenuOption = MENU_A_MN1;
    MenuCameFrom = MENU_A_MN1;
    InitSetOfMenus();
    ResetDesignerTeams();
    DoMainMenu();
}

/*
================
StoreOriginalTeams

Keeps a copy of all teams, for the time when the player has changed some
================
*/
void StoreOriginalTeams(void)
{
    memcpy(TempKOTeamTable, KOTeamTable, sizeof(KOTeamTable));
}

/*
================
RestoreOriginalTeams

Takes back everything that the player has changed in the teams
================
*/
void RestoreOriginalTeams(void)
{
    short i;

    memcpy(KOTeamTable, TempKOTeamTable, sizeof(KOTeamTable));
    for (i = 0; i < 204; i++) {
        EditedTeams[i] = TEAM_NONE;
    }
}

/*
================
DelayWithInput

Waits for a number of pictures, or until the first button of the pad is pressed. It isn't 0 if the button was pressed.
================
*/
short DelayWithInput(short FrameDelay)
{
    long KissButt = 0;
    short Temp;
    short Temp2 = 0;

    for (Temp = 0; Temp < FrameDelay && (KissButt & 1) == 0;) {
        DoMouse(&Temp2, &Temp2, &KissButt);
        Temp++;
        VSync();
    }

    if (KissButt & 1) {
        return 1;
    }
    return 0;
}

/*
================
DoMainMenu

Shows the pictures at the start, one after the other, and then one menu after the other. Each menu sets MenuOption to the
one that follows.
================
*/
void DoMainMenu(void)
{
    EnterGameInfoT *Info;
    static short VideoOptionsCameFrom;

    DoBackground(B_3DOL);
    BGComplete();
    FinishedDrawing();
    DelayWithInput(250);

    DoBackground(B_ANCO);
    BGComplete();
    FinishedDrawing();
    DelayWithInput(250);

    DoBackground(B_STitle);
    BGComplete();
    FinishedDrawing();
    DelayWithInput(250);

    DoBackground(B_CREDPR1);
    FinishedDrawing();
    if (!DelayWithInput(250)) {
        DoBackground(B_CREDPR2);
        FinishedDrawing();
        if (!DelayWithInput(250)) {
            DoBackground(B_CREDPR3);
            FinishedDrawing();
            if (!DelayWithInput(250)) {
                DoBackground(B_CREDART);
                FinishedDrawing();
                if (!DelayWithInput(250)) {
                    DoBackground(B_CREDTES);
                    FinishedDrawing();
                    DelayWithInput(250);
                }
            }
        }
    }

    ExtendedVersion = FALSE;
    WorldCupQSaved = TRUE;
    WorldCupSaved = TRUE;
    LeagueSaved = TRUE;
    CupSaved = TRUE;

    while (MenuOption != -1) {
        if (MenuOption != 63) {
            VideoOptionsCameFrom = MenuOption;    // nothing reads it
        }

        switch (MenuOption) {
        case MENU_KICKOFF:
            Info = GetEnterInfo();
            Info->PlayOptions.WhichWay = PlayDirection;
            Info->PlayOptions.KickOff = Toss ^ 1;
            PlayKickOff();
            break;
        case MENU_A_MN1:
            DoMenu(Menu_A_MN1);
            break;
        case MENU_A_MN2:
            DoMenu(Menu_A_MN2);
            break;
        case MENU_A_MN15:
            FreeMemory_Cup(&CupDesigner);
            DoMenu(Menu_A_MN15);
            break;
        case MENU_A_MN13:
            DoMenu(Menu_A_MN13);
            break;
        case MENU_M_MN25:
            DoMenu(Menu_M_MN25);
            break;
        case MENU_A_MN6:
            if (EditingGroup == -1) {
                FreeMemory_WorldCup(&WorldCupDesigner);
            }
            DoMenu(Menu_A_MN6);
            break;
        case MENU_M_MN10:
            DoMenu(Menu_M_MN10);
            break;
        case MENU_W_MN0:
            DoMenu(Menu_W_MN0);
            break;
        case MENU_FRIENDLY:
            CompetitionFlag = COMPETITION_NONE;
            DoMenu(Menu_A_MN0);
            break;
        case MENU_M_MN20:
            DoMenu(Menu_M_MN20);
            break;
        case MENU_M_MN21:
            DoMenu(Menu_M_MN21);
            break;
        case MENU_A_MN4:
            DoMenu(Menu_A_MN4);
            break;
        case MENU_A_MN3:
            DoMenu(Menu_A_MN3);
            break;
        case MENU_M_MN13:
            DoMenu(Menu_M_MN13);
            break;
        case MENU_S_MN9:
            DoMenu(Menu_S_MN9);
            break;
        case MENU_M_MN8:
            DoMenu(Menu_M_MN8);
            break;
        case MENU_M_MN0:
            DoMenu(Menu_M_MN0);
            break;
        case MENU_S_MN0:
            DoMenu(Menu_S_MN0);
            break;
        case MENU_A_MN12:
            FreeMemory_League(&LeagueDesigner);
            DoMenu(Menu_A_MN12);
            break;
        case MENU_M_MN9:
            DoMenuMMN9();
            break;
        case MENU_M_MN27:
            DoMenu(Menu_M_MN27);
            break;
        case MENU_A_MN0:
            DoMenu(Menu_A_MN0);
            break;
        case MENU_M_MN28:
            DoMenu(Menu_M_MN28);
            break;
        case MENU_M_SNDOPT:
            DoMenu(Menu_M_SndOpt);
            break;
        case MENU_S_MN8:
            DoMenu(Menu_S_MN8);
            break;
        case MENU_MATCH:
            if (CompetitionFlag != COMPETITION_WORLDCUP) {
                DoBackground(B_Loading2);
            } else if (DayNight == 0) {
                DoBackground(DayBackground);
                DayBackground++;
                if (DayBackground > B_ulsan) {
                    DayBackground = B_Busan;
                }
            } else {
                DoBackground(NightBackground);
                NightBackground++;
                if (NightBackground > B_N10) {
                    NightBackground = B_N1;
                }
            }

            if (CompetitionFlag != COMPETITION_PRACTICE) {
                DoFont(3);
                DoColour(1, FCOL_White);
                DoText(320, 13, 1436, ALIGN_TOP);
                DoTextAddr(270, 93, TeamNameTable[KOTeam[0]].Name, ALIGN_TOPRIGHT);
                DoText(320, 93, 152, ALIGN_TOP);
                DoTextAddr(370, 93, TeamNameTable[KOTeam[1]].Name, ALIGN_TOPLEFT);
            }

            DoFont(3);
            DoText(320, 448, 297, ALIGN_TOP);
            BGComplete();
            FinishedDrawing();
            PlayKickOff();
            break;
        case MENU_A_MN10:
            DoMenu(Menu_A_MN10);
            break;
        case MENU_S_MN10:
            DoMenu(Menu_S_MN10);
            break;
        case MENU_G_MN1:
            DoMenu(Menu_G_MN1);
            break;
        case MENU_G_MN0:
            DoMenu(Menu_G_MN0);
            break;
        case MENU_S_MN11:
            DoMenu(Menu_S_MN11);
            break;
        case MENU_A_MN20:
            DoMenu(Menu_A_MN20);
            break;
        case -1:
            break;
        }
    }
}

/*
================
Auto_SetUp_Menus

Flags with 4 in it cut the menus at the top of the screen down to their main items (see DropDown_Init)
================
*/
void Auto_SetUp_Menus(short Flags)
{
    if (Flags & 4) {
        CutDownDDMenus = 1;
        return;
    }
    CutDownDDMenus = 0;
}

/*
================
Func_GoTo

The function of all items of the menus at the top. It only gives 8, so nothing is opened here.
================
*/
short Func_GoTo(DROP_MENU_HEADER *DMHPtr)
{
    return 8;
}

/*
================
TableShadedBarSpecial

Draws the bar behind a line of a table; every second line is darker
================
*/
void TableShadedBarSpecial(short x, short y, short w, short h, short tabrow)
{
    short percent;

    DoColour(2, 0);
    if (tabrow & 1) {
        percent = 25;
    } else {
        percent = 50;
    }
    DoTransFill(x, y, w, h, percent);
}

/*
================
FadeToBlack

Draws a dark panel
================
*/
void FadeToBlack(short x, short y, short w, short h, short tabrows)
{
    DoColour(2, 0x333333);
    DoButton(x, y, w, h);
}

/*
================
Draw_OutlineSpecial

Draws a black frame
================
*/
void Draw_OutlineSpecial(short x, short y, short w, short h, short tabrows)
{
    DoColour(2, 0);
    DoBox(x, y, w, h);
}

// the menus at the top of the screen: DDMI_HEADER_IMM begins each, and the texts are numbers of texts
DROP_MENU_ITEM DM_MainCommon[] = {
    { DDMI_HEADER_IMM, DDMI_ACTIVE, -1, -1, -1, -1, NULL, (char *) 440, NULL, DropDown_Init },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 89, Func_GoTo, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, NULL, Func_GoTo, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 1015, Func_GoTo, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 426, Func_GoTo, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 427, Func_GoTo, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 1050, Func_GoTo, NULL },
    { DDMI_HEADER_IMM, DDMI_ACTIVE, -1, -1, -1, -1, NULL, (char *) 745, NULL, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 700, Func_GoTo, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 29, Func_GoTo, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 497, Func_GoTo, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 167, Func_GoTo, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 1314, Func_GoTo, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 445, Func_GoTo, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 294, Func_GoTo, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 1216, Func_GoTo, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 791, Func_GoTo, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 423, Func_GoTo, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 79, Func_GoTo, NULL },
    { DDMI_HEADER_IMM, DDMI_ACTIVE, -1, -1, -1, -1, NULL, (char *) 746, NULL, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 700, Func_GoTo, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 252, Func_GoTo, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 136, Func_GoTo, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 1476, Func_GoTo, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 1682, Func_GoTo, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 791, Func_GoTo, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 795, Func_GoTo, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 28, Func_GoTo, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 888, Func_GoTo, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 1817, Func_GoTo, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 1833, Func_GoTo, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 1834, Func_GoTo, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 1681, Func_GoTo, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 1469, Func_GoTo, NULL },
    { DDMI_ITEM_IMM, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) 157, Func_GoTo, NULL },
    { DDMI_END, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL }
};

MENU_ITEM Auto_SetUp_Menu[] = {
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_TEXT_CPTR, { { 604, 34, ALIGN_BOTTOMRIGHT, 0 } }, Datestring1, NULL },
    { M_TEXT_CPTR, { { 604, 30, ALIGN_TOPRIGHT, 0 } }, Datestring2, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 0, NULL },
    { EXMTP_DROPMENU, { { 0, 0, 0, 0 } }, DM_MainCommon, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

MENU_ITEM Auto_SetUp_Menu2[] = {
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_TEXT_CPTR, { { 604, 34, ALIGN_BOTTOMRIGHT, 0 } }, Datestring1, NULL },
    { M_TEXT_CPTR, { { 604, 30, ALIGN_TOPRIGHT, 0 } }, Datestring2, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 0, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};
