// w_mn0.c -- the menu of the famous matches of the past: its table of ten, the message with all about one of them, and the choice of one to play

#include "common.h"

extern short SetExtraTime;
static short Func_Back(HOTSPOT_ITEM *HS_Ptr);
static short Func_Continue(HOTSPOT_ITEM *HS_Ptr);
static short Func_DisplayInfo(HOTSPOT_ITEM *HS_Ptr);
static void DoMessageThing(short x, short y, short w, short h, short tabrows);

FamousMatchesT FamousMatches[10] = {
    {
        "Quarter Final", 1994, "Bulgaria", "Germany", 0, 0,
        "Mihailov,Yankov,Kiriakov,Houbtchev,Balakov, Letchkov(1),Sirakov,Ivanov,Tzvetanov, Kostadinov(Guentchev),Stoichkov(1)(Yordanov)",
        "Illgner,Matthaus(1,pen),Kohler,Berthol,   Helmer,Hassler(Brehme),Buchwald,Moller, Wagner(Struntz),Voller,Klinsmann",
        0, 0, 2, 1, 0, 0, "Stoichkov,Letchkov", "Matthaus(pen)", "Torres(Colombia)", 72416,
        "New York, 10th July 1994, Giants Stadium"
    },
    {
        "Final", 1998, "France", "Brazil", 0, 0,
        "Barthez,Lizarazu,Leboeuf,Desailly,Thuram, Djorkaeff(Viera),Deschamps,Zidane(2),Petit(1), Karembeu(Boghossian),Guivarc'h(Dugarry)",
        "Taffarel,Cafu,Aldair,Baiano,Carlos, Sampaio(Edmundo),Dunga,Rivaldo, Leonardo(Denilson),Bebeto,Ronaldo", 2,
        0, 3, 0, 0, 0, "Zidane(2),Petit", "", "S.Belqola(Morocco)", 80000,
        "Saint-Denis,12th July 1998 , Stade de France"
    },
    {
        "Second Round", 1998, "Argentina", "England", 0, 0,
        "Roa,Ayala,Vivas,Zanetti(1),Almeyda, Simeone(Berti),Ortega,Veron,Lopez(Gallardo), Batistuta(1)(Crespo)",
        "Seaman,Campbell,LeSaux(Southgate),Adams, Neville,Ince,Beckham,Anderton(Batty), Scholes(Merson),Shearer(1),Owen(1)",
        2, 2, 2, 2, 4, 3, "Batistuta,Zanetti", "Shearer,Owen", "K.M Nielsen(Denmark)", 36000,
        "Saint-Etienne, 30th June 1982 ,Stade Geoffrey Guichard"
    },
    {
        "Final", 1982, "Italy", "West Germany", 0, 0,
        "Zoff,Cabrini,Scirea,Gentile,Collovati,Oriali, Bergomi,Tardelli(1),Conti,Rossi(1), Graziani(Altobelli(1))(Causio)",
        "Schumacher,Kaltz,Stielike,K-H Forster, Dremmler(Hubesch),Breitner(1),Briegel, Littbarski,Fischer,Rummenigge(H.Muller)",
        0, 0, 3, 1, 0, 0, "Rossi,Tardelli,Altobelli", "Breitner", "Arnaldo Cesar Coelho(Brazil)", 90000,
        "Madrid,11th July 1982,Estadio Santiago Bernabeu"
    },
    {
        "First Round", 1978, "Peru", "Scotland", 0, 0,
        "Quigora,Duarte,Manzo,Chumpitaz,Diaz,Valasquez, Cueto(1)(P.Rojas),Cubillas(2),Munante, La Rosa(Sotil),Oblitas",
        "Rough,Kennedy,Burns,Buchan,Forsyth, Rioch(Gemmill),Masson(Macari),Hartford,Daglish, Jordan(1),Johnston",
        1, 1, 3, 1, 0, 0, "Cueto,Cubillas(2)", "Jordan", "Ulf Eriksson (Sweden)", 45000,
        "Cordoba,3rd June 1978 ,Estadio Cordoba"
    },
    {
        "Final", 1954, "West Germany", "Hungary", 0, 0,
        "Turek,Posipal,Kohlmeyer,Eckel,Liebrich,Mai, Rahn(2),Morlock(1),O.Walter,F.Walter,Schafer",
        "Grosics,Buzanszky,Lantos,Bozsik,Lorant, Zakarias,Puskas(1),Kocsis,Hidegkuti,Czibor(1), Toth", 2, 2, 3, 2,
        0, 0, "Morlock,Rahn(2)", "Puskas,Czibor", "Bill Ling(England)", 60000,
        "Berne,4th July 1954 ,Wankdorf Stadion"
    },
    {
        "First Round", 1990, "Cameroon", "Argentina", 0, 0,
        "N'kono,Ebwelle,Massinga,Kunde,N'Dip,Tataw, M'Bouh,Kana-Biyika,Makanay(Milla), M'Fede(Libiih),Omam-Biyik(1)",
        "Pumpido,Simon,Ruggeri(Caniggia),Fabbri, Sensini(Calderon),Lorenzo,Batista,Burruchaga, Basualdo,Maradona,Balbo",
        0, 0, 1, 0, 0, 0, "Oman-Biyik", "", "Michael Vautrot (France)", 73780,
        "Milan,8th June 1990 ,Stadio Giuseppe Meazza"
    },
    {
        "Final", 1978, "Argentina", "Holland", 0, 0,
        "Fillol,Olguin,L.Galvan,Passarella,Tarantini, Ardiles(Larossa),Gallego,Kempes(2),Bertoni(1), Luque,Otiz(Houseman)",
        "Jongbloed,Jansen(Suurbier),Brandts,Krol, Poortvliet,Haan,W.van der Kerkhof,Neeskens, R.van der Kerkhof,Rep(Nanninga(1)),Rensenbrink",
        1, 1, 3, 1, 0, 0, "Kempes(2), Bertoni", "Nanninga", "Sergio Gonella", 77260,
        "Beunos Aires,25th June 1978,Estadio Monumental"
    },
    {
        "Final", 1966, "England", "West Germany", 0, 0,
        "Banks,Cohen,Wilson,Stiles,J.Charlton,Moore, Ball,Hurst(3),R.Charlton,Hunt,Peters(1)",
        "Tlkowski,Hottges,Weber(1),Schulz,Schnellinger, Beckenbauer,Haller(1),Overath,Seeler,Held, Emmerich", 1, 1,
        4, 2, 0, 0, "Hurst(3),Peters", "Haller,Weber", "Gottfried Dienst (Switzerland)", 96924,
        "London,30th July 1966 ,Wembley"
    },
    {
        "Final", 1970, "Brazil", "Italy", 0, 0,
        "Felix,Carlos Alberto(1),Brito,Piazza,Everaldo, Clodoaldo,Gerson(1),Jairzinho(1),Toastao, Pele(1),Rivelino",
        "Albertosi,Cera,Burgnich,Bertini(Juliano), Rosato,Faccheti,Domenghini,Mazzola,de Sisti, Boninsegna(1)(Rivera),Riva",
        1, 1, 4, 1, 0, 0, "Pele,Gerson,Jairzinho,Carlos Alberto", "Boninsegna", "Rudolf Glockner (East Germany)",
        107000, "Mexico City,21st June 1970,Estadio Azteca"
    }
};
static bool DisplayingBox = FALSE;
static short string[500];

