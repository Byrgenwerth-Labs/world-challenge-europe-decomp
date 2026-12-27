// a_mn4.c -- the menu in front of a match: each team's tactic, ball control, goalkeeper and squad. The teams' data is copied here as well

#include "common.h"

extern short PitchType;
extern short DrawRule;
static short Func_BallControl1L(HOTSPOT_ITEM *HS_Ptr);
static short Func_BallControl2L(HOTSPOT_ITEM *HS_Ptr);
static short Func_KeeperSkill1L(HOTSPOT_ITEM *HS_Ptr);
static short Func_KeeperSkill2L(HOTSPOT_ITEM *HS_Ptr);
static short Func_P1_TacticL(HOTSPOT_ITEM *HS_Ptr);
static short Func_P2_TacticL(HOTSPOT_ITEM *HS_Ptr);
static short Func_BallControl1R(HOTSPOT_ITEM *HS_Ptr);
static short Func_BallControl2R(HOTSPOT_ITEM *HS_Ptr);
static short Func_KeeperSkill1R(HOTSPOT_ITEM *HS_Ptr);
static short Func_KeeperSkill2R(HOTSPOT_ITEM *HS_Ptr);
static short Func_P1_TacticR(HOTSPOT_ITEM *HS_Ptr);
static short Func_P2_TacticR(HOTSPOT_ITEM *HS_Ptr);
static short Func_Select_SquadA(HOTSPOT_ITEM *HS_Ptr);
static short Func_Select_SquadB(HOTSPOT_ITEM *HS_Ptr);
static short Func_TwoPlayer(HOTSPOT_ITEM *HS_Ptr);
static short Func_Done(HOTSPOT_ITEM *HS_Ptr);
void Func_DrawLines(short x, short y, short w, short h, short tabrow);

/*
================
Func_BallControl1R

The next of the three ways of ball control for the first team
================
*/
static short Func_BallControl1R(HOTSPOT_ITEM *HS_Ptr)
{
    long Btns;    // BUG: read without being initialised

    if (Btns & 1) {
        BallControl[0]++;
        if (BallControl[0] >= 3) {
            BallControl[0] = 0;
        }
    } else {
        BallControl[0]--;
        if (BallControl[0] < 0) {
            BallControl[0] = 2;
        }
    }
    return MENU_REDRAW;
}

/*
================
Func_BallControl1L

The one before. No table uses this function.
================
*/
static short Func_BallControl1L(HOTSPOT_ITEM *HS_Ptr)
{
    long Btns;    // BUG: read without being initialised

    if (Btns & 1) {
        BallControl[0]--;
        if (BallControl[0] < 0) {
            BallControl[0] = 2;
        }
    } else {
        BallControl[0]++;
        if (BallControl[0] >= 3) {
            BallControl[0] = 0;
        }
    }
    return MENU_REDRAW;
}

/*
================
Func_BallControl2R

The next of the three ways of ball control for the second team
================
*/
static short Func_BallControl2R(HOTSPOT_ITEM *HS_Ptr)
{
    long Btns;    // BUG: read without being initialised

    if (Btns & 1) {
        BallControl[1]++;
        if (BallControl[1] >= 3) {
            BallControl[1] = 0;
        }
    } else {
        BallControl[1]--;
        if (BallControl[1] < 0) {
            BallControl[1] = 2;
        }
    }
    return MENU_REDRAW;
}

/*
================
Func_BallControl2L

The one before. No table uses this function.
================
*/
static short Func_BallControl2L(HOTSPOT_ITEM *HS_Ptr)
{
    long Btns;    // BUG: read without being initialised

    if (Btns & 1) {
        BallControl[1]--;
        if (BallControl[1] < 0) {
            BallControl[1] = 2;
        }
    } else {
        BallControl[1]++;
        if (BallControl[1] >= 3) {
            BallControl[1] = 0;
        }
    }
    return MENU_REDRAW;
}

/*
================
Func_KeeperSkill1R

The next of the four levels of the goalkeeper of the first team
================
*/
static short Func_KeeperSkill1R(HOTSPOT_ITEM *HS_Ptr)
{
    KeeperSkill[0]++;

    if (KeeperSkill[0] >= 4) {
        KeeperSkill[0] = 0;
    }

    return MENU_REDRAW;
}

