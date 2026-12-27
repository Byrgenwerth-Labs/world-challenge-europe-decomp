// g_mn0.c -- the menu of the sound: how loud the music, the effects and the crowd are

#include "common.h"

extern short SetExtraTime;
static short Func_Back(HOTSPOT_ITEM *HS_Ptr);
static short Func_MusicOn(HOTSPOT_ITEM *HS_Ptr);
static short Func_MusicOff(HOTSPOT_ITEM *HS_Ptr);
static short Func_SoundOn(HOTSPOT_ITEM *HS_Ptr);
static short Func_SoundOff(HOTSPOT_ITEM *HS_Ptr);
static short Func_CrowdOn(HOTSPOT_ITEM *HS_Ptr);
static short Func_CrowdOff(HOTSPOT_ITEM *HS_Ptr);
static short Func_MusicUp(HOTSPOT_ITEM *HS_Ptr);
static short Func_MusicDown(HOTSPOT_ITEM *HS_Ptr);
static short Func_SoundUp(HOTSPOT_ITEM *HS_Ptr);
static short Func_SoundDown(HOTSPOT_ITEM *HS_Ptr);
static short Func_CrowdUp(HOTSPOT_ITEM *HS_Ptr);
static short Func_CrowdDown(HOTSPOT_ITEM *HS_Ptr);
static void Func_DrawLines(short x, short y, short w, short h, short tabrow);

static short SavedMusicLevel = 1;
static short SavedSoundLevel = 1;
static short SavedCrowdLevel = 1;
static short MusicLevel;
static short SoundLevel;
static short CrowdLevel;
static short CrowdSoundOnFlag;

/*
================
Func_Back
================
*/
static short Func_Back(HOTSPOT_ITEM *HS_Ptr)
{
    MenuOption = MENU_A_MN1;
    return MENU_EXIT;
}

/*
================
Init_G_MN0

Shows how loud each of the three is, and which of its two buttons, on or off, is chosen. What is switched off shows the volume that it had before.
================
*/
void Init_G_MN0(void)
{
    if (IsItNewMenu()) {
        EmployButton(BUTTON_TRIANGLE, Func_Back);

        MusicLevel = MenuVarsForSound.VolumeMusic;
        SoundLevel = MenuVarsForSound.VolumeSfx;
        CrowdLevel = MenuVarsForSound.VolumeBell;
    }

    Var4[0] = MusicLevel;
    Var4[1] = SoundLevel;
    Var4[2] = CrowdLevel;

    if (MusicLevel > 0) {
        Var1[0] = I_SButIn1;
        Var1[1] = I_SButIn;
        Var5[0] = FCOL_White;
    } else {
        Var1[0] = I_SButIn;
        Var1[1] = I_SButIn1;
        Var5[0] = FCOL_Light_Grey;
        Var4[0] = SavedMusicLevel;
    }

    if (SoundLevel > 0) {
        Var2[0] = I_SButIn1;
        Var2[1] = I_SButIn;
        Var5[1] = FCOL_White;
    } else {
        Var2[0] = I_SButIn;
        Var2[1] = I_SButIn1;
        Var5[1] = FCOL_Light_Grey;
        Var4[1] = SavedSoundLevel;
    }

    if (CrowdLevel > 0) {
        Var3[0] = I_SButIn1;
        Var3[1] = I_SButIn;
        Var5[2] = FCOL_White;
    } else {
        Var3[0] = I_SButIn;
        Var3[1] = I_SButIn1;
        Var5[2] = FCOL_Light_Grey;
        Var4[2] = SavedCrowdLevel;
    }

    MenuVarsForSound.VolumeMusic = MusicLevel;
    MenuVarsForSound.VolumeSfx = SoundLevel;
    MenuVarsForSound.VolumeBell = CrowdLevel;
    ChangeMusicVolume();
    ChangeBellVol();
}

/*
================
Func_MusicOn

The music gets the volume that it had before it was switched off
================
*/
static short Func_MusicOn(HOTSPOT_ITEM *HS_Ptr)
{
    if (MusicLevel == 0) {
        MusicLevel = SavedMusicLevel;
    }
    return MENU_REDRAW;
}

/*
================
Func_MusicOff
================
*/
static short Func_MusicOff(HOTSPOT_ITEM *HS_Ptr)
{
    if (MusicLevel > 0) {
        SavedMusicLevel = MusicLevel;
    }
    MusicLevel = 0;
    return MENU_REDRAW;
}

