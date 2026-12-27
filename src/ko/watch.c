// watch.c -- the picture of the match: the camera, the display, and what is written and drawn over it

#include "common.h"

#define SCREEN_X (2048 - 640 / 2)
#define SCREEN_Y (2048 - 256 / 2)
#define GIF_CHAIN_SIZE 0x3FC00

// where the pictures and their palettes stand in the memory of the GS, in blocks of 256 bytes
#define MISCGFX_PICTURE 0x36EE
#define MISCGFX_PALETTES 7872
#define FONT_PICTURE 0x37EE
#define FONT_PALETTES 7904

static void HoldYourHorses(void);
static void ProcessReplayInput(void);
static void WatchInput(void);
static void InitMiscGfxDrawing(void);
static void UninitMiscGfxDrawing(void);
static void ReinitMiscGfxDrawing(void);
static void MiscGfx(u_int **pgif_ptr, short gfx, int x, int y);
static void MiscGfxBit(u_int **pgif_ptr, short gfx, int x, int y, int n, int of);
static void ElOjoDelCulo(u_int **pgif_ptr, int x, int y, int w, int h);
static void IGTextCol(u_int **pgif_ptr, int col);
static void IGText(u_int **pgif_ptr, byte *text, int x, int y);
static short GetWidth_IGText(byte *text);
static void IGTextR(u_int **pgif_ptr, byte *text, int x, int y);
static void IGTextC(u_int **pgif_ptr, byte *text, int x, int y);
static void HePedidoDosCervezasYMeHaDadoDosCerezas(u_int **pgif_ptr, int x, int y, int w, int h, KitBallColoursT *TL,
        KitBallColoursT *TR, KitBallColoursT *BL, KitBallColoursT *BR);
static void IGFilledBox(u_int **pgif_ptr, int x, int y, int w, int h);
static void DrawWatchPanels(void);
static void DrawMiniScannerLine(u_int **pgif_ptr, int y1, int x1, int y2, int x2);
static void Draw3DMiniScannerLine(u_int **pgif_ptr, int x1, int y1, int x2, int y2);
static void Draw3DMiniScanner(u_int **pgif_ptr);
static void StartIGText(u_int **pgif_ptr);
static void DrawMiniScanner(u_int **pgif_ptr);
static short DrawPopUpBoxCentre(short x, short y, short w, short h, u_int **pgif_ptr, short fade, short item);
static void PopupMenuText(short xpos, short ypos, u_int **pgif_ptr, short Selected);
static void PopupMenuTextYesNo(short xpos, short ypos, u_int **pgif_ptr, short Selected);
static void PopupMenuTextHackScore(short xpos, short ypos, u_int **pgif_ptr, short Selected);
static void DrawBoxCentre(short x, short y, short w, short h, u_int **pgif_ptr);

static sceVu0FVECTOR camera_p = { 0.0f, 0.0f, -1849.0f };
static sceVu0FVECTOR camera_rot = { 0.227f };
sceVu0FVECTOR camera_zd = { 0.0f, 0.0f, 1.0f, 1.0f };
sceVu0FVECTOR camera_yd = { 0.0f, -1.0f, 0.0f, 1.0f };
float camera_lens = 512.0f;
int FreeCamOn = 0;
static const int Speeds[3] = { 1, 2, 4 };
sceVu0FMATRIX world_view;
sceVu0FMATRIX view_screen;
int MissingControllers;
short TimeOfDay;
short GrassCondition;
short GrassPattern;
short StandTypes[4];
short BallTexture;
short GoalPostStyle;
short NetTexture;
static sceGsDBuff db;
u_int g_field;
static sceGsDBuff *p_db;
sceGsDBuff clearz_db;
sceGsDBuff *p_clearz_db;
static short CurrentAlphaForMiscGfx;
static short CamViewBackup;
static int LogicCounter;    // nothing reads it
static int QWatchSpeed;
static short BottomPanelMessageNum;
static long HorsesHeldUntil;
static short TextCols[2];    // nothing reads it
static short HumanTeam;
static KitBallColoursT Cols[2][2];
static short current_goals[2];
static byte *PreloadedMiscgfxTextures;
static byte *PreloadedFontTextures;
static u_int *BitsAndPieces;
static int LaMariposaQuiereCasarseConmigo;
static int IGFontNum;
static int FillLastDrawn;
static int MINI_SCANNER_W;
static int MINI_SCANNER_H;
static sceVu0FMATRIX ThreeDMiniScannerMtx;

/*
================
HoldYourHorses

Keeps the message at the bottom of the picture for 125 more ticks. Nobody calls it.
================
*/
static void HoldYourHorses(void)
{
    HorsesHeldUntil = InterruptCounter + 125;
}

/*
================
ProcessReplayInput

The buttons of the replay: left and right choose one of its seven keys, X presses it. A key that is held down counts once.
================
*/
static void ProcessReplayInput(void)
{
    static short ButtonDown;
    u_int paddatan;

    if (ReplayJoyNo == 0) {
        paddatan = paddata;
    } else {
        paddatan = paddata2;
    }

    if ((paddatan & SCE_PADLleft) && ReplayStyle != 4) {
        if (!ButtonDown) {
            if (ReplayHighLight > 0) {
                ReplayHighLight--;
            } else {
                ReplayHighLight = 6;
            }
            ButtonDown = 1;
        }
    } else if ((paddatan & SCE_PADLright) && ReplayStyle != 4) {
        if (!ButtonDown) {
            ReplayHighLight = (ReplayHighLight + 1) % 7;
            ButtonDown = 1;
        }
    } else if ((paddatan & SCE_PADRdown) && ReplayStyle != 4) {
        if (!ButtonDown) {
            ReplayType = ReplayHighLight;
            ButtonDown = 1;
            ReplayStep_HoldBut = 0;
        }
    } else {
        ButtonDown = 0;
    }
}

/*
================
WatchInput

Reads the pads for this frame, for the replay first if one is shown
================
*/
static void WatchInput(void)
{
    if (ReplayOn != 0) {
        ProcessReplayInput();
    }
    ProcessInput(0);
}

/*
================
ApplyViewPoint

Puts the camera at a place above the pitch. ang1 is the direction in which it looks, ang2 how far down, both in radians;
lens_w is the length of its lens, 1 for the normal picture.
================
*/
void ApplyViewPoint(float camx, float camy, float camz, float ang1, float ang2, float lens_w)
{
    ang1 += 3.1415927f;
    ang2 = 1.5707964f - ang2;
    while (ang1 > 3.1415927f) {
        ang1 -= 6.2831855f;
    }
    while (ang1 < -3.1415927f) {
        ang1 += 6.2831855f;
    }
    while (ang2 > 3.1415927f) {
        ang2 -= 6.2831855f;
    }
    while (ang2 < -3.1415927f) {
        ang2 += 6.2831855f;
    }

    camera_p[0] = (camx - CENTRELINE_X) * 8.0f;
    camera_p[1] = camz * 8.0f;
    camera_p[2] = (camy - CENTRELINE_Y) * 8.0f;
    camera_rot[0] = ang2;
    camera_rot[1] = ang1;
    camera_lens = lens_w * 512.0f;

    sceVu0RotCameraMatrix(world_view, camera_p, camera_zd, camera_yd, camera_rot);
    ViewScreenMatrices(camera_lens);
}

/*
================
UpdateWatchDisplay

Shows one frame of the match: waits for the television, swaps the two pictures and draws the next one
================
*/
void UpdateWatchDisplay(void)
{
    u_int field;

    WatchGameControllerChecking();
    LogicCounter = 0;
    if (BottomPanelMessageNum >= 0 && InterruptCounter > HorsesHeldUntil) {
        BottomPanelMessageNum = -1;
    }

    ProcessViewPoint();
    field = sceGsSyncV(0);
    if (match_portion == 4 && QWatchSpeed) {
        QWatchSpeed = 0;
    }
    g_field = field;
    WatchInput();

    sceGsSwapDBuff(p_db, field == 0);
    sceGsSetHalfOffset((field & 1) ? &p_db->draw0 : &p_db->draw1, 2048, 2048, 1 - field);

    DrawStadium();
    DrawPolymen();
    DrawWatchPanels();
}

/*
================
InitMiscGfxDrawing

Loads the small pictures and the letters that are shown over the match, and gets the memory for drawing them
================
*/
static void InitMiscGfxDrawing(void)
{
    AllocateMemory(&BitsAndPieces, GIF_CHAIN_SIZE, MEMORY_MANUAL_NO_MOVE);
    memset(BitsAndPieces, 0, GIF_CHAIN_SIZE);
    ReadWholeFile("\\STAD\\TEXS\\MISCGFX.DAT;1", &PreloadedMiscgfxTextures, MEMORY_MANUAL_FREE);
    ReadWholeFile("\\IGFONTS.DAT;1", &PreloadedFontTextures, MEMORY_MANUAL_FREE);
}

/*
================
UninitMiscGfxDrawing

Gives back what InitMiscGfxDrawing has got
================
*/
static void UninitMiscGfxDrawing(void)
{
    FreeMemory(&PreloadedMiscgfxTextures);
    FreeMemory(&PreloadedFontTextures);
    FreeMemory(&BitsAndPieces);
}

static char FontCols[7][4] = {
    { 80, 80, 80, 70 },
    { 100, 100, 50, 90 },
    { 100, 100, 100, 40 },
    { 75, 75, 95, 95 },
    { 50, 50, 95, 100 },
    { 80, 80, 80, 85 },
    { 0, 0, 0, 85 }
};

/*
================
ReinitMiscGfxDrawing

Copies the small pictures and the letters into the memory of the GS. The letters get seven palettes, one for each colour of
FontCols, in which they fade from clear to full.
================
*/
static void ReinitMiscGfxDrawing(void)
{
    int i;
    byte *My_texture1;
    sceGsLoadImage pTex;
    u_char *TempFontBuffer;
    u_int font_palette[16];
    short paln;
    u_int alpha;

    CurrentAlphaForMiscGfx = 60;
    My_texture1 = PreloadedMiscgfxTextures;
    sceGsSetDefLoadImage(&pTex, MISCGFX_PICTURE, 8, SCE_GS_PSMT8, 0, 0, 512, 128);
    FlushCache(WRITEBACK_DCACHE);
    sceGsExecLoadImage(&pTex, (u_long128 *) My_texture1);
    sceGsSyncPath(0, 0);

    My_texture1 += 0x10000;
    LoadTexmakePalFileBit(My_texture1, 16, MISCGFX_PALETTES);

    TempFontBuffer = PreloadedFontTextures;
    sceGsSetDefLoadImage(&pTex, FONT_PICTURE, 4, SCE_GS_PSMT4, 0, 0, 256, 256);
    FlushCache(WRITEBACK_DCACHE);
    sceGsExecLoadImage(&pTex, (u_long128 *) TempFontBuffer);
    sceGsSyncPath(0, 0);

    for (paln = 0; paln < 7; paln++) {
        int r = FontCols[paln][0] * 255 / 100;    // our name
        int g = FontCols[paln][1] * 255 / 100;    // our name
        int b = FontCols[paln][2] * 255 / 100;    // our name

        for (i = 0; i < 16; i++) {
            alpha = FontCols[paln][3] * 127 / 1600 * i;
            font_palette[i] = (alpha << 24) + r + ((g << 8) + (b << 16));
        }
        sceGsSetDefLoadImage(&pTex, FONT_PALETTES + paln, 1, SCE_GS_PSMCT32, 0, 0, 8, 2);
        FlushCache(WRITEBACK_DCACHE);
        sceGsExecLoadImage(&pTex, (u_long128 *) font_palette);
        sceGsSyncPath(0, 0);
    }
}