/*
================
Func_KeeperSkill1L

The level before. No table uses this function.
================
*/
static short Func_KeeperSkill1L(HOTSPOT_ITEM *HS_Ptr)
{
    long Btns;    // BUG: read without being initialised

    if (Btns & 1) {
        KeeperSkill[1]--;    // BUG: it means KeeperSkill[0]
        if (KeeperSkill[1] < 0) {
            KeeperSkill[1] = 3;
        }
    } else {
        KeeperSkill[1]++;
        if (KeeperSkill[1] >= 4) {
            KeeperSkill[1] = 0;
        }
    }
    return MENU_REDRAW;
}

/*
================
Func_KeeperSkill2R

The next of the four levels of the goalkeeper of the second team
================
*/
static short Func_KeeperSkill2R(HOTSPOT_ITEM *HS_Ptr)
{
    KeeperSkill[1]++;

    if (KeeperSkill[1] >= 4) {
        KeeperSkill[1] = 0;
    }

    return MENU_REDRAW;
}

/*
================
Func_KeeperSkill2L

The level before. No table uses this function.
================
*/
static short Func_KeeperSkill2L(HOTSPOT_ITEM *HS_Ptr)
{
    long Btns;    // BUG: read without being initialised

    if (Btns & 1) {
        KeeperSkill[1]++;
        if (KeeperSkill[1] >= 4) {
            KeeperSkill[1] = 0;
        }
    } else {
        KeeperSkill[1]--;
        if (KeeperSkill[1] < 0) {
            KeeperSkill[1] = 3;
        }
    }
    return MENU_REDRAW;
}

/*
================
Func_P1_TacticR

The next of the six tactics for the first team, if a person controls it. In a league and a cup the team keeps its tactic for the next match.
================
*/
static short Func_P1_TacticR(HOTSPOT_ITEM *HS_Ptr)
{
    long Btns;    // BUG: read without being initialised
    short TeamId;    // our name

    if (TeamsCanControl[0] == 1) {
        if (Btns & 1) {
            Tactic[0]++;
            if (Tactic[0] >= 6) {
                Tactic[0] = 0;
            }
        } else {
            Tactic[0]--;
            if (Tactic[0] < 0) {
                Tactic[0] = 5;
            }
        }
        if (CompetitionFlag == COMPETITION_LEAGUE) {
            if (LeagueDesigner.TeamInfo[HomeKO].Control == 1) {
                LeagueDesigner.TeamInfo[HomeKO].Tactic = Tactic[0];
            } else {
                Tactic[0] = LeagueDesigner.TeamInfo[HomeKO].Tactic;
            }
        } else if (CompetitionFlag == COMPETITION_CUP) {
            TeamId = GetTeamId_Cup(&CupDesigner, KOTeam[0]);
            if (CupDesigner.TeamInfo[TeamId].Control == 1) {
                CupDesigner.TeamInfo[TeamId].Tactic = Tactic[0];
            } else {
                Tactic[0] = CupDesigner.TeamInfo[TeamId].Tactic;
            }
        }
    }

    SelectTactic = Tactic[0];

    return MENU_REDRAW;
}

/*
================
Func_P1_TacticL

The tactic before
================
*/
static short Func_P1_TacticL(HOTSPOT_ITEM *HS_Ptr)
{
    long Btns;    // BUG: read without being initialised
    short TeamId;    // our name

    if (TeamsCanControl[0] == 1) {
        if (Btns & 1) {
            Tactic[0]--;
            if (Tactic[0] < 0) {
                Tactic[0] = 5;
            }
        } else {
            Tactic[0]++;
            if (Tactic[0] >= 6) {
                Tactic[0] = 0;
            }
        }
        if (CompetitionFlag == COMPETITION_LEAGUE) {
            if (LeagueDesigner.TeamInfo[HomeKO].Control == 1) {
                LeagueDesigner.TeamInfo[HomeKO].Tactic = Tactic[0];
            } else {
                Tactic[0] = LeagueDesigner.TeamInfo[HomeKO].Tactic;
            }
        } else if (CompetitionFlag == COMPETITION_CUP) {
            TeamId = GetTeamId_Cup(&CupDesigner, KOTeam[0]);
            if (CupDesigner.TeamInfo[TeamId].Control == 1) {
                CupDesigner.TeamInfo[TeamId].Tactic = Tactic[0];
            } else {
                Tactic[0] = CupDesigner.TeamInfo[TeamId].Tactic;
            }
        }
    }

    SelectTactic = Tactic[0];

    return MENU_REDRAW;
}