/*
================
Func_SoundOn

The effects get the volume that they had before they were switched off
================
*/
static short Func_SoundOn(HOTSPOT_ITEM *HS_Ptr)
{
    if (SoundLevel == 0) {
        SoundLevel = SavedSoundLevel;
    }
    return MENU_REDRAW;
}

/*
================
Func_SoundOff
================
*/
static short Func_SoundOff(HOTSPOT_ITEM *HS_Ptr)
{
    if (SoundLevel > 0) {
        SavedSoundLevel = SoundLevel;
    }
    SoundLevel = 0;
    return MENU_REDRAW;
}

/*
================
Func_CrowdOn

The crowd gets the volume that it had before it was switched off
================
*/
static short Func_CrowdOn(HOTSPOT_ITEM *HS_Ptr)
{
    if (CrowdLevel == 0) {
        CrowdLevel = SavedCrowdLevel;
    }
    CrowdSoundOnFlag = TRUE;
    return MENU_REDRAW;
}

/*
================
Func_CrowdOff
================
*/
static short Func_CrowdOff(HOTSPOT_ITEM *HS_Ptr)
{
    if (CrowdLevel > 0) {
        SavedCrowdLevel = CrowdLevel;
    }
    CrowdLevel = 0;
    CrowdSoundOnFlag = FALSE;
    return MENU_REDRAW;
}

/*
================
Func_MusicUp

A volume goes from 1 to 3. The arrows do nothing while the music is off.
================
*/
static short Func_MusicUp(HOTSPOT_ITEM *HS_Ptr)
{
    if (MusicLevel == 0) {
        return MENU_REDRAW;
    }
    MusicLevel++;
    if (MusicLevel > 3) {
        MusicLevel = 3;
    }
    return MENU_REDRAW;
}

/*
================
Func_MusicDown
================
*/
static short Func_MusicDown(HOTSPOT_ITEM *HS_Ptr)
{
    if (MusicLevel == 0) {
        return MENU_REDRAW;
    }
    MusicLevel--;
    if (MusicLevel < 1) {
        MusicLevel = 1;
    }
    return MENU_REDRAW;
}

/*
================
Func_SoundUp
================
*/
static short Func_SoundUp(HOTSPOT_ITEM *HS_Ptr)
{
    if (SoundLevel == 0) {
        return MENU_REDRAW;
    }
    SoundLevel++;
    if (SoundLevel > 3) {
        SoundLevel = 3;
    }
    return MENU_REDRAW;
}

/*
================
Func_SoundDown
================
*/
static short Func_SoundDown(HOTSPOT_ITEM *HS_Ptr)
{
    if (SoundLevel == 0) {
        return MENU_REDRAW;
    }
    SoundLevel--;
    if (SoundLevel < 1) {
        SoundLevel = 1;
    }
    return MENU_REDRAW;
}

/*
================
Func_CrowdUp
================
*/
static short Func_CrowdUp(HOTSPOT_ITEM *HS_Ptr)
{
    if (CrowdLevel == 0) {
        return MENU_REDRAW;
    }
    CrowdLevel++;
    if (CrowdLevel > 3) {
        CrowdLevel = 3;
    }
    return MENU_REDRAW;
}

/*
================
Func_CrowdDown
================
*/
static short Func_CrowdDown(HOTSPOT_ITEM *HS_Ptr)
{
    if (CrowdLevel == 0) {
        return MENU_REDRAW;
    }
    CrowdLevel--;
    if (CrowdLevel < 1) {
        CrowdLevel = 1;
    }
    return MENU_REDRAW;
}

/*
================
Func_DrawLines

Draws a line below the buttons that switch on and off, but only when no competition is played
================
*/
static void Func_DrawLines(short x, short y, short w, short h, short tabrow)
{
    if (CompetitionFlag == COMPETITION_NONE) {
        DoColour(2, 0xFFFFFF);
        DoLine(100, 245, 400, 0);
        DoColour(2, 0xB200);
    }
}

