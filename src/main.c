// main.c -- where the program starts

#include "common.h"

short JustStartedProgramFlag = 1;
short Language;
short Main_Lang;

/*
================
main
================
*/
int main(void)
{
    WhichPortInMenuA_MN3 = 0;
    JustStartedProgramFlag = 1;
    FirstInitMachine();
    Main_Lang = 0;
    Language = 0;
    InitText();
    EXMenuEntry();
    printf("Goodbye from Sven Challenge.\n");
    return 0;
}
