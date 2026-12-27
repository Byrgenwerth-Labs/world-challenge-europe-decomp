// gameinfo.c -- what the menus tell a match, and what the match tells them

#include "common.h"

KO_StatsT KO_Stats[2];
static EnterGameInfoT EnterGameInfo;
static ExitGameInfoT ExitGameInfo;

/*
================
RunAMatch

The match finds its input by itself with GetEnterInfo(), so In isn't used
================
*/
ExitGameInfoT *RunAMatch(EnterGameInfoT *In)
{
    ExitGameInfoT *Out;

    Out = &ExitGameInfo;
    KO_PlayAMatch();
    return Out;
}

/*
================
GetEnterInfo
================
*/
EnterGameInfoT *GetEnterInfo(void)
{
    return &EnterGameInfo;
}

/*
================
GetExitInfo
================
*/
ExitGameInfoT *GetExitInfo(void)
{
    return &ExitGameInfo;
}

/*
================
CreateEnterInfo

All bits are set, so what a caller forgets has a value that is easy to see
================
*/
EnterGameInfoT *CreateEnterInfo(void)
{
    EnterGameInfoT *Info;

    Info = &EnterGameInfo;
    memset(Info, 0xFF, sizeof(*Info));
    return Info;
}

/*
================
DebugExitInfo

Does nothing in this build
================
*/
void DebugExitInfo(ExitGameInfoT *e)
{
}
