/*
 * Copyright (c) 2024-2026 xDev-Language
 *
 * Library...: xDev-WTUI
 * File......: AlertTest.c
 *
 */

// The checks of the first letter of an Alert() option: ASCII and Polish letters, upper and lower
// case, a letter of no option, Enter and Esc. The keys come from GtSetKeyRead(). It checks the
// box drawn by the library (gtansi); a driver with a window may show a box of the system instead.
// The results are kept and shown at the end.

#include "xdev-wtui.h"
#include "xdev-wtui-inkey.h"

#include <stdio.h>

#define PAGE_LINES  20
#define MAX_RESULTS 40

// A Unicode key, as a driver gives a letter beyond ASCII
#define KEY_UNICODE( c ) ( 0x43000000 | ( c ) )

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
   The keys: GtSetKeyRead() gives them one by one, then Esc
   --------------------------------------------------------------------------------------------- */

static const int *script;
static int        scriptPos;

static int ScriptKey( int value )
{
   ( void )value;
   if( !script[ scriptPos ] )
      return K_ESC;

   return script[ scriptPos++ ];
}

// Alert() with the options below, answered by keys (ending with 0)
static int Answer( const int *keys )
{
   static const char *options[] = { "Śniadanie", "Obiad", "Łódka", "żółw", NULL };
   int                choice;

   script = keys;
   scriptPos = 0;
   GtSetKeyRead( ScriptKey );
   choice = Alert( "Wybierz", options );
   GtSetKeyRead( NULL );

   return choice;
}

/* ---------------------------------------------------------------------------------------------
   The checks
   --------------------------------------------------------------------------------------------- */

static void TestLetters( void )
{
   static const int smallS[] = { KEY_UNICODE( 0x015B ), 0 };
   static const int bigS[] = { KEY_UNICODE( 0x015A ), 0 };
   static const int smallO[] = { 'o', 0 };
   static const int bigO[] = { 'O', 0 };
   static const int smallL[] = { KEY_UNICODE( 0x0142 ), 0 };
   static const int bigZ[] = { KEY_UNICODE( 0x017B ), 0 };
   static const int other[] = { 'x', KEY_UNICODE( 0x0105 ), 0 };
   static const int enter[] = { K_ENTER, 0 };

   Check( "ś wybiera Śniadanie",                       Answer( smallS ) == 1 );
   Check( "Ś wybiera Śniadanie",                       Answer( bigS ) == 1 );
   Check( "o wybiera Obiad",                           Answer( smallO ) == 2 );
   Check( "O wybiera Obiad",                           Answer( bigO ) == 2 );
   Check( "ł wybiera Łódka",                           Answer( smallL ) == 3 );
   Check( "Ż wybiera żółw",                            Answer( bigZ ) == 4 );
   Check( "x i ą bez opcji, potem Esc: 0",             Answer( other ) == 0 );
   Check( "Enter wybiera pierwszą",                    Answer( enter ) == 1 );
}

int main( void )
{
   char text[ 64 ];

   TestLetters();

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
