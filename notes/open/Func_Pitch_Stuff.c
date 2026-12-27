// Func_Pitch_Stuff (menus/m_mn8.c, 1548 bytes): 57 of 387 instructions differ, only by the registers of addresses that both halves of the function use

/*
OPEN: every statement is there, but the compiler keeps the upper half of SelectTactic's address in a register, where the original loads it anew at each use (0x10D4D0, 0x10D590, 0x10D634,
0x10D760) and keeps that of KOTeamBuffer (lui a3 at 0x10D4DC). Without the last `return MENU_REDRAW;` only 23 instructions differ, but then the arm for dx and dy stands at the end of the
function, where the original has it in its place. The lines 1137 and 1155 of the original have a statement each that left no code. `flag = TRUE;` in the second loop: its value is what
MakingRun gets (0x10D6D4 and 0x10DA30); without it 10 instructions more differ. Tried: `if (!flag)` and `flag = FALSE;` in the second half as in the first, else if in place of else, the
order of the two stores of -1, returns in the arms, int for KOTemp.
*/
/*
================
Func_Pitch_Stuff

A click on a field of the pitch. The first button chooses a player, swaps the chosen one with another, or moves them to an
empty field. The second one sets where a player runs: chosen with it once, they run to the field that is chosen next.
================
*/
static short Func_Pitch_Stuff(HOTSPOT_ITEM *HS_Ptr, int x, int y)
{
    short MouseX, MouseY;
    long MouseButtons;
    short i;
    short flag;
    short KOTemp;    // our name

    DoMouse(&MouseX, &MouseY, &MouseButtons);
    MouseButtons = DoAllMouseButtons();
    CursorStuff = FALSE;

    if (MouseButtons & BUTTON_CROSS) {
        flag = FALSE;
        for (i = 1; i < 11; i++) {
            if (KOTeamBuffer[SelectTeam].TacticBuffer[SelectTactic].Player[i].x == x
                    && KOTeamBuffer[SelectTeam].TacticBuffer[SelectTactic].Player[i].y == y) {
                flag = TRUE;
                if (SelectedPlayer == -1) {
                    SelectedPlayer = i;
                    return MENU_REDRAW;
                } else if (MakingRun == -1) {
                    memcpy(KOSwap, KOTeamBuffer[SelectTeam].Player[SelectedPlayer].Name, sizeof(KOSwap));
                    memcpy(KOTeamBuffer[SelectTeam].Player[SelectedPlayer].Name, KOTeamBuffer[SelectTeam].Player[i].Name, sizeof(KOSwap));
                    memcpy(KOTeamBuffer[SelectTeam].Player[i].Name, KOSwap, sizeof(KOSwap));

                    KOTemp = KOTeamBuffer[SelectTeam].Player[i].Skin;
                    KOTeamBuffer[SelectTeam].Player[i].Skin = KOTeamBuffer[SelectTeam].Player[SelectedPlayer].Skin;
                    KOTeamBuffer[SelectTeam].Player[SelectedPlayer].Skin = KOTemp;

                    KOTemp = KOTeamBuffer[SelectTeam].Player[i].Pos;
                    KOTeamBuffer[SelectTeam].Player[i].Pos = KOTeamBuffer[SelectTeam].Player[SelectedPlayer].Pos;
                    KOTeamBuffer[SelectTeam].Player[SelectedPlayer].Pos = KOTemp;

                    KOTemp = KOTeamBuffer[SelectTeam].Player[i].Shirt;
                    KOTeamBuffer[SelectTeam].Player[i].Shirt = KOTeamBuffer[SelectTeam].Player[SelectedPlayer].Shirt;
                    KOTeamBuffer[SelectTeam].Player[SelectedPlayer].Shirt = KOTemp;

                    KOTemp = KOTeamBuffer[SelectTeam].Player[i].Hair;
                    KOTeamBuffer[SelectTeam].Player[i].Hair = KOTeamBuffer[SelectTeam].Player[SelectedPlayer].Hair;
                    KOTeamBuffer[SelectTeam].Player[SelectedPlayer].Hair = KOTemp;

                    KOTemp = KOTeamBuffer[SelectTeam].Player[i].Star;
                    KOTeamBuffer[SelectTeam].Player[i].Star = KOTeamBuffer[SelectTeam].Player[SelectedPlayer].Star;
                    KOTeamBuffer[SelectTeam].Player[SelectedPlayer].Star = KOTemp;

                    KOTemp = KOTeamBuffer[SelectTeam].Player[i].Pace;
                    KOTeamBuffer[SelectTeam].Player[i].Pace = KOTeamBuffer[SelectTeam].Player[SelectedPlayer].Pace;
                    KOTeamBuffer[SelectTeam].Player[SelectedPlayer].Pace = KOTemp;

                    KOTemp = KOTeamBuffer[SelectTeam].Player[i].Stamina;
                    KOTeamBuffer[SelectTeam].Player[i].Stamina = KOTeamBuffer[SelectTeam].Player[SelectedPlayer].Stamina;
                    KOTeamBuffer[SelectTeam].Player[SelectedPlayer].Stamina = KOTemp;

                    KOTemp = KOTeamBuffer[SelectTeam].Player[i].Resilience;
                    KOTeamBuffer[SelectTeam].Player[i].Resilience = KOTeamBuffer[SelectTeam].Player[SelectedPlayer].Resilience;
                    KOTeamBuffer[SelectTeam].Player[SelectedPlayer].Resilience = KOTemp;

                    KOTemp = KOTeamBuffer[SelectTeam].Player[i].Power;
                    KOTeamBuffer[SelectTeam].Player[i].Power = KOTeamBuffer[SelectTeam].Player[SelectedPlayer].Power;
                    KOTeamBuffer[SelectTeam].Player[SelectedPlayer].Power = KOTemp;

                    KOTemp = KOTeamBuffer[SelectTeam].Player[i].Keeping;
                    KOTeamBuffer[SelectTeam].Player[i].Keeping = KOTeamBuffer[SelectTeam].Player[SelectedPlayer].Keeping;
                    KOTeamBuffer[SelectTeam].Player[SelectedPlayer].Keeping = KOTemp;

                    KOTemp = KOTeamBuffer[SelectTeam].Player[i].Tackling;
                    KOTeamBuffer[SelectTeam].Player[i].Tackling = KOTeamBuffer[SelectTeam].Player[SelectedPlayer].Tackling;
                    KOTeamBuffer[SelectTeam].Player[SelectedPlayer].Tackling = KOTemp;

                    KOTemp = KOTeamBuffer[SelectTeam].Player[i].Passing;
                    KOTeamBuffer[SelectTeam].Player[i].Passing = KOTeamBuffer[SelectTeam].Player[SelectedPlayer].Passing;
                    KOTeamBuffer[SelectTeam].Player[SelectedPlayer].Passing = KOTemp;

                    KOTemp = KOTeamBuffer[SelectTeam].Player[i].Shooting;
                    KOTeamBuffer[SelectTeam].Player[i].Shooting = KOTeamBuffer[SelectTeam].Player[SelectedPlayer].Shooting;
                    KOTeamBuffer[SelectTeam].Player[SelectedPlayer].Shooting = KOTemp;

                    SelectedPlayer = -1;
                    return MENU_REDRAW;
                }
            }
        }

        if (!flag) {
            if (SelectedPlayer != -1 && MakingRun == -1) {
                KOTeamBuffer[SelectTeam].TacticBuffer[SelectTactic].Player[SelectedPlayer].x = x;
                KOTeamBuffer[SelectTeam].TacticBuffer[SelectTactic].Player[SelectedPlayer].y = y;

                if (KOTeamBuffer[SelectTeam].TacticBuffer[SelectTactic].Player[SelectedPlayer].dy > KOTeamBuffer[SelectTeam].TacticBuffer[SelectTactic].Player[SelectedPlayer].y) {
                    KOTeamBuffer[SelectTeam].TacticBuffer[SelectTactic].Player[SelectedPlayer].dx = 0;
                    KOTeamBuffer[SelectTeam].TacticBuffer[SelectTactic].Player[SelectedPlayer].dy = 0;
                }
                if (KOTeamBuffer[SelectTeam].TacticBuffer[SelectTactic].Player[SelectedPlayer].ry < KOTeamBuffer[SelectTeam].TacticBuffer[SelectTactic].Player[SelectedPlayer].y) {
                    KOTeamBuffer[SelectTeam].TacticBuffer[SelectTactic].Player[SelectedPlayer].rx = 0;
                    KOTeamBuffer[SelectTeam].TacticBuffer[SelectTactic].Player[SelectedPlayer].ry = 0;
                }

                SelectedPlayer = -1;
            }
        }
    } else if (MouseButtons & BUTTON_CIRCLE) {
        for (i = 1; i < 11; i++) {
            if (KOTeamBuffer[SelectTeam].TacticBuffer[SelectTactic].Player[i].x == x
                    && KOTeamBuffer[SelectTeam].TacticBuffer[SelectTactic].Player[i].y == y) {
                flag = TRUE;
                if (SelectedPlayer == -1) {
                    MakingRun = 1;
                    SelectedPlayer = i;
                    return MENU_REDRAW;
                } else {
                    if (y == KOTeamBuffer[SelectTeam].TacticBuffer[SelectTactic].Player[SelectedPlayer].y
                            && x == KOTeamBuffer[SelectTeam].TacticBuffer[SelectTactic].Player[SelectedPlayer].x) {
                        KOTeamBuffer[SelectTeam].TacticBuffer[SelectTactic].Player[SelectedPlayer].rx = 0;
                        KOTeamBuffer[SelectTeam].TacticBuffer[SelectTactic].Player[SelectedPlayer].ry = 0;
                        KOTeamBuffer[SelectTeam].TacticBuffer[SelectTactic].Player[SelectedPlayer].dx = 0;
                        KOTeamBuffer[SelectTeam].TacticBuffer[SelectTactic].Player[SelectedPlayer].dy = 0;
                    }
                    MakingRun = -1;
                    SelectedPlayer = -1;
                }
                return MENU_REDRAW;
            }
        }

        if (MakingRun != -1 && SelectedPlayer != -1) {
            if (y >= KOTeamBuffer[SelectTeam].TacticBuffer[SelectTactic].Player[SelectedPlayer].y) {
                KOTeamBuffer[SelectTeam].TacticBuffer[SelectTactic].Player[SelectedPlayer].rx = x;
                KOTeamBuffer[SelectTeam].TacticBuffer[SelectTactic].Player[SelectedPlayer].ry = y;
            } else {
                KOTeamBuffer[SelectTeam].TacticBuffer[SelectTactic].Player[SelectedPlayer].dx = x;
                KOTeamBuffer[SelectTeam].TacticBuffer[SelectTactic].Player[SelectedPlayer].dy = y;
            }
            MakingRun = -1;
            SelectedPlayer = -1;
            return MENU_REDRAW;
        }
    }

    return MENU_REDRAW;
}
