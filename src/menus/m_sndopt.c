// m_sndopt.c -- the sound options: how loud the effects, the music and the bell are

#include "common.h"

static short Func_Quit(HOTSPOT_ITEM *HS_Ptr);
static short Func_Cancle(HOTSPOT_ITEM *HS_Ptr);
static short Func_SfxVol(HOTSPOT_ITEM *HS_Ptr);
static short Func_MusicVol(HOTSPOT_ITEM *HS_Ptr);
static short Func_BellVol(HOTSPOT_ITEM *HS_Ptr);

MenuVarsForSoundT KeepMenuVarsForSound;    // the settings when the menu was opened, for Func_Cancle

/*
================
SetMenu

The texts for the three settings
================
*/
void SetMenu(void)
{
    short i;
    short items[3];

    items[0] = MenuVarsForSound.VolumeSfx;
    items[1] = MenuVarsForSound.VolumeMusic;
    items[2] = MenuVarsForSound.VolumeBell;

    for (i = 0; i < 3; i++) {
        switch (items[i]) {
        case 0:
            Var1[i] = 529;
            break;
        case 1:
            Var1[i] = 532;
            break;
        case 2:
            Var1[i] = 531;
            break;
        case 3:
            Var1[i] = 530;
            break;
        }
    }
}

/*
================
Func_Quit

Goes back to the main menu with the new settings
================
*/
static short Func_Quit(HOTSPOT_ITEM *HS_Ptr)
{
    MenuOption = MENU_A_MN1;
    MenuCameFrom = MENU_M_SNDOPT;
    return MENU_EXIT;
}

/*
================
Func_Cancle

Goes back to the main menu with the settings from before
================
*/
static short Func_Cancle(HOTSPOT_ITEM *HS_Ptr)
{
    MenuOption = MENU_A_MN1;
    MenuCameFrom = MENU_M_SNDOPT;

    MenuVarsForSound.VolumeSfx = KeepMenuVarsForSound.VolumeSfx;
    MenuVarsForSound.VolumeMusic = KeepMenuVarsForSound.VolumeMusic;
    MenuVarsForSound.VolumeBell = KeepMenuVarsForSound.VolumeBell;

    ChangeMusicVolume();

    return MENU_EXIT;
}

/*
================
Init_M_SndOpt
================
*/
void Init_M_SndOpt(void)
{
    if (IsItNewMenu()) {
        EmployButton(BUTTON_TRIANGLE, Func_Cancle);
        EmployButton(BUTTON_CIRCLE, Func_Quit);
        SetMenu();
        KeepMenuVarsForSound.VolumeSfx = MenuVarsForSound.VolumeSfx;
        KeepMenuVarsForSound.VolumeMusic = MenuVarsForSound.VolumeMusic;
        KeepMenuVarsForSound.VolumeBell = MenuVarsForSound.VolumeBell;
    }
}

/*
================
Func_SfxVol

The next of the four levels for the effects; after the last comes the first
================
*/
static short Func_SfxVol(HOTSPOT_ITEM *HS_Ptr)
{
    MenuVarsForSound.VolumeSfx++;
    MenuVarsForSound.VolumeSfx %= 4;

    SetMenu();

    return MENU_REDRAW;
}

/*
================
Func_MusicVol

The next of the four levels for the music, which changes at once
================
*/
static short Func_MusicVol(HOTSPOT_ITEM *HS_Ptr)
{
    MenuVarsForSound.VolumeMusic++;
    MenuVarsForSound.VolumeMusic %= 4;

    ChangeMusicVolume();
    SetMenu();

    return MENU_REDRAW;
}

/*
================
Func_BellVol

The next of the four levels for the bell, which changes at once
================
*/
static short Func_BellVol(HOTSPOT_ITEM *HS_Ptr)
{
    MenuVarsForSound.VolumeBell++;
    MenuVarsForSound.VolumeBell %= 4;

    ChangeBellVol();
    SetMenu();

    return MENU_REDRAW;
}

MENU_ITEM Menu_M_SndOpt[] = {
    { M_INIT, { { 0, 0, 0, 0 } }, Init_M_SndOpt, NULL },
    { M_BACKGROUND_IMM, { { 0, 0, 0, 0 } }, (void *) B_3LONG, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 3, NULL },
    { M_TEXT_IMM, { { 320, 13, ALIGN_TOPLEFT, 0 } }, (void *) 1658, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_COMPLETE, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_TEXT_IMM, { { 180, 176, ALIGN_TOPLEFT, 0 } }, (void *) 831, NULL },
    { M_HOTSPOT, { { 138, 167, 192, 32 } }, (void *) -1, Func_SfxVol },
    { M_TEXT_IMM, { { 180, 235, ALIGN_TOPLEFT, 0 } }, (void *) 832, NULL },
    { M_HOTSPOT, { { 138, 226, 192, 32 } }, (void *) -1, Func_MusicVol },
    { M_TEXT_IMM, { { 180, 294, ALIGN_TOPLEFT, 0 } }, (void *) 1659, NULL },
    { M_HOTSPOT, { { 138, 285, 192, 32 } }, (void *) -1, Func_BellVol },
    { M_TEXT_SPTR, { { 424, 176, ALIGN_TOPLEFT, 0 } }, Var1, NULL },
    { M_TEXT_SPTR, { { 424, 235, ALIGN_TOPLEFT, 0 } }, &Var1[1], NULL },
    { M_TEXT_SPTR, { { 424, 294, ALIGN_TOPLEFT, 0 } }, &Var1[2], NULL },
    { M_TEXT_IMM, { { 538, 466, ALIGN_BOTTOMRIGHT, 0 } }, (void *) 75, NULL },
    { M_TEXT_IMM, { { 106, 466, ALIGN_BOTTOMLEFT, 0 } }, (void *) 345, NULL },
    { M_END, { { 320, 452, ALIGN_CENTRE, 0 } }, NULL, Func_NoExit }
};
