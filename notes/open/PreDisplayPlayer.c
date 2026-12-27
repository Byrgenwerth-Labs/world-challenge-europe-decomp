// PreDisplayPlayer (ko/polyman.c, 2560 bytes): 38 of 640 instructions differ, all of them only in the place on the stack
//
// OPEN: every instruction is there. Six addresses that are kept on the stack (0x57C to 0x598) stand in another order: that of player_view comes
// first here and last in the original. The compiler gives these places out in the order of a table whose size depends on the number of statements,
// and those that leave no code count, too. With 16 assignments more that nobody reads, 4 instructions differ (measured, a test only). So statements
// are missing here that left no code, and nothing shows what they were. Tried: PeopleScreenPoints[num] in place of screen_point (98), rect_size / 2
// with and without a variable of its own, the corners one from another or each from the centre (38 each).
/*
================
PreDisplayPlayer

Uses the pose from GetMotionFrames to prepare a visible player or referee and his shadows for drawing.
The three players nearest the camera's target keep their detailed models at any distance.
================
*/
void PreDisplayPlayer(int num)
{
    sceVu0FMATRIX world_screen;
    sceVu0FMATRIX player_world;
    sceVu0FMATRIX player_light;
    sceVu0FMATRIX work;
    sceVu0FMATRIX drop_shadow_matrix[4];
    sceVu0FMATRIX shadow_world[4];
    sceVu0FMATRIX shadow_screen[4];
    sceVu0FVECTOR FakeMotData;
    sceVu0FVECTOR shadow_light;
    int *ChildPtr;
    int PointNumber;
    int ShadowPointNumber;
    int i;
    int shadown;
    int model_used;
    sceVu0FMATRIX BodyPartLightMatrix;
    sceVu0FMATRIX BodyPartMatrix;
    OSMModelT *Monique;
    static sceVu0FVECTOR player_centre = { 0.0f, 368.0f, 0.0f, 1.0f };
    sceVu0FMATRIX player_screen;
    sceVu0FMATRIX player_view;
    sceVu0IVECTOR view_point;
    int *screen_point;    // our name
    int rect_size;
    XYT corners[4];
    int Flag;
    int Areas[4];
    float rot_ang;
    static sceVu0IVECTOR c01 = { 127, 127, 127, 127 };

    ObjectsOnScreen[num] = 0;
    if (sprite[num].MotionNum == -1) {
        return;
    }

    if (TimeOfDay == 0) {
        sceVu0DropShadowMatrix(drop_shadow_matrix[0], ShadowDayLight, 0.0f, 1000000.0f, 0.0f, 0);
    } else {
        for (shadown = 0; shadown < 4; shadown++) {
            shadow_light[0] = FloodlightPoss[shadown][0] - sprite[num].xpos;
            shadow_light[1] = FloodlightPoss[shadown][1];
            shadow_light[2] = FloodlightPoss[shadown][2] - sprite[num].ypos;
            shadow_light[3] = 0.0f;
            sceVu0DropShadowMatrix(drop_shadow_matrix[shadown], shadow_light, 0.0f, 1000000.0f, 0.0f, 0);
        }
    }

    sceVu0UnitMatrix(work);
    rot_ang = (256 - (sprite[num].MotionDir & 0xFF)) * (6.2831855f / 256);
    if (rot_ang > 3.1415927f) {
        rot_ang -= 6.2831855f;
    }
    sceVu0RotMatrixY(player_world, work, rot_ang);

    FakeMotData[0] = (sprite[num].xpos - CENTRELINE_X) * 8;
    FakeMotData[1] = 0.0f;
    FakeMotData[2] = (sprite[num].ypos - CENTRELINE_Y) * 8;

    for (shadown = 0; shadown < NumShadows; shadown++) {
        sceVu0MulMatrix(shadow_world[shadown], drop_shadow_matrix[shadown], player_world);
        sceVu0TransMatrix(shadow_world[shadown], shadow_world[shadown], FakeMotData);
    }

    sceVu0MulMatrix(player_light, NormalLight, player_world);
    sceVu0TransMatrix(player_world, player_world, FakeMotData);

    sceVu0MulMatrix(world_screen, view_screen, world_view);
    sceVu0MulMatrix(player_screen, world_screen, player_world);
    for (shadown = 0; shadown < NumShadows; shadown++) {
        sceVu0MulMatrix(shadow_screen[shadown], world_screen, shadow_world[shadown]);
    }

    sceVu0MulMatrix(player_view, world_view, player_world);
    sceVu0RotTransPers(view_point, player_view, player_centre, 0);
    if (view_point[2] <= -736) {
        return;
    }

    // The square is one player high. Depth and screen coordinates both have four fractional bits.
    rect_size = camera_lens * 736.0f * 16 * 16 / view_point[2];
    screen_point = PeopleScreenPoints[num];
    sceVu0RotTransPers(screen_point, player_screen, player_centre, 0);

    corners[0].X = screen_point[0] - rect_size / 2;
    corners[0].Y = screen_point[1] - rect_size / 2;
    corners[1].X = screen_point[0] + rect_size / 2;
    corners[1].Y = screen_point[1] - rect_size / 2;
    corners[2].X = screen_point[0] - rect_size / 2;
    corners[2].Y = screen_point[1] + rect_size / 2;
    corners[3].X = screen_point[0] + rect_size / 2;
    corners[3].Y = screen_point[1] + rect_size / 2;

    for (i = 0; i < 4; i++) {
        if (corners[i].X < (2048 - 320) * 16) {
            Flag = 1;
        } else if (corners[i].X >= (2048 + 320) * 16) {
            Flag = 4;
        } else {
            Flag = 0;
        }

        if (corners[i].Y < (2048 - 128) * 16) {
            Flag |= 2;
        } else if (corners[i].Y >= (2048 + 128) * 16) {
            Flag |= 8;
        }
        Areas[i] = Flag2Area[Flag];
    }

    // The diagonal also catches a square whose four edges lie beyond the screen.
    if (!(DrawTable[Areas[0]][Areas[1]] || DrawTable[Areas[0]][Areas[2]] ||
            DrawTable[Areas[1]][Areas[3]] || DrawTable[Areas[2]][Areas[3]] ||
            DrawTable[Areas[0]][Areas[3]])) {
        return;
    }

    ObjectsOnScreen[num] = 1;
    NumPeopleObjectsOnScreen++;

    ObjectsOnScreenButClipped[num] = view_point[2] <= 8832;
    if (ObjectsOnScreenButClipped[num]) {
        NumObjectsOnScreenButClipped++;
    }

    if (num == NearestPlayers[0] || num == NearestPlayers[1] || num == NearestPlayers[2]) {
        model_used = DetailLevel2PlayerModel[num][0];
    } else if (rect_size < 2500) {
        model_used = DetailLevel2PlayerModel[num][1];
    } else {
        model_used = DetailLevel2PlayerModel[num][0];
    }

    Monique = &OSMModel[model_used];
    ModelsOnScreen[model_used]++;
    ObjectModelsOnScreen[num] = model_used;

    ChildPtr = Monique->Children;
    PointNumber = 0;
    ShadowPointNumber = 0;

    for (i = 0; i < 18; i++) {
        // Each list ends with -1, even for a part with no children.
        while (*ChildPtr != -1) {
            sceVu0ApplyMatrix(FakeMotData, CurrentPlayerFrameMatrices[num][i],
                    Monique->Points[Monique->RotationNum2ParentPoint[*ChildPtr]]);
            sceVu0TransMatrix(CurrentPlayerFrameMatrices[num][*ChildPtr], CurrentPlayerFrameMatrices[num][*ChildPtr], FakeMotData);
            ChildPtr++;
        }
        ChildPtr++;

        if (Monique->PointsPerRotationNum[i]) {
            sceVu0MulMatrix(BodyPartMatrix, player_screen, CurrentPlayerFrameMatrices[num][i]);
            sceVu0MulMatrix(BodyPartLightMatrix, player_light, CurrentPlayerFrameMatrices[num][i]);

            if (ObjectsOnScreenButClipped[num]) {
                SilverAndGold((u_long128 *) &ScreenClean[num][PointNumber], BodyPartMatrix,
                        &Monique->Points[PointNumber], &Monique->Normals[PointNumber],
                        BodyPartLightMatrix, LightColours, ClipVector, Monique->PointsPerRotationNum[i]);
            } else if (model_used == 5) {
                ALifeApart((u_long128 *) &ScreenClean[num][PointNumber], BodyPartMatrix,
                        &Monique->Points[PointNumber], &c01, Monique->PointsPerRotationNum[i]);
            } else {
                Ignarus((u_long128 *) &ScreenClean[num][PointNumber], BodyPartMatrix,
                        &Monique->Points[PointNumber], &Monique->Normals[PointNumber],
                        BodyPartLightMatrix, LightColours, Monique->PointsPerRotationNum[i]);
            }
            PointNumber += Monique->PointsPerRotationNum[i];
        }

        if (OSMShadowModel[0].PointsPerRotationNum[i]) {
            for (shadown = 0; shadown < NumShadows; shadown++) {
                sceVu0MulMatrix(BodyPartMatrix, shadow_screen[shadown], CurrentPlayerFrameMatrices[num][i]);

                if (ObjectsOnScreenButClipped[num]) {
                    TheModernThings((u_long128 *) &ScreenShadow[num * 4 + shadown][ShadowPointNumber], BodyPartMatrix,
                            &OSMShadowModel[0].Points[ShadowPointNumber], ClipVector, OSMShadowModel[0].PointsPerRotationNum[i]);
                } else {
                    sceVu0RotTransPersN(&ScreenShadow[num * 4 + shadown][ShadowPointNumber], BodyPartMatrix,
                            &OSMShadowModel[0].Points[ShadowPointNumber], OSMShadowModel[0].PointsPerRotationNum[i], 1);
                }
            }
            ShadowPointNumber += OSMShadowModel[0].PointsPerRotationNum[i];
        }
    }
}
