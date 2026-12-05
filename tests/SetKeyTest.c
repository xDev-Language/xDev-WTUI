/*
 * Copyright (c) 2024-2026 xDev-Language
 *
 * Library...: xDev-WTUI
 * File......: SetKeyTest.c
 *
 */

// The checks of SetKey() and SetKeyGet(): a key without a block, assigning, changing and taking
// a block away, the cargo, several keys at once, and the block called as a wait state calls it.
// The results are kept and shown at the end.

#include "xdev-wtui.h"
#include "xdev-wtui-classes.h"
#include "xdev-wtui-inkey.h"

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

/* ---------------------------------------------------------------------------------------------
   The blocks: the cargo counts the calls, the last readVar is kept
   --------------------------------------------------------------------------------------------- */

static char lastVar[ 32 ];

static xBool Help( const char *readVar, void *cargo )
{
   ++*( int * )cargo;
   snprintf( lastVar, sizeof( lastVar ), "%s", readVar );

   return T;
}

static xBool Pass( const char *readVar, void *cargo )
{
   ( void )readVar;
   ( void )cargo;

   return F;
}

/* ---------------------------------------------------------------------------------------------
   The checks
   --------------------------------------------------------------------------------------------- */

static void TestAssign( void )
{
   int   calls = 0;
   int   other = 0;
   void *cargo = &other;

   Check( "klawisz bez bloku: NULL, cargo NULL",      SetKeyGet( K_F1, &cargo ) == NULL && cargo == NULL );
   Check( "SetKey pierwszy raz: stary NULL",          SetKey( K_F1, Help, &calls ) == NULL );
   Check( "SetKeyGet: blok i cargo",                  SetKeyGet( K_F1, &cargo ) == Help && cargo == &calls );
   Check( "SetKeyGet z cargo NULL",                   SetKeyGet( K_F1, NULL ) == Help );
   Check( "SetKey zmienia: stary Help",               SetKey( K_F1, Pass, &other ) == Help );
   Check( "po zmianie: nowy blok i cargo",            SetKeyGet( K_F1, &cargo ) == Pass && cargo == &other );
   Check( "SetKey NULL zabiera: stary Pass",          SetKey( K_F1, NULL, NULL ) == Pass );
   Check( "po zabraniu: NULL",                        SetKeyGet( K_F1, &cargo ) == NULL && cargo == NULL );
   Check( "SetKey NULL bez bloku: NULL",              SetKey( K_F1, NULL, NULL ) == NULL );
}

static void TestMany( void )
{
   int a = 0;
   int b = 0;
   int c = 0;
   void *cargo;

   SetKey( K_F2, Help, &a );
   SetKey( K_F3, Help, &b );
   SetKey( K_ALT_X, Pass, &c );
   Check( "trzy klawisze: każdy swój blok",           SetKeyGet( K_F2, NULL ) == Help && SetKeyGet( K_F3, NULL ) == Help && SetKeyGet( K_ALT_X, NULL ) == Pass );
   SetKey( K_F3, NULL, NULL );
   Check( "zabranie środkowego zostawia inne",        SetKeyGet( K_F2, &cargo ) == Help && cargo == &a && SetKeyGet( K_ALT_X, &cargo ) == Pass && cargo == &c );
   Check( "zabrany środkowy: NULL",                   SetKeyGet( K_F3, NULL ) == NULL );
   SetKey( K_F2, NULL, NULL );
   SetKey( K_ALT_X, NULL, NULL );
   Check( "wszystkie zabrane",                        !SetKeyGet( K_F2, NULL ) && !SetKeyGet( K_ALT_X, NULL ) );
}

// As a wait state does: the block of the key with ReadVar() and its cargo
static void TestCall( void )
{
   int         calls = 0;
   void       *cargo;
   SetKeyBlock block;

   SetKey( K_F1, Help, &calls );
   block = SetKeyGet( K_F1, &cargo );
   Check( "blok wołany z ReadVar() i cargo: T",       block && block( ReadVar(), cargo ) && calls == 1 && strcmp( lastVar, "" ) == 0 );
   Check( "drugie wołanie liczy 2",                   block( "NAME", cargo ) && calls == 2 && strcmp( lastVar, "NAME" ) == 0 );
   SetKey( K_F1, NULL, NULL );
}

int main( void )
{
   char text[ 64 ];

   TestAssign();
   TestMany();
   TestCall();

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
