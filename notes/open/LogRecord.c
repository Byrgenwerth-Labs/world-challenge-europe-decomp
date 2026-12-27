// LogRecord (menus/m_mn13.c, 1332 bytes): 54 of 333 instructions differ. The first is at 0x187018
//
// OPEN: the arm for the home team, lines 792 to 798. The original's address of the player isn't made ready in front of the inner loop there, as for
// the visitors. It is worked out inside the loop, on line 794, from a value that the compiler couldn't see through. What stood on that line isn't
// known. A choice between Scorer[j] and Scorer[j] - 16 by LogTeam gives the original's instructions, but LogTeam is 0 there, so that can't be what
// was written. About sixty other forms were tried: i or Scorer[j] as the index, less LogTeam * 16, % 16, & 15, a conditional expression, and two
// ifs. They differ in 22 to 87 instructions.
/*
================
LogRecord

Adds the match to the records of a team that the player has made (230 and more): results, record win and defeat, and for each player matches, goals,
cards and how often they were man of the match.
================
*/
void LogRecord(short LogTeam)
{
    short temp;
    short i;
    short j;
    ExitGameInfoT *ExitGameInfo;
    TeamReturnT *Teams;

    ExitGameInfo = GetExitInfo();

    if (gamegoals[LogTeam] < gamegoals[LogTeam ^ 1]) {
        DesignerTeamTable[KOTeam[LogTeam] - TEAM_DESIGNER].RecordInfo.Lost++;
        temp = gamegoals[LogTeam ^ 1] - gamegoals[LogTeam];
        // BUG: should be RecordDefeatA - RecordDefeatF. This is never above 0, so every defeat becomes the record
        j = DesignerTeamTable[KOTeam[LogTeam] - TEAM_DESIGNER].RecordInfo.RecordWinA
                - DesignerTeamTable[KOTeam[LogTeam] - TEAM_DESIGNER].RecordInfo.RecordWinF;
        if (temp > j) {
            DesignerTeamTable[KOTeam[LogTeam] - TEAM_DESIGNER].RecordInfo.RecordDefeatF = gamegoals[LogTeam];
            DesignerTeamTable[KOTeam[LogTeam] - TEAM_DESIGNER].RecordInfo.RecordDefeatA = gamegoals[LogTeam ^ 1];
            strcpy(DesignerTeamTable[KOTeam[LogTeam] - TEAM_DESIGNER].RecordInfo.RecordDefeatTeam, KOTeamBuffer[LogTeam ^ 1].Name);
        }
    } else if (gamegoals[LogTeam] == gamegoals[LogTeam ^ 1]) {
        DesignerTeamTable[KOTeam[LogTeam] - TEAM_DESIGNER].RecordInfo.Drawn++;
    } else if (gamegoals[LogTeam] > gamegoals[LogTeam ^ 1]) {
        DesignerTeamTable[KOTeam[LogTeam] - TEAM_DESIGNER].RecordInfo.Won++;
        temp = gamegoals[LogTeam] - gamegoals[LogTeam ^ 1];
        j = DesignerTeamTable[KOTeam[LogTeam] - TEAM_DESIGNER].RecordInfo.RecordWinF
                - DesignerTeamTable[KOTeam[LogTeam] - TEAM_DESIGNER].RecordInfo.RecordWinA;
        if (temp > j) {
            DesignerTeamTable[KOTeam[LogTeam] - TEAM_DESIGNER].RecordInfo.RecordWinF = gamegoals[LogTeam];
            DesignerTeamTable[KOTeam[LogTeam] - TEAM_DESIGNER].RecordInfo.RecordWinA = gamegoals[LogTeam ^ 1];
            strcpy(DesignerTeamTable[KOTeam[LogTeam] - TEAM_DESIGNER].RecordInfo.RecordWinTeam, KOTeamBuffer[LogTeam ^ 1].Name);
        }
    }

    DesignerTeamTable[KOTeam[LogTeam] - TEAM_DESIGNER].RecordInfo.For += gamegoals[LogTeam];
    DesignerTeamTable[KOTeam[LogTeam] - TEAM_DESIGNER].RecordInfo.Against += gamegoals[LogTeam ^ 1];

    Teams = &ExitGameInfo->TeamReturn[LogTeam];

    for (i = 0; i < 16; i++) {
        for (j = 0; j < 100; j++) {
            if (Teams->GoalRecord.Scorer[j] != -1) {
                if (Teams->GoalRecord.Scorer[j] >= 100) {
                    Teams->GoalRecord.Scorer[j] -= 100;
                }

                if (LogTeam) {    // the guests' players are 16 to 31
                    if (Teams->GoalRecord.Scorer[j] == i + 16) {
                        temp = KOTeamBuffer[LogTeam].Player[i].Shirt - 1;

                        DesignerTeamTable[KOTeam[LogTeam] - TEAM_DESIGNER].RecordInfo.PlayerInfo[temp].Goals++;
                    }
                } else {
                    if (Teams->GoalRecord.Scorer[j] == i) {
                        // OPEN: the original works out the player's address inside the inner loop here, each time anew
                        temp = KOTeamBuffer[LogTeam].Player[i].Shirt - 1;

                        DesignerTeamTable[KOTeam[LogTeam] - TEAM_DESIGNER].RecordInfo.PlayerInfo[temp].Goals++;
                    }
                }
            }
        }

        if (Teams->PlayerExtras[i].Performance > 0) {
            DesignerTeamTable[KOTeam[LogTeam] - TEAM_DESIGNER].RecordInfo.PlayerInfo[KOTeamBuffer[LogTeam].Player[i].Shirt - 1].Apps++;
        }

        if (Teams->PlayerExtras[i].Cards) {
            DesignerTeamTable[KOTeam[LogTeam] - TEAM_DESIGNER].RecordInfo.PlayerInfo[KOTeamBuffer[LogTeam].Player[i].Shirt - 1].Cards++;
        }
    }

    // Injury is the number of times that a player was man of the match
    if (MOM_award < 16 && LogTeam == 0) {
        DesignerTeamTable[KOTeam[LogTeam] - TEAM_DESIGNER].RecordInfo.PlayerInfo[KOTeamBuffer[LogTeam].Player[MOM_award].Shirt - 1].Injury++;
    } else if (MOM_award >= 16 && LogTeam) {
        DesignerTeamTable[KOTeam[LogTeam] - TEAM_DESIGNER].RecordInfo.PlayerInfo[KOTeamBuffer[LogTeam].Player[MOM_award - 16].Shirt - 1].Injury++;
    }
}
