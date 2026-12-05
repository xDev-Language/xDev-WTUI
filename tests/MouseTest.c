/*
 * Copyright (c) 2024-2026 xDev-Language
 *
 * Library...: xDev-WTUI
 * File......: MouseTest.c
 *
 */

// The checks of the mouse functions: the region of MSetBounds() and how MSetPos(), MRow() and
// MCol() are held in it, and MSaveState() with MRestState(). The results are kept and shown at
// the end.

#include "xdev-wtui.h"

#include <stdio.h>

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

// T when the mouse is at row, col
static int MouseAt( int row, int col )
{
   return MRow() == row && MCol() == col;
}

// T when the region of MSetBounds(), read with MSaveState(), is top, left, bottom, right
static int Region( int top, int left, int bottom, int right )
{
   MouseSaveState state;

   MSaveState( &state );

   return state.region.top == top && state.region.left == left && IIF( state.region.bottom == NIL, MaxRow(), state.region.bottom ) == bottom && IIF( state.region.right == NIL, MaxCol(), state.region.right ) == right;
}

/* ---------------------------------------------------------------------------------------------
   The checks
   --------------------------------------------------------------------------------------------- */

static void TestBounds( void )
{
   Check( "na starcie obszar to cały ekran",           Region( 0, 0, MaxRow(), MaxCol() ) );
   MSetPos( 3, 4 );
   Check( "bez obszaru MSetPos 3, 4",                  MouseAt( 3, 4 ) );

   MSetBounds( 5, 10, 15, 60 );
   Check( "MSetBounds 5, 10, 15, 60",                  Region( 5, 10, 15, 60 ) );
   MSetPos( 0, 0 );
   Check( "MSetPos 0, 0 trafia na róg 5, 10",          MouseAt( 5, 10 ) );
   MSetPos( 20, 70 );
   Check( "MSetPos 20, 70 trafia na róg 15, 60",       MouseAt( 15, 60 ) );
   MSetPos( 8, 30 );
   Check( "MSetPos 8, 30 w obszarze bez zmian",        MouseAt( 8, 30 ) );
   MSetPos( 2, 30 );
   Check( "MSetPos 2, 30 trafia na górę 5, 30",        MouseAt( 5, 30 ) );

   MSetBounds( 15, 60, 5, 10 );
   Check( "odwrócone krawędzie zamienione",            Region( 5, 10, 15, 60 ) );
   MSetBounds( -3, -3, 9999, 9999 );
   Check( "poza ekranem przycięte do ekranu",          Region( 0, 0, MaxRow(), MaxCol() ) );
   MSetBounds( 2, 2, NIL, NIL );
   Check( "NIL to brzeg ekranu",                       Region( 2, 2, MaxRow(), MaxCol() ) );

   MSetBounds( 0, 0, MaxRow(), MaxCol() );
   MSetPos( 1, 1 );
   Check( "cały ekran zdejmuje ograniczenie",          Region( 0, 0, MaxRow(), MaxCol() ) && MouseAt( 1, 1 ) );
   MSetBounds( NIL, NIL, NIL, NIL );
   Check( "MSetBounds z NIL to cały ekran",            Region( 0, 0, MaxRow(), MaxCol() ) );
   MSetPos( 0, 0 );
}

static void TestSaveRest( void )
{
   MouseSaveState saved, moved = { 0, 0, T, { 5, 10, 15, 60 } };

   MSetBounds( 5, 10, 15, 60 );
   MSetPos( 7, 20 );
   MSetCursor( F );
   MSaveState( &saved );
   Check( "MSaveState: pozycja 7, 20",                 saved.row == 7 && saved.col == 20 );
   Check( "MSaveState: ukryty",                        !saved.visible );
   Check( "MSaveState: obszar 5, 10, 15, 60",          saved.region.top == 5 && saved.region.left == 10 && saved.region.bottom == 15 && saved.region.right == 60 );

   MSetBounds( NIL, NIL, NIL, NIL );
   MSetCursor( T );
   MSetPos( 0, 0 );
   MRestState( &saved );
   Check( "MRestState: obszar wrócił",                 Region( 5, 10, 15, 60 ) );
   Check( "MRestState: pozycja wróciła",               MouseAt( 7, 20 ) );
   Check( "MRestState: znów ukryty",                   !MSetCursor( NIL ) );

   MRestState( &moved );
   Check( "MRestState: pozycja trzymana w obszarze",   MouseAt( 5, 10 ) && MSetCursor( NIL ) );

   MSetBounds( 2, 3, NIL, NIL );
   MSaveState( &saved );
   Check( "brzeg ekranu zapisany jako NIL",            saved.region.top == 2 && saved.region.left == 3 && saved.region.bottom == NIL && saved.region.right == NIL );
   MSetBounds( NIL, NIL, NIL, NIL );
   MRestState( &saved );
   Check( "po MRestState znów do brzegu ekranu",       Region( 2, 3, MaxRow(), MaxCol() ) );

   MSetBounds( NIL, NIL, NIL, NIL );
   MSetCursor( T );
   MSetPos( 0, 0 );
}

int main( void )
{
   char text[ 64 ];

   TestBounds();
   TestSaveRest();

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