/*
================
Func_P2_TacticR

The next of the six tactics for the second team, if a person controls it. In a league and a cup the team keeps its tactic for the next match.
================
*/
static short Func_P2_TacticR(HOTSPOT_ITEM *HS_Ptr)
{
    long Btns;    // BUG: read without being initialised
    short TeamId;    // our name

    if (TeamsCanControl[1] == 1) {
        if (Btns & 1) {
            Tactic[1]++;
            if (Tactic[1] >= 6) {
                Tactic[1] = 0;
            }
        } else {
            Tactic[1]--;
            if (Tactic[1] < 0) {
                Tactic[1] = 5;
            }
        }
        if (CompetitionFlag == COMPETITION_LEAGUE) {
            if (LeagueDesigner.TeamInfo[AwayKO].Control == 1) {
                LeagueDesigner.TeamInfo[AwayKO].Tactic = Tactic[1];
            } else {
                Tactic[1] = LeagueDesigner.TeamInfo[AwayKO].Tactic;
            }
        } else if (CompetitionFlag == COMPETITION_CUP) {
            TeamId = GetTeamId_Cup(&CupDesigner, KOTeam[1]);
            if (CupDesigner.TeamInfo[TeamId].Control == 1) {
                CupDesigner.TeamInfo[TeamId].Tactic = Tactic[1];
            } else {
                Tactic[1] = CupDesigner.TeamInfo[TeamId].Tactic;
            }
        }
    }

    SelectTactic = Tactic[1];
    return MENU_REDRAW;
}

/*
================
Func_P2_TacticL

The tactic before
================
*/
static short Func_P2_TacticL(HOTSPOT_ITEM *HS_Ptr)
{
    long Btns;    // BUG: read without being initialised
    short TeamId;    // our name

    if (TeamsCanControl[1] == 1) {
        if (Btns & 1) {
            Tactic[1]--;
            if (Tactic[1] < 0) {
                Tactic[1] = 5;
            }
        } else {
            Tactic[1]++;
            if (Tactic[1] >= 6) {
                Tactic[1] = 0;
            }
        }
        if (CompetitionFlag == COMPETITION_LEAGUE) {
            if (LeagueDesigner.TeamInfo[AwayKO].Control == 1) {
                LeagueDesigner.TeamInfo[AwayKO].Tactic = Tactic[1];
            } else {
                Tactic[1] = LeagueDesigner.TeamInfo[AwayKO].Tactic;
            }
        } else if (CompetitionFlag == COMPETITION_CUP) {
            TeamId = GetTeamId_Cup(&CupDesigner, KOTeam[1]);
            if (CupDesigner.TeamInfo[TeamId].Control == 1) {
                CupDesigner.TeamInfo[TeamId].Tactic = Tactic[1];
            } else {
                Tactic[1] = CupDesigner.TeamInfo[TeamId].Tactic;
            }
        }
    }
    SelectTactic = Tactic[1];
    return MENU_REDRAW;
}

/*
================
Func_Select_SquadA

Opens the squad of the first team
================
*/
static short Func_Select_SquadA(HOTSPOT_ITEM *HS_Ptr)
{
    SelectTeam = 0;

    MenuOption = MENU_S_MN9;
    return MENU_EXIT;
}

/*
================
Func_Select_SquadB

Opens the squad of the second team
================
*/
static short Func_Select_SquadB(HOTSPOT_ITEM *HS_Ptr)
{
    SelectTeam = 1;

    MenuOption = MENU_S_MN9;
    return MENU_EXIT;
}

static MENU_ITEM Menu_mn4_Tab1[] = {
    { M_ICON_SPTR, { { 100, 86, ALIGN_TOPLEFT, 0 } }, Var4, Func_Select_SquadA },
    { M_ICON_SPTR, { { 535, 123, ALIGN_TOPLEFT, 0 } }, &Var4[1], Func_P1_TacticR },
    { M_ICON_SPTR, { { 535, 158, ALIGN_TOPLEFT, 0 } }, &Var4[2], Func_BallControl1R },
    { M_ICON_SPTR, { { 535, 193, ALIGN_TOPLEFT, 0 } }, &Var4[3], Func_KeeperSkill1R },
    { M_END, { { 400, 566, ALIGN_CENTRE, 0 } }, NULL, Func_NoExit }
};

