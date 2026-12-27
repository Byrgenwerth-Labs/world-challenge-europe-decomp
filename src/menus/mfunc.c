// mfunc.c -- what all menus share: variables that their tables point to, buttons without a meaning of their own, and the texts by number

#include "common.h"

MENU_ITEM EmptyTable[] = { { M_END, { { 0, 0, 0, 0 } }, NULL, NULL } };
char AllowableCharacters[92] =
        "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ1234567890!\234$%^&*()=+[{]};:'@#~,<.>/?- ";

// what the tables of the menus point to: each menu gives them its own meaning when it starts
short Var1[50];
short Var2[32];
short Var3[32];
short Var4[32];
short Var5[32];
short Var6[32];
short Var7[32];
short Var8[32];
short Var9[32];
short Var10[32];
short Var11[32];
short Var12[32];
short Var13[32];
short Var14[32];
short Var15[32];
short Var16[32];
short Var17[32];
short Var18[32];
short Var19[32];
short Var20[32];
short Var21[32];
short Var22[32];
short Var23[32];
short Var24[32];
short Var25[32];
short Var26[32];
short Var27[32];
short Var28[32];
long LVar1[32];
long LVar2[32];
long LVar3[32];
short *PVar1[32];
short *PVar2[32];
short *PVar3[32];
char *PCVar1[32];
char *PCVar2[32];
char *PCVar3[32];
char *PCVar4[32];
char *PCVar5[32];
char *PCVar6[32];

// the tables of the menus' M_TABLE_PTR items
MENU_ITEM *TablePtr1;
MENU_ITEM *TablePtr2;
MENU_ITEM *TablePtr3;
MENU_ITEM *TablePtr4;
MENU_ITEM *TablePtr5;
MENU_ITEM *TablePtr6;
MENU_ITEM *TablePtr7;
MENU_ITEM *TablePtr8;

/*
================
Func_Exit
================
*/
short Func_Exit(HOTSPOT_ITEM *HS_Ptr)
{
    return MENU_EXIT;
}

/*
================
Func_NoExit
================
*/
short Func_NoExit(HOTSPOT_ITEM *HS_Ptr)
{
    return MENU_NOEXIT;
}

/*
================
Func_Redraw
================
*/
short Func_Redraw(HOTSPOT_ITEM *HS_Ptr)
{
    return MENU_REDRAW;
}

/*
================
GetTextAddr

A text of the current language. One that is missing is replaced by its number, in a buffer that the next call overwrites. A negative number is
an empty text.
================
*/
byte *GetTextAddr(short TextNum)
{
    static char String[16];

    if (TextNum >= 0) {
        if (!EngTextList[TextNum] || *EngTextList[TextNum] == '\0' || *EngTextList[TextNum] == 156) {    // 156: a pound sign
            sprintf(String, "MISSING TEXT!!:%d", TextNum);
            return String;
        }
        return EngTextList[TextNum];
    }
    String[0] = '\0';
    return String;
}
