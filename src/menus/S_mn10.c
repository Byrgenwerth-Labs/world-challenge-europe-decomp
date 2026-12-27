// S_mn10.c -- the menu in which the names of a team's players are edited

#include "common.h"

extern short PitchType;
extern short DrawRule;
static short Func_Letter(short Let);
static short Func_Letter_8(HOTSPOT_ITEM *HS_Ptr);
static short Func_Letter_9(HOTSPOT_ITEM *HS_Ptr);
static short Func_Letter_10(HOTSPOT_ITEM *HS_Ptr);
static short Func_Letter_11(HOTSPOT_ITEM *HS_Ptr);
static short Func_Return(HOTSPOT_ITEM *HS_Ptr);
static short Func_Letter_1(HOTSPOT_ITEM *HS_Ptr);
static short Func_Letter_2(HOTSPOT_ITEM *HS_Ptr);
static short Func_Letter_3(HOTSPOT_ITEM *HS_Ptr);
static short Func_Letter_4(HOTSPOT_ITEM *HS_Ptr);
static short Func_Letter_5(HOTSPOT_ITEM *HS_Ptr);
static short Func_Letter_6(HOTSPOT_ITEM *HS_Ptr);
static short Func_Letter_7(HOTSPOT_ITEM *HS_Ptr);
static short Func_Delete(HOTSPOT_ITEM *HS_Ptr);
static short Func_Done(HOTSPOT_ITEM *HS_Ptr);
static short Func_Name(HOTSPOT_ITEM *HS_Ptr);
static short Func_Name2(HOTSPOT_ITEM *HS_Ptr);
static void Func_Flash(short x, short y, short w, short h, short f);
static void SetTableRowSpecial(short x, short y, short w, short h, short tabrow);

static short Counter;
static short Letter;
static char alphabet[56];
static short SelectedPlayer;
char PlayerName[16];
static short CursorStuff;

/*
================
Func_Return

The name that was typed becomes the name of the player that is being edited. An empty one leaves the player's old name.
================
*/
static short Func_Return(HOTSPOT_ITEM *HS_Ptr)
{
    if (strcmp("", PlayerName) == 0) {
        strcpy(PlayerName, KOTeamTable[SelectedEditTeam].Player[SelectedPlayer].Name);
    }

    if (strcmp(KOTeamTable[SelectedEditTeam].Player[SelectedPlayer].Name, PlayerName) != 0) {
        printf("hit this point\n");    // the original had no prototype of printf() in sight
        printf("Player one : %s\n", KOTeamTable[SelectedEditTeam].Player[SelectedPlayer].Name);
        printf("Player two : %s\n", PlayerName);
        SavedOrNot = FALSE;
    }

    if (SelectedPlayer >= 0) {
        strcpy(KOTeamTable[SelectedEditTeam].Player[SelectedPlayer].Name, PlayerName);
        SelectedPlayer = -1;
    }

    ReplaceCursorAt(40, 98);
    CursorStuff = 1;

    return MENU_REDRAW;
}

/*
================
Func_Letter

Puts the letter with the number Let of the alphabet behind the name. Nothing happens when no player is chosen or the name is too long already.
================
*/
static short Func_Letter(short Let)
{
    short x, y;

    if (SelectedPlayer == -1) {
        return MENU_NOEXIT;
    }
    if (Letter >= 16) {
        return MENU_NOEXIT;
    }
    RetTextAddrSize(PlayerName, &x, &y);
    if (x >= 146) {
        return MENU_NOEXIT;
    }

    PlayerName[Letter] = alphabet[Let];
    Letter++;
    PlayerName[Letter] = '\0';    // BUG: behind a name of 16 letters this is past the end of PlayerName
    CursorStuff = 0;
    return MENU_REDRAW;
}

/*
================
Func_Letter_1

The letter in column 1 of the keyboard was chosen
================
*/
static short Func_Letter_1(HOTSPOT_ITEM *HS_Ptr)
{
    short MouseX, MouseY;
    long MouseButtons;

    DoMouse(&MouseX, &MouseY, &MouseButtons);
    MouseButtons = DoAllMouseButtons();

    if (MouseButtons & 2) {
        return MENU_REDRAW;
    }
    return Func_Letter(HS_Ptr->HS_TabRowNum * 7);
}

