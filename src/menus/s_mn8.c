// s_mn8.c -- the options of a friendly match: wind, length, extra time, substitutions, and which rules the referee applies

#include "common.h"

extern short DrawRule;
extern short SetExtraTime;
static short GameSpeedUp(void);
static short GameSpeedDown(void);
static short WindOff(HOTSPOT_ITEM *HS_Ptr);
static short LengthDown(HOTSPOT_ITEM *HS_Ptr);
static short SubsFive(void);
static short SubsThree(void);
static short ExtraTimeNo(void);
static short ExtraTimeYes(void);
static short DrawRulePenalties(void);
static short DrawRuleReplay(void);
static short ProffesionalFoulYes(void);
static short ProffesionalFoulNo(void);
static short PushingYes(void);
static short PushingNo(void);
static short BackPassYes(void);
static short BackPassNo(void);
static short OffsideYes(void);
static short OffsideNo(void);
static short Func_PlayDirection(HOTSPOT_ITEM *HS_Ptr);
static short Func_SpunkyDrawRule(HOTSPOT_ITEM *HS_Ptr);
static short WindUp(HOTSPOT_ITEM *HS_Ptr);
static short LengthUp(HOTSPOT_ITEM *HS_Ptr);
static short Func_Back(HOTSPOT_ITEM *HS_Ptr);
static short Func_ClickLeft(HOTSPOT_ITEM *HS_Ptr);
static short Func_ClickRight(HOTSPOT_ITEM *HS_Ptr);

static short SpunkyDrawRule = 1;    // 0 extra time and penalties, 1 none; the third line of the options at the top

/*
================
Init_S_MN8

Fills the menu with the options as they are set. Var4[] is the left button of each line of the table and Var6[] the
right one, and the one that counts has the picture I_SButIn1.
================
*/
void Init_S_MN8(void)
{
    short i;
    static char String[32][70];
    static char String1[70];
    static char String2[70];
    short OptionTitle[6] = { 641, 73, 644, 645, 646, 647 };

    if (IsItNewMenu()) {
        EmployButton(BUTTON_TRIANGLE, Func_Back);
    }

    GetEnterInfo();

    if (CompetitionFlag == COMPETITION_LEAGUE) {
        Var5[0] = 1028;
    } else if (CompetitionFlag == COMPETITION_WORLDCUP) {
        Var5[0] = 1029;
    } else if (CompetitionFlag == COMPETITION_QUALIFIER) {
        Var5[0] = 1030;
    } else if (CompetitionFlag == COMPETITION_PRACTICE) {
        Var5[0] = 355;
    } else {
        Var5[0] = 1204;
    }

    switch (SpunkyDrawRule) {
    case 0:
        Var3[29] = 165;
        break;
    case 1:
        Var3[29] = 2480;
        break;
    default:
        ExitPrintf("Your spunk is no good s_mn8.c");
        break;
    }

    for (i = 0; i < 6; i++) {
        Var2[i] = OptionTitle[i];
    }

    for (i = 0; i < 6; i++) {
        Var20[i] = 0;
    }

    Var3[30] = GetTextForWindType(WindOption);
    Var3[31] = GetTextForDurationType(HalfLength);

    Var3[0] = 1;
    Var3[1] = 934;

    Var3[2] = 25;
    Var3[3] = 25;
    Var3[4] = 25;
    Var3[5] = 25;

    Var7[0] = 655;
    Var7[1] = 935;

    Var7[2] = 24;
    Var7[3] = 24;
    Var7[4] = 24;
    Var7[5] = 24;

    if (SetExtraTime == 0) {
        Var4[0] = I_SButIn1;
    } else {
        Var4[0] = I_SButIn;
    }

    if (SubsAllowed == 3) {
        Var4[1] = I_SButIn1;
    } else {
        Var4[1] = I_SButIn;
    }

    if (Proffesional == 0) {
        Var4[2] = I_SButIn1;
    } else {
        Var4[2] = I_SButIn;
    }

    if (Pushing == 0) {
        Var4[3] = I_SButIn1;
    } else {
        Var4[3] = I_SButIn;
    }

    if (Backpass == 0) {
        Var4[4] = I_SButIn1;
    } else {
        Var4[4] = I_SButIn;
    }

    if (Offside == 0) {
        Var4[5] = I_SButIn1;
    } else {
        Var4[5] = I_SButIn;
    }

    Var6[29] = I_SButIn;
    Var6[30] = I_SButIn;
    Var6[31] = I_SButIn;

    if (SetExtraTime == 1) {
        Var6[0] = I_SButIn1;
    } else {
        Var6[0] = I_SButIn;
    }

    if (SubsAllowed == 5) {
        Var6[1] = I_SButIn1;
    } else {
        Var6[1] = I_SButIn;
    }

    if (Proffesional == 1) {
        Var6[2] = I_SButIn1;
    } else {
        Var6[2] = I_SButIn;
    }

    if (Pushing == 1) {
        Var6[3] = I_SButIn1;
    } else {
        Var6[3] = I_SButIn;
    }

    if (Backpass == 1) {
        Var6[4] = I_SButIn1;
    } else {
        Var6[4] = I_SButIn;
    }

    if (Offside == 1) {
        Var6[5] = I_SButIn1;
    } else {
        Var6[5] = I_SButIn;
    }
}

