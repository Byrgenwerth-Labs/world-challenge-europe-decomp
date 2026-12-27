// ResetDesignerTeams (funcs.c, 1728 bytes): 37 of 432 instructions differ. All are in the first loop over the players
//
// OPEN: the original works out the address of the player again for Hair (line 376), and that of PlayerInfo for the second four numbers (line 379).
// Something without code of its own stood between them. Tried: a pointer to the player (84), the table declared again in the function without its
// length (37), and one statement for the players 11 to 14 together with the full length for the copy of the name (76);
// a pointer to the player from Star to Shirt only (79).
/*
================
ResetDesignerTeams

Restores all 32 teams in the editor to their starting settings. Each has a blank name, a squad of 16 and six formations.
================
*/
void ResetDesignerTeams(void)
{
    short i;
    short j;
    short temp;
    short best;

    for (j = 0; j < 32; j++) {
        memcpy(DesignerTeamTable[j].Name, BlankTeamName, sizeof(BlankTeamName));

        for (i = 0; i < 16; i++) {
            sprintf(DesignerTeamTable[j].Player[i].Name, "%s", GetTextAddr(41));
            DesignerTeamTable[j].Player[i].Star = 0;
            DesignerTeamTable[j].Player[i].Pace = 5;
            DesignerTeamTable[j].Player[i].Stamina = 5;
            DesignerTeamTable[j].Player[i].Resilience = 5;
            DesignerTeamTable[j].Player[i].Power = 5;
            DesignerTeamTable[j].Player[i].Keeping = 5;
            DesignerTeamTable[j].Player[i].Tackling = 5;
            DesignerTeamTable[j].Player[i].Passing = 5;
            DesignerTeamTable[j].Player[i].Shooting = 5;
            DesignerTeamTable[j].Player[i].Shirt = i + 1;

            DesignerTeamTable[j].RecordInfo.PlayerInfo[i].Goals = 0;
            DesignerTeamTable[j].RecordInfo.PlayerInfo[i].Cards = 0;
            DesignerTeamTable[j].RecordInfo.PlayerInfo[i].Apps = 0;
            DesignerTeamTable[j].RecordInfo.PlayerInfo[i].Injury = 0;

            DesignerTeamTable[j].Player[i].Hair = 2;
            DesignerTeamTable[j].Player[i].Skin = 0;

            DesignerTeamTable[j].RecordInfo.PlayerInfo[i].Apps = 0;
            DesignerTeamTable[j].RecordInfo.PlayerInfo[i].Goals = 0;
            DesignerTeamTable[j].RecordInfo.PlayerInfo[i].Injury = 0;
            DesignerTeamTable[j].RecordInfo.PlayerInfo[i].Cards = 0;
            DesignerTeamTable[j].RecordInfo.PlayerInfo[i].Suspended = 0;

            switch (i) {
            case 0:
                DesignerTeamTable[j].Player[i].Pos = 0;
                break;
            case 1:
                DesignerTeamTable[j].Player[i].Pos = 1;
                break;
            case 2:
                DesignerTeamTable[j].Player[i].Pos = 1;
                break;
            case 3:
                DesignerTeamTable[j].Player[i].Pos = 2;
                break;
            case 4:
                DesignerTeamTable[j].Player[i].Pos = 2;
                break;
            case 5:
                DesignerTeamTable[j].Player[i].Pos = 6;
                break;
            case 6:
                DesignerTeamTable[j].Player[i].Pos = 9;
                break;
            case 7:
                DesignerTeamTable[j].Player[i].Pos = 8;
                break;
            case 8:
                DesignerTeamTable[j].Player[i].Pos = 12;
                break;
            case 9:
                DesignerTeamTable[j].Player[i].Pos = 11;
                break;
            case 10:
                DesignerTeamTable[j].Player[i].Pos = 9;
                break;
            case 11:
                DesignerTeamTable[j].Player[i].Pos = rand() % 12;
                break;
            case 12:
                DesignerTeamTable[j].Player[i].Pos = rand() % 12;
                break;
            case 13:
                DesignerTeamTable[j].Player[i].Pos = rand() % 12;
                break;
            case 14:
                DesignerTeamTable[j].Player[i].Pos = rand() % 12;
                break;
            case 15:
                DesignerTeamTable[j].Player[i].Pos = 0;
                break;
            }
        }

        DesignerTeamTable[j].DesignerKits[0].KeeperCol = 20;
        DesignerTeamTable[j].DesignerKits[0].ShirtDes = 8;
        DesignerTeamTable[j].DesignerKits[0].ShortDes = 0;
        DesignerTeamTable[j].DesignerKits[0].ShirtCols[0] = 37;
        DesignerTeamTable[j].DesignerKits[0].ShirtCols[1] = 6;
        DesignerTeamTable[j].DesignerKits[0].ShirtCols[2] = 0;
        DesignerTeamTable[j].DesignerKits[0].ShirtCols[3] = 8;
        DesignerTeamTable[j].DesignerKits[0].ShortCols[0] = 5;
        DesignerTeamTable[j].DesignerKits[0].ShortCols[1] = 0;
        DesignerTeamTable[j].DesignerKits[0].ShortCols[2] = 0;
        DesignerTeamTable[j].DesignerKits[0].SockDesign = 0;
        DesignerTeamTable[j].DesignerKits[0].SockCols[0] = 5;
        DesignerTeamTable[j].DesignerKits[0].SockCols[1] = 0;
        DesignerTeamTable[j].DesignerKits[0].SockCols[2] = 0;
        DesignerTeamTable[j].DesignerKits[0].KeeperCol = 0;

        DesignerTeamTable[j].DesignerKits[1].KeeperCol = 74;
        DesignerTeamTable[j].DesignerKits[1].ShirtDes = 2;
        DesignerTeamTable[j].DesignerKits[1].ShortDes = 0;
        DesignerTeamTable[j].DesignerKits[1].ShirtCols[0] = 64;
        DesignerTeamTable[j].DesignerKits[1].ShirtCols[1] = 5;
        DesignerTeamTable[j].DesignerKits[1].ShirtCols[2] = 0;
        DesignerTeamTable[j].DesignerKits[1].ShirtCols[3] = 5;
        DesignerTeamTable[j].DesignerKits[1].ShortCols[0] = 5;
        DesignerTeamTable[j].DesignerKits[1].ShortCols[1] = 0;
        DesignerTeamTable[j].DesignerKits[1].ShortCols[2] = 0;
        DesignerTeamTable[j].DesignerKits[1].SockDesign = 0;
        DesignerTeamTable[j].DesignerKits[1].SockCols[0] = 5;
        DesignerTeamTable[j].DesignerKits[1].SockCols[1] = 0;
        DesignerTeamTable[j].DesignerKits[1].SockCols[2] = 0;
        DesignerTeamTable[j].DesignerKits[1].KeeperCol = 0;

        strcpy(DesignerTeamTable[j].TacticBuffer[0].Name, TDefault1);
        strcpy(DesignerTeamTable[j].TacticBuffer[1].Name, TDefault2);
        strcpy(DesignerTeamTable[j].TacticBuffer[2].Name, TDefault3);
        strcpy(DesignerTeamTable[j].TacticBuffer[3].Name, TDefault4);
        strcpy(DesignerTeamTable[j].TacticBuffer[4].Name, TDefault5);
        strcpy(DesignerTeamTable[j].TacticBuffer[5].Name, TDefault6);
        for (i = 0; i < 11; i++) {
            DesignerTeamTable[j].TacticBuffer[0].Player[i].x = FourFourTwo[i].x;
            DesignerTeamTable[j].TacticBuffer[0].Player[i].y = FourFourTwo[i].y;
            DesignerTeamTable[j].TacticBuffer[1].Player[i].x = FiveThreeTwo[i].x;
            DesignerTeamTable[j].TacticBuffer[1].Player[i].y = FiveThreeTwo[i].y;
            DesignerTeamTable[j].TacticBuffer[2].Player[i].x = ThreeFiveTwo[i].x;
            DesignerTeamTable[j].TacticBuffer[2].Player[i].y = ThreeFiveTwo[i].y;
            DesignerTeamTable[j].TacticBuffer[3].Player[i].x = FourThreeThree[i].x;
            DesignerTeamTable[j].TacticBuffer[3].Player[i].y = FourThreeThree[i].y;
            DesignerTeamTable[j].TacticBuffer[4].Player[i].x = FiveTwoThree[i].x;
            DesignerTeamTable[j].TacticBuffer[4].Player[i].y = FiveTwoThree[i].y;
            DesignerTeamTable[j].TacticBuffer[5].Player[i].x = FourTwoFour[i].x;
            DesignerTeamTable[j].TacticBuffer[5].Player[i].y = FourTwoFour[i].y;
        }

        temp = 0;
        for (i = 0; i < 11; i++) {
            if (DesignerTeamTable[j].Player[i].Shooting >= temp) {
                temp = DesignerTeamTable[j].Player[i].Shooting;
                best = i;
            }
        }
        DesignerTeamTable[j].Pen = best;
        DesignerTeamTable[j].FK = best;

        temp = 0;
        for (i = 0; i < 11; i++) {
            if (DesignerTeamTable[j].Player[i].Passing >= temp) {
                temp = DesignerTeamTable[j].Player[i].Passing;
                best = i;
            }
        }
        DesignerTeamTable[j].Corner = best;

        strcpy(DesignerTeamTable[j].StadiumInfo.Name, StadName);
        DesignerTeamTable[j].StadiumInfo.Roll = 5;
        DesignerTeamTable[j].StadiumInfo.Bounce = 5;
        DesignerTeamTable[j].StadiumInfo.Mix = 5;
        DesignerTeamTable[j].StadiumInfo.Crowd = 5;
        DesignerTeamTable[j].RecordInfo.For = 0;
        DesignerTeamTable[j].RecordInfo.Against = 0;
        DesignerTeamTable[j].RecordInfo.Won = 0;
        DesignerTeamTable[j].RecordInfo.Lost = 0;
        DesignerTeamTable[j].RecordInfo.Drawn = 0;
        DesignerTeamTable[j].RecordInfo.RecordWinF = 0;
        DesignerTeamTable[j].RecordInfo.RecordWinA = 0;
        DesignerTeamTable[j].RecordInfo.RecordDefeatF = 0;
        DesignerTeamTable[j].RecordInfo.RecordDefeatA = 0;
    }
}