/*
================
UninitWatch

Frees everything that the picture of the match has loaded
================
*/
void UninitWatch(void)
{
    UninitStadium();
    UninitPolymanDrawing();
    UninitMiscGfxDrawing();
}

/*
================
InterlacedMode

Sets the GS to a PAL picture of two half frames and starts the timer anew
================
*/
void InterlacedMode(void)
{
    sceGsResetGraph(0, SCE_GS_INTERLACE, SCE_GS_PAL, SCE_GS_FRAME);
    sceGsResetPath();
    sceDmaReset(1);
    InitInterruptCounter();
}

/*
================
InitWatch

Gets everything ready for showing a match: takes over what was chosen for the stadium, the pitch, the ball and the goals,
sets up the two pictures and loads the players, the stadium and the small pictures.
================
*/
void InitWatch(void)
{
    short i;
    EnterGameInfoT *Enter;

    if (MenuSystemOperational) {
        DestroySetOfMenus();
    }

    Enter = GetEnterInfo();
    TimeOfDay = Enter->LookOptions.StadiumInfo.NightFlag;
    GrassCondition = rand() % 3;
    GrassPattern = Enter->LookOptions.PitchPattern;
    StandTypes[0] = Enter->LookOptions.StadiumInfo.StadiumLevel[0];
    StandTypes[1] = Enter->LookOptions.StadiumInfo.StadiumLevel[2];
    StandTypes[2] = Enter->LookOptions.StadiumInfo.StadiumLevel[1];
    StandTypes[3] = Enter->LookOptions.StadiumInfo.StadiumLevel[3];
    BallTexture = Enter->LookOptions.Ball;
    GoalPostStyle = Enter->LookOptions.Goal;
    NetTexture = 0;

    p_db = (sceGsDBuff *) (((u_int) &db & 0x0FFFFFFF) | 0x20000000);
    p_clearz_db = (sceGsDBuff *) (((u_int) &clearz_db & 0x0FFFFFFF) | 0x20000000);
    sceGsSetDefDBuff(&db, SCE_GS_PSMCT32, 640, 256, 3, SCE_GS_PSMZ32, SCE_GS_CLEAR);

    clearz_db = db;
    clearz_db.clear0.testa.ATE = 1;
    clearz_db.clear0.testa.ATST = 6;
    clearz_db.clear0.testa.AREF = 0;
    clearz_db.clear0.testa.AFAIL = 2;
    clearz_db.clear1.testa.ATE = 1;
    clearz_db.clear1.testa.ATST = 6;
    clearz_db.clear1.testa.AREF = 0;
    clearz_db.clear1.testa.AFAIL = 2;
    clearz_db.clear0.rgbaq.A = 0;
    clearz_db.clear1.rgbaq.A = 0;

    InitStadiumDrawing();
    InitPolymanDrawing();
    InitMiscGfxDrawing();
    InitCameraView();

    LogicCounter = 0;
    QWatchSpeed = 2;
    BottomPanelMessageNum = -1;
    if (Enter->TeamInfo[0].HumanManaged) {
        HumanTeam = 0;
    } else {
        HumanTeam = 1;
    }

    Cols[0][0] = Enter->TeamInfo[0].PrimaryShirtCols[0];
    Cols[0][1] = Enter->TeamInfo[0].PrimaryShirtCols[1];
    Cols[1][0] = Enter->TeamInfo[1].PrimaryShirtCols[0];
    Cols[1][1] = Enter->TeamInfo[1].PrimaryShirtCols[1];
    if (HumanTeam == 0) {
        TextCols[0] = 1;
        TextCols[1] = 0;
    } else {
        TextCols[0] = 0;
        TextCols[1] = 1;
    }

    for (i = 0; i < 2; i++) {
        DrawPopUpBoxCentre(-1, -1, -1, -1, NULL, -1, i);
    }
}

/*
================
ReinitWatch

Fills the memory of the GS again after something else has used it, and sets the colour of the sky for day or night. Without
load_textures the pictures stay as they are.
================
*/
void ReinitWatch(int load_textures)
{
    if (TimeOfDay == 0) {
        *(u_long *) &db.clear0.rgbaq = SCE_GS_SET_RGBAQ(20, 88, 127, 128, 0x3F800000);
        *(u_long *) &db.clear1.rgbaq = SCE_GS_SET_RGBAQ(20, 88, 127, 128, 0x3F800000);
    } else {
        *(u_long *) &db.clear0.rgbaq = SCE_GS_SET_RGBAQ(10, 44, 63, 128, 0x3F800000);
        *(u_long *) &db.clear1.rgbaq = SCE_GS_SET_RGBAQ(10, 44, 63, 128, 0x3F800000);
    }

    ReinitStadiumDrawing(load_textures);
    ReinitPolymanDrawing(load_textures);
    if (load_textures) {
        ReinitMiscGfxDrawing();
    }
    current_goals[0] = gamegoals[0];
    current_goals[1] = gamegoals[1];
}

static TexInfoT MiscGfxInfo[15] = {
    { 194, 0, 16, 21, 0, 2 },
    { 210, 0, 16, 21, 2, 2 },
    { 126, 0, 68, 21, 4, 2 },
    { 226, 0, 16, 16, 6, 2 },
    { 242, 0, 16, 16, 8, 2 },
    { 258, 0, 16, 16, 10, 2 },
    { 274, 0, 16, 16, 12, 2 },
    { 290, 0, 16, 16, 14, 2 },
    { 306, 0, 16, 16, 16, 2 },
    { 322, 0, 16, 16, 18, 2 },
    { 338, 0, 16, 16, 20, 2 },
    { 354, 0, 16, 16, 22, 2 },
    { 370, 0, 16, 16, 24, 2 },
    { 386, 0, 16, 16, 26, 2 },
    { 0, 0, 126, 42, 28, 2 }
};

/*
================
MiscGfx

Draws one of the small pictures of MiscGfxInfo, a little transparent. This and the functions below write what they draw at
*pgif_ptr and move the pointer behind it; DrawWatchPanels sends all of it.
================
*/
static void MiscGfx(u_int **pgif_ptr, short gfx, int x, int y)
{
    TexInfoT *info;

    info = &MiscGfxInfo[gfx];
    *(u_long *) *pgif_ptr = SCE_GIF_SET_TAG(1, 0, 1, SCE_GS_SET_PRIM(6, 0, 1, 0, 1, 0, 1, 0, 0), 0, 6);
    *pgif_ptr += 2;
    *(u_long *) *pgif_ptr = 0x43431E;    // a register and its value, colour, two corners with their places in the picture
    *pgif_ptr += 2;
    *(u_long *) *pgif_ptr = SCE_GS_SET_TEX0(MISCGFX_PICTURE, 8, SCE_GS_PSMT8, 9, 7, 1, 0, MISCGFX_PALETTES + gfx * 2,
            SCE_GS_PSMCT16, 0, 0, 1);
    *pgif_ptr += 2;
    *(u_long *) *pgif_ptr = SCE_GS_TEX0_1;
    *pgif_ptr += 2;
    *(*pgif_ptr)++ = 127;
    *(*pgif_ptr)++ = 127;
    *(*pgif_ptr)++ = 127;
    *(*pgif_ptr)++ = CurrentAlphaForMiscGfx;
    *(*pgif_ptr)++ = info->U * 16 + 8;
    *(*pgif_ptr)++ = info->V * 16 + 8;
    *pgif_ptr += 2;
    *(*pgif_ptr)++ = (x + SCREEN_X) * 16;
    *(*pgif_ptr)++ = (y + SCREEN_Y) * 16;
    *(*pgif_ptr)++ = 0;
    *(*pgif_ptr)++ = 0;
    *(*pgif_ptr)++ = (info->U + info->Width) * 16 + 8;
    *(*pgif_ptr)++ = (info->V + info->Height) * 16 + 8;
    *pgif_ptr += 2;
    *(*pgif_ptr)++ = (x + SCREEN_X + info->Width) * 16;
    *(*pgif_ptr)++ = (y + SCREEN_Y + info->Height) * 16;
    *(*pgif_ptr)++ = 0;
    *(*pgif_ptr)++ = 0;
}

/*
================
MiscGfxBit

Draws the part n of a small picture that is cut into `of` parts side by side. Nobody calls it.
================
*/
static void MiscGfxBit(u_int **pgif_ptr, short gfx, int x, int y, int n, int of)
{
    TexInfoT *info;

    info = &MiscGfxInfo[gfx];
    *(u_long *) *pgif_ptr = SCE_GIF_SET_TAG(1, 0, 1, SCE_GS_SET_PRIM(6, 0, 1, 0, 0, 0, 1, 0, 0), 0, 6);
    *pgif_ptr += 2;
    *(u_long *) *pgif_ptr = 0x43431E;    // a register and its value, colour, two corners with their places in the picture
    *pgif_ptr += 2;
    *(u_long *) *pgif_ptr = SCE_GS_SET_TEX0(MISCGFX_PICTURE, 8, SCE_GS_PSMT8, 9, 7, 1, 0, MISCGFX_PALETTES + gfx * 2,
            SCE_GS_PSMCT16, 0, 0, 1);
    *pgif_ptr += 2;
    *(u_long *) *pgif_ptr = SCE_GS_TEX0_1;
    *pgif_ptr += 2;
    *(*pgif_ptr)++ = 127;
    *(*pgif_ptr)++ = 127;
    *(*pgif_ptr)++ = 127;
    *(*pgif_ptr)++ = 127;
    *(*pgif_ptr)++ = (info->U + n * info->Width / of) * 16 + 8;
    *(*pgif_ptr)++ = info->V * 16 + 8;
    *pgif_ptr += 2;
    *(*pgif_ptr)++ = (x + SCREEN_X) * 16;
    *(*pgif_ptr)++ = (y + SCREEN_Y) * 16;
    *(*pgif_ptr)++ = 0;
    *(*pgif_ptr)++ = 0;
    *(*pgif_ptr)++ = (info->U + (n + 1) * info->Width / of) * 16 + 8;
    *(*pgif_ptr)++ = (info->V + info->Height - 1) * 16 + 8;
    *pgif_ptr += 2;
    *(*pgif_ptr)++ = (x + SCREEN_X + info->Width / of) * 16;
    *(*pgif_ptr)++ = (y + SCREEN_Y + info->Height) * 16;
    *(*pgif_ptr)++ = 0;
    *(*pgif_ptr)++ = 0;
}

