// a_mn10.c -- the menu of the competitions: a new one with the buttons on the left, a saved one with those on the right

#include "common.h"

static short Func_MainMenu(HOTSPOT_ITEM *HS_Ptr);
static short Func_DesignWorldCupQualifiers(HOTSPOT_ITEM *HS_Ptr);
static short Func_DesignCup(HOTSPOT_ITEM *HS_Ptr);
static short Func_DesignLeague(HOTSPOT_ITEM *HS_Ptr);
static short Func_DesignWorldCup(HOTSPOT_ITEM *HS_Ptr);
static short Func_LoadWorldCupQualifiers(HOTSPOT_ITEM *HS_Ptr);
static short Func_LoadCup(HOTSPOT_ITEM *HS_Ptr);
static short Func_LoadLeague(HOTSPOT_ITEM *HS_Ptr);
static short Func_LoadWorldCup(HOTSPOT_ITEM *HS_Ptr);

/*
================
Init_A_MN10

A new visit starts without anything that is worth saving
================
*/
void Init_A_MN10(void)
{
    if (IsItNewMenu()) {
        WorldCupQSaved = FALSE;
        WorldCupSaved = FALSE;
        LeagueSaved = FALSE;
        CupSaved = FALSE;
        EmployButton(BUTTON_TRIANGLE, Func_MainMenu);
    }
}

/*
================
Func_MainMenu
================
*/
static short Func_MainMenu(HOTSPOT_ITEM *HS_Ptr)
{
    MenuOption = MENU_A_MN1;
    return MENU_EXIT;
}

/*
================
Func_DesignWorldCupQualifiers

Each of these functions puts the options of a match back to their defaults
================
*/
static short Func_DesignWorldCupQualifiers(HOTSPOT_ITEM *HS_Ptr)
{
    MenuOption = MENU_A_MN20;
    CompetitionFlag = COMPETITION_QUALIFIER;
    SubsAllowed = 3;
    PitchOption = 0;
    WindOption = 0;
    Proffesional = ON;
    Pushing = ON;
    Offside = ON;
    Backpass = ON;
    Penalties = OFF;
    ExtraTime = 0;
    HalfLength = 1;
    PracticeType = NO_PRACTICE;
    KeeperSkill[0] = 3;
    KeeperSkill[1] = 3;
    return MENU_EXIT;
}

/*
================
Func_DesignCup
================
*/
static short Func_DesignCup(HOTSPOT_ITEM *HS_Ptr)
{
    MenuOption = MENU_A_MN15;
    CompetitionFlag = COMPETITION_CUP;
    SubsAllowed = 3;
    PitchOption = 0;
    WindOption = 0;
    Proffesional = ON;
    Pushing = ON;
    Offside = ON;
    Backpass = ON;
    Penalties = OFF;
    ExtraTime = 0;
    HalfLength = 1;
    PracticeType = NO_PRACTICE;
    KeeperSkill[0] = 3;
    KeeperSkill[1] = 3;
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
    CompetitionFlag = COMPETITION_LEAGUE;
    SubsAllowed = 3;
    PitchOption = 0;
    WindOption = 0;
    Proffesional = ON;
    Pushing = ON;
    Offside = ON;
    Backpass = ON;
    Penalties = OFF;
    ExtraTime = 0;
    HalfLength = 1;
    PracticeType = NO_PRACTICE;
    KeeperSkill[0] = 3;
    KeeperSkill[1] = 3;
    return MENU_EXIT;
}

/*
================
Func_DesignWorldCup
================
*/
static short Func_DesignWorldCup(HOTSPOT_ITEM *HS_Ptr)
{
    MenuOption = MENU_A_MN6;
    CompetitionFlag = COMPETITION_WORLDCUP;
    World_Cup_Mode = 0;
    EditingGroup = -1;
    SubsAllowed = 3;
    PitchOption = 0;
    WindOption = 0;
    Proffesional = ON;
    Pushing = ON;
    Offside = ON;
    Backpass = ON;
    Penalties = OFF;
    ExtraTime = 0;
    HalfLength = 1;
    PracticeType = NO_PRACTICE;
    KeeperSkill[0] = 3;
    KeeperSkill[1] = 3;
    SetupWorldCupNeed = 1;
    return MENU_EXIT;
}