static MENU_ITEM Menu_mn4_Tab2[] = {
    { M_ICON_SPTR, { { 100, 265, ALIGN_TOPLEFT, 0 } }, &Var4[4], Func_Select_SquadB },
    { M_ICON_SPTR, { { 535, 303, ALIGN_TOPLEFT, 0 } }, &Var4[5], Func_P2_TacticR },
    { M_ICON_SPTR, { { 535, 337, ALIGN_TOPLEFT, 0 } }, &Var4[6], Func_BallControl2R },
    { M_ICON_SPTR, { { 535, 372, ALIGN_TOPLEFT, 0 } }, &Var4[7], Func_KeeperSkill2R },
    { M_END, { { 400, 566, ALIGN_CENTRE, 0 } }, NULL, Func_NoExit }
};

static MENU_ITEM Menu_mn4_Blank[] = { { M_END, { { 400, 566, ALIGN_CENTRE, 0 } }, NULL, Func_NoExit } };

/*
================
SetupButtons

Shows the buttons and the ball control of the two teams. In a competition a team that the computer controls has no buttons.
================
*/
void SetupButtons(void)
{
    static char String12[70];
    static char String13[70];

    switch (CompetitionFlag) {
    case COMPETITION_NONE:
        Var4[0] = I_SButIn;
        Var4[1] = I_SButIn;
        Var4[2] = I_SButIn;
        Var4[3] = I_SButIn;
        Var4[4] = I_SButIn;
        Var4[5] = I_SButIn;
        Var4[6] = I_SButIn;
        Var4[7] = I_SButIn;

        sprintf(String12, "%s", GetTextAddr(BallControl[0] + 21));
        PCVar1[12] = String12;
        sprintf(String13, "%s", GetTextAddr(BallControl[1] + 21));
        PCVar1[13] = String13;

        TablePtr1 = Menu_mn4_Tab1;
        TablePtr2 = Menu_mn4_Tab2;
        break;
    case COMPETITION_LEAGUE:
    case COMPETITION_CUP:
    case COMPETITION_WORLDCUP:
    case COMPETITION_QUALIFIER:
    case COMPETITION_PRACTICE:
        if (TeamsCanControl[0] == 1) {
            sprintf(String12, "%s", GetTextAddr(BallControl[0] + 21));
            PCVar1[12] = String12;

            Var4[0] = I_SButIn;
            Var4[1] = I_SButIn;
            Var4[2] = I_SButIn;
            Var4[3] = I_SButIn;
            TablePtr1 = Menu_mn4_Tab1;
        } else {
            sprintf(String12, "%s", GetTextAddr(1549));
            PCVar1[12] = String12;
            KeeperSkill[0] = 3;

            Var4[0] = I_BlankIcon;
            Var4[1] = I_BlankIcon;
            Var4[2] = I_BlankIcon;
            Var4[3] = I_BlankIcon;
            TablePtr1 = Menu_mn4_Blank;
        }

        if (TeamsCanControl[1] == 1) {
            sprintf(String13, "%s", GetTextAddr(BallControl[1] + 21));
            PCVar1[13] = String13;
            Var4[4] = I_SButIn;
            Var4[5] = I_SButIn;
            Var4[6] = I_SButIn;
            Var4[7] = I_SButIn;
            TablePtr2 = Menu_mn4_Tab2;
        } else {
            sprintf(String13, "%s", GetTextAddr(1549));
            PCVar1[13] = String13;
            KeeperSkill[1] = 3;

            Var4[4] = I_BlankIcon;
            Var4[5] = I_BlankIcon;
            Var4[6] = I_BlankIcon;
            Var4[7] = I_BlankIcon;
            TablePtr2 = Menu_mn4_Blank;
        }
        break;
    default:
        sprintf(String12, "%s", GetTextAddr(BallControl[0] + 21));
        PCVar1[12] = String12;
        sprintf(String13, "%s", GetTextAddr(BallControl[1] + 21));
        PCVar1[13] = String13;

        Var3[0] = -1;
        Var4[0] = I_SButIn;
        Var4[1] = I_SButIn;
        Var4[2] = I_SButIn;
        Var4[3] = I_SButIn;
        Var4[4] = I_SButIn;
        Var4[5] = I_SButIn;
        Var4[6] = I_SButIn;
        Var4[7] = I_SButIn;
        TablePtr1 = Menu_mn4_Tab1;
        TablePtr2 = Menu_mn4_Tab2;
        break;
    }
}