/*
================
ElOjoDelCulo

Draws a black box with a white frame. Nobody calls it.
================
*/
static void ElOjoDelCulo(u_int **pgif_ptr, int x, int y, int w, int h)
{
    *(u_long *) *pgif_ptr = SCE_GIF_SET_TAG(1, 0, 1, SCE_GS_SET_PRIM(6, 0, 0, 0, 0, 0, 0, 0, 0), 0, 3);
    *pgif_ptr += 2;
    *(u_long *) *pgif_ptr = 0x441;    // colour, two corners
    *pgif_ptr += 2;
    *(*pgif_ptr)++ = 0;
    *(*pgif_ptr)++ = 0;
    *(*pgif_ptr)++ = 0;
    *(*pgif_ptr)++ = 63;
    *(*pgif_ptr)++ = (x + SCREEN_X) * 16;
    *(*pgif_ptr)++ = (y + SCREEN_Y) * 16;
    *(*pgif_ptr)++ = 0;
    *(*pgif_ptr)++ = 0;
    *(*pgif_ptr)++ = (x + SCREEN_X + w) * 16;
    *(*pgif_ptr)++ = (y + SCREEN_Y + h) * 16;
    *(*pgif_ptr)++ = 0;
    *(*pgif_ptr)++ = 0;

    *(u_long *) *pgif_ptr = SCE_GIF_SET_TAG(1, 0, 1, SCE_GS_SET_PRIM(2, 0, 0, 0, 0, 0, 0, 0, 0), 0, 6);
    *pgif_ptr += 2;
    *(u_long *) *pgif_ptr = 0x444441;    // colour, five corners
    *pgif_ptr += 2;
    *(*pgif_ptr)++ = 255;
    *(*pgif_ptr)++ = 255;
    *(*pgif_ptr)++ = 255;
    *(*pgif_ptr)++ = 63;
    *(*pgif_ptr)++ = (x + SCREEN_X) * 16;
    *(*pgif_ptr)++ = (y + SCREEN_Y) * 16;
    *(*pgif_ptr)++ = 0;
    *(*pgif_ptr)++ = 0;
    *(*pgif_ptr)++ = (x + SCREEN_X + w) * 16;
    *(*pgif_ptr)++ = (y + SCREEN_Y) * 16;
    *(*pgif_ptr)++ = 0;
    *(*pgif_ptr)++ = 0;
    *(*pgif_ptr)++ = (x + SCREEN_X + w) * 16;
    *(*pgif_ptr)++ = (y + SCREEN_Y + h) * 16;
    *(*pgif_ptr)++ = 0;
    *(*pgif_ptr)++ = 0;
    *(*pgif_ptr)++ = (x + SCREEN_X) * 16;
    *(*pgif_ptr)++ = (y + SCREEN_Y + h) * 16;
    *(*pgif_ptr)++ = 0;
    *(*pgif_ptr)++ = 0;
    *(*pgif_ptr)++ = (x + SCREEN_X) * 16;
    *(*pgif_ptr)++ = (y + SCREEN_Y) * 16;
    *(*pgif_ptr)++ = 0;
    *(*pgif_ptr)++ = 0;
}

