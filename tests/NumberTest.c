/*
 * Copyright (c) 2024-2026 xDev-Language
 *
 * Library...: xDev-WTUI
 * File......: NumberTest.c
 *
 */

// The checks of the number functions Max() and Min(): positive and negative numbers, equal
// numbers, the edges of int64_t, positions in a file past 4 GB, dates, and each argument counted
// once. The results are kept and shown at the end.

#include "xdev-wtui.h"

#include <stdio.h>
#include <string.h>

#define PAGE_LINES  20
#define MAX_RESULTS 160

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
   The checks
   --------------------------------------------------------------------------------------------- */

static void TestMax( void )
{
   Check( "Max 1, 2: 2",                              Max( 1, 2 ) == 2 && Max( 2, 1 ) == 2 );
   Check( "Max ujemne: -1",                           Max( -1, -5 ) == -1 && Max( -5, -1 ) == -1 );
   Check( "Max ujemna i dodatnia",                    Max( -3, 3 ) == 3 );
   Check( "Max równe",                                Max( 7, 7 ) == 7 && Max( 0, 0 ) == 0 );
   Check( "Max brzegi int64_t",                       Max( INT64_MIN, INT64_MAX ) == INT64_MAX && Max( INT64_MAX, INT64_MIN ) == INT64_MAX );
   Check( "Max pozycje w pliku ponad 4 GB",           Max( 5000000000LL, 4294967296LL ) == 5000000000LL );
}

static void TestMin( void )
{
   Check( "Min 1, 2: 1",                              Min( 1, 2 ) == 1 && Min( 2, 1 ) == 1 );
   Check( "Min ujemne: -5",                           Min( -1, -5 ) == -5 && Min( -5, -1 ) == -5 );
   Check( "Min ujemna i dodatnia",                    Min( -3, 3 ) == -3 );
   Check( "Min równe",                                Min( 7, 7 ) == 7 && Min( 0, 0 ) == 0 );
   Check( "Min brzegi int64_t",                       Min( INT64_MIN, INT64_MAX ) == INT64_MIN && Min( INT64_MAX, INT64_MIN ) == INT64_MIN );
   Check( "Min pozycje w pliku ponad 4 GB",           Min( 5000000000LL, 4294967296LL ) == 4294967296LL );
}

static void TestDates( void )
{
   int earlier = 20251231;
   int later = 20261203;

   Check( "daty: Max późniejsza",                     Max( earlier, later ) == later && Same( DToS( ( int )Max( earlier, later ) ), "20261203" ) );
   Check( "daty: Min wcześniejsza",                   Min( later, earlier ) == earlier && Same( DToS( ( int )Min( later, earlier ) ), "20251231" ) );
}

static void TestOnce( void )
{
   int left = 1;
   int right = 5;

   Check( "Max liczy argumenty raz",                  Max( left++, right++ ) == 5 && left == 2 && right == 6 );
   Check( "Min liczy argumenty raz",                  Min( left++, right++ ) == 2 && left == 3 && right == 7 );
}

// As in the viewer: a line number kept between 1 and the number of lines
static void TestViewer( void )
{
   int lines = 100;

   Check( "przeglądarka: linia w zakresie",           Max( 1, Min( 50, lines ) ) == 50 );
   Check( "przeglądarka: linia za końcem",            Max( 1, Min( 120, lines ) ) == 100 );
   Check( "przeglądarka: linia przed początkiem",     Max( 1, Min( -3, lines ) ) == 1 );
   Check( "przeglądarka: pusty plik",                 Max( 1, Min( 1, 0 ) ) == 1 && Min( 1, 0 ) == 0 );
}

int main( void )
{
   char text[ 64 ];

   TestMax();
   TestMin();
   TestDates();
   TestOnce();
   TestViewer();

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
