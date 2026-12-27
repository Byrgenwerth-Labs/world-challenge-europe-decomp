// gfxdata.c -- twelve small pictures with 64 colours each, drawn dot by dot from the file GFXGEN.DAT

#include "common.h"

// where the pictures are in GFXGEN.DAT; GfxGen_Initialise works out the offsets
GfxGen_IconListT GfxGen_IconList[12] = {
    { 81, 33, 0, 0 },
    { 81, 33, 0, 0 },
    { 81, 33, 0, 0 },
    { 81, 33, 0, 0 },
    { 81, 33, 0, 0 },
    { 81, 33, 0, 0 },
    { 81, 33, 0, 0 },
    { 81, 33, 0, 0 },
    { 81, 33, 0, 0 },
    { 57, 29, 0, 0 },
    { 43, 25, 0, 0 },
    { 81, 35, 0, 0 }
};
static byte *GfxGen_Data;
static int GfxGen_Palette[256];

/*
================
GfxGen_DrawGraphic

Draws a picture with one byte for each dot. Colour 0 is left out, so the background shows through.
================
*/
void GfxGen_DrawGraphic(short x, short y, short w, short h, byte *data, int *palette)
{
    short i;
    short j;
    short temp;

    for (i = 0; i < h; i++) {
        for (j = 0; j < w; j++) {
            temp = *data;
            data++;
            if (temp != 0) {
                DoColour(2, palette[temp]);
                DoDot(x + j, y + i * 2);
            }
        }
    }
}

/*
================
GfxGen_Initialise

Loads GFXGEN.DAT and works out where in it each picture is: first come all the palettes, then the
pictures one behind the other.
================
*/
void GfxGen_Initialise(void)
{
    int offset;
    int filesize;
    int i;                     // our name
    GfxGen_IconListT *item;    // our name

    filesize = ReadWholeFile("\\GFXGEN.DAT;1", &GfxGen_Data, MEMORY_MANUAL_NO_MOVE);

    offset = 0;
    for (i = 0; i < 12; i++) {
        item = &GfxGen_IconList[i];
        item->paloffset = offset;
        offset += 64 * 3;
    }
    for (i = 0; i < 12; i++) {
        item = &GfxGen_IconList[i];
        item->gfxoffset = offset;
        offset += item->w * item->h;
    }

    if (offset != filesize) {
        ExitPrintf("Error: GfxGen_Initialise(): file size was %d, should be %d\n", filesize, offset);
    }
}

/*
================
GfxGen_Uninitialise

Gives the memory of the pictures back
================
*/
void GfxGen_Uninitialise(void)
{
    FreeMemory(&GfxGen_Data);
}

/*
================
GfxGen_WorkOutGraphic

Draws one of the twelve pictures with its palette. The file has 6 bits for each of red, green and blue.
================
*/
void GfxGen_WorkOutGraphic(short x, short y, short graphno)
{
    byte *graphdata;
    int i;
    GfxGen_IconListT *item;
    byte *palettedata;    // our name

    item = &GfxGen_IconList[graphno];
    graphdata = &GfxGen_Data[item->gfxoffset];
    palettedata = &GfxGen_Data[item->paloffset];
    for (i = 0; i < 64; i++) {
        GfxGen_Palette[i] = (palettedata[i * 3] << 2) + (palettedata[i * 3 + 1] << 10) + (palettedata[i * 3 + 2] << 18);
    }
    GfxGen_DrawGraphic(x, y, item->w, item->h, graphdata, GfxGen_Palette);
}

/*
================
GfxGen_MakePaletteSpread

Fills a part of the palette with an even change from one colour to another
================
*/
void GfxGen_MakePaletteSpread(int first, int num, int r1, int g1, int b1, int r2, int g2, int b2)
{
    int i;
    int r;
    int g;
    int b;

    for (i = 0; i < num; i++) {
        r = r1 + (r2 - r1) * i / num;
        g = g1 + (g2 - g1) * i / num;
        b = b1 + (b2 - b1) * i / num;
        GfxGen_Palette[first + i] = r + (g << 8) + (b << 16);
    }
}
