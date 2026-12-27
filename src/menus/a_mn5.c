// a_mn5.c -- the friendly match menu showing the two chosen teams

#include "common.h"

static short Func_TwoPlayer(HOTSPOT_ITEM *HS_Ptr);
static short Func_P1_Team(HOTSPOT_ITEM *HS_Ptr);
static short Func_P2_Team(HOTSPOT_ITEM *HS_Ptr);
static short Func_Done(HOTSPOT_ITEM *HS_Ptr);

/*
================
Init_A_MN5

Fills the screen with the names of the two chosen teams
================
*/
void Init_A_MN5(void)
{
    if (IsItNewMenu()) {
        if (KOTeam[0] < 204) {
            PCVar1[0] = TeamNameTable[KOTeam[0]].Name;
        } else if (KOTeam[0] < TEAM_DESIGNER) {
            PCVar1[0] = TeamNameTable[KOTeam[0]].Name;
        } else {
            PCVar1[0] = DesignerTeamTable[KOTeam[0] - TEAM_DESIGNER].Name;
        }

        if (KOTeam[1] < 204) {
            PCVar1[1] = TeamNameTable[KOTeam[1]].Name;
        } else if (KOTeam[1] < TEAM_DESIGNER) {
            PCVar1[1] = TeamNameTable[KOTeam[1]].Name;
        } else {
            PCVar1[1] = DesignerTeamTable[KOTeam[1] - TEAM_DESIGNER].Name;
        }
    }
}

/*
================
Func_TwoPlayer

Goes on to the menu of the match. A person can take over either of the teams.
================
*/
static short Func_TwoPlayer(HOTSPOT_ITEM *HS_Ptr)
{
    MenuOption = MENU_A_MN4;

    TeamsCanControl[0] = 1;
    TeamsCanControl[1] = 1;
    return MENU_EXIT;
}

/*
================
Func_P1_Team

Back to the choice of the first team, but only before a friendly match
================
*/
static short Func_P1_Team(HOTSPOT_ITEM *HS_Ptr)
{
    if (CompetitionFlag == COMPETITION_NONE) {
        MenuOption = MENU_A_MN0;
        SelectTeam = 0;
        Edit0 = 0;
        return MENU_EXIT;
    }

    return MENU_NOEXIT;
}

/*
================
Func_P2_Team

Back to the choice of the second team, but only before a friendly match
================
*/
static short Func_P2_Team(HOTSPOT_ITEM *HS_Ptr)
{
    if (CompetitionFlag == COMPETITION_NONE) {
        MenuOption = MENU_A_MN0;
        SelectTeam = 1;
        Edit1 = 0;
        return MENU_EXIT;
    }

    return MENU_NOEXIT;
}

/*
================
Func_Done

Back to the menu that this one was called from
================
*/
static short Func_Done(HOTSPOT_ITEM *HS_Ptr)
{
    MenuOption = MenuCameFrom;
    Edit0 = 1;
    Edit1 = 1;
    return MENU_EXIT;
}

MENU_ITEM Menu_A_MN5[] = {
    { M_INIT, { { 0, 0, 0, 0 } }, Init_A_MN5, NULL },
    { M_BACKGROUND_IMM, { { 0, 0, 0, 0 } }, (void *) B_1Panel, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_Black, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 3, NULL },
    { M_TEXT_IMM, { { 320, 13, ALIGN_CENTRE, 0 } }, (void *) 1204, NULL },
    { M_ICON_IMM, { { 630, 169, ALIGN_TOP, 0 } }, (void *) I_SButIn, Func_P1_Team },
    { M_ICON_IMM, { { 630, 349, ALIGN_TOP, 0 } }, (void *) I_SButIn, Func_P2_Team },
    { M_COMPLETE, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_TEXT_IMM, { { 170, 134, ALIGN_CENTRE, 0 } }, (void *) 1302, NULL },
    { M_TEXT_IMM, { { 290, 179, ALIGN_LEFT, 0 } }, (void *) 1304, NULL },
    { M_TEXT_IMM, { { 170, 314, ALIGN_CENTRE, 0 } }, (void *) 1303, NULL },
    { M_TEXT_IMM, { { 290, 359, ALIGN_LEFT, 0 } }, (void *) 1304, NULL },
    { M_ICON_IMM, { { 60, 449, ALIGN_TOPLEFT, 0 } }, (void *) I_LBut, Func_Done },
    { M_ICON_IMM, { { 580, 449, ALIGN_TOPLEFT, 0 } }, (void *) I_RBut, Func_TwoPlayer },
    { M_TEXT_PTR_CPTR, { { 290, 134, ALIGN_LEFT, 0 } }, PCVar1, NULL },
    { M_TEXT_PTR_CPTR, { { 290, 314, ALIGN_LEFT, 0 } }, &PCVar1[1], NULL },
    { M_END, { { 400, 566, ALIGN_CENTRE, 0 } }, NULL, Func_NoExit }
};