/*
================
Init_W_MN0

Fills the table with the teams and the years
================
*/
void Init_W_MN0(void)
{
    short i;

    if (IsItNewMenu()) {
        EmployButton(BUTTON_TRIANGLE, Func_Back);
        for (i = 0; i < 10; i++) {
            PCVar1[i] = FamousMatches[i].TeamAName;
            PCVar2[i] = FamousMatches[i].TeamBName;
            Var3[i] = FamousMatches[i].Year;
        }
        DisplayingBox = FALSE;
    }
}

/*
================
Func_Back
================
*/
static short Func_Back(HOTSPOT_ITEM *HS_Ptr)
{
    MenuOption = MENU_A_MN1;
    return MENU_EXIT;
}

/*
================
Func_Continue

The match of this line is played again. A person can take over either of the teams.
================
*/
static short Func_Continue(HOTSPOT_ITEM *HS_Ptr)
{
    MenuCameFrom = MenuOption;
    MenuOption = MENU_A_MN4;

    KOTeam[0] = FamousMatches[HS_Ptr->HS_TabRowNum].TeamANo;
    KOTeam[1] = FamousMatches[HS_Ptr->HS_TabRowNum].TeamBNo;

    Edit0 = 0;
    Edit1 = 0;
    CopyTeams(0);    // the original had no prototype of it in sight
    CopyTeams(1);

    TeamsCanControl[0] = 1;
    TeamsCanControl[1] = 1;

    return MENU_EXIT;
}