/*
================
Init_A_MN4

Shows the two teams with their flags, tactics and goalkeepers
================
*/
void Init_A_MN4(void)
{
    static char String1[70];
    static char String2[70];
    static char String7[70];
    static char String8[70];

    if (IsItNewMenu()) {
        EmployButton(BUTTON_TRIANGLE, Func_Done);
        EmployButton(BUTTON_CIRCLE, Func_TwoPlayer);
    }

    SetupButtons();

    switch (CompetitionFlag) {
    case COMPETITION_NONE:
        Var3[0] = 1204;
        break;
    case COMPETITION_CUP:
        Var3[0] = 931;
        break;
    case COMPETITION_LEAGUE:
        Var3[0] = 930;
        break;
    case COMPETITION_WORLDCUP:
        Var3[0] = 1029;
        break;
    case COMPETITION_QUALIFIER:
        Var3[0] = 1205;
        break;
    case COMPETITION_PRACTICE:
        Var3[0] = 355;
        break;
    default:
        Var3[0] = -1;
        break;
    }

    PCVar2[0] = KOTeamBuffer[0].TacticBuffer[Tactic[0]].Name;
    PCVar2[1] = KOTeamBuffer[1].TacticBuffer[Tactic[1]].Name;

    if (KOTeam[0] < 204) {
        PCVar1[0] = TeamNameTable[KOTeam[0]].Name;
        Var5[0] = KOTeam[0] + I_LFLAG0000;
    } else {
        if (KOTeam[0] < TEAM_DESIGNER) {
            PCVar1[0] = TeamNameTable[KOTeam[0]].Name;
        } else {
            PCVar1[0] = DesignerTeamTable[KOTeam[0] - TEAM_DESIGNER].Name;
        }
        Var5[0] = I_ANCORITEFLAG;
    }

    if (KOTeam[1] < 204) {
        PCVar1[1] = TeamNameTable[KOTeam[1]].Name;
        Var5[1] = KOTeam[1] + I_RFLAG0000;
    } else {
        if (KOTeam[1] < TEAM_DESIGNER) {
            PCVar1[1] = TeamNameTable[KOTeam[1]].Name;
        } else {
            PCVar1[1] = DesignerTeamTable[KOTeam[1] - TEAM_DESIGNER].Name;
        }
        Var5[1] = I_ANCOLEFTFLAG;
    }

    sprintf(String1, "%s", GetTextAddr(KeeperSkill[0] + 380));
    PCVar1[2] = String1;
    sprintf(String2, "%s", GetTextAddr(KeeperSkill[1] + 380));
    PCVar1[3] = String2;
}