MENU_ITEM Menu_G_MN0[] = {
    { M_INIT, { { 0, 0, 0, 0 } }, Init_G_MN0, NULL },
    { M_BACKGROUND_IMM, { { 0, 0, 0, 0 } }, (void *) B_1Panel, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 3, NULL },
    { M_TEXT_IMM, { { 320, 13, ALIGN_CENTRE, 0 } }, (void *) 937, NULL },
    { M_COMPLETE, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 3, NULL },
    { M_SPECIAL, { { 0, 0, 0, 0 } }, Func_DrawLines, NULL },
    { M_TEXT_IMM, { { 293, 115, ALIGN_RIGHT, 0 } }, (void *) 239, NULL },
    { M_TEXT_IMM, { { 293, 157, ALIGN_RIGHT, 0 } }, (void *) 938, NULL },
    { M_TEXT_IMM, { { 293, 200, ALIGN_RIGHT, 0 } }, (void *) 2484, NULL },
    { M_TEXT_IMM, { { 360, 115, ALIGN_LEFT, 0 } }, (void *) 24, NULL },
    { M_TEXT_IMM, { { 450, 115, ALIGN_LEFT, 0 } }, (void *) 25, NULL },
    { M_TEXT_IMM, { { 360, 157, ALIGN_LEFT, 0 } }, (void *) 24, NULL },
    { M_TEXT_IMM, { { 450, 157, ALIGN_LEFT, 0 } }, (void *) 25, NULL },
    { M_TEXT_IMM, { { 360, 200, ALIGN_LEFT, 0 } }, (void *) 24, NULL },
    { M_TEXT_IMM, { { 450, 200, ALIGN_LEFT, 0 } }, (void *) 25, NULL },
    { M_ICON_SPTR, { { 340, 115, ALIGN_CENTRE, 0 } }, Var1, Func_MusicOn },
    { M_ICON_SPTR, { { 430, 115, ALIGN_CENTRE, 0 } }, &Var1[1], Func_MusicOff },
    { M_ICON_SPTR, { { 340, 157, ALIGN_CENTRE, 0 } }, Var2, Func_SoundOn },
    { M_ICON_SPTR, { { 430, 157, ALIGN_CENTRE, 0 } }, &Var2[1], Func_SoundOff },
    { M_ICON_SPTR, { { 340, 200, ALIGN_CENTRE, 0 } }, Var3, Func_CrowdOn },
    { M_ICON_SPTR, { { 430, 200, ALIGN_CENTRE, 0 } }, &Var3[1], Func_CrowdOff },
    { M_ICON_IMM, { { 470, 285, ALIGN_CENTRE, 0 } }, (void *) I_SArrowL, Func_MusicDown },
    { M_ICON_IMM, { { 470, 329, ALIGN_CENTRE, 0 } }, (void *) I_SArrowL, Func_SoundDown },
    { M_ICON_IMM, { { 470, 371, ALIGN_CENTRE, 0 } }, (void *) I_SArrowL, Func_CrowdDown },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, Var5, NULL },
    { M_TEXT_IMM, { { 433, 285, ALIGN_RIGHT, 0 } }, (void *) 832, NULL },
    { M_NUMBER_SPTR, { { 513, 285, ALIGN_CENTRE, 0 } }, Var4, NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var5[1], NULL },
    { M_TEXT_IMM, { { 433, 329, ALIGN_RIGHT, 0 } }, (void *) 940, NULL },
    { M_NUMBER_SPTR, { { 510, 329, ALIGN_CENTRE, 0 } }, &Var4[1], NULL },
    { M_FONTCOLOUR_SPTR, { { 0, 0, 0, 0 } }, &Var5[2], NULL },
    { M_TEXT_IMM, { { 433, 371, ALIGN_RIGHT, 0 } }, (void *) 2485, NULL },
    { M_NUMBER_SPTR, { { 510, 371, ALIGN_CENTRE, 0 } }, &Var4[2], NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_ICON_IMM, { { 550, 285, ALIGN_CENTRE, 0 } }, (void *) I_SArrowR, Func_MusicUp },
    { M_ICON_IMM, { { 550, 329, ALIGN_CENTRE, 0 } }, (void *) I_SArrowR, Func_SoundUp },
    { M_ICON_IMM, { { 550, 371, ALIGN_CENTRE, 0 } }, (void *) I_SArrowR, Func_CrowdUp },
    { M_ICON_IMM, { { 60, 449, ALIGN_TOP, 0 } }, (void *) I_NTriangle, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_END, { { 320, 452, ALIGN_CENTRE, 0 } }, NULL, Func_NoExit }
};
