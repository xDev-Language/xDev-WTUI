/*
 * Copyright (c) 2024-2026 xDev-Language
 *
 * Library...: xDev-WTUI
 * File......: ScrollBarTest.c
 *
 */

// The checks of ScrollBar: creating, instance variables, the styles of both orientations, the
// default colors, the place of the thumb for current and total, the cases drawn without a thumb,
// HitTest of a vertical and a horizontal scroll bar, and Update with sBlock. The scroll bars draw
// on the screen while the checks run, so the results are kept and shown at the end.

#include "xdev-wtui.h"
#include "xdev-wtui-classes.h"

#include <stdio.h>
#include <string.h>

#define PAGE_LINES  20
#define MAX_RESULTS 128

static char results[ MAX_RESULTS ][ 96 ];
static int  resultCount = 0;
static int  failures = 0;

// Keep the result of one check
static void Check( const char *name, int passed )
{
   if( resultCount < MAX_RESULTS )
      snprintf( results[ resultCount++ ], sizeof( results[ 0 ] ), "%s %s", IIF( passed, "OK  ", "BŁĄD" ), name );

   if( !passed )
      ++failures;
}

// T: text is not NULL and equal to expected
static int Same( const char *text, const char *expected )
{
   return text && strcmp( text, expected ) == 0;
}

/* ---------------------------------------------------------------------------------------------
   The block: it counts its calls and keeps the thumb it saw
   --------------------------------------------------------------------------------------------- */

static int stateCalls = 0;
static int thumbSeen = 0;

static void OnState( ScrollBar *scrollBar )
{
   ++stateCalls;
   thumbSeen = ScrollBarGetThumbPos( scrollBar );
}

// The thumb of scrollBar after current and total are set and the scroll bar is updated
static int ThumbFor( ScrollBar *scrollBar, int current, int total )
{
   ScrollBarSetTotal( scrollBar, total );
   ScrollBarSetCurrent( scrollBar, current );
   ScrollBarUpdate( scrollBar );

   return ScrollBarGetThumbPos( scrollBar );
}

/* ---------------------------------------------------------------------------------------------
   The checks
   --------------------------------------------------------------------------------------------- */