/*
================
Func_SpunkyDrawRule

Switches extra time on or off. The same setting stands in the table below.
================
*/
static short Func_SpunkyDrawRule(HOTSPOT_ITEM *HS_Ptr)
{
    SpunkyDrawRule++;
    if (SpunkyDrawRule > 1) {
        SpunkyDrawRule = 0;
    }
    if (SpunkyDrawRule == 0) {
        SetExtraTime = 1;
    } else {
        SetExtraTime = 0;
    }
    return MENU_REDRAW;
}

/*
================
GameSpeedUp

The next speed of the game; after the last comes the first
================
*/
static short GameSpeedUp(void)
{
    KOSpeed++;
    if (KOSpeed > 2) {
        KOSpeed = 0;
    }
    return MENU_REDRAW;
}

/*
================
GameSpeedDown

The speed before; before the first comes the last
================
*/
static short GameSpeedDown(void)
{
    KOSpeed--;
    if (KOSpeed < 0) {
        KOSpeed = 2;
    }
    return MENU_REDRAW;
}

/*
================
WindUp

The next strength of the wind; after the last there is none
================
*/
static short WindUp(HOTSPOT_ITEM *HS_Ptr)
{
    WindOption++;
    if (WindOption > 3) {
        WindOption = 0;
    }
    return MENU_REDRAW;
}

/*
================
WindOff
================
*/
static short WindOff(HOTSPOT_ITEM *HS_Ptr)
{
    WindOption = 0;
    return MENU_REDRAW;
}

/*
================
LengthUp

The next length of a half; after the longest comes the shortest
================
*/
static short LengthUp(HOTSPOT_ITEM *HS_Ptr)
{
    HalfLength++;
    if (HalfLength > 3) {
        HalfLength = 0;
    }
    return MENU_REDRAW;
}

/*
================
LengthDown

The length before; before the shortest comes the longest
================
*/
static short LengthDown(HOTSPOT_ITEM *HS_Ptr)
{
    HalfLength--;
    if (HalfLength < 0) {
        HalfLength = 3;
    }
    return MENU_REDRAW;
}

/*
================
SubsFive
================
*/
static short SubsFive(void)
{
    SubsAllowed = 5;
    return MENU_REDRAW;
}

/*
================
SubsThree
================
*/
static short SubsThree(void)
{
    SubsAllowed = 3;
    return MENU_REDRAW;
}

/*
================
ExtraTimeNo
================
*/
static short ExtraTimeNo(void)
{
    SetExtraTime = 0;
    SpunkyDrawRule = 1;
    return MENU_REDRAW;
}

/*
================
ExtraTimeYes
================
*/
static short ExtraTimeYes(void)
{
    SetExtraTime = 1;
    if (SpunkyDrawRule == 1) {
        SpunkyDrawRule = 0;
    }
    return MENU_REDRAW;
}

/*
================
DrawRulePenalties
================
*/
static short DrawRulePenalties(void)
{
    DrawRule = 0;
    return MENU_REDRAW;
}

/*
================
DrawRuleReplay
================
*/
static short DrawRuleReplay(void)
{
    DrawRule = 1;
    return MENU_REDRAW;
}

/*
================
ProffesionalFoulYes
================
*/
static short ProffesionalFoulYes(void)
{
    Proffesional = 1;
    return MENU_REDRAW;
}

/*
================
ProffesionalFoulNo
================
*/
static short ProffesionalFoulNo(void)
{
    Proffesional = 0;
    return MENU_REDRAW;
}

/*
================
PushingYes
================
*/
static short PushingYes(void)
{
    Pushing = 1;
    return MENU_REDRAW;
}

/*
================
PushingNo
================
*/
static short PushingNo(void)
{
    Pushing = 0;
    return MENU_REDRAW;
}

/*
================
BackPassYes
================
*/
static short BackPassYes(void)
{
    Backpass = 1;
    return MENU_REDRAW;
}

/*
================
BackPassNo
================
*/
static short BackPassNo(void)
{
    Backpass = 0;
    return MENU_REDRAW;
}

/*
================
OffsideYes
================
*/
static short OffsideYes(void)
{
    Offside = 1;
    return MENU_REDRAW;
}

/*
================
OffsideNo
================
*/
static short OffsideNo(void)
{
    Offside = 0;
    return MENU_REDRAW;
}

