// m_mn0.c -- a menu with three empty boxes and one button that leads back

#include "common.h"

static void DoShadedBox(short x, short y, short w, short h, short tabrows);
static short Func_Done(HOTSPOT_ITEM *HS_Ptr);

/*
================
Init_M_MN0
================
*/
void Init_M_MN0(void)
{
    IsItNewMenu();
}

/*
================
DoShadedBox

A frame with a transparent filling. The menu's items call it with their place and size.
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
================
*/
static short Func_Done(HOTSPOT_ITEM *HS_Ptr)
{
    MenuOption = MENU_A_MN1;
    return MENU_EXIT;
}

MENU_ITEM Menu_M_MN0[] = {
    { M_INIT, { { 0, 0, 0, 0 } }, Init_M_MN0, NULL },
    { M_BACKGROUND_IMM, { { 0, 0, 0, 0 } }, (void *) B_UKLogo, NULL },
    { M_COMPLETE, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_SPECIAL, { { 90, 80, 460, 50 } }, DoShadedBox, NULL },
    { M_SPECIAL, { { 90, 150, 460, 50 } }, DoShadedBox, NULL },
    { M_SPECIAL, { { 90, 220, 460, 50 } }, DoShadedBox, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { EXMTP_BUTTON_IMM, { { 0, 440, 640, 30 } }, (void *) 2497, Func_Done },
    { M_END, { { 320, 452, ALIGN_CENTRE, 0 } }, NULL, Func_NoExit }
};