static void TestNew( void )
{
   int                     cargo = 7;
   const ScrollBarInstance full = { .colorSpec = "W/B,W+/B", .style = "<-#>", .current = 30, .total = 60, .cargo = &cargo };
   const ScrollBarInstance odd = { .style = "<#>", .current = -5, .total = -1 };
   ScrollBar              *scrollBar;

   Check( "New z NIL: NULL",                         !ScrollBarNew( NIL, 12, 40, NULL, NIL, NULL ) && !ScrollBarNew( 2, NIL, 40, NULL, NIL, NULL ) && !ScrollBarNew( 2, 12, NIL, NULL, NIL, NULL ) );
   Check( "New z orient 3: NULL",                    !ScrollBarNew( 2, 12, 40, NULL, 3, NULL ) );

   scrollBar = ScrollBarNew( 2, 12, 40, NULL, NIL, NULL );
   Check( "orient NIL: pionowy",                     ScrollBarGetOrient( scrollBar ) == SCROLL_VERTICAL );
   Check( "start, end, offset",                      ScrollBarGetStart( scrollBar ) == 2 && ScrollBarGetEnd( scrollBar ) == 12 && ScrollBarGetOffset( scrollBar ) == 40 );
   Check( "barLength end - start - 1",               ScrollBarGetBarLength( scrollBar ) == 9 );
   Check( "current 1, total 100, thumbPos 1",        ScrollBarGetCurrent( scrollBar ) == 1 && ScrollBarGetTotal( scrollBar ) == 100 && ScrollBarGetThumbPos( scrollBar ) == 1 );
   Check( "style pionowy \"↑░▓↓\"",                  Same( ScrollBarGetStyle( scrollBar ), "↑░▓↓" ) );
   Check( "colorSpec z SetColor(): 5, 2",            Same( ScrollBarGetColorSpec( scrollBar ), "N/W,N/W" ) );
   Check( "bez sBlock",                              !ScrollBarGetSBlock( scrollBar ) );

   Check( "SetStart: barLength 7",                   ScrollBarSetStart( scrollBar, 4 ) && ScrollBarGetStart( scrollBar ) == 4 && ScrollBarGetBarLength( scrollBar ) == 7 );
   Check( "SetEnd: barLength 15",                    ScrollBarSetEnd( scrollBar, 20 ) && ScrollBarGetEnd( scrollBar ) == 20 && ScrollBarGetBarLength( scrollBar ) == 15 );
   Check( "SetOffset",                               ScrollBarSetOffset( scrollBar, 50 ) && ScrollBarGetOffset( scrollBar ) == 50 );
   Check( "SetCurrent, SetTotal",                    ScrollBarSetCurrent( scrollBar, 30 ) && ScrollBarSetTotal( scrollBar, 60 ) && ScrollBarGetCurrent( scrollBar ) == 30 && ScrollBarGetTotal( scrollBar ) == 60 );
   Check( "SetCurrent bez Update: thumbPos stoi",    ScrollBarGetThumbPos( scrollBar ) == 1 );
   Check( "SetOrient 3: F",                          !ScrollBarSetOrient( scrollBar, 3 ) && ScrollBarGetOrient( scrollBar ) == SCROLL_VERTICAL );
   Check( "SetOrient poziomy: styl zostaje",         ScrollBarSetOrient( scrollBar, SCROLL_HORIZONTAL ) && Same( ScrollBarGetStyle( scrollBar ), "↑░▓↓" ) );
   Check( "SetStyle NULL: poziomy \"←░▓→\"",         ScrollBarSetStyle( scrollBar, NULL ) && Same( ScrollBarGetStyle( scrollBar ), "←░▓→" ) );
   Check( "SetStyle 4 znaki",                        ScrollBarSetStyle( scrollBar, "<-#>" ) && Same( ScrollBarGetStyle( scrollBar ), "<-#>" ) );
   Check( "SetStyle 3 znaki: F, bez zmian",          !ScrollBarSetStyle( scrollBar, "<#>" ) && Same( ScrollBarGetStyle( scrollBar ), "<-#>" ) );
   Check( "SetCargo",                                ScrollBarSetCargo( scrollBar, &cargo ) && ScrollBarGetCargo( scrollBar ) == &cargo );
   Check( "SetSBlock",                               ScrollBarSetSBlock( scrollBar, OnState ) && ScrollBarGetSBlock( scrollBar ) == OnState );
   Check( "SetColorSpec, NULL: domyślny",            ScrollBarSetColorSpec( scrollBar, "W/B,W+/B" ) && Same( ScrollBarGetColorSpec( scrollBar ), "W/B,W+/B" )
                                                     && ScrollBarSetColorSpec( scrollBar, NULL ) && Same( ScrollBarGetColorSpec( scrollBar ), "N/W,N/W" ) );
   ScrollBarFree( scrollBar );

   scrollBar = ScrollBarNew( 10, 30, 20, NULL, SCROLL_HORIZONTAL, NULL );
   Check( "poziomy: style \"←░▓→\"",                 ScrollBarGetOrient( scrollBar ) == SCROLL_HORIZONTAL && Same( ScrollBarGetStyle( scrollBar ), "←░▓→" ) );
   ScrollBarFree( scrollBar );

   scrollBar = ScrollBarNew( 2, 12, 40, NULL, NIL, &full );
   Check( "instance: colorSpec, style, cargo",       Same( ScrollBarGetColorSpec( scrollBar ), "W/B,W+/B" ) && Same( ScrollBarGetStyle( scrollBar ), "<-#>" ) && ScrollBarGetCargo( scrollBar ) == &cargo );
   Check( "instance: current 30, total 60",          ScrollBarGetCurrent( scrollBar ) == 30 && ScrollBarGetTotal( scrollBar ) == 60 && ScrollBarGetThumbPos( scrollBar ) == 1 );
   ScrollBarFree( scrollBar );
   scrollBar = ScrollBarNew( 10, 30, 20, NULL, SCROLL_HORIZONTAL, &odd );
   Check( "instance poniżej 1 i zły styl",           ScrollBarGetCurrent( scrollBar ) == 1 && ScrollBarGetTotal( scrollBar ) == 100 && Same( ScrollBarGetStyle( scrollBar ), "←░▓→" ) );
   ScrollBarFree( scrollBar );

   SetColor( "W/B,GR+/R,,BG/B,N/W" );
   scrollBar = ScrollBarNew( 2, 12, 40, NULL, NIL, NULL );
   Check( "colorSpec z innego SetColor(): 5, 2",     Same( ScrollBarGetColorSpec( scrollBar ), "N/W,GR+/R" ) );
   ScrollBarFree( scrollBar );
   SetColor( "W/N,N/W,N/N,N/N,N/W" );

   Check( "Get na NULL",                             ScrollBarGetStart( NULL ) == 0 && ScrollBarGetStyle( NULL ) == NULL && ScrollBarGetThumbPos( NULL ) == 0 );
   Check( "Set na NULL: F",                          !ScrollBarSetStart( NULL, 1 ) && !ScrollBarSetOrient( NULL, SCROLL_VERTICAL ) && !ScrollBarSetStyle( NULL, NULL ) );
   Check( "metody na NULL",                          !ScrollBarDisplay( NULL ) && !ScrollBarUpdate( NULL ) && ScrollBarHitTest( NULL, 1, 1 ) == HTNOWHERE );
   ScrollBarFree( NULL );
}