UVWT IGUVWs[2][224] = {
    {
        { 134, 126, 4, 0 },
        { 138, 126, 5, 0 },
        { 144, 126, 7, 0 },
        { 152, 126, 10, 0 },
        { 162, 126, 7, 0 },
        { 170, 126, 12, 0 },
        { 182, 126, 8, 0 },
        { 190, 126, 4, 0 },
        { 194, 126, 6, 0 },
        { 200, 126, 6, 0 },
        { 206, 126, 7, 0 },
        { 214, 126, 10, 0 },
        { 224, 126, 5, 0 },
        { 230, 126, 6, 0 },
        { 236, 126, 5, 0 },
        { 242, 126, 6, 0 },
        { 248, 126, 8, 0 },
        { 0, 140, 8, 0 },
        { 8, 140, 8, 0 },
        { 16, 140, 8, 0 },
        { 24, 140, 8, 0 },
        { 32, 140, 8, 0 },
        { 40, 140, 8, 0 },
        { 48, 140, 8, 0 },
        { 56, 140, 8, 0 },
        { 64, 140, 8, 0 },
        { 72, 140, 5, 0 },
        { 78, 140, 5, 0 },
        { 84, 140, 10, 0 },
        { 94, 140, 10, 0 },
        { 104, 140, 10, 0 },
        { 114, 140, 7, 0 },
        { 122, 140, 12, 0 },
        { 134, 140, 8, 0 },
        { 142, 140, 8, 0 },
        { 150, 140, 6, 0 },
        { 156, 140, 8, 0 },
        { 164, 140, 7, 0 },
        { 172, 140, 7, 0 },
        { 180, 140, 8, 0 },
        { 188, 140, 8, 0 },
        { 196, 140, 4, 0 },
        { 200, 140, 5, 0 },
        { 206, 140, 8, 0 },
        { 214, 140, 6, 0 },
        { 220, 140, 9, 0 },
        { 230, 140, 8, 0 },
        { 238, 140, 8, 0 },
        { 246, 140, 8, 0 },
        { 0, 148, 8, 0 },
        { 8, 148, 8, 0 },
        { 16, 148, 7, 0 },
        { 24, 148, 7, 0 },
        { 32, 148, 8, 0 },
        { 40, 148, 8, 0 },
        { 48, 148, 10, 0 },
        { 58, 148, 8, 0 },
        { 66, 148, 8, 0 },
        { 74, 148, 7, 0 },
        { 82, 148, 6, 0 },
        { 88, 148, 6, 0 },
        { 94, 148, 6, 0 },
        { 100, 148, 9, 0 },
        { 110, 148, 8, 0 },
        { 118, 148, 5, 0 },
        { 124, 148, 8, 0 },
        { 132, 148, 8, 0 },
        { 140, 148, 6, 0 },
        { 146, 148, 8, 0 },
        { 154, 148, 7, 0 },
        { 162, 148, 7, 0 },
        { 170, 148, 8, 0 },
        { 178, 148, 8, 0 },
        { 186, 148, 4, 0 },
        { 190, 148, 5, 0 },
        { 196, 148, 8, 0 },
        { 204, 148, 6, 0 },
        { 210, 148, 9, 0 },
        { 220, 148, 8, 0 },
        { 228, 148, 8, 0 },
        { 236, 148, 8, 0 },
        { 244, 148, 8, 0 },
        { 0, 156, 8, 0 },
        { 8, 156, 7, 0 },
        { 16, 156, 7, 0 },
        { 24, 156, 8, 0 },
        { 32, 156, 8, 0 },
        { 40, 156, 10, 0 },
        { 50, 156, 8, 0 },
        { 58, 156, 8, 0 },
        { 66, 156, 7, 0 },
        { 74, 156, 6, 0 },
        { 80, 156, 9, 0 },
        { 90, 156, 6, 0 },
        { 96, 156, 10, 0 },
        { 106, 156, 11, 0 },
        { 118, 156, 11, 0 },
        { 130, 156, 11, 0 },
        { 142, 156, 5, 0 },
        { 148, 156, 8, 0 },
        { 156, 156, 8, 0 },
        { 164, 156, 15, 0 },
        { 180, 156, 7, 0 },
        { 188, 156, 7, 0 },
        { 196, 156, 5, 0 },
        { 202, 156, 17, 0 },
        { 220, 156, 7, 0 },
        { 228, 156, 3, 0 },
        { 232, 156, 12, 0 },
        { 244, 156, 11, 0 },
        { 0, 164, 11, 0 },
        { 12, 164, 11, 0 },
        { 24, 164, 11, 0 },
        { 36, 164, 5, 0 },
        { 42, 164, 5, 0 },
        { 48, 164, 8, 0 },
        { 56, 164, 8, 0 },
        { 64, 164, 5, 0 },
        { 70, 164, 8, 0 },
        { 78, 164, 15, 0 },
        { 94, 164, 5, 0 },
        { 100, 164, 15, 0 },
        { 116, 164, 6, 0 },
        { 122, 164, 3, 0 },
        { 126, 164, 11, 0 },
        { 138, 164, 11, 0 },
        { 150, 164, 11, 0 },
        { 162, 164, 8, 0 },
        { 170, 164, 4, 0 },
        { 174, 164, 5, 0 },
        { 180, 164, 6, 0 },
        { 186, 164, 8, 0 },
        { 194, 164, 10, 0 },
        { 204, 164, 8, 0 },
        { 212, 164, 9, 0 },
        { 222, 164, 8, 0 },
        { 230, 164, 5, 0 },
        { 236, 164, 11, 0 },
        { 248, 164, 5, 0 },
        { 0, 172, 6, 0 },
        { 6, 172, 10, 0 },
        { 16, 172, 6, 0 },
        { 22, 172, 11, 0 },
        { 34, 172, 8, 0 },
        { 42, 172, 6, 0 },
        { 48, 172, 10, 0 },
        { 58, 172, 6, 0 },
        { 64, 172, 6, 0 },
        { 70, 172, 5, 0 },
        { 76, 172, 8, 0 },
        { 84, 172, 8, 0 },
        { 92, 172, 6, 0 },
        { 98, 172, 5, 0 },
        { 104, 172, 6, 0 },
        { 110, 172, 5, 0 },
        { 116, 172, 6, 0 },
        { 122, 172, 12, 0 },
        { 134, 172, 12, 0 },
        { 146, 172, 12, 0 },
        { 158, 172, 7, 0 },
        { 166, 172, 8, 0 },
        { 174, 172, 8, 0 },
        { 182, 172, 8, 0 },
        { 190, 172, 8, 0 },
        { 198, 172, 8, 0 },
        { 206, 172, 8, 0 },
        { 214, 172, 11, 0 },
        { 226, 172, 6, 0 },
        { 232, 172, 7, 0 },
        { 240, 172, 7, 0 },
        { 248, 172, 7, 0 },
        { 0, 180, 7, 0 },
        { 8, 180, 4, 0 },
        { 12, 180, 4, 0 },
        { 16, 180, 4, 0 },
        { 20, 180, 5, 0 },
        { 26, 180, 8, 0 },
        { 34, 180, 8, 0 },
        { 42, 180, 8, 0 },
        { 50, 180, 8, 0 },
        { 58, 180, 8, 0 },
        { 66, 180, 8, 0 },
        { 74, 180, 8, 0 },
        { 82, 180, 10, 0 },
        { 92, 180, 8, 0 },
        { 100, 180, 8, 0 },
        { 108, 180, 8, 0 },
        { 116, 180, 8, 0 },
        { 124, 180, 8, 0 },
        { 132, 180, 8, 0 },
        { 140, 180, 8, 0 },
        { 148, 180, 8, 0 },
        { 156, 180, 8, 0 },
        { 164, 180, 8, 0 },
        { 172, 180, 8, 0 },
        { 180, 180, 8, 0 },
        { 188, 180, 8, 0 },
        { 196, 180, 8, 0 },
        { 204, 180, 11, 0 },
        { 216, 180, 6, 0 },
        { 222, 180, 7, 0 },
        { 230, 180, 7, 0 },
        { 238, 180, 7, 0 },
        { 246, 180, 7, 0 },
        { 0, 188, 4, 0 },
        { 4, 188, 4, 0 },
        { 8, 188, 4, 0 },
        { 12, 188, 5, 0 },
        { 18, 188, 8, 0 },
        { 26, 188, 8, 0 },
        { 34, 188, 8, 0 },
        { 42, 188, 8, 0 },
        { 50, 188, 8, 0 },
        { 58, 188, 8, 0 },
        { 66, 188, 8, 0 },
        { 74, 188, 10, 0 },
        { 84, 188, 8, 0 },
        { 92, 188, 8, 0 },
        { 100, 188, 8, 0 },
        { 108, 188, 8, 0 },
        { 116, 188, 8, 0 },
        { 124, 188, 8, 0 },
        { 132, 188, 8, 0 },
        { 140, 188, 8, 0 }
    },
    {
        { 0, 0, 5, 0 },
        { 6, 0, 6, 0 },
        { 12, 0, 10, 0 },
        { 22, 0, 14, 0 },
        { 36, 0, 10, 0 },
        { 46, 0, 16, 0 },
        { 62, 0, 11, 0 },
        { 74, 0, 5, 0 },
        { 80, 0, 9, 0 },
        { 90, 0, 9, 0 },
        { 100, 0, 10, 0 },
        { 110, 0, 14, 0 },
        { 124, 0, 6, 0 },
        { 130, 0, 8, 0 },
        { 138, 0, 6, 0 },
        { 144, 0, 8, 0 },
        { 152, 0, 11, 0 },
        { 164, 0, 11, 0 },
        { 176, 0, 11, 0 },
        { 188, 0, 11, 0 },
        { 200, 0, 11, 0 },
        { 212, 0, 11, 0 },
        { 224, 0, 11, 0 },
        { 236, 0, 11, 0 },
        { 0, 14, 11, 0 },
        { 12, 14, 11, 0 },
        { 24, 14, 6, 0 },
        { 30, 14, 6, 0 },
        { 36, 14, 14, 0 },
        { 50, 14, 14, 0 },
        { 64, 14, 14, 0 },
        { 78, 14, 9, 0 },
        { 88, 14, 17, 0 },
        { 106, 14, 11, 0 },
        { 118, 14, 11, 0 },
        { 130, 14, 9, 0 },
        { 140, 14, 11, 0 },
        { 152, 14, 10, 0 },
        { 162, 14, 9, 0 },
        { 172, 14, 10, 0 },
        { 182, 14, 11, 0 },
        { 194, 14, 6, 0 },
        { 200, 14, 7, 0 },
        { 208, 14, 10, 0 },
        { 218, 14, 9, 0 },
        { 228, 14, 13, 0 },
        { 242, 14, 11, 0 },
        { 0, 28, 11, 0 },
        { 12, 28, 10, 0 },
        { 22, 28, 11, 0 },
        { 34, 28, 10, 0 },
        { 44, 28, 9, 0 },
        { 54, 28, 10, 0 },
        { 64, 28, 11, 0 },
        { 76, 28, 11, 0 },
        { 88, 28, 14, 0 },
        { 102, 28, 11, 0 },
        { 114, 28, 10, 0 },
        { 124, 28, 10, 0 },
        { 134, 28, 8, 0 },
        { 142, 28, 8, 0 },
        { 150, 28, 8, 0 },
        { 158, 28, 12, 0 },
        { 170, 28, 11, 0 },
        { 182, 28, 7, 0 },
        { 190, 28, 9, 0 },
        { 200, 28, 10, 0 },
        { 210, 28, 8, 0 },
        { 218, 28, 10, 0 },
        { 228, 28, 10, 0 },
        { 238, 28, 6, 0 },
        { 244, 28, 10, 0 },
        { 0, 42, 10, 0 },
        { 10, 42, 6, 0 },
        { 16, 42, 6, 0 },
        { 22, 42, 9, 0 },
        { 32, 42, 6, 0 },
        { 38, 42, 14, 0 },
        { 52, 42, 10, 0 },
        { 62, 42, 10, 0 },
        { 72, 42, 10, 0 },
        { 82, 42, 10, 0 },
        { 92, 42, 7, 0 },
        { 100, 42, 8, 0 },
        { 108, 42, 7, 0 },
        { 116, 42, 10, 0 },
        { 126, 42, 8, 0 },
        { 134, 42, 13, 0 },
        { 148, 42, 9, 0 },
        { 158, 42, 9, 0 },
        { 168, 42, 9, 0 },
        { 178, 42, 8, 0 },
        { 186, 42, 12, 0 },
        { 198, 42, 8, 0 },
        { 206, 42, 13, 0 },
        { 220, 42, 15, 0 },
        { 236, 42, 15, 0 },
        { 0, 56, 15, 0 },
        { 16, 56, 6, 0 },
        { 22, 56, 11, 0 },
        { 34, 56, 11, 0 },
        { 46, 56, 20, 0 },
        { 66, 56, 10, 0 },
        { 76, 56, 10, 0 },
        { 86, 56, 7, 0 },
        { 94, 56, 24, 0 },
        { 118, 56, 9, 0 },
        { 128, 56, 5, 0 },
        { 134, 56, 16, 0 },
        { 150, 56, 15, 0 },
        { 166, 56, 15, 0 },
        { 182, 56, 15, 0 },
        { 198, 56, 15, 0 },
        { 214, 56, 6, 0 },
        { 220, 56, 6, 0 },
        { 226, 56, 11, 0 },
        { 238, 56, 11, 0 },
        { 0, 70, 7, 0 },
        { 8, 70, 10, 0 },
        { 18, 70, 20, 0 },
        { 38, 70, 7, 0 },
        { 46, 70, 20, 0 },
        { 66, 70, 8, 0 },
        { 74, 70, 5, 0 },
        { 80, 70, 15, 0 },
        { 96, 70, 15, 0 },
        { 112, 70, 15, 0 },
        { 128, 70, 10, 0 },
        { 138, 70, 5, 0 },
        { 144, 70, 6, 0 },
        { 150, 70, 8, 0 },
        { 158, 70, 11, 0 },
        { 170, 70, 14, 0 },
        { 184, 70, 10, 0 },
        { 194, 70, 12, 0 },
        { 206, 70, 11, 0 },
        { 218, 70, 7, 0 },
        { 226, 70, 15, 0 },
        { 242, 70, 6, 0 },
        { 248, 70, 8, 0 },
        { 0, 84, 14, 0 },
        { 14, 84, 8, 0 },
        { 22, 84, 15, 0 },
        { 38, 84, 12, 0 },
        { 50, 84, 8, 0 },
        { 58, 84, 14, 0 },
        { 72, 84, 8, 0 },
        { 80, 84, 8, 0 },
        { 88, 84, 7, 0 },
        { 96, 84, 10, 0 },
        { 106, 84, 11, 0 },
        { 118, 84, 8, 0 },
        { 126, 84, 7, 0 },
        { 134, 84, 8, 0 },
        { 142, 84, 7, 0 },
        { 150, 84, 8, 0 },
        { 158, 84, 17, 0 },
        { 176, 84, 17, 0 },
        { 194, 84, 17, 0 },
        { 212, 84, 9, 0 },
        { 222, 84, 11, 0 },
        { 234, 84, 11, 0 },
        { 0, 98, 11, 0 },
        { 12, 98, 11, 0 },
        { 24, 98, 11, 0 },
        { 36, 98, 11, 0 },
        { 48, 98, 15, 0 },
        { 64, 98, 9, 0 },
        { 74, 98, 10, 0 },
        { 84, 98, 10, 0 },
        { 94, 98, 10, 0 },
        { 104, 98, 10, 0 },
        { 114, 98, 6, 0 },
        { 120, 98, 6, 0 },
        { 126, 98, 6, 0 },
        { 132, 98, 6, 0 },
        { 138, 98, 11, 0 },
        { 150, 98, 11, 0 },
        { 162, 98, 11, 0 },
        { 174, 98, 11, 0 },
        { 186, 98, 11, 0 },
        { 198, 98, 11, 0 },
        { 210, 98, 11, 0 },
        { 222, 98, 14, 0 },
        { 236, 98, 11, 0 },
        { 0, 112, 11, 0 },
        { 12, 112, 11, 0 },
        { 24, 112, 11, 0 },
        { 36, 112, 11, 0 },
        { 48, 112, 10, 0 },
        { 58, 112, 10, 0 },
        { 68, 112, 10, 0 },
        { 78, 112, 9, 0 },
        { 88, 112, 9, 0 },
        { 98, 112, 9, 0 },
        { 108, 112, 9, 0 },
        { 118, 112, 9, 0 },
        { 128, 112, 9, 0 },
        { 138, 112, 14, 0 },
        { 152, 112, 8, 0 },
        { 160, 112, 10, 0 },
        { 170, 112, 10, 0 },
        { 180, 112, 10, 0 },
        { 190, 112, 10, 0 },
        { 200, 112, 6, 0 },
        { 206, 112, 6, 0 },
        { 212, 112, 6, 0 },
        { 218, 112, 6, 0 },
        { 224, 112, 11, 0 },
        { 236, 112, 10, 0 },
        { 246, 112, 10, 0 },
        { 0, 126, 10, 0 },
        { 10, 126, 10, 0 },
        { 20, 126, 10, 0 },
        { 30, 126, 10, 0 },
        { 40, 126, 14, 0 },
        { 54, 126, 10, 0 },
        { 64, 126, 10, 0 },
        { 74, 126, 10, 0 },
        { 84, 126, 10, 0 },
        { 94, 126, 10, 0 },
        { 104, 126, 9, 0 },
        { 114, 126, 10, 0 },
        { 124, 126, 9, 0 }
    }
};

static int IGFontHeights[] = { 8, 14 };

/*
================
IGTextCol

Chooses one of the seven colours of FontCols for the letters that follow
================
*/
static void IGTextCol(u_int **pgif_ptr, int col)
{
    if (LaMariposaQuiereCasarseConmigo == col) {
        return;
    }
    LaMariposaQuiereCasarseConmigo = col;
    *(u_long *) *pgif_ptr = SCE_GIF_SET_TAG(1, 0, 0, 0, 0, 1);
    *pgif_ptr += 2;
    *(u_long *) *pgif_ptr = SCE_GIF_PACKED_AD;
    *pgif_ptr += 2;
    *(u_long *) *pgif_ptr = SCE_GS_SET_TEX0(FONT_PICTURE, 4, SCE_GS_PSMT4, 8, 8, 1, 0, FONT_PALETTES + col,
            SCE_GS_PSMCT32, 0, 0, 1);
    *pgif_ptr += 2;
    *(u_long *) *pgif_ptr = SCE_GS_TEX0_1;
    *pgif_ptr += 2;
}