/*
================
Func_Back

Sets the match up once more, now with these options, and goes back to the menu in front of a match. Penalties are only
played after extra time.
================
*/
static short Func_Back(HOTSPOT_ITEM *HS_Ptr)
{
    ExtraTime = SetExtraTime;
    Penalties = SetExtraTime;
    SetupKickOff(KOTeam[0], KOTeam[1]);
    MenuOption = MENU_A_MN3;
    return MENU_EXIT;
}

/*
================
Func_PlayDirection
================
*/
static short Func_PlayDirection(HOTSPOT_ITEM *HS_Ptr)
{
    if (PlayDirection == 1) {
        PlayDirection = 0;
    } else {
        PlayDirection = 1;
    }
    return MENU_REDRAW;
}

/*
================
Func_ClickLeft

The left button in a line of the table, which says no (three for the substitutions)
================
*/
static short Func_ClickLeft(HOTSPOT_ITEM *HS_Ptr)
{
    switch (HS_Ptr->HS_TabRowNum) {
    case 0:
        return ExtraTimeNo();
    case 1:
        return SubsThree();
    case 2:
        return ProffesionalFoulNo();
    case 3:
        return PushingNo();
    case 4:
        return BackPassNo();
    case 5:
        return OffsideNo();
    }
    ExitPrintf("Options Table Down Not Working S_MN8");
    return MENU_REDRAW;
}

/*
================
Func_ClickRight

The right button in a line of the table, which says yes (five for the substitutions)
================
*/
static short Func_ClickRight(HOTSPOT_ITEM *HS_Ptr)
{
    switch (HS_Ptr->HS_TabRowNum) {
    case 0:
        return ExtraTimeYes();
    case 1:
        return SubsFive();
    case 2:
        return ProffesionalFoulYes();
    case 3:
        return PushingYes();
    case 4:
        return BackPassYes();
    case 5:
        return OffsideYes();
    }
    ExitPrintf("Options Table Up Not Working S_MN8");
    return MENU_REDRAW;
}

static MENU_ITEM Menu_Tab1[] = {
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_TEXT_SPTR, { { -20, 4, ALIGN_TOPLEFT, 2 } }, Var2, NULL },
    { M_TEXT_SPTR, { { 265, 4, ALIGN_TOPLEFT, 2 } }, Var3, NULL },
    { M_TEXT_SPTR, { { 407, 4, ALIGN_TOPLEFT, 2 } }, Var7, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_ICON_SPTR, { { 235, 0, ALIGN_TOPLEFT, 2 } }, Var4, Func_ClickLeft },
    { M_ICON_SPTR, { { 377, 0, ALIGN_TOPLEFT, 2 } }, Var6, Func_ClickRight },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

MENU_ITEM Menu_S_MN8[] = {
    { M_INIT, { { 0, 0, 0, 0 } }, Init_S_MN8, NULL },
    { M_BACKGROUND_IMM, { { 0, 0, 0, 0 } }, (void *) B_1Panel, NULL },
    { M_COMPLETE, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_TEXT_IMM, { { 80, 97, ALIGN_TOPLEFT, 0 } }, (void *) 68, NULL },
    { M_TEXT_IMM, { { 80, 129, ALIGN_TOPLEFT, 0 } }, (void *) 640, NULL },
    { M_TEXT_IMM, { { 80, 161, ALIGN_TOPLEFT, 0 } }, (void *) 1010, NULL },
    { M_TEXT_SPTR, { { 365, 97, ALIGN_TOPLEFT, 2 } }, &Var3[30], NULL },
    { M_TEXT_SPTR, { { 365, 129, ALIGN_TOPLEFT, 2 } }, &Var3[31], NULL },
    { M_TEXT_SPTR, { { 365, 161, ALIGN_TOPLEFT, 2 } }, &Var3[29], NULL },
    { M_ICON_SPTR, { { 335, 93, ALIGN_TOPLEFT, 2 } }, &Var6[30], WindUp },
    { M_ICON_SPTR, { { 335, 125, ALIGN_TOPLEFT, 2 } }, &Var6[31], LengthUp },
    { M_ICON_SPTR, { { 335, 157, ALIGN_TOPLEFT, 2 } }, &Var6[29], Func_SpunkyDrawRule },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 3, NULL },
    { M_TEXT_SPTR, { { 320, 13, ALIGN_CENTRE, 0 } }, Var5, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_TABLE, { { 100, 189, 6, 32 } }, Menu_Tab1, NULL },
    { M_ICON_IMM, { { 60, 449, ALIGN_TOP, 0 } }, (void *) I_NTriangle, NULL },
    { M_END, { { 400, 566, ALIGN_CENTRE, 0 } }, NULL, Func_NoExit }
};