static void TestThumb( void )
{
   ScrollBar *scrollBar = ScrollBarNew( 2, 12, 40, NULL, NIL, NULL );   /* barLength 9 */

   Check( "Display",                                 ScrollBarDisplay( scrollBar ) );
   Check( "thumb: 1 ze 100 -> 1",                    ThumbFor( scrollBar, 1, 100 ) == 1 );
   Check( "thumb: 25 ze 100 -> 3",                   ThumbFor( scrollBar, 25, 100 ) == 3 );
   Check( "thumb: 50 ze 100 -> 5",                   ThumbFor( scrollBar, 50, 100 ) == 5 );
   Check( "thumb: 100 ze 100 -> 9",                  ThumbFor( scrollBar, 100, 100 ) == 9 );
   Check( "thumb: 6 z 10 -> 6",                      ThumbFor( scrollBar, 6, 10 ) == 6 );
   Check( "thumb: 0 -> 1",                           ThumbFor( scrollBar, 0, 100 ) == 1 );
   Check( "thumb: 200 ze 100 -> 9 (koniec)",         ThumbFor( scrollBar, 200, 100 ) == 9 );
   Check( "thumb: total 1 -> bez zmian",             ThumbFor( scrollBar, 1, 1 ) == 9 );

   ScrollBarSetTotal( scrollBar, 100 );
   ScrollBarSetEnd( scrollBar, 4 );                                /* barLength 1 */
   ScrollBarSetCurrent( scrollBar, 1 );
   Check( "barLength 1: Display bez suwaka",         ScrollBarDisplay( scrollBar ) && ScrollBarGetThumbPos( scrollBar ) == 9 );
   ScrollBarFree( scrollBar );
}

