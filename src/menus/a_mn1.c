// a_mn1.c -- the main menu

#include "common.h"

static short Func_Qualifiers(HOTSPOT_ITEM *HS_Ptr);
static short Func_FamousMatches(HOTSPOT_ITEM *HS_Ptr);
static short Func_Trial(HOTSPOT_ITEM *HS_Ptr);
static short Func_QUICK_START(HOTSPOT_ITEM *HS_Ptr);
static short Func_Friendly(HOTSPOT_ITEM *HS_Ptr);
static short Func_GameModes(HOTSPOT_ITEM *HS_Ptr);
static short Func_SoundOptions(HOTSPOT_ITEM *HS_Ptr);
static short Func_Practice(HOTSPOT_ITEM *HS_Ptr);
static short Func_EditTeams(HOTSPOT_ITEM *HS_Ptr);
static short Func_LoadEditTeams(HOTSPOT_ITEM *HS_Ptr);

short Select;

/*
================
Init_A_MN1

Frees what a competition has left behind. When it is called for the first time since the start of the game, it also sets the options of the match to
their usual values.
================
*/
void Init_A_MN1(void)
{
    static short First = FALSE;

    if (IsItNewMenu()) {
        FreeMemory_WCQ_Euro(&WCQ_European);
        FreeMemory_Cup(&CupDesigner);
        FreeMemory_WorldCup(&WorldCupDesigner);
        FreeMemory_League(&LeagueDesigner);

        KOSpeed = 2;
        FirstTimeEntry = TRUE;
        CompetitionFlag = COMPETITION_NONE;

        if (First == FALSE) {
            Challenge = 0;
            Edit0 = 0;
            Edit1 = 0;
            SubsAllowed = 3;

            PitchOption = 0;
            WindOption = 0;
            Referee = 0;
            RandomRef = TRUE;
            Proffesional = ON;
            Pushing = ON;
            Offside = ON;
            Backpass = ON;
            Penalties = OFF;
            ExtraTime = 0;
            HalfLength = 1;
            BallType = 0;

            PracticeType = NO_PRACTICE;
            HumanControlMethod[0] = 256;
            HumanControlMethod[1] = 257;

            KOTeam[0] = TEAM_NONE;
            KOTeam[1] = TEAM_NONE;

            KeeperSkill[0] = 3;
            KeeperSkill[1] = 3;
            BallControl[0] = 0;
            BallControl[1] = 0;

            Tactic[0] = 5;
            Tactic[1] = 5;
            KOSpeed = 2;
            First = TRUE;
            EditTeam = 0;
            SavedOrNot = TRUE;
        }
    }
}

/*
================
Func_QUICK_START

Opens the menu of quick matches
================
*/
static short Func_QUICK_START(HOTSPOT_ITEM *HS_Ptr)
{
    CompetitionFlag = COMPETITION_NONE;
    MenuOption = MENU_A_MN2;
    MenuCameFrom = MENU_A_MN1;
    return MENU_EXIT;
}

/*
================
Func_Friendly

Opens the choice of teams for a friendly match
================
*/
static short Func_Friendly(HOTSPOT_ITEM *HS_Ptr)
{
    CompetitionFlag = COMPETITION_NONE;
    MenuOption = MENU_FRIENDLY;
    MenuCameFrom = MENU_A_MN1;
    return MENU_EXIT;
}

/*
================
Func_GameModes

Opens the menu of the competitions
================
*/
static short Func_GameModes(HOTSPOT_ITEM *HS_Ptr)
{
    MenuOption = MENU_A_MN10;
    MenuCameFrom = MENU_A_MN1;
    return MENU_EXIT;
}

/*
================
Func_Qualifiers

Not used by any table
================
*/
static short Func_Qualifiers(HOTSPOT_ITEM *HS_Ptr)
{
    return MENU_EXIT;
}

/*
================
Func_SoundOptions
================
*/
static short Func_SoundOptions(HOTSPOT_ITEM *HS_Ptr)
{
    MenuOption = MENU_G_MN0;
    return MENU_EXIT;
}

