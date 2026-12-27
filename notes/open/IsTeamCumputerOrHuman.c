// IsTeamCumputerOrHuman (funcs.c, 364 bytes): 87 of 91 instructions differ
//
// OPEN: in the original the first comparison of each loop was copied in front of it, for i = 0, and i stays a number, where ours becomes a pointer.
// More than the condition of the for belonged to the test of the loop. Tried: else if, nested ifs, a break with a test behind the loop (70 of 100),
// break behind the loops, a default, LeagueTeams and CupTeams declared again in the function without their length, inline.
/*
================
IsTeamCumputerOrHuman

Returns 0 for a computer team and 1 for a human team in the current league or cup.
Returns -1 for other competitions or when the team has no such entry.
================
*/
short IsTeamCumputerOrHuman(short Team)
{
    short i;

    switch (CompetitionFlag) {
    case COMPETITION_NONE:
    case 1:
        return -1;
    case COMPETITION_LEAGUE:
        for (i = 0; i < 18; i++) {
            if (LeagueTeams[i][0] == Team && LeagueTeams[i][1] == 0) {
                return 0;
            }

            if (LeagueTeams[i][0] == Team && LeagueTeams[i][1] == 1) {
                return 1;
            }
        }
        return -1;
    case COMPETITION_CUP:
        for (i = 0; i < 64; i++) {
            if (CupTeams[i][0] == Team && CupTeams[i][1] == 0) {
                return 0;
            }

            if (CupTeams[i][0] == Team && CupTeams[i][1] == 1) {
                return 1;
            }
        }
        return -1;
    case COMPETITION_WORLDCUP:
        return -1;
    }
    return -1;

    ExitPrintf("Invalid Competion M_MN31");    // guess: the place. The text stands among those of this function, and no code reads it
}