static void TestHitTest( void )
{
   ScrollBar *scrollBar = ScrollBarNew( 2, 12, 40, NULL, NIL, NULL );

   ThumbFor( scrollBar, 50, 100 );                                 /* the thumb at row 7 */
   Check( "pionowy: strzałki",                       ScrollBarHitTest( scrollBar, 2, 40 ) == HTSCROLLUNITDEC && ScrollBarHitTest( scrollBar, 12, 40 ) == HTSCROLLUNITINC );
   Check( "pionowy: suwak",                          ScrollBarHitTest( scrollBar, 7, 40 ) == HTSCROLLTHUMBDRAG );
   Check( "pionowy: przed suwakiem",                 ScrollBarHitTest( scrollBar, 3, 40 ) == HTSCROLLBLOCKDEC && ScrollBarHitTest( scrollBar, 6, 40 ) == HTSCROLLBLOCKDEC );
   Check( "pionowy: za suwakiem",                    ScrollBarHitTest( scrollBar, 8, 40 ) == HTSCROLLBLOCKINC && ScrollBarHitTest( scrollBar, 11, 40 ) == HTSCROLLBLOCKINC );
   Check( "pionowy: poza",                           ScrollBarHitTest( scrollBar, 7, 41 ) == HTNOWHERE && ScrollBarHitTest( scrollBar, 1, 40 ) == HTNOWHERE
                                                     && ScrollBarHitTest( scrollBar, 13, 40 ) == HTNOWHERE );
   ScrollBarFree( scrollBar );

   scrollBar = ScrollBarNew( 10, 30, 20, NULL, SCROLL_HORIZONTAL, NULL );
   ThumbFor( scrollBar, 100, 100 );                                /* the thumb at column 29 */
   Check( "poziomy: Display",                        ScrollBarDisplay( scrollBar ) );
   Check( "poziomy: strzałki",                       ScrollBarHitTest( scrollBar, 20, 10 ) == HTSCROLLUNITDEC && ScrollBarHitTest( scrollBar, 20, 30 ) == HTSCROLLUNITINC );
   Check( "poziomy: suwak przy końcu",               ScrollBarHitTest( scrollBar, 20, 29 ) == HTSCROLLTHUMBDRAG );
   Check( "poziomy: przed suwakiem",                 ScrollBarHitTest( scrollBar, 20, 15 ) == HTSCROLLBLOCKDEC );
   Check( "poziomy: inny wiersz",                    ScrollBarHitTest( scrollBar, 21, 15 ) == HTNOWHERE );
   ScrollBarFree( scrollBar );
}

static void TestUpdate( void )
{
   ScrollBar *scrollBar = ScrollBarNew( 2, 12, 40, OnState, NIL, NULL );

   ScrollBarDisplay( scrollBar );
   ScrollBarSetCurrent( scrollBar, 50 );
   ScrollBarUpdate( scrollBar );
   Check( "Update: sBlock 1 raz, przed ruchem",      stateCalls == 1 && thumbSeen == 1 );
   Check( "Update: suwak na 5",                      ScrollBarGetThumbPos( scrollBar ) == 5 );
   ScrollBarUpdate( scrollBar );
   Check( "Update bez ruchu: sBlock i tak",          stateCalls == 2 && thumbSeen == 5 && ScrollBarGetThumbPos( scrollBar ) == 5 );
   ScrollBarFree( scrollBar );
}

int main( void )
{
   char text[ 64 ];

   SetColor( "W/N,N/W,N/N,N/N,N/W" );
   Scroll( NIL, NIL, NIL, NIL, 0, 0 );
   TestNew();
   TestThumb();
   TestHitTest();
   TestUpdate();

   Scroll( NIL, NIL, NIL, NIL, 0, 0 );
   SetPos( 0, 0 );
   for( int i = 0; i < resultCount; ++i )
   {
      if( i > 0 && i % PAGE_LINES == 0 )
      {
         SetPos( MaxRow(), 0 );
         DispOut( "Naciśnij klawisz: następna strona", "N/W" );
         Inkey( 0, NIL );
         Scroll( NIL, NIL, NIL, NIL, 0, 0 );
         SetPos( 0, 0 );
      }

      QOut( results[ i ] );
   }

   snprintf( text, sizeof( text ), "%s: %d błędów", IIF( failures, "BŁĄD", "OK" ), failures );
   QOut( text );

   SetPos( MaxRow(), 0 );
   DispOut( "Naciśnij klawisz: koniec", "N/W" );
   Inkey( 0, NIL );

   return IIF( failures, 1, 0 );
}