/*
================
CopyTeams

Copies the players, tactics and takers of the set pieces of the team KOTeam[team] into KOTeamBuffer[team], where the match finds them. The best shot
takes the penalties and free kicks and the best passer the corners, but a team that the player has edited brings its own takers and tactics.
================
*/
void CopyTeams(short team)
{
    short i;
    short j;
    short temp;
    short best;

    SelectTactic = 5;

    if (KOTeam[team] < TEAM_DESIGNER) {
        memcpy(KOTeamBuffer[team].Name, TeamNameTable[KOTeam[team]].Name, 20);

        if (TeamNameTable[KOTeam[team]].Filename) {
            strcpy(KOTeamBuffer[team].Filename, TeamNameTable[KOTeam[team]].Filename);
        } else {
            KOTeamBuffer[team].Filename[0] = '\0';
        }

        KOTeamBuffer[team].Tactic = TeamNameTable[KOTeam[team]].Tactic;
        memcpy(KOTeamBuffer[team].Player, KOTeamTable[KOTeam[team]].Player, sizeof(KOTeamBuffer[team].Player));
        if (CompetitionFlag == COMPETITION_NONE || CompetitionFlag == 1 || CompetitionFlag == COMPETITION_PRACTICE) {
            Tactic[team] = TeamNameTable[KOTeam[team]].Tactic;
        }

        strcpy(KOTeamBuffer[team].TacticBuffer[0].Name, TDefault1);
        for (i = 0; i < 11; i++) {
            KOTeamBuffer[team].TacticBuffer[0].Player[i].x = FourFourTwo[i].x;
            KOTeamBuffer[team].TacticBuffer[0].Player[i].y = FourFourTwo[i].y;
            KOTeamBuffer[team].TacticBuffer[0].Player[i].rx = -1;
            KOTeamBuffer[team].TacticBuffer[0].Player[i].ry = -1;
            KOTeamBuffer[team].TacticBuffer[0].Player[i].dx = -1;
            KOTeamBuffer[team].TacticBuffer[0].Player[i].dy = -1;
        }

        strcpy(KOTeamBuffer[team].TacticBuffer[1].Name, TDefault2);
        for (i = 0; i < 11; i++) {
            KOTeamBuffer[team].TacticBuffer[1].Player[i].x = FiveThreeTwo[i].x;
            KOTeamBuffer[team].TacticBuffer[1].Player[i].y = FiveThreeTwo[i].y;
            KOTeamBuffer[team].TacticBuffer[1].Player[i].rx = -1;
            KOTeamBuffer[team].TacticBuffer[1].Player[i].ry = -1;
            KOTeamBuffer[team].TacticBuffer[1].Player[i].dx = -1;
            KOTeamBuffer[team].TacticBuffer[1].Player[i].dy = -1;
        }

        strcpy(KOTeamBuffer[team].TacticBuffer[2].Name, TDefault3);
        for (i = 0; i < 11; i++) {
            KOTeamBuffer[team].TacticBuffer[2].Player[i].x = ThreeFiveTwo[i].x;
            KOTeamBuffer[team].TacticBuffer[2].Player[i].y = ThreeFiveTwo[i].y;
            KOTeamBuffer[team].TacticBuffer[2].Player[i].rx = -1;
            KOTeamBuffer[team].TacticBuffer[2].Player[i].ry = -1;
            KOTeamBuffer[team].TacticBuffer[2].Player[i].dx = -1;
            KOTeamBuffer[team].TacticBuffer[2].Player[i].dy = -1;
        }

        strcpy(KOTeamBuffer[team].TacticBuffer[3].Name, TDefault4);
        for (i = 0; i < 11; i++) {
            KOTeamBuffer[team].TacticBuffer[3].Player[i].x = FourThreeThree[i].x;
            KOTeamBuffer[team].TacticBuffer[3].Player[i].y = FourThreeThree[i].y;
            KOTeamBuffer[team].TacticBuffer[3].Player[i].rx = -1;
            KOTeamBuffer[team].TacticBuffer[3].Player[i].ry = -1;
            KOTeamBuffer[team].TacticBuffer[3].Player[i].dx = -1;
            KOTeamBuffer[team].TacticBuffer[3].Player[i].dy = -1;
        }

        strcpy(KOTeamBuffer[team].TacticBuffer[4].Name, TDefault5);
        for (i = 0; i < 11; i++) {
            KOTeamBuffer[team].TacticBuffer[4].Player[i].x = FiveTwoThree[i].x;
            KOTeamBuffer[team].TacticBuffer[4].Player[i].y = FiveTwoThree[i].y;
            KOTeamBuffer[team].TacticBuffer[4].Player[i].rx = -1;
            KOTeamBuffer[team].TacticBuffer[4].Player[i].ry = -1;
            KOTeamBuffer[team].TacticBuffer[4].Player[i].dx = -1;
            KOTeamBuffer[team].TacticBuffer[4].Player[i].dy = -1;
        }

        strcpy(KOTeamBuffer[team].TacticBuffer[5].Name, TDefault6);
        for (i = 0; i < 11; i++) {
            KOTeamBuffer[team].TacticBuffer[5].Player[i].x = FourTwoFour[i].x;
            KOTeamBuffer[team].TacticBuffer[5].Player[i].y = FourTwoFour[i].y;
            KOTeamBuffer[team].TacticBuffer[5].Player[i].rx = -1;
            KOTeamBuffer[team].TacticBuffer[5].Player[i].ry = -1;
            KOTeamBuffer[team].TacticBuffer[5].Player[i].dx = -1;
            KOTeamBuffer[team].TacticBuffer[5].Player[i].dy = -1;
        }

        temp = 0;
        for (i = 0; i < 11; i++) {
            if (KOTeamBuffer[team].Player[i].Shooting >= temp) {
                temp = KOTeamBuffer[team].Player[i].Shooting;
                best = i;
            }
        }
        KOTeamBuffer[team].Pen = best;
        KOTeamBuffer[team].FK = best;

        temp = 0;
        for (i = 0; i < 11; i++) {
            if (KOTeamBuffer[team].Player[i].Passing >= temp) {
                temp = KOTeamBuffer[team].Player[i].Passing;
                best = i;
            }
        }

        KOTeamBuffer[team].Corner = best;
    } else {
        memcpy(KOTeamBuffer[team].Name, DesignerTeamTable[KOTeam[team] - TEAM_DESIGNER].Name, 20);
        KOTeamBuffer[team].Tactic = DesignerTeamTable[KOTeam[team] - TEAM_DESIGNER].Tactic;
        memcpy(KOTeamBuffer[team].Player, DesignerTeamTable[KOTeam[team] - TEAM_DESIGNER].Player, sizeof(KOTeamBuffer[team].Player));
        Tactic[team] = KOTeamBuffer[team].Tactic;
        KOTeamBuffer[team].Pen = DesignerTeamTable[KOTeam[team] - TEAM_DESIGNER].Pen;
        KOTeamBuffer[team].FK = DesignerTeamTable[KOTeam[team] - TEAM_DESIGNER].FK;
        KOTeamBuffer[team].Corner = DesignerTeamTable[KOTeam[team] - TEAM_DESIGNER].Corner;

        for (j = 0; j < 6; j++) {
            strcpy(KOTeamBuffer[team].TacticBuffer[j].Name, DesignerTeamTable[KOTeam[team] - TEAM_DESIGNER].TacticBuffer[j].Name);
            for (i = 0; i < 11; i++) {
                KOTeamBuffer[team].TacticBuffer[j].Player[i].x = DesignerTeamTable[KOTeam[team] - TEAM_DESIGNER].TacticBuffer[j].Player[i].x;
                KOTeamBuffer[team].TacticBuffer[j].Player[i].y = DesignerTeamTable[KOTeam[team] - TEAM_DESIGNER].TacticBuffer[j].Player[i].y;
                KOTeamBuffer[team].TacticBuffer[j].Player[i].rx = DesignerTeamTable[KOTeam[team] - TEAM_DESIGNER].TacticBuffer[j].Player[i].rx;
                KOTeamBuffer[team].TacticBuffer[j].Player[i].ry = DesignerTeamTable[KOTeam[team] - TEAM_DESIGNER].TacticBuffer[j].Player[i].ry;
                KOTeamBuffer[team].TacticBuffer[j].Player[i].dx = DesignerTeamTable[KOTeam[team] - TEAM_DESIGNER].TacticBuffer[j].Player[i].dx;
                KOTeamBuffer[team].TacticBuffer[j].Player[i].dy = DesignerTeamTable[KOTeam[team] - TEAM_DESIGNER].TacticBuffer[j].Player[i].dy;
            }
        }
    }
}