/*
================
Func_LoadWorldCupQualifiers
================
*/
static short Func_LoadWorldCupQualifiers(HOTSPOT_ITEM *HS_Ptr)
{
    Edit0 = 0;
    Edit1 = 0;
    S_MN0_FileType = FILE_TYPE_WCQ;
    S_MN0_LoadSaveFlag = S_MN0_LOAD;
    CompetitionFlag = COMPETITION_QUALIFIER;
    MenuOption = MENU_S_MN0;
    SubsAllowed = 3;
    PitchOption = 0;
    WindOption = 0;
    Proffesional = ON;
    Pushing = ON;
    Offside = ON;
    Backpass = ON;
    Penalties = OFF;
    ExtraTime = 0;
    HalfLength = 1;
    PracticeType = NO_PRACTICE;
    KeeperSkill[0] = 3;
    KeeperSkill[1] = 3;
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
    CompetitionFlag = COMPETITION_CUP;
    MenuOption = MENU_S_MN0;
    SubsAllowed = 3;
    PitchOption = 0;
    WindOption = 0;
    Proffesional = ON;
    Pushing = ON;
    Offside = ON;
    Backpass = ON;
    Penalties = OFF;
    ExtraTime = 0;
    HalfLength = 1;
    PracticeType = NO_PRACTICE;
    KeeperSkill[0] = 3;
    KeeperSkill[1] = 3;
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
    CompetitionFlag = COMPETITION_LEAGUE;
    MenuOption = MENU_S_MN0;
    SubsAllowed = 3;
    PitchOption = 0;
    WindOption = 0;
    Proffesional = ON;
    Pushing = ON;
    Offside = ON;
    Backpass = ON;
    Penalties = OFF;
    ExtraTime = 0;
    HalfLength = 1;
    PracticeType = NO_PRACTICE;
    KeeperSkill[0] = 3;
    KeeperSkill[1] = 3;
    return MENU_EXIT;
}

/*
================
Func_LoadWorldCup
================
*/
static short Func_LoadWorldCup(HOTSPOT_ITEM *HS_Ptr)
{
    SubsAllowed = 3;
    PitchOption = 0;
    WindOption = 0;
    Proffesional = ON;
    Pushing = ON;
    Offside = ON;
    Backpass = ON;
    Penalties = OFF;
    ExtraTime = 0;
    HalfLength = 1;
    PracticeType = NO_PRACTICE;
    KeeperSkill[0] = 3;
    KeeperSkill[1] = 3;
    Edit0 = 0;
    Edit1 = 0;
    S_MN0_FileType = FILE_TYPE_WORLD_CUP;
    S_MN0_LoadSaveFlag = S_MN0_LOAD;
    CompetitionFlag = COMPETITION_WORLDCUP;
    MenuOption = MENU_S_MN0;
    return MENU_EXIT;
}

MENU_ITEM Menu_A_MN10[] = {
    { M_INIT, { { 0, 0, 0, 0 } }, Init_A_MN10, NULL },
    { M_BACKGROUND_IMM, { { 0, 0, 0, 0 } }, (void *) B_1Panel, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 3, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_TEXT_IMM, { { 320, 13, ALIGN_CENTRE, 0 } }, (void *) 1201, NULL },
    { M_COMPLETE, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 3, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_Yellow, NULL },
    { M_TEXT_IMM, { { 85, 101, ALIGN_LEFT, 0 } }, (void *) 910, NULL },
    { M_TEXT_IMM, { { 555, 101, ALIGN_RIGHT, 0 } }, (void *) 16, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_TEXT_IMM, { { 320, 163, ALIGN_CENTRE, 0 } }, (void *) 1205, NULL },
    { M_TEXT_IMM, { { 320, 223, ALIGN_CENTRE, 0 } }, (void *) 1052, NULL },
    { M_TEXT_IMM, { { 320, 283, ALIGN_CENTRE, 0 } }, (void *) 1029, NULL },
    { M_TEXT_IMM, { { 320, 343, ALIGN_CENTRE, 0 } }, (void *) 1053, NULL },
    { M_ICON_IMM, { { 535, 155, ALIGN_TOP, 0 } }, (void *) I_SButIn, Func_LoadWorldCupQualifiers },
    { M_ICON_IMM, { { 535, 215, ALIGN_TOP, 0 } }, (void *) I_SButIn, Func_LoadLeague },
    { M_ICON_IMM, { { 535, 275, ALIGN_TOP, 0 } }, (void *) I_SButIn, Func_LoadWorldCup },
    { M_ICON_IMM, { { 535, 335, ALIGN_TOP, 0 } }, (void *) I_SButIn, Func_LoadCup },
    { M_ICON_IMM, { { 105, 155, ALIGN_TOP, 0 } }, (void *) I_SButIn, Func_DesignWorldCupQualifiers },
    { M_ICON_IMM, { { 105, 215, ALIGN_TOP, 0 } }, (void *) I_SButIn, Func_DesignLeague },
    { M_ICON_IMM, { { 105, 275, ALIGN_TOP, 0 } }, (void *) I_SButIn, Func_DesignWorldCup },
    { M_ICON_IMM, { { 105, 335, ALIGN_TOP, 0 } }, (void *) I_SButIn, Func_DesignCup },
    { M_ICON_IMM, { { 60, 449, ALIGN_TOP, 0 } }, (void *) I_NTriangle, NULL },
    { M_END, { { 320, 452, ALIGN_CENTRE, 0 } }, NULL, Func_NoExit }
};