/*
================
IGText

Writes a text whose left end is at x. Its letters come from the font IGFontNum: 0 the small one, 1 the large one.
================
*/
static void IGText(u_int **pgif_ptr, byte *text, int x, int y)
{
    byte *t;
    int len;
    int IGFONT_HEIGHT;
    UVWT *IGUVW;
    byte c;    // our name

    len = strlen((char *) text);
    IGFONT_HEIGHT = IGFontHeights[IGFontNum];
    IGUVW = IGUVWs[IGFontNum];

    if (FillLastDrawn) {
        StartIGText(pgif_ptr);
    }

    *(u_long *) *pgif_ptr = SCE_GIF_SET_TAG(len, 0, 0, 0, 0, 4);
    *pgif_ptr += 2;
    FillLastDrawn = 0;
    *(u_long *) *pgif_ptr = 0x4343;    // for each letter two corners with their places in the picture
    *pgif_ptr += 2;

    for (t = text; *t; t++) {
        c = *t - 32;
        *(*pgif_ptr)++ = IGUVW[c].U * 16 + 8;
        *(*pgif_ptr)++ = IGUVW[c].V * 16 + 8;
        *(*pgif_ptr)++ = 0;
        *(*pgif_ptr)++ = 0;
        *(*pgif_ptr)++ = (x + SCREEN_X) * 16;
        *(*pgif_ptr)++ = (y + SCREEN_Y) * 16;
        *(*pgif_ptr)++ = 0;
        *(*pgif_ptr)++ = 0;
        *(*pgif_ptr)++ = (IGUVW[c].U + IGUVW[c].Width) * 16 + 8;
        *(*pgif_ptr)++ = (IGUVW[c].V + IGFONT_HEIGHT) * 16;
        *(*pgif_ptr)++ = 0;
        *(*pgif_ptr)++ = 0;
        *(*pgif_ptr)++ = (x + SCREEN_X + IGUVW[c].Width) * 16;
        *(*pgif_ptr)++ = (y + SCREEN_Y + IGFONT_HEIGHT) * 16;
        *(*pgif_ptr)++ = 0;
        *(*pgif_ptr)++ = 0;
        x += IGUVW[c].Width;
    }
}

/*
================
GetWidth_IGText

How wide a text is in the chosen font
================
*/
static short GetWidth_IGText(byte *text)
{
    short x;
    byte *t;
    UVWT *IGUVW;
    byte c;    // our name

    IGUVW = IGUVWs[IGFontNum];
    x = 0;
    for (t = text; *t; t++) {
        c = *t - 32;
        x += IGUVW[c].Width;
    }
    return x;
}

/*
================
IGTextR

Writes a text whose right end is at x
================
*/
static void IGTextR(u_int **pgif_ptr, byte *text, int x, int y)
{
    byte *t;
    UVWT *IGUVW;
    byte c;    // our name

    IGUVW = IGUVWs[IGFontNum];
    for (t = text; *t; t++) {
        c = *t - 32;
        x -= IGUVW[c].Width;
    }
    IGText(pgif_ptr, text, x, y);
}

/*
================
IGTextC

Writes a text with its middle at x
================
*/
static void IGTextC(u_int **pgif_ptr, byte *text, int x, int y)
{
    byte *t;
    int w;
    UVWT *IGUVW;
    byte c;    // our name

    w = 0;
    IGUVW = IGUVWs[IGFontNum];
    for (t = text; *t; t++) {
        c = *t - 32;
        w += IGUVW[c].Width;
    }
    IGText(pgif_ptr, text, x - w / 2, y);
}

/*
================
StartIGText

Gets the GS ready for letters, in the first colour. It is needed after everything else that was drawn.
================
*/
static void StartIGText(u_int **pgif_ptr)
{
    *(u_long *) *pgif_ptr = SCE_GIF_SET_TAG(1, 0, 1, SCE_GS_SET_PRIM(6, 0, 1, 0, 1, 0, 1, 0, 0), 0, 2);
    *pgif_ptr += 2;
    *(u_long *) *pgif_ptr = 0x1E;    // a register and its value, colour
    *pgif_ptr += 2;
    *(u_long *) *pgif_ptr = SCE_GS_SET_TEX0(FONT_PICTURE, 4, SCE_GS_PSMT4, 8, 8, 1, 0, FONT_PALETTES,
            SCE_GS_PSMCT32, 0, 0, 1);
    *pgif_ptr += 2;
    *(u_long *) *pgif_ptr = SCE_GS_TEX0_1;
    *pgif_ptr += 2;
    *(*pgif_ptr)++ = 127;
    *(*pgif_ptr)++ = 127;
    *(*pgif_ptr)++ = 127;
    *(*pgif_ptr)++ = 127;
    FillLastDrawn = 0;
}

/*
================
HePedidoDosCervezasYMeHaDadoDosCerezas

Draws a box with a colour of its own in each corner, which run into each other. Nobody calls it.
================
*/
static void HePedidoDosCervezasYMeHaDadoDosCerezas(u_int **pgif_ptr, int x, int y, int w, int h, KitBallColoursT *TL,
        KitBallColoursT *TR, KitBallColoursT *BL, KitBallColoursT *BR)
{
    *(u_long *) *pgif_ptr = SCE_GIF_SET_TAG(4, 0, 1, SCE_GS_SET_PRIM(4, 1, 0, 0, 0, 0, 0, 0, 0), 0, 2);
    *pgif_ptr += 2;
    *(u_long *) *pgif_ptr = 0x41;    // colour, corner
    *pgif_ptr += 2;

    *(*pgif_ptr)++ = TL->r;
    *(*pgif_ptr)++ = TL->g;
    *(*pgif_ptr)++ = TL->b;
    *(*pgif_ptr)++ = 127;
    *(*pgif_ptr)++ = (x + SCREEN_X) * 16;
    *(*pgif_ptr)++ = (y + SCREEN_Y) * 16;
    *(*pgif_ptr)++ = 0;
    *(*pgif_ptr)++ = 0x8000;

    *(*pgif_ptr)++ = TR->r;
    *(*pgif_ptr)++ = TR->g;
    *(*pgif_ptr)++ = TR->b;
    *(*pgif_ptr)++ = 127;
    *(*pgif_ptr)++ = (x + SCREEN_X + w) * 16;
    *(*pgif_ptr)++ = (y + SCREEN_Y) * 16;
    *(*pgif_ptr)++ = 0;
    *(*pgif_ptr)++ = 0x8000;

    *(*pgif_ptr)++ = BL->r;
    *(*pgif_ptr)++ = BL->g;
    *(*pgif_ptr)++ = BL->b;
    *(*pgif_ptr)++ = 127;
    *(*pgif_ptr)++ = (x + SCREEN_X) * 16;
    *(*pgif_ptr)++ = (y + SCREEN_Y + h) * 16;
    *(*pgif_ptr)++ = 0;
    *(*pgif_ptr)++ = 0;

    *(*pgif_ptr)++ = BR->r;
    *(*pgif_ptr)++ = BR->g;
    *(*pgif_ptr)++ = BR->b;
    *(*pgif_ptr)++ = 127;
    *(*pgif_ptr)++ = (x + SCREEN_X + w) * 16;
    *(*pgif_ptr)++ = (y + SCREEN_Y + h) * 16;
    *(*pgif_ptr)++ = 0;
    *(*pgif_ptr)++ = 0;
}

/*
================
IGFilledBox

Darkens a box of the picture, for the line of a menu that is chosen. The next text calls StartIGText by itself.
================
*/
static void IGFilledBox(u_int **pgif_ptr, int x, int y, int w, int h)
{
    *(u_long *) *pgif_ptr = SCE_GIF_SET_TAG(4, 0, 1, SCE_GS_SET_PRIM(4, 0, 0, 0, 1, 0, 0, 0, 0), 0, 2);
    *pgif_ptr += 2;
    *(u_long *) *pgif_ptr = 0x41;    // colour, corner
    *pgif_ptr += 2;

    *(*pgif_ptr)++ = 0;
    *(*pgif_ptr)++ = 0;
    *(*pgif_ptr)++ = 0;
    *(*pgif_ptr)++ = 63;
    *(*pgif_ptr)++ = (x + SCREEN_X) * 16;
    *(*pgif_ptr)++ = (y + SCREEN_Y) * 16;
    *(*pgif_ptr)++ = 0;
    *(*pgif_ptr)++ = 0x8000;

    *(*pgif_ptr)++ = 0;
    *(*pgif_ptr)++ = 0;
    *(*pgif_ptr)++ = 0;
    *(*pgif_ptr)++ = 63;
    *(*pgif_ptr)++ = (x + SCREEN_X + w) * 16;
    *(*pgif_ptr)++ = (y + SCREEN_Y) * 16;
    *(*pgif_ptr)++ = 0;
    *(*pgif_ptr)++ = 0x8000;

    *(*pgif_ptr)++ = 0;
    *(*pgif_ptr)++ = 0;
    *(*pgif_ptr)++ = 0;
    *(*pgif_ptr)++ = 63;
    *(*pgif_ptr)++ = (x + SCREEN_X) * 16;
    *(*pgif_ptr)++ = (y + SCREEN_Y + h) * 16;
    *(*pgif_ptr)++ = 0;
    *(*pgif_ptr)++ = 0;

    *(*pgif_ptr)++ = 0;
    *(*pgif_ptr)++ = 0;
    *(*pgif_ptr)++ = 0;
    *(*pgif_ptr)++ = 63;
    *(*pgif_ptr)++ = (x + SCREEN_X + w) * 16;
    *(*pgif_ptr)++ = (y + SCREEN_Y + h) * 16;
    *(*pgif_ptr)++ = 0;
    *(*pgif_ptr)++ = 0;

    FillLastDrawn = 1;
}

static short TeamMenuOptions[4][2] = {
    { 1, 964 },
    { 2, 189 },
    { 3, 966 },
    { 0, 967 }
};