/*
================
Func_DisplayInfo

Puts together the text about the match of this line. DoMessageThing() shows it.
================
*/
static short Func_DisplayInfo(HOTSPOT_ITEM *HS_Ptr)
{
    short MouseX, MouseY;
    long Btns;

    DoMouse(&MouseX, &MouseY, &Btns);
    Btns = DoAllMouseButtons();

    sprintf(string, "%s\n%s\n\n%s %d (%d) %s (%d) %d %s\n%s %s - %s (%i)\n\n%s\n%s\n%s\n%s",
            FamousMatches[HS_Ptr->HS_TabRowNum].RoundName,
            FamousMatches[HS_Ptr->HS_TabRowNum].Venue,
            FamousMatches[HS_Ptr->HS_TabRowNum].TeamAName,
            FamousMatches[HS_Ptr->HS_TabRowNum].FullTimeGoalsA,
            FamousMatches[HS_Ptr->HS_TabRowNum].FirstHalfGoalsA,
            GetTextAddr(152),
            FamousMatches[HS_Ptr->HS_TabRowNum].FirstHalfGoalsB,
            FamousMatches[HS_Ptr->HS_TabRowNum].FullTimeGoalsB,
            FamousMatches[HS_Ptr->HS_TabRowNum].TeamBName,
            GetTextAddr(40),
            FamousMatches[HS_Ptr->HS_TabRowNum].RefereeName,
            GetTextAddr(1217),
            FamousMatches[HS_Ptr->HS_TabRowNum].Attendance,
            GetTextAddr(150),
            FamousMatches[HS_Ptr->HS_TabRowNum].TeamASquad,
            GetTextAddr(151),
            FamousMatches[HS_Ptr->HS_TabRowNum].TeamBSquad);

    DisplayingBox = TRUE;
    return MENU_REDRAW;
}

/*
================
DoMessageThing

Shows the text about a match in a message box when one has been chosen, otherwise only the picture of the button that leads back
================
*/
static void DoMessageThing(short x, short y, short w, short h, short tabrows)
{
    x = 60;
    if (DisplayingBox == TRUE) {
        DisplayingBox = FALSE;
        DoMessageBox2(string, 0);
        return;
    }
    DoGraphic(x, 449, I_NTriangle, ALIGN_TOP);
}

static MENU_ITEM Menu_Tab1[] = {
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_ICON_IMM, { { 92, -3, ALIGN_TOPLEFT, 0 } }, (void *) I_SButIn, Func_DisplayInfo },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_Black, NULL },
    { M_TEXT_IMM, { { 95, -2, ALIGN_TOPLEFT, 0 } }, (void *) 1216, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_TEXT_PTR_CPTR, { { 280, 0, ALIGN_TOPRIGHT, 4 } }, PCVar1, NULL },
    { M_TEXT_PTR_CPTR, { { 360, 0, ALIGN_TOPLEFT, 4 } }, PCVar2, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_Light_Green, NULL },
    { M_TEXT_IMM, { { 320, 1, ALIGN_TOP, 0 } }, (void *) 152, NULL },
    { M_ICON_IMM, { { 550, -4, ALIGN_TOPLEFT, 0 } }, (void *) I_SButIn, Func_Continue },
    { M_NUMBER_SPTR, { { 486, -2, ALIGN_TOPLEFT, 2 } }, Var3, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};

static SPECIAL_ANIMATION MessageThing = { 0, 1, DoMessageThing };

MENU_ITEM Menu_W_MN0[] = {
    { M_INIT, { { 0, 0, 0, 0 } }, Init_W_MN0, NULL },
    { M_BACKGROUND_IMM, { { 0, 0, 0, 0 } }, (void *) B_1Panel, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 3, NULL },
    { M_TEXT_IMM, { { 320, 13, ALIGN_CENTRE, 0 } }, (void *) 1202, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_COMPLETE, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_TABLE, { { -2, 90, 10, 32 } }, Menu_Tab1, NULL },
    { M_ANIMATION, { { 0, 0, 0, 0 } }, &MessageThing, NULL },
    { M_END, { { 320, 452, ALIGN_CENTRE, 0 } }, NULL, Func_NoExit }
};
