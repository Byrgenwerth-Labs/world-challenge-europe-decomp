// DisplayFlares (ko/stadium.c, 1664 bytes): 5 of 416 instructions differ, all of them only in the place on the stack
//
// OPEN: two addresses that are kept on the stack (0x598 and 0x59C) are exchanged, probably for the same reason as in PreDisplayPlayer. Tried: the
// five conditions one by one (5), in two and three groups (15, 21), NumFlares in place of good_flares in the loops (5, 38).
/*
================
DisplayFlares

Draws the stadium flares in front of the camera and within the screen limits.
They turn and change size with the viewing angle.
================
*/
void DisplayFlares(void)
{
    u_int *gif_ptr;
    int actual_length;
    int flare;
    int good_flares;
    sceVu0IVECTOR flare_screen[32];
    sceVu0IVECTOR flare_view[32];
    sceVu0FVECTOR flare_vector;
    float flare_sizes[32];
    float flare_angles[32];
    float flare_size;
    float a_squared;
    int flares_on_screen[32];
    int num_flares_on_screen;

    gif_ptr = (u_int *) (((u_int) FlaresAndPieces & 0x0FFFFFFF) | 0x20000000);
    gif_ptr += 20;    // Skip the drawing settings to reach the tag for the flares.

    num_flares_on_screen = 0;
    good_flares = NumFlares;

    for (flare = 0; flare < good_flares; flare++) {
        flares_on_screen[flare] = 0;
    }

    for (flare = 0; flare < good_flares; flare++) {
        sceVu0RotTransPers(flare_screen[flare], VU1_DMA_WorldScreenMatrix, FlarePosns[flare].Position, 0);
        sceVu0RotTransPers(flare_view[flare], world_view, FlarePosns[flare].Position, 0);

        // The screen is centred at (2048, 2048). The coordinates are in sixteenths of a pixel.
        if (flare_view[flare][2] <= 0 ||
                flare_screen[flare][0] < (2048 - 690) * 16 ||
                flare_screen[flare][0] >= (2048 + 690) * 16 ||
                flare_screen[flare][1] < (2048 - 281) * 16 ||
                flare_screen[flare][1] >= (2048 + 281) * 16) {
            continue;
        }

        flares_on_screen[flare] = 1;
        num_flares_on_screen++;

        flare_vector[0] = CameraDirection[0] - FlarePosns[flare].Direction[0];
        flare_vector[1] = CameraDirection[1] - FlarePosns[flare].Direction[1];
        flare_vector[2] = CameraDirection[2] - FlarePosns[flare].Direction[2];

        // For unit directions, (2 - a_squared) / 2 is the cosine of the viewing angle.
        a_squared = flare_vector[0] * flare_vector[0] + flare_vector[1] * flare_vector[1] + flare_vector[2] * flare_vector[2];
        flare_sizes[flare] = fabs((2.0 - a_squared) * 0.5) * FlarePosns[flare].Bigness + 100.0;
        flare_angles[flare] = acos((2.0 - a_squared) * 0.5);
    }

    *(u_long *) gif_ptr = SCE_GIF_SET_TAG(num_flares_on_screen, 1, 0, 0, 0, 8);
    gif_ptr += 4;

    for (flare = 0; flare < NumFlares; flare++) {
        if (flares_on_screen[flare]) {
            // Both the view depth and the screen coordinates are in sixteenths.
            flare_size = flare_sizes[flare] * camera_lens * 16.0f * 16.0f / flare_view[flare][2];

            // Keep the texture coordinates and draw flags from InitFlareDisplay.
            // The horizontal scale is twice the vertical scale, as in ViewScreenMatrices.
            gif_ptr += 4;
            *gif_ptr++ = flare_screen[flare][0] + (int) (flare_size * cos(flare_angles[flare]) * 2.0);
            *gif_ptr++ = flare_screen[flare][1] + (int) (flare_size * sin(flare_angles[flare]));
            *gif_ptr = flare_screen[flare][2];

            gif_ptr += 6;
            *gif_ptr++ = flare_screen[flare][0] + (int) (flare_size * cos(flare_angles[flare] + 1.5707964f) * 2.0);
            *gif_ptr++ = flare_screen[flare][1] + (int) (flare_size * sin(flare_angles[flare] + 1.5707964f));
            *gif_ptr = flare_screen[flare][2];

            gif_ptr += 6;
            *gif_ptr++ = flare_screen[flare][0] + (int) (flare_size * cos(flare_angles[flare] - 1.5707964f) * 2.0);
            *gif_ptr++ = flare_screen[flare][1] + (int) (flare_size * sin(flare_angles[flare] - 1.5707964f));
            *gif_ptr = flare_screen[flare][2];

            gif_ptr += 6;
            *gif_ptr++ = flare_screen[flare][0] + (int) (flare_size * cos(flare_angles[flare] + 3.1415927f) * 2.0);
            *gif_ptr++ = flare_screen[flare][1] + (int) (flare_size * sin(flare_angles[flare] + 3.1415927f));
            *gif_ptr = flare_screen[flare][2];
            gif_ptr += 2;
        }
    }

    gif_ptr = (u_int *) ((u_int) gif_ptr & 0x0FFFFFFF);
    actual_length = (u_int) gif_ptr - (u_int) FlaresAndPieces;
    sceDmaSendN(dmaGif, FlaresAndPieces, actual_length / 16);
}
