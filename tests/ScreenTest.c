/*
 * Copyright (c) 2024-2026 xDev-Language
 *
 * Library...: xDev-WTUI
 * File......: ScreenTest.c
 *
 */

// The checks of the screen functions ColorToN(), NToColor() and DispOutAt(): color names,
// numbers, blinking, the first color pair only, wrong color strings; the names and the numbers
// of all 256 attributes there and back, the "*" after the background in the colors of
// SetColor(); the characters and colors written to the cells, the current color, the cursor
// after the text, the right edge of the screen. The screen
// rows are read with SaveScreen(), 12 bytes a cell: the character in two bytes, then the color.
// The results are kept and shown at the end.

#include "xdev-wtui.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PAGE_LINES  20
#define MAX_RESULTS 160
#define CELL_SIZE   12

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

/* ---------------------------------------------------------------------------------------------
   The screen
   --------------------------------------------------------------------------------------------- */

// T: text is not NULL and equal to expected
static int Same( const char *text, const char *expected )
{
   return text && strcmp( text, expected ) == 0;
}

// T: the cell at row and col has character in color
static int Cell( int row, int col, int character, int color )
{
   char                *screen = SaveScreen( row, col, row, col );
   const unsigned char *cell = ( const unsigned char * )screen;
   int                  passed = ( cell[ 0 ] | ( cell[ 1 ] << 8 ) ) == character && cell[ 2 ] == color;

   free( screen );

   return passed;
}

/* ---------------------------------------------------------------------------------------------
   The checks
   --------------------------------------------------------------------------------------------- */

static void TestColorToN( void )
{
   Check( "ColorToN \"W+/B\": 31",                    ColorToN( "W+/B" ) == 31 );
   Check( "ColorToN \"N/W\": 112",                    ColorToN( "N/W" ) == 112 );
   Check( "ColorToN \"W/N\": 7",                      ColorToN( "W/N" ) == 7 );
   Check( "ColorToN \"GR+/N\": 14",                   ColorToN( "GR+/N" ) == 14 );
   Check( "ColorToN liczby \"15/1\": 31",             ColorToN( "15/1" ) == 31 && ColorToN( "0/0" ) == 0 );
   Check( "ColorToN liczby \"7/15\": 247",            ColorToN( "7/15" ) == 247 );
   Check( "ColorToN zera z przodu \"00/15\": 240",    ColorToN( "00/15" ) == 240 );
   Check( "ColorToN zera z przodu \"07/01\": 23",     ColorToN( "07/01" ) == 23 && ColorToN( "07/01" ) == ColorToN( "W/B" ) );
   Check( "ColorToN \"00/00\": 0 jak \"N/N\"",        ColorToN( "00/00" ) == 0 && ColorToN( "N/N" ) == 0 );
   Check( "ColorToN miganie \"W+*/N\": 143",          ColorToN( "W+*/N" ) == 143 );
   Check( "ColorToN tylko pierwsza para",             ColorToN( "W+/B,N/W,GR+/R" ) == 31 );
   Check( "ColorToN błędny napis i NULL: -1",         ColorToN( "Q/B" ) == -1 && ColorToN( NULL ) == -1 );
   Check( "ColorToN \"\": 0",                         ColorToN( "" ) == 0 );

   SetColor( "15/1" );
   Check( "ColorToN( SetColor() ) po \"15/1\": 31",   ColorToN( SetColor( NULL ) ) == 31 );
   SetColor( "W/N" );
}