/*
================
NewInGameMenusStartedByStraws9thMarch2002

Draws the panel in which a team is changed during the match. teampanel_mode says what it shows: 0 the names of the team, 1
its menu, 2 who goes off, 3 who comes on, 4 both of them, 5 the tactics, 6 two players who change places.
teampanel_player is the line that is chosen, -1 the last one, which leaves the panel.
================
*/
void NewInGameMenusStartedByStraws9thMarch2002(u_int **pgif_ptr)
{
    int i;
    int p;
    int s;
    char TempStr[80];
    int player;
    int player2;
    int plrindex;

    player = teampanel_player;
    if (teampanel_team == 1 && player >= 16) {
        player -= 16;
    }
    player2 = teampanel_player2;
    if (teampanel_team == 1 && player2 >= 16) {
        player2 -= 16;
    }

    switch (teampanel_mode) {
    case 0:
        StartIGText(pgif_ptr);
        IGTextCol(pgif_ptr, 0);
        IGFontNum = 1;
        for (i = 0; i < 11; i++) {
            p = position_swap_table[teampanel_team][i];
            if (teampanel_team == 1 && p >= 16) {
                p -= 16;
            }
            if (p == player) {
                IGText(pgif_ptr, (byte *) ">", 46, 100 + i * 10);
            }
            sprintf(TempStr, "%s", GetEnterInfo()->TeamInfo[teampanel_team].PlayerInfo[p].Name);
            IGText(pgif_ptr, (byte *) TempStr, 60, 100 + i * 10);
        }
        break;

    case 1:
        for (i = 0; i < 4; i++) {
            if (i == 0 && Football_SubsUsed(teampanel_team) >= SubsAllowed) {
                continue;
            }
            if (player == TeamMenuOptions[i][0]) {
                IGFilledBox(pgif_ptr, 50, 111 + i * 20, 210, 12);
            }
            IGText(pgif_ptr, GetTextAddr(TeamMenuOptions[i][1]), 60, 110 + i * 20);
        }
        break;

    case 2:
        IGTextC(pgif_ptr, GetTextAddr(97), 155, 100);
        for (i = 0; i < 11; i++) {
            p = position_swap_table[teampanel_team][i];
            if (teampanel_team == 1 && p >= 16) {
                p -= 16;
            }
            if (p == player) {
                IGFilledBox(pgif_ptr, 46, 111 + i * 10, 218, 12);
            }
            sprintf(TempStr, "%d %s", p + 1,
                    GetTextAddr(GetEnterInfo()->TeamInfo[teampanel_team].PlayerInfo[p].Stats.Position + 47));
            IGText(pgif_ptr, (byte *) TempStr, 60, 110 + i * 10);
            IGText(pgif_ptr, (byte *) GetEnterInfo()->TeamInfo[teampanel_team].PlayerInfo[p].Name, 136, 110 + i * 10);
        }
        if (player == -1) {
            IGFilledBox(pgif_ptr, 46, 111 + i * 10, 218, 12);
        }
        IGText(pgif_ptr, GetTextAddr(345), 86, 110 + i * 10);
        break;

    case 3:
        IGTextC(pgif_ptr, GetTextAddr(98), 155, 112);
        if (player2 >= 0) {
            plrindex = teampanel_team == 1 ? player2 + 16 : player2;
            if (sprite[plrindex].Injured && plrindex >= 0 && plrindex < 32) {
                sprintf(TempStr, "%s %s %s", GetTextAddr(1645),
                        GetEnterInfo()->TeamInfo[teampanel_team].PlayerInfo[player2].Name,
                        GetTextAddr(GetEnterInfo()->TeamInfo[teampanel_team].PlayerInfo[player2].Stats.Position + 47));
                IGTextC(pgif_ptr, (byte *) TempStr, 154, 100);
            } else {
                sprintf(TempStr, "%d %s %s", player2 + 1,
                        GetTextAddr(GetEnterInfo()->TeamInfo[teampanel_team].PlayerInfo[player2].Stats.Position + 47),
                        GetEnterInfo()->TeamInfo[teampanel_team].PlayerInfo[player2].Name);
                IGTextC(pgif_ptr, (byte *) TempStr, 154, 100);
            }
        }
        i = 0;
        for (p = 0; p < 16; p++) {
            s = position_swap_table[teampanel_team][p];
            if (!sprite[s].Performance) {
                if (teampanel_team == 1 && s >= 16) {
                    s -= 16;
                }
                if (s == player) {
                    IGFilledBox(pgif_ptr, 46, 131 + i * 10, 218, 12);
                }
                sprintf(TempStr, "%d %s", p + 1,
                        GetTextAddr(GetEnterInfo()->TeamInfo[teampanel_team].PlayerInfo[p].Stats.Position + 47));
                IGText(pgif_ptr, (byte *) TempStr, 60, 130 + i * 10);
                IGText(pgif_ptr, (byte *) GetEnterInfo()->TeamInfo[teampanel_team].PlayerInfo[p].Name,
                        136, 130 + i * 10);
                i++;
            }
        }
        i++;
        if (player == -1) {
            IGFilledBox(pgif_ptr, 46, 131 + i * 10, 218, 12);
        }
        IGText(pgif_ptr, GetTextAddr(345), 86, 130 + i * 10);
        break;

    case 4:
        if (player2 != -1) {
            sprintf(TempStr, "< %d. %s", player2 + 1,
                    GetEnterInfo()->TeamInfo[teampanel_team].PlayerInfo[player2].Name);
            IGTextC(pgif_ptr, (byte *) TempStr, 155, 152);
        }
        if (player != -1) {
            sprintf(TempStr, "> %d. %s", player + 1,
                    GetEnterInfo()->TeamInfo[teampanel_team].PlayerInfo[player].Name);
            IGTextC(pgif_ptr, (byte *) TempStr, 155, 172);
        }
        break;

    case 5:
        IGTextC(pgif_ptr, GetTextAddr(495), 155, 110);
        for (i = 0; i < 6; i++) {
            if (player == i) {
                IGFilledBox(pgif_ptr, 46, 131 + i * 10, 218, 12);
            }
            if (i == team_tactic[sub_team]) {
                sprintf(TempStr, ">%s", GameTacticBuffer[teampanel_team][i].Name);
                IGTextC(pgif_ptr, (byte *) TempStr, 102, 130 + i * 10);
            } else {
                IGText(pgif_ptr, (byte *) GameTacticBuffer[teampanel_team][i].Name, 86, 130 + i * 10);
            }
        }
        i++;
        if (player == -1) {
            IGFilledBox(pgif_ptr, 46, 131 + i * 10, 218, 12);
        }
        IGText(pgif_ptr, GetTextAddr(75), 86, 130 + i * 10);
        break;

    case 6:
        IGTextC(pgif_ptr, GetTextAddr(966), 155, 100);
        for (i = 0; i < 11; i++) {
            p = position_swap_table[teampanel_team][i];
            if (teampanel_team == 1 && p >= 16) {
                p -= 16;
            }
            if (p == player) {
                IGFilledBox(pgif_ptr, 46, 111 + i * 10, 218, 12);
            } else if (p == player2) {
                IGFilledBox(pgif_ptr, 46, 111 + i * 10, 218, 12);
            }
            sprintf(TempStr, "%d %s", p + 1,
                    GetTextAddr(GetEnterInfo()->TeamInfo[teampanel_team].PlayerInfo[p].Stats.Position + 47));
            IGText(pgif_ptr, (byte *) TempStr, 60, 110 + i * 10);
            IGText(pgif_ptr, (byte *) GetEnterInfo()->TeamInfo[teampanel_team].PlayerInfo[p].Name, 136, 110 + i * 10);
        }
        if (player == -1) {
            IGFilledBox(pgif_ptr, 46, 111 + i * 10, 218, 12);
        } else if (player2 == -1) {
            IGFilledBox(pgif_ptr, 46, 111 + i * 10, 218, 12);
        }
        IGText(pgif_ptr, GetTextAddr(345), 86, 110 + i * 10);
        break;
    }
}

/*
================
DrawWatchPanels

Draws everything that is shown over the match: the scanner, the names, goals and time, who has the ball, the menu of the pause
and the messages. All of it is written into BitsAndPieces and sent at the end; if it doesn't fit, the game stops.
================
*/
static void DrawWatchPanels(void)
{
    u_int *gif_ptr;
    int actual_length;
    EnterGameInfoT *Enter;
    TeamInfoT *Teams;
    TeamInfoT *Teams2;
    char TempStr[80];
    char TempStr2[80];

    GetExitInfo();

    gif_ptr = (u_int *) (((u_int) BitsAndPieces & 0x0FFFFFFF) | 0x20000000);
    *(u_long *) gif_ptr = SCE_GIF_SET_TAG(3, 0, 0, 0, 0, 1);
    gif_ptr += 2;
    *(u_long *) gif_ptr = SCE_GIF_PACKED_AD;
    gif_ptr += 2;
    *(u_long *) gif_ptr = SCE_GS_SET_TEST(1, 6, 0, 0, 0, 0, 1, 1);
    gif_ptr += 2;
    *(u_long *) gif_ptr = SCE_GS_TEST_1;
    gif_ptr += 2;
    *(u_long *) gif_ptr = SCE_GS_SET_ALPHA(0, 1, 0, 1, 0);
    gif_ptr += 2;
    *(u_long *) gif_ptr = SCE_GS_ALPHA_1;
    gif_ptr += 2;
    *(u_long *) gif_ptr = SCE_GS_SET_TEXA(0, 0, 128);
    gif_ptr += 2;
    *(u_long *) gif_ptr = SCE_GS_TEXA;
    gif_ptr += 2;

    if (EnableScanner) {
        DrawMiniScanner(&gif_ptr);
    }

    Enter = GetEnterInfo();
    Teams = &Enter->TeamInfo[0];
    Teams2 = &Enter->TeamInfo[1];

    if (!PracticeFlag) {
        StartIGText(&gif_ptr);
        LaMariposaQuiereCasarseConmigo = 0;
        IGFontNum = 0;
        IGTextCol(&gif_ptr, 5);
        current_goals[0] = gamegoals[0];
        current_goals[1] = gamegoals[1];
        if (Enter->PlayOptions.AwayGoalsRule && match_portion < 4) {
            sprintf(TempStr, "%s %2d (%d)", Teams->Name, current_goals[0],
                    Enter->TeamInfo[0].OldGoals + current_goals[0]);
            IGText(&gif_ptr, (byte *) TempStr, 64, 5);
            sprintf(TempStr, "%s %2d (%d)", Teams2->Name, current_goals[1],
                    Enter->TeamInfo[1].OldGoals + current_goals[1]);
            IGText(&gif_ptr, (byte *) TempStr, 64, 13);
        } else {
            if (match_portion == 4) {
                current_goals[0] = pen_gamegoals[0];
                current_goals[1] = pen_gamegoals[1];
            }
            sprintf(TempStr, "%s %2d", Teams->Name, current_goals[0]);
            IGText(&gif_ptr, (byte *) TempStr, 64, 5);
            sprintf(TempStr, "%s %2d", Teams2->Name, current_goals[1]);
            IGText(&gif_ptr, (byte *) TempStr, 64, 13);
        }

        GetTimeText(TempStr);
        IGFontNum = 1;
        if (TempStr[0]) {
            IGTextR(&gif_ptr, (byte *) TempStr, 250, 8);
        }
    }

    IGTextCol(&gif_ptr, 0);

    if (!PracticeFlag && !PM2001BottomPanelActive && !MenuStatus.MenuActive && teampanel_mode == -1) {
        IGTextCol(&gif_ptr, 0);
        IGFontNum = 0;
        sprintf(TempStr, "%d %s", sprite[last_team[0]].ShirtNo, Teams->PlayerInfo[last_team[0]].Name);
        IGText(&gif_ptr, (byte *) TempStr, 38, 240);
        sprintf(TempStr, "%d %s", sprite[last_team[1]].ShirtNo, Teams2->PlayerInfo[last_team[1] - 16].Name);
        IGTextR(&gif_ptr, (byte *) TempStr, 614, 240);

        sprintf(TempStr, "%s", GetTextAddr(427));
        IGFontNum = 1;
        if (Football_AwaitingSubstitution[0]) {
            IGText(&gif_ptr, (byte *) TempStr, 30, 224);
        }
        sprintf(TempStr2, "%s", GetTextAddr(428));
        IGFontNum = 1;
        if (Football_AwaitingSubstitution[1]) {
            IGTextR(&gif_ptr, (byte *) TempStr2, 610, 224);
        }
    }

    IGFontNum = 1;
    if (MenuStatus.MenuActive && !MenuStatus.SpinStatus) {
        StartIGText(&gif_ptr);
        IGTextCol(&gif_ptr, 4);
        if (MenuStatus.YesNo == 2) {
            sprintf(TempStr, "%s", GetTextAddr(547));
        } else {
            sprintf(TempStr, "%s", GetTextAddr(968));
        }
        IGTextC(&gif_ptr, (byte *) TempStr, 320, 70);

        if (MenuStatus.YesNo == 1) {
            PopupMenuTextYesNo(320, 102, &gif_ptr, MenuStatus.Selected);
        } else if (MenuStatus.YesNo == 2) {
            PopupMenuTextHackScore(320, 90, &gif_ptr, MenuStatus.Selected);
        } else {
            PopupMenuText(320, 90, &gif_ptr, MenuStatus.Selected);
        }
    }

    if (!MenuStatus.MenuActive && !ReplayOn) {
        if (!MissingControllers) {
            NewInGameMenusStartedByStraws9thMarch2002(&gif_ptr);
        }
    }

    if (teampanel_mode == -1 || MissingControllers) {
        if (PM2001BottomPanelActive) {
            if (MissingControllers) {
                IGFontNum = 0;
            } else {
                IGFontNum = 1;
            }
            StartIGText(&gif_ptr);
            IGTextC(&gif_ptr, (byte *) PM2001BottomPanelStr, 320, 224);
        }
    }

    IGFontNum = 0;
    *(u_long *) gif_ptr = SCE_GIF_SET_TAG(0, 1, 0, 0, 0, 0);
    gif_ptr += 2;
    gif_ptr = (u_int *) ((u_int) gif_ptr & 0x0FFFFFFF);
    actual_length = (u_int) gif_ptr - (u_int) BitsAndPieces;
    if (actual_length >= GIF_CHAIN_SIZE) {
        printf("Memory allocated for miscgfx GIF chain %d bytes.\n", GIF_CHAIN_SIZE);
        printf("Required memory for miscgfx GIF chain %d bytes.\n", actual_length);
        printf("Yo creo que esto es malo. El programa termina.\n");
        exit(0);
    }
    sceDmaSendN(dmaGif, BitsAndPieces, actual_length / 16);
}

