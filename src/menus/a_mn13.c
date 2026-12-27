// a_mn13.c -- a menu of its own for each competition: set up a new one, or load one from the memory card

#include "common.h"

static short Func_MainMenu(HOTSPOT_ITEM *HS_Ptr);
static short Func_SelectCups(HOTSPOT_ITEM *HS_Ptr);
static short Func_DesignLeague(HOTSPOT_ITEM *HS_Ptr);
static short Func_LoadCup(HOTSPOT_ITEM *HS_Ptr);
static short Func_LoadLeague(HOTSPOT_ITEM *HS_Ptr);
static short Func_SelectQual(HOTSPOT_ITEM *HS_Ptr);
static short Func_LoadQual(HOTSPOT_ITEM *HS_Ptr);
static short Func_SelectWC(HOTSPOT_ITEM *HS_Ptr);
static short Func_LoadWC(HOTSPOT_ITEM *HS_Ptr);

static MENU_ITEM CupButtons[];
static MENU_ITEM LeagueButtons[];
static MENU_ITEM QualifierButtons[];
static MENU_ITEM WorldCupButtons[];

/*
================
Init_A_MN13

Shows the buttons of the competition that was chosen before (CompetitionFlag)
================
*/
void Init_A_MN13(void)
{
    if (IsItNewMenu()) {
        EmployButton(BUTTON_TRIANGLE, Func_MainMenu);
    }
    if (CompetitionFlag == COMPETITION_CUP) {
        TablePtr1 = CupButtons;
    } else if (CompetitionFlag == COMPETITION_LEAGUE) {
        TablePtr1 = LeagueButtons;
    } else if (CompetitionFlag == COMPETITION_QUALIFIER) {
        TablePtr1 = QualifierButtons;
    } else if (CompetitionFlag == COMPETITION_WORLDCUP) {
        TablePtr1 = WorldCupButtons;
    } else {
        ExitPrintf("Invalid Competition Type A_MN13.c");
    }
}

/*
================
Func_MainMenu
================
*/
static short Func_MainMenu(HOTSPOT_ITEM *HS_Ptr)
{
    MenuOption = MENU_A_MN10;
    return MENU_EXIT;
}

/*
================
Func_SelectCups
================
*/
static short Func_SelectCups(HOTSPOT_ITEM *HS_Ptr)
{
    MenuOption = MENU_A_MN15;
    return MENU_EXIT;
}

/*
================
Func_DesignLeague
================
*/
static short Func_DesignLeague(HOTSPOT_ITEM *HS_Ptr)
{
    MenuOption = MENU_A_MN12;
    return MENU_EXIT;
}

/*
================
Func_LoadCup
================
*/
static short Func_LoadCup(HOTSPOT_ITEM *HS_Ptr)
{
    Edit0 = 0;
    Edit1 = 0;
    S_MN0_FileType = FILE_TYPE_CUP;
    S_MN0_LoadSaveFlag = S_MN0_LOAD;
    MenuOption = MENU_S_MN0;
    return MENU_EXIT;
}

/*
================
Func_LoadLeague
================
*/
static short Func_LoadLeague(HOTSPOT_ITEM *HS_Ptr)
{
    Edit0 = 0;
    Edit1 = 0;
    S_MN0_FileType = FILE_TYPE_LEAGUE;
    S_MN0_LoadSaveFlag = S_MN0_LOAD;
    MenuOption = MENU_S_MN0;
    return MENU_EXIT;
}

/*
================
Func_SelectQual
================
*/
static short Func_SelectQual(HOTSPOT_ITEM *HS_Ptr)
{
    MenuOption = MENU_A_MN20;
    return MENU_EXIT;
}

/*
================
Func_LoadQual
================
*/
static short Func_LoadQual(HOTSPOT_ITEM *HS_Ptr)
{
    Edit0 = 0;
    Edit1 = 0;
    S_MN0_FileType = FILE_TYPE_WCQ;
    S_MN0_LoadSaveFlag = S_MN0_LOAD;
    MenuOption = MENU_S_MN0;
    return MENU_EXIT;
}

/*
================
Func_SelectWC
================
*/
static short Func_SelectWC(HOTSPOT_ITEM *HS_Ptr)
{
    MenuOption = MENU_A_MN6;
    return MENU_EXIT;
}

