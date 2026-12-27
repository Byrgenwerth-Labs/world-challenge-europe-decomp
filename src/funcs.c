// funcs.c -- menu text for match settings, team selection and defaults for the team editor

#include "common.h"

/*
================
GetTextForLeagueSorting

The text number for the rule that separates teams level on points in the league table
================
*/
short GetTextForLeagueSorting(short SortDefine)
{
    switch (SortDefine) {
    case 0:    // goal difference
        return 1005;
    case 1:    // goals scored
        return 1006;
    case 2:    // results against each other
        return 1007;
    }

    ExitPrintf("Invlaid Number In GetTextForLeagueSorting() " __FILE__);
    return 0;
}

/*
================
GetTextForCupDrawRule

The text number for what happens if a cup match ends in a draw
================
*/
short GetTextForCupDrawRule(short RuleDefine)
{
    switch (RuleDefine) {
    case 0:    // replay
        return 1011;
    case 1:    // extra time, then a replay
        return 1012;
    case 2:    // golden goal, then penalties
        return 1013;
    case 3:    // extra time, then penalties
        return 1014;
    }

    ExitPrintf("Invlaid Number In GetTextForCupDrawRule() " __FILE__);
    return 0;
}

/*
================
GetTextForPitchType

Returns the text number for the pitch setting. Type 4 lets the game choose the pitch at random.
================
*/
short GetTextForPitchType(short Type)
{
    switch (Type) {
    case 0:
        return 157;
    case 1:
        return 158;
    case 2:
        return 159;
    case 3:
        return 160;
    case 4:
        return 161;
    }

    ExitPrintf("Invlaid Number In GetTextForPitchType() " __FILE__);
    return 0;
}

/*
================
GetTextForDurationType

The text number for the chosen length of each half
================
*/
short GetTextForDurationType(short Type)
{
    switch (Type) {
    case 0:
        return 636;
    case 1:
        return 637;
    case 2:
        return 638;
    case 3:
        return 639;
    }

    ExitPrintf("Invlaid Type In GetTextForDurationType() " __FILE__);
    return 0;
}

/*
================
GetTextForSpeedType

The text number for the selected game speed
================
*/
short GetTextForSpeedType(short Type)
{
    if (Type == 0) {
        return 28;
    }
    if (Type == 1) {
        return 531;
    }
    if (Type == 2) {
        return 932;
    }

    ExitPrintf("Invlaid Type In GetTextForSpeedType() " __FILE__);
    return 0;
}

/*
================
GetTextForWindType

Returns the text number for the wind strength. Type 0 means no wind.
================
*/
short GetTextForWindType(short Type)
{
    if (Type == 0) {
        return 25;
    }
    if (Type == 1) {
        return 70;
    }
    if (Type == 2) {
        return 531;
    }
    if (Type == 3) {
        return 72;
    }

    ExitPrintf("Invalid Type In GetTextForWindType() " __FILE__);
    return 0;
}

/*
================
GetTextForSubsType

Returns the text number for the substitute limit. Type is the limit itself, either 3 or 5.
================
*/
short GetTextForSubsType(short Type)
{
    if (Type == 3) {
        return 921;
    }
    if (Type == 5) {
        return 922;
    }

    ExitPrintf("Invalid Type In GetTextForSubsType() " __FILE__);
    return 0;
}

/*
================
GetTextForExtraTimeType

The text number for the extra time rule that applies when the scores are level
================
*/
short GetTextForExtraTimeType(short Type)
{
    if (Type == 0) {
        return 1;
    }
    if (Type == 1) {
        return 655;
    }
    if (Type == 2) {
        return 923;
    }

    ExitPrintf("Invalid Type In GetTextForExtraTimeType() " __FILE__);
    return 0;
}

/*
================
GetTextForDrawType

The text number for the chosen draw rule. Type 1 calls for a replay.
================
*/
short GetTextForDrawType(short Type)
{
    if (Type == 0) {
        return 165;
    } else if (Type == 1) {
        return 1011;
    }

    ExitPrintf("Invalid Type In GetTextForDrawType() " __FILE__);
    return 0;
}

/*
================
GetTextForOnOffOptions

The text number for off when Type is 0 and on when it is 1
================
*/
short GetTextForOnOffOptions(short Type)
{
    if (Type == 0) {
        return 25;
    } else if (Type == 1) {
        return 24;
    }

    ExitPrintf("Invalid Type In GetTextForOnOffType() " __FILE__);
    return 0;
}

/*
================
AlphaSortTeams

Sorts the team numbers in place by name. When DesignTeams is set, the numbers are indices into DesignerTeamTable.
================
*/
void AlphaSortTeams(short *team_list, short num_teams, short DesignTeams)
{
    short i;
    short j;
    short temp;    // our name
    char name[2][50];

    for (i = 0; i < num_teams - 1; i++) {
        for (j = i + 1; j < num_teams; j++) {
            if (DesignTeams == 0) {
                sprintf(name[0], "%s", TeamNameTable[team_list[i]].Name);
                sprintf(name[1], "%s", TeamNameTable[team_list[j]].Name);
            } else {
                sprintf(name[0], "%s", DesignerTeamTable[team_list[i]].Name);
                sprintf(name[1], "%s", DesignerTeamTable[team_list[j]].Name);
            }

            if (strcmp(name[0], name[1]) > 0) {
                temp = team_list[i];
                team_list[i] = team_list[j];
                team_list[j] = temp;
            }
        }
    }
}

/*
================
CheckTeamHasBeenEdited

Returns true if the team and all 16 players have names. Only a single space counts as blank.
Team must be an editor slot from 0 to 31.
================
*/
bool CheckTeamHasBeenEdited(short Team)
{
    short flag;
    short i;

    if (Team >= 217) {
        printf("To many designer teams for array M_MN31");
    }

    flag = 0;
    for (i = 0; i < 16; i++) {
        if (strcmp(DesignerTeamTable[Team].Player[i].Name, " ") == 0) {
            flag = 1;
        } else if (strcmp(DesignerTeamTable[Team].Name, " ") == 0) {
            flag = 1;
        }
    }

    return !flag;
}

/*
================
DelayScreenDraw

Keeps the current screen on display for the requested number of frames
================
*/
void DelayScreenDraw(short Frames)
{
    short i;

    for (i = 0; i < Frames; i++) {
        M_VSync();
    }
}
