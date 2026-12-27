// a_mn2.c -- the menu of quick matches: ten pairs of teams to choose from

#include "common.h"

void CopyTeams(short team);    // functions.h doesn't declare it, but here its parameter is known

static short Func_Continue(HOTSPOT_ITEM *HS_Ptr);
static short Func_MainMenu(HOTSPOT_ITEM *HS_Ptr);

static short QuickTeamList[20] =
        { 166, 132, 166, 173, 171, 179, 171, 134, 179, 197, 197, 190, 173, 186, 132, 134, 190, 171, 166, 194 };
static short String1;
static short ScrollBase;
static short Count;

/*
================
Init_A_MN2

Fills the table with the names of the teams of the ten matches
================
*/
void Init_A_MN2(void)
{
    short i;

    if (IsItNewMenu()) {
        Count = 0;
        ScrollBase = 0;
        for (i = 0; i < 10; i++) {
            PCVar1[0] = GetTextAddr(-1);    // BUG: it means PCVar1[i]
        }
        PCVar2[0] = GetTextAddr(-1);
        PCVar2[1] = GetTextAddr(-1);
        EmployButton(BUTTON_TRIANGLE, Func_MainMenu);
    }

    for (i = 0; i < 20; i += 2) {
        if (QuickTeamList[i] >= 0 && QuickTeamList[i] < 204) {
            PCVar1[Count] = TeamNameTable[QuickTeamList[i]].Name;
            PCVar1[Count + 10] = TeamNameTable[QuickTeamList[i + 1]].Name;
        } else {
            PCVar1[i] = GetTextAddr(-1);
            PCVar1[i + 1] = GetTextAddr(-1);
        }
        if (Count < 10) {
            Count++;
        }
    }
}

/*
================
Func_Continue

The two teams of the line that was chosen play. A person can take over either of them.
================
*/
static short Func_Continue(HOTSPOT_ITEM *HS_Ptr)
{
    MenuOption = MENU_A_MN4;

    if (QuickTeamList[HS_Ptr->HS_TabRowNum * 2] >= 0 && QuickTeamList[HS_Ptr->HS_TabRowNum * 2] < 204
            && QuickTeamList[HS_Ptr->HS_TabRowNum * 2 + 1] >= 0 && QuickTeamList[HS_Ptr->HS_TabRowNum * 2 + 1] < 204) {
        KOTeam[0] = QuickTeamList[HS_Ptr->HS_TabRowNum * 2];
        KOTeam[1] = QuickTeamList[HS_Ptr->HS_TabRowNum * 2 + 1];

        Edit0 = 0;
        Edit1 = 0;
        CopyTeams(0);
        CopyTeams(1);
    } else {
        ExitPrintf("Invalid team numbers passed to KOTeam");
    }

    TeamsCanControl[0] = 1;
    TeamsCanControl[1] = 1;

    return MENU_EXIT;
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

MENU_ITEM Menu_Tab1[] = {
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_TEXT_PTR_CPTR, { { 280, 0, ALIGN_TOPRIGHT, 4 } }, PCVar1, NULL },
    { M_TEXT_PTR_CPTR, { { 360, 0, ALIGN_TOPLEFT, 4 } }, &PCVar1[10], NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_Light_Green, NULL },
    { M_TEXT_IMM, { { 320, 1, ALIGN_TOP, 0 } }, (void *) 152, NULL },
    { M_ICON_IMM, { { 535, -2, ALIGN_TOPLEFT, 0 } }, (void *) I_SButIn, Func_Continue },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

MENU_ITEM Menu_A_MN2[] = {
    { M_INIT, { { 0, 0, 0, 0 } }, Init_A_MN2, NULL },
    { M_BACKGROUND_IMM, { { 0, 0, 0, 0 } }, (void *) B_1Panel, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 0, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 3, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_TEXT_IMM, { { 320, 13, ALIGN_CENTRE, 0 } }, (void *) 1200, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_COMPLETE, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_TABLE, { { 0, 90, 10, 32 } }, Menu_Tab1, NULL },
    { M_TEXT_PTR_CPTR, { { 150, 30, ALIGN_CENTRE, 4 } }, PCVar2, NULL },
    { M_TEXT_PTR_CPTR, { { 308, 30, ALIGN_CENTRE, 4 } }, &PCVar2[1], NULL },
    { M_ICON_IMM, { { 60, 449, ALIGN_TOP, 0 } }, (void *) I_NTriangle, NULL },
    { M_END, { { 320, 452, ALIGN_CENTRE, 0 } }, NULL, Func_NoExit }
};