/*
================
Func_Practice
================
*/
static short Func_Practice(HOTSPOT_ITEM *HS_Ptr)
{
    MenuOption = MENU_M_MN21;
    MenuCameFrom = MENU_A_MN1;
    CompetitionFlag = COMPETITION_PRACTICE;
    return MENU_EXIT;
}

/*
================
Func_FamousMatches

Opens the menu of the famous matches. No table uses it.
================
*/
static short Func_FamousMatches(HOTSPOT_ITEM *HS_Ptr)
{
    MenuOption = MENU_W_MN0;
    MenuCameFrom = MENU_A_MN1;
    return MENU_EXIT;
}

/*
================
Func_EditTeams
================
*/
static short Func_EditTeams(HOTSPOT_ITEM *HS_Ptr)
{
    MenuOption = MENU_G_MN1;
    MenuCameFrom = MENU_A_MN1;
    return MENU_EXIT;
}

/*
================
Func_LoadEditTeams

Opens the menu of the memory card, to load teams that were edited
================
*/
static short Func_LoadEditTeams(HOTSPOT_ITEM *HS_Ptr)
{
    Edit0 = 0;
    Edit1 = 0;
    S_MN0_FileType = FILE_TYPE_TEAMS;
    S_MN0_LoadSaveFlag = S_MN0_LOAD;

    MenuOption = MENU_S_MN0;
    return MENU_EXIT;
}

/*
================
Func_Trial

Not used by any table
================
*/
static short Func_Trial(HOTSPOT_ITEM *HS_Ptr)
{
    return MENU_EXIT;
}

MENU_ITEM Menu_A_MN1[] = {
    { M_INIT, { { 0, 0, 0, 0 } }, Init_A_MN1, NULL },
    { M_BACKGROUND_IMM, { { 0, 0, 0, 0 } }, (void *) B_Flagtwat, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 3, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_Black, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_TEXT_IMM, { { 320, 13, ALIGN_CENTRE, 0 } }, (void *) 958, NULL },
    { M_COMPLETE, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_ICON_IMM, { { 500, 235, ALIGN_TOP, 0 } }, (void *) I_SButIn, Func_QUICK_START },
    { M_ICON_IMM, { { 500, 185, ALIGN_TOP, 0 } }, (void *) I_SButIn, Func_Practice },
    { M_ICON_IMM, { { 500, 85, ALIGN_TOP, 0 } }, (void *) I_SButIn, Func_Friendly },
    { M_ICON_IMM, { { 500, 135, ALIGN_TOP, 0 } }, (void *) I_SButIn, Func_GameModes },
    { M_ICON_IMM, { { 500, 285, ALIGN_TOP, 0 } }, (void *) I_SButIn, Func_EditTeams },
    { M_ICON_IMM, { { 500, 335, ALIGN_TOP, 0 } }, (void *) I_SButIn, Func_LoadEditTeams },
    { M_ICON_IMM, { { 500, 335, ALIGN_TOP, 0 } }, (void *) I_SButIn, Func_LoadEditTeams },
    { M_ICON_IMM, { { 500, 385, ALIGN_TOP, 0 } }, (void *) I_SButIn, Func_SoundOptions },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_TEXT_IMM, { { 290, 243, ALIGN_CENTRE, 0 } }, (void *) 1200, NULL },
    { M_TEXT_IMM, { { 290, 93, ALIGN_CENTRE, 0 } }, (void *) 1204, NULL },
    { M_TEXT_IMM, { { 290, 143, ALIGN_CENTRE, 0 } }, (void *) 1201, NULL },
    { M_TEXT_IMM, { { 290, 293, ALIGN_CENTRE, 0 } }, (void *) 2493, NULL },
    { M_TEXT_IMM, { { 290, 193, ALIGN_CENTRE, 0 } }, (void *) 355, NULL },
    { M_TEXT_IMM, { { 290, 343, ALIGN_CENTRE, 0 } }, (void *) 2492, NULL },
    { M_TEXT_IMM, { { 290, 393, ALIGN_CENTRE, 0 } }, (void *) 937, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_END, { { 320, 452, ALIGN_CENTRE, 0 } }, NULL, Func_NoExit }
};