static void TestNToColor( void )
{
   int names = 1;
   int numbers = 1;

   Check( "NToColor T: \"N/N\", \"W/N\", \"N/W\"",    Same( NToColor( 0, T ), "N/N" ) && Same( NToColor( 7, T ), "W/N" ) && Same( NToColor( 0x70, T ), "N/W" ) );
   Check( "NToColor T: 31 \"W+/B\", 78 \"GR+/R\"",    Same( NToColor( 31, T ), "W+/B" ) && Same( NToColor( 0x4E, T ), "GR+/R" ) );
   Check( "NToColor T: gwiazdka przy tle",            Same( NToColor( 159, T ), "W+/B*" ) && Same( NToColor( 0x8F, T ), "W+/N*" ) && Same( NToColor( 255, T ), "W+/W*" ) );
   Check( "NToColor F: numery z zerami",              Same( NToColor( 31, F ), "15/01" ) && Same( NToColor( 0, F ), "00/00" ) );
   Check( "NToColor F: \"00/15\" i \"15/15\"",        Same( NToColor( 240, F ), "00/15" ) && Same( NToColor( 255, F ), "15/15" ) );
   Check( "NToColor poza 0-255: \"\"",                Same( NToColor( -1, T ), "" ) && Same( NToColor( 256, F ), "" ) );

   for( int i = 0; i <= 255; ++i )
   {
      names = names && ColorToN( NToColor( i, T ) ) == i;
      numbers = numbers && ColorToN( NToColor( i, F ) ) == i;
   }

   Check( "NToColor i ColorToN: wszystkie 256 nazw",  names );
   Check( "NToColor i ColorToN: wszystkie 256 liczb", numbers );

   SetColor( "15/9" );
   Check( "SetColor zwraca \"W+/B*\"",                strncmp( SetColor( NULL ), "W+/B*,", 6 ) == 0 );
   SetColor( "W/N" );
   Check( "stary zapis \"W+*/B\" czytany jak dawniej", ColorToN( "W+*/B" ) == 159 && ColorToN( "W*+/B" ) == 159 );
}

static void TestDispOutAt( void )
{
   Scroll( NIL, NIL, NIL, NIL, 0, 0 );
   SetColor( "W/N" );

   DispOutAt( 2, 5, "Łódź", "W+/B" );
   Check( "DispOutAt: znaki w komórkach",             Cell( 2, 5, 0x141, 31 ) && Cell( 2, 6, 0xF3, 31 ) && Cell( 2, 7, 'd', 31 ) && Cell( 2, 8, 0x17A, 31 ) );
   Check( "DispOutAt: komórki obok bez zmian",        Cell( 2, 4, ' ', 7 ) && Cell( 2, 9, ' ', 7 ) );
   Check( "DispOutAt: kursor za tekstem",             Row() == 2 && Col() == 9 );
   Check( "DispOutAt: kolor bieżący zostaje",         ColorToN( SetColor( NULL ) ) == 7 );

   SetColor( "GR+/N" );
   DispOutAt( 3, 0, "ab", NULL );
   Check( "DispOutAt NULL: kolor bieżący",            Cell( 3, 0, 'a', 14 ) && Cell( 3, 1, 'b', 14 ) );
   SetColor( "W/N" );

   DispOutAt( 4, MaxCol() - 1, "abcd", NULL );
   Check( "DispOutAt: przycięty na prawej krawędzi",  Cell( 4, MaxCol() - 1, 'a', 7 ) && Cell( 4, MaxCol(), 'b', 7 ) && Cell( 5, 0, ' ', 7 ) );
   Check( "DispOutAt: kursor w tym samym wierszu",    Row() == 4 );

   DispOutAt( 6, 3, "", "W+/B" );
   Check( "DispOutAt \"\": tylko kursor",             Cell( 6, 3, ' ', 7 ) && Row() == 6 && Col() == 3 );
   DispOutAt( 7, 3, NULL, NULL );
   Check( "DispOutAt NULL jako tekst: tylko kursor",  Row() == 7 && Col() == 3 );

   DispOutAt( 8, 0, PadC( "W+/B", 8, NULL ), "W+/B" );
   Check( "DispOutAt jak w przykładzie kolorów",      Cell( 8, 0, ' ', 31 ) && Cell( 8, 2, 'W', 31 ) && Cell( 8, 5, 'B', 31 ) && Cell( 8, 7, ' ', 31 ) );
}

int main( void )
{
   char text[ 64 ];

   TestColorToN();
   TestNToColor();
   TestDispOutAt();

   Scroll( NIL, NIL, NIL, NIL, 0, 0 );
   SetPos( 0, 0 );
   for( int i = 0; i < resultCount; ++i )
   {
      if( i > 0 && i % PAGE_LINES == 0 )
      {
         SetPos( MaxRow() - 1, 0 );
         DispOut( "Naciśnij klawisz: następna strona", "N/W" );
         Inkey( 0, NIL );
         Scroll( NIL, NIL, NIL, NIL, 0, 0 );
         SetPos( 0, 0 );
      }

      QOut( results[ i ] );
   }

   snprintf( text, sizeof( text ), "%s: %d błędów", IIF( failures, "BŁĄD", "OK" ), failures );
   QOut( text );

   SetPos( MaxRow() - 1, 0 );
   DispOut( "Naciśnij klawisz: koniec", "N/W" );
   Inkey( 0, NIL );

   return IIF( failures, 1, 0 );
}