/*
================
DrawMiniScannerLine

Draws a line of the pitch in the scanner. Nobody calls it.
================
*/
static void DrawMiniScannerLine(u_int **pgif_ptr, int y1, int x1, int y2, int x2)
{
    x1 = (x1 - TOUCHLINE_LEFT) * MINI_SCANNER_W / PITCH_WIDTH;
    y1 = (y1 - GOALLINE_TOP) * MINI_SCANNER_H / PITCH_LENGTH;
    *(*pgif_ptr)++ = (x1 + 485 + SCREEN_X) * 16;
    *(*pgif_ptr)++ = (y1 + 4 + SCREEN_Y) * 16;
    *(*pgif_ptr)++ = 0;
    *(*pgif_ptr)++ = 0;

    x2 = (x2 - TOUCHLINE_LEFT) * MINI_SCANNER_W / PITCH_WIDTH;
    y2 = (y2 - GOALLINE_TOP) * MINI_SCANNER_H / PITCH_LENGTH;
    *(*pgif_ptr)++ = (x2 + 485 + SCREEN_X) * 16;
    *(*pgif_ptr)++ = (y2 + 4 + SCREEN_Y) * 16;
    *(*pgif_ptr)++ = 0;
    *(*pgif_ptr)++ = 0;
}

/*
================
DrawMiniScanner

Draws the scanner, a small pitch at the top right on which each player is a dot in the colour of the team's shirt and the
ball a white one. It lies on its side, with the upper goal at the right.
================
*/
static void DrawMiniScanner(u_int **pgif_ptr)
{
    int i;
    int num_dots;
    EnterGameInfoT *Enter;
    int x;    // our name
    int y;    // our name

    Enter = GetEnterInfo();
    MINI_SCANNER_W = 126;
    MINI_SCANNER_H = 42;
    MiscGfx(pgif_ptr, 14, 485, 4);

    num_dots = 0;
    for (i = 0; i < 32; i++) {
        if (sprite[i].MotionNum != -1) {
            num_dots++;
        }
    }

    *(u_long *) *pgif_ptr = SCE_GIF_SET_TAG(num_dots, 0, 1, SCE_GS_SET_PRIM(6, 0, 0, 0, 1, 0, 0, 0, 0), 0, 6);
    *pgif_ptr += 2;
    *(u_long *) *pgif_ptr = 0x551551;    // twice: colour, two corners
    *pgif_ptr += 2;

    for (i = 0; i < 32; i++) {
        if (sprite[i].MotionNum != -1) {
            y = (sprite[i].xpos - TOUCHLINE_LEFT) * MINI_SCANNER_H / PITCH_WIDTH + 4;
            x = (PITCH_LENGTH - (sprite[i].ypos - GOALLINE_TOP)) * MINI_SCANNER_W / PITCH_LENGTH + 485;

            *(*pgif_ptr)++ = 10;
            *(*pgif_ptr)++ = 10;
            *(*pgif_ptr)++ = 10;
            *(*pgif_ptr)++ = 63;
            *(*pgif_ptr)++ = (x - 1 + SCREEN_X) * 16;
            *(*pgif_ptr)++ = (y + SCREEN_Y) * 16;
            *(*pgif_ptr)++ = 0;
            *(*pgif_ptr)++ = 0;
            *(*pgif_ptr)++ = (x + 3 + SCREEN_X) * 16;
            *(*pgif_ptr)++ = (y + 2 + SCREEN_Y) * 16;
            *(*pgif_ptr)++ = 0;
            *(*pgif_ptr)++ = 0;

            *(*pgif_ptr)++ = Enter->TeamInfo[i / 16].PrimaryShirtCols[0].r;
            *(*pgif_ptr)++ = Enter->TeamInfo[i / 16].PrimaryShirtCols[0].g;
            *(*pgif_ptr)++ = Enter->TeamInfo[i / 16].PrimaryShirtCols[0].b;
            *(*pgif_ptr)++ = 63;
            *(*pgif_ptr)++ = (x - 1 + SCREEN_X) * 16;
            *(*pgif_ptr)++ = (y - 1 + SCREEN_Y) * 16;
            *(*pgif_ptr)++ = 0;
            *(*pgif_ptr)++ = 0;
            *(*pgif_ptr)++ = (x + 1 + SCREEN_X) * 16;
            *(*pgif_ptr)++ = (y + 1 + SCREEN_Y) * 16;
            *(*pgif_ptr)++ = 0;
            *(*pgif_ptr)++ = 0;
        }
    }

    *(u_long *) *pgif_ptr = SCE_GIF_SET_TAG(1, 0, 1, SCE_GS_SET_PRIM(6, 0, 0, 0, 1, 0, 0, 0, 0), 0, 3);
    *pgif_ptr += 2;
    *(u_long *) *pgif_ptr = 0x551;    // colour, two corners
    *pgif_ptr += 2;

    y = (sprite[35].xpos - TOUCHLINE_LEFT) * MINI_SCANNER_H / PITCH_WIDTH + 4;
    x = (PITCH_LENGTH - (sprite[35].ypos - GOALLINE_TOP)) * MINI_SCANNER_W / PITCH_LENGTH + 485;

    *(*pgif_ptr)++ = 255;
    *(*pgif_ptr)++ = 255;
    *(*pgif_ptr)++ = 255;
    *(*pgif_ptr)++ = 64;
    *(*pgif_ptr)++ = (x - 2 + SCREEN_X) * 16;
    *(*pgif_ptr)++ = (y - 1 + SCREEN_Y) * 16;
    *(*pgif_ptr)++ = 0;
    *(*pgif_ptr)++ = 0;
    *(*pgif_ptr)++ = (x + 2 + SCREEN_X) * 16;
    *(*pgif_ptr)++ = (y + 1 + SCREEN_Y) * 16;
    *(*pgif_ptr)++ = 0;
    *(*pgif_ptr)++ = 0;
}

/*
================
Draw3DMiniScannerLine

Draws a line of the pitch in the turning scanner
================
*/
static void Draw3DMiniScannerLine(u_int **pgif_ptr, int x1, int y1, int x2, int y2)
{
    sceVu0FVECTOR vector;
    sceVu0IVECTOR ovector;

    vector[0] = (float) x1;
    vector[1] = (float) y1;
    vector[2] = 0.0f;
    vector[3] = 1.0f;
    sceVu0RotTransPers(ovector, ThreeDMiniScannerMtx, vector, 1);
    *(*pgif_ptr)++ = ovector[0];
    *(*pgif_ptr)++ = ovector[1];
    *(*pgif_ptr)++ = 0;
    *(*pgif_ptr)++ = 0;

    vector[0] = (float) x2;
    vector[1] = (float) y2;
    vector[2] = 0.0f;
    vector[3] = 1.0f;
    sceVu0RotTransPers(ovector, ThreeDMiniScannerMtx, vector, 1);
    *(*pgif_ptr)++ = ovector[0];
    *(*pgif_ptr)++ = ovector[1];
    *(*pgif_ptr)++ = 0;
    *(*pgif_ptr)++ = 0;
}