/*
================
CopyChallengeTeam

Keeps the first team as it is now in ChallengeInfo
================
*/
void CopyChallengeTeam(void)
{
    memcpy(ChallengeInfo.TeamBuffer.Name, KOTeamBuffer[0].Name, 20);
    ChallengeInfo.TeamBuffer.Tactic = Tactic[0];
    memcpy(ChallengeInfo.TeamBuffer.Player, KOTeamBuffer[0].Player, sizeof(KOTeamBuffer[0].Player));
    memcpy(ChallengeInfo.TeamBuffer.TacticBuffer, KOTeamBuffer[0].TacticBuffer, sizeof(KOTeamBuffer[0].TacticBuffer));

    ChallengeInfo.TeamBuffer.Pen = KOTeamBuffer[0].Pen;
    ChallengeInfo.TeamBuffer.FK = KOTeamBuffer[0].FK;
    ChallengeInfo.TeamBuffer.Corner = KOTeamBuffer[0].Corner;
}

/*
================
ReCopyChallengeTeam

Takes the first team back from ChallengeInfo
================
*/
void ReCopyChallengeTeam(void)
{
    memcpy(KOTeamBuffer[0].Name, ChallengeInfo.TeamBuffer.Name, 20);
    Tactic[0] = ChallengeInfo.TeamBuffer.Tactic;
    memcpy(KOTeamBuffer[0].Player, ChallengeInfo.TeamBuffer.Player, sizeof(KOTeamBuffer[0].Player));
    memcpy(KOTeamBuffer[0].TacticBuffer, ChallengeInfo.TeamBuffer.TacticBuffer, sizeof(KOTeamBuffer[0].TacticBuffer));

    KOTeamBuffer[0].Pen = ChallengeInfo.TeamBuffer.Pen;
    KOTeamBuffer[0].FK = ChallengeInfo.TeamBuffer.FK;
    KOTeamBuffer[0].Corner = ChallengeInfo.TeamBuffer.Corner;
}