/*
================
Func_Letter_2

The letter in column 2 of the keyboard was chosen
================
*/
static short Func_Letter_2(HOTSPOT_ITEM *HS_Ptr)
{
    short MouseX, MouseY;
    long MouseButtons;

    DoMouse(&MouseX, &MouseY, &MouseButtons);
    MouseButtons = DoAllMouseButtons();

    if (MouseButtons & 2) {
        return MENU_REDRAW;
    }
    return Func_Letter(HS_Ptr->HS_TabRowNum * 7 + 1);
}

/*
================
Func_Letter_3

The letter in column 3 of the keyboard was chosen
================
*/
static short Func_Letter_3(HOTSPOT_ITEM *HS_Ptr)
{
    short MouseX, MouseY;
    long MouseButtons;

    DoMouse(&MouseX, &MouseY, &MouseButtons);
    MouseButtons = DoAllMouseButtons();

    if (MouseButtons & 2) {
        return MENU_REDRAW;
    }
    return Func_Letter(HS_Ptr->HS_TabRowNum * 7 + 2);
}

/*
================
Func_Letter_4

The letter in column 4 of the keyboard was chosen
================
*/
static short Func_Letter_4(HOTSPOT_ITEM *HS_Ptr)
{
    short MouseX, MouseY;
    long MouseButtons;

    DoMouse(&MouseX, &MouseY, &MouseButtons);
    MouseButtons = DoAllMouseButtons();

    if (MouseButtons & 2) {
        return MENU_REDRAW;
    }
    return Func_Letter(HS_Ptr->HS_TabRowNum * 7 + 3);
}

/*
================
Func_Letter_5

The letter in column 5 of the keyboard was chosen
================
*/
static short Func_Letter_5(HOTSPOT_ITEM *HS_Ptr)
{
    short MouseX, MouseY;
    long MouseButtons;

    DoMouse(&MouseX, &MouseY, &MouseButtons);
    MouseButtons = DoAllMouseButtons();

    if (MouseButtons & 2) {
        return MENU_REDRAW;
    }
    return Func_Letter(HS_Ptr->HS_TabRowNum * 7 + 4);
}

/*
================
Func_Letter_6

The letter in column 6 of the keyboard was chosen
================
*/
static short Func_Letter_6(HOTSPOT_ITEM *HS_Ptr)
{
    short MouseX, MouseY;
    long MouseButtons;

    DoMouse(&MouseX, &MouseY, &MouseButtons);
    MouseButtons = DoAllMouseButtons();

    if (MouseButtons & 2) {
        return MENU_REDRAW;
    }
    return Func_Letter(HS_Ptr->HS_TabRowNum * 7 + 5);
}

/*
================
Func_Letter_7

The letter in column 7 of the keyboard was chosen
================
*/
static short Func_Letter_7(HOTSPOT_ITEM *HS_Ptr)
{
    short MouseX, MouseY;
    long MouseButtons;

    DoMouse(&MouseX, &MouseY, &MouseButtons);
    MouseButtons = DoAllMouseButtons();

    if (MouseButtons & 2) {
        return MENU_REDRAW;
    }
    return Func_Letter(HS_Ptr->HS_TabRowNum * 7 + 6);
}

/*
================
Func_Letter_8

The letter in column 8 of a wider keyboard; no table uses it
================
*/
static short Func_Letter_8(HOTSPOT_ITEM *HS_Ptr)
{
    short MouseX, MouseY;
    long MouseButtons;

    DoMouse(&MouseX, &MouseY, &MouseButtons);
    MouseButtons = DoAllMouseButtons();

    if (MouseButtons & 2) {
        return MENU_REDRAW;
    }
    return Func_Letter(HS_Ptr->HS_TabRowNum * 7 + 7);
}

/*
================
Func_Letter_9

The letter in column 9 of a wider keyboard; no table uses it
================
*/
static short Func_Letter_9(HOTSPOT_ITEM *HS_Ptr)
{
    short MouseX, MouseY;
    long MouseButtons;

    DoMouse(&MouseX, &MouseY, &MouseButtons);
    MouseButtons = DoAllMouseButtons();

    if (MouseButtons & 2) {
        return MENU_REDRAW;
    }
    return Func_Letter(HS_Ptr->HS_TabRowNum * 7 + 8);
}