/*
================
Draw3DMiniScanner

An attempt at a scanner in which the lines of the pitch turn in space. Nobody calls it, and nothing useful would come of it:
the numbers of its lens reach SetViewScreenMatrix in the wrong form.
================
*/
static void Draw3DMiniScanner(u_int **pgif_ptr)
{
    void SetViewScreenMatrix();    // without its parameters: the floats go to the function as doubles
    sceVu0FMATRIX view_screen_matrix;
    sceVu0FMATRIX world_view_matrix;
    sceVu0FMATRIX world_screen;
    sceVu0FMATRIX local_world;
    static sceVu0FVECTOR camera_p = { 0.0f };
    static sceVu0FVECTOR camera_rot = { 0.0f };
    static sceVu0FVECTOR Pos = { 0.0f };
    static float ang = 0.0f;

    GetEnterInfo();

    ang += 0.025;
    if (ang > 3.1415927f) {
        ang = -3.1415927f;
    }

    camera_p[0] = (float) CENTRELINE_X;
    camera_p[1] = (float) CENTRELINE_Y;
    Pos[0] = (float) CENTRELINE_X;
    Pos[1] = (float) CENTRELINE_Y;
    Pos[2] = (float) (PITCH_WIDTH / 10);

    sceVu0UnitMatrix(local_world);
    sceVu0RotMatrixX(local_world, local_world, ang);
    sceVu0RotMatrixY(local_world, local_world, -ang);
    sceVu0TransMatrix(local_world, local_world, Pos);

    // BUG: the function wants float, but gets double, because the compiler wasn't told
    SetViewScreenMatrix(view_screen_matrix, 3500.0f, 1.0f, 0.5f, 2048.0f, 2048.0f, 1.0f, 2147483648.0f, 0.1f, 34576.0f);

    sceVu0RotCameraMatrix(world_view_matrix, camera_p, camera_zd, camera_yd, camera_rot);
    sceVu0MulMatrix(world_screen, view_screen_matrix, world_view_matrix);
    sceVu0MulMatrix(ThreeDMiniScannerMtx, world_screen, local_world);

    *(u_long *) *pgif_ptr = SCE_GIF_SET_TAG(1, 0, 1, SCE_GS_SET_PRIM(1, 0, 0, 0, 1, 0, 0, 0, 0), 0, 1);
    *pgif_ptr += 2;
    *(u_long *) *pgif_ptr = 1;
    *pgif_ptr += 2;
    *(*pgif_ptr)++ = 200;
    *(*pgif_ptr)++ = 233;
    *(*pgif_ptr)++ = 200;
    *(*pgif_ptr)++ = 63;

    *(u_long *) *pgif_ptr = SCE_GIF_SET_TAG(17, 0, 0, 0, 0, 2);
    *pgif_ptr += 2;
    *(u_long *) *pgif_ptr = 0x55;    // two ends
    *pgif_ptr += 2;

    Draw3DMiniScannerLine(pgif_ptr, TOUCHLINE_LEFT, GOALLINE_TOP, TOUCHLINE_RIGHT, GOALLINE_TOP);
    Draw3DMiniScannerLine(pgif_ptr, TOUCHLINE_RIGHT, GOALLINE_TOP, TOUCHLINE_RIGHT, GOALLINE_BOTTOM);
    Draw3DMiniScannerLine(pgif_ptr, TOUCHLINE_LEFT, GOALLINE_BOTTOM, TOUCHLINE_RIGHT, GOALLINE_BOTTOM);
    Draw3DMiniScannerLine(pgif_ptr, TOUCHLINE_LEFT, GOALLINE_TOP, TOUCHLINE_LEFT, GOALLINE_BOTTOM);
    Draw3DMiniScannerLine(pgif_ptr, TOUCHLINE_LEFT, CENTRELINE_Y, TOUCHLINE_RIGHT, CENTRELINE_Y);
    Draw3DMiniScannerLine(pgif_ptr, PENALTY_AREA_LEFT, PENALTY_AREA_TOP, PENALTY_AREA_RIGHT, PENALTY_AREA_TOP);
    Draw3DMiniScannerLine(pgif_ptr, PENALTY_AREA_LEFT, GOALLINE_TOP, PENALTY_AREA_LEFT, PENALTY_AREA_TOP);
    Draw3DMiniScannerLine(pgif_ptr, PENALTY_AREA_RIGHT, GOALLINE_TOP, PENALTY_AREA_RIGHT, PENALTY_AREA_TOP);
    Draw3DMiniScannerLine(pgif_ptr, PENALTY_AREA_LEFT, PENALTY_AREA_BOTTOM, PENALTY_AREA_RIGHT, PENALTY_AREA_BOTTOM);
    Draw3DMiniScannerLine(pgif_ptr, PENALTY_AREA_LEFT, GOALLINE_BOTTOM, PENALTY_AREA_LEFT, PENALTY_AREA_BOTTOM);
    Draw3DMiniScannerLine(pgif_ptr, PENALTY_AREA_RIGHT, GOALLINE_BOTTOM, PENALTY_AREA_RIGHT, PENALTY_AREA_BOTTOM);
    Draw3DMiniScannerLine(pgif_ptr, SIX_YARD_BOX_LEFT, SIX_YARD_BOX_TOP, SIX_YARD_BOX_RIGHT, SIX_YARD_BOX_TOP);
    Draw3DMiniScannerLine(pgif_ptr, SIX_YARD_BOX_LEFT, GOALLINE_TOP, SIX_YARD_BOX_LEFT, SIX_YARD_BOX_TOP);
    Draw3DMiniScannerLine(pgif_ptr, SIX_YARD_BOX_RIGHT, GOALLINE_TOP, SIX_YARD_BOX_RIGHT, SIX_YARD_BOX_TOP);
    Draw3DMiniScannerLine(pgif_ptr, SIX_YARD_BOX_LEFT, SIX_YARD_BOX_BOTTOM, SIX_YARD_BOX_RIGHT, SIX_YARD_BOX_BOTTOM);
    Draw3DMiniScannerLine(pgif_ptr, SIX_YARD_BOX_LEFT, GOALLINE_BOTTOM, SIX_YARD_BOX_LEFT, SIX_YARD_BOX_BOTTOM);
    Draw3DMiniScannerLine(pgif_ptr, SIX_YARD_BOX_RIGHT, GOALLINE_BOTTOM, SIX_YARD_BOX_RIGHT, SIX_YARD_BOX_BOTTOM);
}

/*
================
LoadTexmakePalFileBit

Copies the palettes behind a picture of the disc into the memory of the GS, from the block clut_base on. The game stops if
there are more than max_cluts.
================
*/
void LoadTexmakePalFileBit(byte *data, int max_cluts, int clut_base)
{
    int palpos;
    int numpals;
    int i;
    int paltype;
    short Pal[256];
    uint32 TruPal[256];
    sceGsLoadImage pTex;

    palpos = 0;
    numpals = *(int *) data;
    data += 4;
    if (numpals > max_cluts) {
        printf("File has %d > %d cluts!\n", numpals, max_cluts);
        exit(0);
    }

    for (i = 0; i < numpals; i++) {
        paltype = *(int *) data;
        data += 4;
        if (paltype == 1) {
            memcpy(TruPal, data, sizeof(TruPal));
            data += sizeof(TruPal);
            PS2PaletteAdjustment32(TruPal);
            sceGsSetDefLoadImage(&pTex, clut_base + palpos, 1, SCE_GS_PSMCT32, 0, 0, 16, 16);
            FlushCache(WRITEBACK_DCACHE);
            sceGsExecLoadImage(&pTex, (u_long128 *) TruPal);
            palpos += 4;
        } else {
            memcpy(Pal, data, sizeof(Pal));
            data += sizeof(Pal);
            PS2PaletteAdjustment16(Pal, 8);
            sceGsSetDefLoadImage(&pTex, clut_base + palpos, 1, SCE_GS_PSMCT16, 0, 0, 16, 16);
            FlushCache(WRITEBACK_DCACHE);
            sceGsExecLoadImage(&pTex, (u_long128 *) Pal);
            palpos += 2;
        }
        sceGsSyncPath(0, 0);
    }
}

/*
================
DrawPopUpBoxCentre

Draws the box behind a menu, which grows from its middle while fade is above 0 and shrinks while it is below. Returns 1 when
the box has its full size. A fade of -1 puts the box item back to its smallest size; that and 0 draw nothing.
================
*/
static short DrawPopUpBoxCentre(short x, short y, short w, short h, u_int **pgif_ptr, short fade, short item)
{
    static short ix[2];
    static short iy[2];
    static short LastFade[2];

    if (fade == 0) {
        return 0;
    }
    if (fade == -1) {
        ix[item] = 32;
        iy[item] = 32;
        LastFade[item] = 0;
        return;    // BUG: nothing is returned; InitWatch, which calls it this way, doesn't look
    }
    if (fade != 0 || ix[item] > 32 || iy[item] > 32) {
        if (fade > 0) {
            ix[item] += fade * 16;
            iy[item] += fade * 16;
            if (ix[item] > w) {
                ix[item] = w;
            }
            if (iy[item] > h) {
                iy[item] = h;
            }
            LastFade[item] = fade;
        } else {
            ix[item] -= LastFade[item] * 16;
            iy[item] -= LastFade[item] * 16;
            if (ix[item] < 32) {
                ix[item] = 32;
            }
            if (iy[item] < 32) {
                iy[item] = 32;
            }
        }

        DrawBoxCentre(x, y, ix[item], iy[item], pgif_ptr);
        if (ix[item] == w && iy[item] == h) {
            return 1;
        }
    }
    return 0;
}

/*
================
PopupMenuText

Writes the lines of the menu of the pause. The chosen one is yellow.
================
*/
static void PopupMenuText(short xpos, short ypos, u_int **pgif_ptr, short Selected)
{
    short Text[7] = { 965, 972, 971, 522, 967, 1054, -1 };
    char TempStr[80];
    short i;

    i = 0;
    while (Text[i] != -1) {
        if (Selected == i) {
            IGTextCol(pgif_ptr, 1);
        } else {
            IGTextCol(pgif_ptr, 0);
        }
        sprintf(TempStr, "%s", GetTextAddr(Text[i]));
        IGTextC(pgif_ptr, (byte *) TempStr, xpos, ypos);
        ypos += 14;
        i++;
    }
}

/*
================
PopupMenuTextYesNo

Asks whether the match shall really be left, with the two answers
================
*/
static void PopupMenuTextYesNo(short xpos, short ypos, u_int **pgif_ptr, short Selected)
{
    short Text[3] = { 656, 655, -1 };
    char TempStr[80];
    short i;

    IGTextCol(pgif_ptr, 3);
    sprintf(TempStr, "%s", GetTextAddr(1054));
    IGTextC(pgif_ptr, (byte *) TempStr, xpos, ypos);
    ypos += 24;

    i = 0;
    while (Text[i] != -1) {
        if (Selected == i) {
            IGTextCol(pgif_ptr, 1);
        } else {
            IGTextCol(pgif_ptr, 0);
        }
        sprintf(TempStr, "%s", GetTextAddr(Text[i]));
        IGTextC(pgif_ptr, (byte *) TempStr, xpos, ypos);
        ypos += 14;
        i++;
    }
}

/*
================
PopupMenuTextHackScore

Writes the lines of the menu that sets the score of the match, a help for the developers
================
*/
static void PopupMenuTextHackScore(short xpos, short ypos, u_int **pgif_ptr, short Selected)
{
    short Text[5] = { 544, 545, 546, 967, -1 };
    char TempStr[80];
    short i;

    i = 0;
    while (Text[i] != -1) {
        if (Selected == i) {
            IGTextCol(pgif_ptr, 1);
        } else {
            IGTextCol(pgif_ptr, 0);
        }
        sprintf(TempStr, "%s", GetTextAddr(Text[i]));
        IGTextC(pgif_ptr, (byte *) TempStr, xpos, ypos);
        ypos += 14;
        i++;
    }
}

/*
================
DrawBoxCentre

Draws a box with a frame around its middle, put together from pictures of 16 by 16 dots
================
*/
static void DrawBoxCentre(short x, short y, short w, short h, u_int **pgif_ptr)
{
    short xpos;
    short ypos;
    short Store_xpos;
    short iw;
    short ih;

    if (h < 32) {
        h = 32;
    }
    if (w < 32) {
        w = 32;
    }
    xpos = x - w / 2;
    ypos = y - h / 2;

    w -= 32;
    w /= 16;
    h -= 32;
    h /= 16;

    Store_xpos = xpos;

    MiscGfx(pgif_ptr, 3, xpos, ypos);
    xpos += 16;
    for (iw = 0; iw < w; iw++) {
        MiscGfx(pgif_ptr, 4, xpos, ypos);
        xpos += 16;
    }
    MiscGfx(pgif_ptr, 5, xpos, ypos);

    ypos += 16;

    for (ih = 0; ih < h; ih++) {
        MiscGfx(pgif_ptr, 6, Store_xpos, ypos);
        xpos = Store_xpos + 16;
        for (iw = 0; iw < w; iw++) {
            MiscGfx(pgif_ptr, 7, xpos, ypos);
            xpos += 16;
        }
        MiscGfx(pgif_ptr, 8, xpos, ypos);
        ypos += 16;
    }

    MiscGfx(pgif_ptr, 9, Store_xpos, ypos);
    xpos = Store_xpos + 16;
    for (iw = 0; iw < w; iw++) {
        MiscGfx(pgif_ptr, 10, xpos, ypos);
        xpos += 16;
    }
    MiscGfx(pgif_ptr, 11, xpos, ypos);
}