/*
================
Func_TwoPlayer

Tosses the coin and goes on to the choice of the pads
================
*/
static short Func_TwoPlayer(HOTSPOT_ITEM *HS_Ptr)
{
    PracticeType = NO_PRACTICE;
    Challenge = 0;

    MenuOption = MENU_M_MN9;
    PlayDirection = 0;
    Toss = rand() % 100 & 1;
    Edit0 = 1;
    Edit1 = 1;
    return MENU_EXIT;
}

/*
================
Func_Done

Goes back to the menu that this one was called from. The next match gets another referee.
================
*/
static short Func_Done(HOTSPOT_ITEM *HS_Ptr)
{
    CurrentReferee = rand() % 32;

    if (MenuCameFrom != -1) {
        MenuOption = MenuCameFrom;
    } else {
        MenuOption = MENU_A_MN2;
    }
    Edit0 = 1;
    Edit1 = 1;
    return MENU_EXIT;
}

/*
================
Func_DrawLines
================
*/
void Func_DrawLines(short x, short y, short w, short h, short tabrow)
{
    DoColour(2, 0xFFFFFF);

    DoShadedFillWithAlpha(100, 119, 470, 4, 255, 255, 255, 128, 255, 255, 255, 0, 255, 255, 255, 128, 255, 255, 255, 0);

    DoShadedFillWithAlpha(100, 298, 470, 4, 255, 255, 255, 128, 255, 255, 255, 0, 255, 255, 255, 128, 255, 255, 255, 0);
}

MENU_ITEM Menu_A_MN4[] = {
    { M_INIT, { { 0, 0, 0, 0 } }, Init_A_MN4, NULL },
    { M_BACKGROUND_IMM, { { 0, 0, 0, 0 } }, (void *) B_2Panel, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 3, NULL },
    { M_TEXT_SPTR, { { 320, 13, ALIGN_CENTRE, 0 } }, Var3, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_SPECIAL, { { 0, 0, 0, 0 } }, Func_DrawLines, NULL },
    { M_COMPLETE, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_TABLE_PTR, { { 0, 0, 1, 1 } }, &TablePtr1, NULL },
    { M_TABLE_PTR, { { 0, 0, 1, 1 } }, &TablePtr2, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 3, NULL },
    { M_TEXT_PTR_CPTR, { { 140, 76, ALIGN_TOPLEFT, 0 } }, PCVar1, NULL },
    { M_TEXT_PTR_CPTR, { { 140, 255, ALIGN_TOPLEFT, 0 } }, &PCVar1[1], NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_TEXT_IMM, { { 100, 128, ALIGN_TOPLEFT, 0 } }, (void *) 189, NULL },
    { M_TEXT_IMM, { { 100, 307, ALIGN_TOPLEFT, 0 } }, (void *) 189, NULL },
    { M_TEXT_PTR_CPTR, { { 432, 128, ALIGN_TOP, 0 } }, PCVar2, NULL },
    { M_TEXT_PTR_CPTR, { { 432, 307, ALIGN_TOP, 0 } }, &PCVar2[1], NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_TEXT_IMM, { { 100, 163, ALIGN_TOPLEFT, 0 } }, (void *) 974, NULL },
    { M_TEXT_PTR_CPTR, { { 432, 163, ALIGN_TOP, 0 } }, &PCVar1[12], NULL },
    { M_TEXT_IMM, { { 100, 342, ALIGN_TOPLEFT, 0 } }, (void *) 974, NULL },
    { M_TEXT_PTR_CPTR, { { 432, 342, ALIGN_TOP, 0 } }, &PCVar1[13], NULL },
    { M_TEXT_IMM, { { 100, 198, ALIGN_TOPLEFT, 0 } }, (void *) 975, NULL },
    { M_TEXT_PTR_CPTR, { { 432, 198, ALIGN_TOP, 0 } }, &PCVar1[2], NULL },
    { M_TEXT_IMM, { { 100, 377, ALIGN_TOPLEFT, 0 } }, (void *) 975, NULL },
    { M_TEXT_PTR_CPTR, { { 432, 377, ALIGN_TOP, 0 } }, &PCVar1[3], NULL },
    { M_ICON_IMM, { { 60, 449, ALIGN_TOP, 0 } }, (void *) I_NTriangle, NULL },
    { M_ICON_IMM, { { 580, 449, ALIGN_TOP, 0 } }, (void *) I_NCircle, NULL },
    { M_END, { { 400, 566, ALIGN_CENTRE, 0 } }, NULL, Func_NoExit }
};