/*
================
Func_Letter_10

The letter in column 10 of a wider keyboard; no table uses it
================
*/
static short Func_Letter_10(HOTSPOT_ITEM *HS_Ptr)
{
    short MouseX, MouseY;
    long MouseButtons;

    DoMouse(&MouseX, &MouseY, &MouseButtons);
    MouseButtons = DoAllMouseButtons();

    if (MouseButtons & 2) {
        return MENU_REDRAW;
    }
    return Func_Letter(HS_Ptr->HS_TabRowNum * 7 + 9);
}

/*
================
Func_Letter_11

The letter in column 11 of a wider keyboard; no table uses it
================
*/
static short Func_Letter_11(HOTSPOT_ITEM *HS_Ptr)
{
    short MouseX, MouseY;
    long MouseButtons;

    DoMouse(&MouseX, &MouseY, &MouseButtons);
    MouseButtons = DoAllMouseButtons();

    if (MouseButtons & 2) {
        return MENU_REDRAW;
    }
    return Func_Letter(HS_Ptr->HS_TabRowNum * 7 + 10);
}

/*
================
Func_Delete

Takes the last letter of the name away
================
*/
static short Func_Delete(HOTSPOT_ITEM *HS_Ptr)
{
    short MouseX, MouseY;
    long MouseButtons;

    DoMouse(&MouseX, &MouseY, &MouseButtons);
    MouseButtons = DoAllMouseButtons();

    if (MouseButtons & 2) {
        return MENU_REDRAW;
    }
    if (Letter <= 0) {
        return MENU_NOEXIT;
    }

    PlayerName[Letter] = ' ';
    Letter--;
    PlayerName[Letter] = '\0';
    CursorStuff = 0;
    return MENU_REDRAW;
}

static MENU_ITEM BlankTable[] = { { 55, { { 0, 0, 0, 0 } }, NULL, NULL } };

