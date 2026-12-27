// s_mn11.c -- the menu that shows the winner of a competition

#include "common.h"

extern short PitchType;
extern short DrawRule;
static short Func_Done(HOTSPOT_ITEM *HS_Ptr);

short CompWinner;

/*
================
Init_S_MN11

Shows the name of the competition and of its winner, CompWinner. The numbers of the teams that the player has made begin at 230.
================
*/
void Init_S_MN11(void)
{
    if (IsItNewMenu()) {
        EmployButton(BUTTON_TRIANGLE, Func_Done);
    }

    if (CompetitionFlag == COMPETITION_LEAGUE) {
        PCVar1[1] = GetLeagueName(&LeagueDesigner);
        Var10[0] = B_LagWin;
    } else if (CompetitionFlag == COMPETITION_CUP) {
        PCVar1[1] = GetCupName(&CupDesigner);
        Var10[0] = B_CupWin;
    } else if (CompetitionFlag == COMPETITION_WORLDCUP) {
        PCVar1[1] = GetTextAddr(1029);
        Var10[0] = B_WCWin;
    } else if (CompetitionFlag == COMPETITION_QUALIFIER) {
        PCVar1[1] = GetTextAddr(1029);
        Var10[0] = B_WCWin;
    } else {
        PCVar1[1] = GetTextAddr(107);
        Var10[0] = B_ChlWin;
    }

    if (CompWinner >= TEAM_DESIGNER) {
        PCVar1[0] = DesignerTeamTable[CompWinner - TEAM_DESIGNER].Name;
    } else {
        PCVar1[0] = TeamNameTable[CompWinner].Name;
    }
    Var1[0] = CompWinner + I_LFLAG0000;
    PCVar1[2] = TeamNameTable[CompWinner].Name;    // BUG: one of the teams from 230 on is not in this table
}

/*
================
Func_Done
================
*/
static short Func_Done(HOTSPOT_ITEM *HS_Ptr)
{
    MenuOption = MenuCameFrom;
    return MENU_EXIT;
}

MENU_ITEM Menu_S_MN11[] = {
    { M_INIT, { { 0, 0, 0, 0 } }, Init_S_MN11, NULL },
    { M_BACKGROUND_SPTR, { { 0, 0, 0, 0 } }, Var10, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 3, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_TEXT_PTR_CPTR, { { 320, 13, ALIGN_CENTRE, 0 } }, &PCVar1[1], NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_TEXT_IMM, { { 480, 80, ALIGN_CENTRE, 0 } }, (void *) 281, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_ICON_SPTR, { { 2, 66, ALIGN_TOPLEFT, 0 } }, Var1, NULL },
    { M_TEXT_PTR_CPTR, { { 480, 400, ALIGN_TOP, 0 } }, &PCVar1[2], NULL },
    { M_ICON_IMM, { { 60, 449, ALIGN_TOP, 0 } }, (void *) I_NTriangle, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_COMPLETE, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_END, { { 320, 452, ALIGN_CENTRE, 0 } }, NULL, Func_NoExit }
};