/*
================
Func_LoadWC
================
*/
static short Func_LoadWC(HOTSPOT_ITEM *HS_Ptr)
{
    Edit0 = 0;
    Edit1 = 0;
    S_MN0_FileType = FILE_TYPE_WORLD_CUP;
    S_MN0_LoadSaveFlag = S_MN0_LOAD;
    MenuOption = MENU_S_MN0;
    return MENU_EXIT;
}

static MENU_ITEM CupButtons[] = {
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 3, NULL },
    { M_TEXT_IMM, { { 320, 13, ALIGN_CENTRE, 0 } }, (void *) 931, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_TEXT_IMM, { { 430, 184, ALIGN_RIGHT, 0 } }, (void *) 976, NULL },
    { M_TEXT_IMM, { { 430, 234, ALIGN_RIGHT, 0 } }, (void *) 362, NULL },
    { M_ICON_IMM, { { 450, 182, ALIGN_CENTRE, 0 } }, (void *) I_SButIn, Func_SelectCups },
    { M_ICON_IMM, { { 450, 232, ALIGN_CENTRE, 0 } }, (void *) I_SButIn, Func_LoadCup },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static MENU_ITEM LeagueButtons[] = {
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 3, NULL },
    { M_TEXT_IMM, { { 320, 13, ALIGN_CENTRE, 0 } }, (void *) 930, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_TEXT_IMM, { { 390, 184, ALIGN_RIGHT, 0 } }, (void *) 947, NULL },
    { M_TEXT_IMM, { { 390, 234, ALIGN_RIGHT, 0 } }, (void *) 360, NULL },
    { M_ICON_IMM, { { 410, 182, ALIGN_CENTRE, 0 } }, (void *) I_SButIn, Func_DesignLeague },
    { M_ICON_IMM, { { 410, 232, ALIGN_CENTRE, 0 } }, (void *) I_SButIn, Func_LoadLeague },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static MENU_ITEM QualifierButtons[] = {
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 3, NULL },
    { M_TEXT_IMM, { { 320, 13, ALIGN_CENTRE, 0 } }, (void *) 924, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_TEXT_IMM, { { 500, 184, ALIGN_RIGHT, 0 } }, (void *) 988, NULL },
    { M_TEXT_IMM, { { 500, 234, ALIGN_RIGHT, 0 } }, (void *) 989, NULL },
    { M_ICON_IMM, { { 520, 182, ALIGN_CENTRE, 0 } }, (void *) I_SButIn, Func_SelectQual },
    { M_ICON_IMM, { { 520, 232, ALIGN_CENTRE, 0 } }, (void *) I_SButIn, Func_LoadQual },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static MENU_ITEM WorldCupButtons[] = {
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 3, NULL },
    { M_TEXT_IMM, { { 320, 13, ALIGN_CENTRE, 0 } }, (void *) 1029, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_TEXT_IMM, { { 450, 184, ALIGN_RIGHT, 0 } }, (void *) 986, NULL },
    { M_TEXT_IMM, { { 450, 234, ALIGN_RIGHT, 0 } }, (void *) 987, NULL },
    { M_ICON_IMM, { { 470, 182, ALIGN_CENTRE, 0 } }, (void *) I_SButIn, Func_SelectWC },
    { M_ICON_IMM, { { 470, 232, ALIGN_CENTRE, 0 } }, (void *) I_SButIn, Func_LoadWC },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

MENU_ITEM Menu_A_MN13[] = {
    { M_INIT, { { 0, 0, 0, 0 } }, Init_A_MN13, NULL },
    { M_BACKGROUND_IMM, { { 0, 0, 0, 0 } }, (void *) B_1Panel, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_TEXT_CPTR, { { 20, 1, ALIGN_TOPLEFT, 0 } }, "A_MN13.c pm01", NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 3, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_COMPLETE, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_TABLE_PTR, { { 0, 0, 1, 0 } }, &TablePtr1, NULL },
    { M_ICON_IMM, { { 60, 449, ALIGN_TOP, 0 } }, (void *) I_LBut, NULL },
    { M_ICON_IMM, { { 100, 449, ALIGN_TOP, 0 } }, (void *) I_NTriangle, NULL },
    { M_END, { { 320, 452, ALIGN_CENTRE, 0 } }, NULL, Func_NoExit }
};