static MENU_ITEM Menu_Tab4[] = {
    { M_HOTSPOT, { { 30, 97, 2, 2 } }, (void *) -1, Func_Name },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static MENU_ITEM Menu_Tab5[] = {
    { M_HOTSPOT, { { 30, 97, 2, 2 } }, (void *) -1, Func_Name2 },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static MENU_ITEM Menu_Tab6[] = {
    { M_HOTSPOT, { { 256, 148, 62, 17 } }, (void *) -1, Func_Delete },
    { M_HOTSPOT, { { 324, 148, 62, 17 } }, (void *) -1, Func_Return },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static MENU_ITEM Menu_Alphabet[] = {
    { M_HOTSPOT, { { 5, 0, 15, 17 } }, (void *) -1, Func_Letter_1 },
    { M_HOTSPOT, { { 24, 0, 15, 17 } }, (void *) -1, Func_Letter_2 },
    { M_HOTSPOT, { { 43, 0, 15, 17 } }, (void *) -1, Func_Letter_3 },
    { M_HOTSPOT, { { 62, 0, 15, 17 } }, (void *) -1, Func_Letter_4 },
    { M_HOTSPOT, { { 81, 0, 15, 17 } }, (void *) -1, Func_Letter_5 },
    { M_HOTSPOT, { { 100, 0, 15, 17 } }, (void *) -1, Func_Letter_6 },
    { M_HOTSPOT, { { 119, 0, 15, 17 } }, (void *) -1, Func_Letter_7 },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

/*
================
Init_S_MN10

Fills the list with the numbers and names of the team's 23 players. The keyboard can be used only while a player is chosen, and the list only while
none is.
================
*/
void Init_S_MN10(void)
{
    static char String[32][70];
    static Pstruct tempplr;
    short i;
    short MouseX, MouseY;
    long Btns;

    if (IsItNewMenu()) {
        SelectedPlayer = -1;
        strcpy(PlayerName, GetTextAddr(41));
        sprintf(alphabet, "ABCDEFGHIJKLMNOPQRSTUVWXYZ. _-!()");

        ReplaceCursorAt(97, 387);
        DoMouseCoords(&MouseX, &MouseY, &Btns);
        CursorStuff = MouseX >= 248 && MouseY >= 0 && MouseX < 387 && MouseY < 481;

        EmployButton(BUTTON_TRIANGLE, Func_Done);
    }

    PCVar1[0] = TeamNameTable[SelectedEditTeam].Name;

    Counter = 0;
    for (i = 0; i < 11; i++) {
        tempplr = KOTeamTable[SelectedEditTeam].Player[i];
        sprintf(String[i], "%s", tempplr.Name);
        PCVar2[i] = String[i];
        Var8[i] = tempplr.Pos + 47;
        Var1[i] = i + 1;
        Var3[i] = FCOL_White;
    }

    for (i = 11; i < 23; i++) {
        tempplr = KOTeamTable[SelectedEditTeam].Player[i];
        sprintf(String[i], "%s", tempplr.Name);
        PCVar2[i] = String[i];
        Var8[i] = tempplr.Pos + 47;
        Var1[i] = i + 1;
        Var3[i] = FCOL_White;
        Counter++;
    }

    if (SelectedPlayer != -1) {
        TablePtr1 = BlankTable;
        TablePtr2 = BlankTable;
        TablePtr3 = Menu_Alphabet;
        TablePtr4 = Menu_Tab6;
    } else {
        TablePtr1 = Menu_Tab4;
        TablePtr2 = Menu_Tab5;
        TablePtr3 = BlankTable;
        TablePtr4 = BlankTable;
    }
}

/*
================
Func_Done
================
*/
static short Func_Done(HOTSPOT_ITEM *HS_Ptr)
{
    MenuOption = MENU_G_MN1;
    return MENU_EXIT;
}

/*
================
Func_Name

A player of the left list was chosen: the name can be edited now. Choosing the same player again leaves the name as it was.
================
*/
static short Func_Name(HOTSPOT_ITEM *HS_Ptr)
{
    short MouseX, MouseY;
    long MouseButtons;

    DoMouse(&MouseX, &MouseY, &MouseButtons);
    MouseButtons = DoAllMouseButtons();

    if (MouseButtons & 4) {
        if (SelectedPlayer == HS_Ptr->HS_TabRowNum) {
            SelectedPlayer = -1;
            strcpy(PlayerName, GetTextAddr(41));
            Letter = strlen(PlayerName);
        } else {
            if (SelectedPlayer != -1) {
                return MENU_NOEXIT;
            }

            SelectedPlayer = HS_Ptr->HS_TabRowNum;
            strcpy(PlayerName, KOTeamTable[SelectedEditTeam].Player[SelectedPlayer].Name);
            Letter = strlen(PlayerName);
            ReplaceCursorAt(258, 150);
        }
        return MENU_REDRAW;
    }
    return MENU_NOEXIT;
}

/*
================
Func_Name2

The same for the right list, which begins with the twelfth player
================
*/
static short Func_Name2(HOTSPOT_ITEM *HS_Ptr)
{
    short MouseX, MouseY;
    long MouseButtons;

    DoMouse(&MouseX, &MouseY, &MouseButtons);
    MouseButtons = DoAllMouseButtons();

    if (MouseButtons & 4) {
        if (SelectedPlayer == HS_Ptr->HS_TabRowNum + 11) {
            SelectedPlayer = -1;
            strcpy(PlayerName, GetTextAddr(41));
            Letter = strlen(PlayerName);
        } else {
            if (SelectedPlayer != -1) {
                return MENU_NOEXIT;
            }

            SelectedPlayer = HS_Ptr->HS_TabRowNum + 11;
            strcpy(PlayerName, KOTeamTable[SelectedEditTeam].Player[SelectedPlayer].Name);
            Letter = strlen(PlayerName);
            ReplaceCursorAt(258, 150);
        }
        return MENU_REDRAW;
    }
    return MENU_NOEXIT;
}

/*
================
Func_Flash

Draws the name that is being edited, with a flashing line behind it. The pointer is a box while it is on the keyboard, and marks pictures elsewhere.
================
*/
static void Func_Flash(short x, short y, short w, short h, short f)
{
    short MouseX, MouseY;
    long Btns;

    DoMouseCoords(&MouseX, &MouseY, &Btns);
    Btns = DoAllMouseButtons();

    if (MouseX >= 248 && MouseY >= 0 && MouseX < 387 && MouseY < 481) {
        if (!CursorStuff) {
            MakeHighlightABox();
        }
        CursorStuff = 1;
    } else {
        if (CursorStuff) {
            MakeHighlightAnIcon();
        }
        CursorStuff = 0;
    }

    // as wide as the word "PlayerName", not as the name itself
    DoBGRestore(x, y, RetTextAddrSize("PlayerName", NULL, NULL) + RetTextAddrSize("_", NULL, NULL), 20, ALIGN_CENTRE);
    DoFont(1);
    DoTextAddr(x, y, PlayerName, ALIGN_CENTRE);

    x += RetTextAddrSize(PlayerName, NULL, NULL) / 2;
    if (f) {
        DoTextAddr(x, y, "_", ALIGN_LEFT);
    }
}

/*
================
SetTableRowSpecial

The second table has as many lines as there are players in it
================
*/
static void SetTableRowSpecial(short x, short y, short w, short h, short tabrow)
{
    SetMenuTableRows(Counter);
}

static MENU_ITEM Menu_Tab1[] = {
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_ICON_IMM, { { 40, 98, ALIGN_CENTRE, 0 } }, (void *) I_SButIn, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_Black, NULL },
    { M_NUMBER_SPTR, { { 40, 98, ALIGN_CENTRE, 2 } }, Var1, NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, Var3, NULL },
    { M_TEXT_PTR_CPTR, { { 60, 98, ALIGN_LEFT, 4 } }, PCVar2, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static MENU_ITEM Menu_Tab2[] = {
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_ICON_IMM, { { 40, 98, ALIGN_CENTRE, 0 } }, (void *) I_SButIn, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_Black, NULL },
    { M_NUMBER_SPTR, { { 40, 98, ALIGN_CENTRE, 2 } }, &Var1[11], NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 2 } }, &Var3[11], NULL },
    { M_TEXT_PTR_CPTR, { { 60, 98, ALIGN_LEFT, 4 } }, &PCVar2[11], NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static SPECIAL_ANIMATION Flash = { 10, 2, Func_Flash };

MENU_ITEM Menu_S_MN10[] = {
    { M_INIT, { { 0, 0, 0, 0 } }, Init_S_MN10, NULL },
    { M_BACKGROUND_IMM, { { 0, 0, 0, 0 } }, (void *) B_KeyBoard, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 3, NULL },
    { M_TEXT_IMM, { { 320, 13, ALIGN_CENTRE, 0 } }, (void *) 18, NULL },
    { M_COMPLETE, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_TEXT_PTR_CPTR, { { 320, 66, ALIGN_CENTRE, 0 } }, PCVar1, NULL },
    { M_TABLE_PTR, { { 252, 174, 4, 20 } }, &TablePtr3, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_ANIMATION, { { 320, 122, 10, 10 } }, &Flash, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_TABLE, { { 0, 0, 11, 27 } }, Menu_Tab1, NULL },
    { M_SPECIAL, { { 0, 0, 0, 0 } }, SetTableRowSpecial, NULL },
    { M_TABLE, { { 380, 0, 12, 27 } }, Menu_Tab2, NULL },
    { M_TABLE_PTR, { { 0, 0, 11, 27 } }, &TablePtr1, NULL },
    { M_TABLE_PTR, { { 380, 0, 12, 27 } }, &TablePtr2, NULL },
    { M_TABLE_PTR, { { 0, 0, 1, 0 } }, &TablePtr4, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_TEXT_IMM, { { 287, 155, ALIGN_CENTRE, 0 } }, (void *) 342, NULL },
    { M_TEXT_IMM, { { 353, 155, ALIGN_CENTRE, 0 } }, (void *) 75, NULL },
    { M_ICON_IMM, { { 60, 449, ALIGN_TOP, 0 } }, (void *) I_NTriangle, NULL },
    { M_END, { { 320, 452, ALIGN_CENTRE, 0 } }, NULL, MakeHighlightAnIcon }
};
