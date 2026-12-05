/*
 * Copyright (c) 2024-2026 xDev-Language
 *
 * Library...: xDev-WTUI
 * File......: AChoiceTest.c
 *
 */

// The checks of AChoice(): the drawing (the standard, enhanced and unselected colors, the items
// cut to the window), Enter and Esc, the keys Up, Down, PgUp, PgDn, Home, End, Ctrl+Home,
// Ctrl+End, Ctrl+PgUp, Ctrl+PgDn, Left, Right, the first letter (also a Polish one), initial and
// windowRow, count, no items and no item that can be selected, the mouse, and the user function:
// its modes, the item and its row, cargo, LastKey(), AC_ABORT, AC_SELECT, AC_CONT and AC_GOTO.
// The keys come from GtSetKeyRead(), the mouse position from MSetPos(). The screen rows are read
// with SaveScreen(), 12 bytes a cell: the character in two bytes, then the color. The results
// are kept and shown at the end.

#include "xdev-wtui.h"
#include "xdev-wtui-achoice.h"
#include "xdev-wtui-inkey.h"
#include "xdev-wtui-setcursor.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PAGE_LINES  20
#define MAX_RESULTS 160
#define CELL_SIZE   12

/* The Inkey() value of a Unicode character up to U+FFFF, as the terminal gives it */
#define KEY_UNICODE( c ) ( 0x43000000 | ( c ) )

/* The colors: SetColor( "W/N,N/W,N/N,N/N,W+/N" ) */
#define STANDARD    0x07
#define ENHANCED    0x70
#define UNSELECTED  0x0F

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
   A screen row: its characters and colors
   --------------------------------------------------------------------------------------------- */

static int rowChar[ 1024 ];
static int rowColor[ 1024 ];

// Read the screen row into rowChar and rowColor
static void ReadRow( int row )
{
   char *screen = SaveScreen( row, 0, row, MaxCol() );

   for( int col = 0; col <= MaxCol() && col < 1024; ++col )
   {
      const unsigned char *cell = ( const unsigned char * )screen + ( size_t )col * CELL_SIZE;

      rowChar[ col ] = cell[ 0 ] | ( cell[ 1 ] << 8 );
      rowColor[ col ] = cell[ 2 ];
   }

   free( screen );
}

// T: the row read from col to last is the character in color
static int Fill( int col, int last, int character, int color )
{
   for( ; col <= last; ++col )
   {
      if( rowChar[ col ] != character || rowColor[ col ] != color )
         return 0;
   }

   return 1;
}

// T: the screen row shows text (ASCII) in color in the window, columns 10 to 19, filled with
// spaces to the width
static int Line( int row, const char *text, int color )
{
   int len = ( int )strlen( text );

   ReadRow( row );
   for( int i = 0; i < len; ++i )
   {
      if( rowChar[ 10 + i ] != ( unsigned char )text[ i ] || rowColor[ 10 + i ] != color )
         return 0;
   }

   return Fill( 10 + len, 19, ' ', color );
}

// The row of the window, from 0, that shows the highlight; -1 when none does
static int HighlightRow( void )
{
   for( int row = 2; row <= 5; ++row )
   {
      ReadRow( row );
      if( rowColor[ 10 ] == ENHANCED )
         return row - 2;
   }

   return -1;
}

/* ---------------------------------------------------------------------------------------------
   The keys and the mouse events: GtSetKeyRead() gives them one by one, then Esc
   --------------------------------------------------------------------------------------------- */

typedef struct
{
   int key;
   int row;   /* NIL: a key; otherwise the mouse position of a mouse event */
   int col;
} Event;

#define KEY( k )            { ( k ), NIL, NIL }
#define MOUSE( k, r, c )    { ( k ), ( r ), ( c ) }
#define END                 { 0, NIL, NIL }

static const Event *script;
static int          scriptPos;

static int ScriptKey( int value )
{
   const Event *event;

   ( void )value;
   if( !script[ scriptPos ].key )
      return K_ESC;

   event = &script[ scriptPos++ ];
   if( event->row != NIL )
      MSetPos( event->row, event->col );

   return event->key;
}

/* ---------------------------------------------------------------------------------------------
   The user functions: they keep what they saw
   --------------------------------------------------------------------------------------------- */

#define MAX_CALLS 16

typedef struct
{
   int mode;
   int current;
   int rowPos;
   int key;         /* LastKey() */
   int highlight;   /* the row of the window with the highlight, from 0; -1: none */
   int top;         /* the first character on the top row of the window */
   int cursor;
} Call;

static Call  calls[ MAX_CALLS ];
static int   callCount;
static void *cargoSeen;
static int   cargoValue;

// Keep one call
static void Keep( int mode, int current, int rowPos, void *cargo )
{
   if( callCount < MAX_CALLS )
   {
      Call *call = &calls[ callCount ];

      call->mode = mode;
      call->current = current;
      call->rowPos = rowPos;
      call->key = LastKey();
      call->highlight = HighlightRow();
      ReadRow( 2 );
      call->top = rowChar[ 10 ];
      call->cursor = SetCursor( -1 );
   }

   ++callCount;
   cargoSeen = cargo;
}

// Enter and a double click choose, Esc gives up, a letter goes to its item, the rest goes on
static int Record( int mode, int current, int rowPos, void *cargo )
{
   Keep( mode, current, rowPos, cargo );
   if( callCount > 40 )
      return AC_ABORT;

   if( mode == AC_EXCEPT )
   {
      switch( LastKey() )
      {
      case K_ENTER:
      case K_LDBLCLK:
         return AC_SELECT;

      case K_ESC:
         return AC_ABORT;
      }

      if( *GtKeyChar( LastKey() ) )
         return AC_GOTO;
   }

   return AC_CONT;
}

// AC_GOTO in AC_IDLE, AC_SELECT for a key
static int GotoIdle( int mode, int current, int rowPos, void *cargo )
{
   Keep( mode, current, rowPos, cargo );
   if( callCount > 40 )
      return AC_ABORT;

   return IIF( mode == AC_IDLE, AC_GOTO, AC_SELECT );
}

// AC_ABORT at once
static int AbortNow( int mode, int current, int rowPos, void *cargo )
{
   Keep( mode, current, rowPos, cargo );

   return AC_ABORT;
}

// AC_SELECT at once
static int SelectNow( int mode, int current, int rowPos, void *cargo )
{
   Keep( mode, current, rowPos, cargo );

   return AC_SELECT;
}

// A value that is not one of AC_ in AC_IDLE, AC_SELECT for a key
static int Odd( int mode, int current, int rowPos, void *cargo )
{
   Keep( mode, current, rowPos, cargo );
   if( callCount > 40 )
      return AC_ABORT;

   return IIF( mode == AC_IDLE, 7, AC_SELECT );
}

/* ---------------------------------------------------------------------------------------------
   The menu: ten items, the third cannot be selected; the window rows 2-5, columns 10-19
   --------------------------------------------------------------------------------------------- */

static const char *items[] = { "Alfa", "Beta", "-----", "Gamma", "Delta", "Epsilon", "Eta", "Łódź", "Theta", "Iota", NULL };
static const xBool selectable[] = { T, T, F, T, T, T, T, T, T, T };
static const xBool none[] = { F, F, F, F, F, F, F, F, F, F };

// AChoice() in the window top, 10, bottom, 19 with the events, on a clear screen with '#' on row
// 2 left and right of the window, the cursor shown
static int RunAt( int top, int bottom, const char **list, int count, const xBool *sel, const Event *events, AChoiceBlock block, int initial, int windowRow )
{
   int result;

   Scroll( NIL, NIL, NIL, NIL, 0, 0 );
   SetPos( 2, 9 );
   DispOut( "#", "W/N" );
   SetPos( 2, 20 );
   DispOut( "#", "W/N" );
   SetCursor( SC_NORMAL );

   script = events;
   scriptPos = 0;
   callCount = 0;
   cargoSeen = NULL;
   GtSetKeyRead( ScriptKey );
   result = AChoice( top, 10, bottom, 19, list, count, sel, block, initial, windowRow, &cargoValue );
   GtSetKeyRead( NULL );

   return result;
}

// AChoice() with the ten items in the window rows 2-5
static int Run( const Event *events, AChoiceBlock block, int initial, int windowRow )
{
   return RunAt( 2, 5, items, NIL, selectable, events, block, initial, windowRow );
}

// T: call n has the mode, the item and its row
static int Called( int n, int mode, int current, int rowPos )
{
   return n < callCount && calls[ n ].mode == mode && calls[ n ].current == current && calls[ n ].rowPos == rowPos;
}

/* ---------------------------------------------------------------------------------------------
   The blocks of SetKey(): they count their calls in the cargo and keep ReadVar()
   --------------------------------------------------------------------------------------------- */

static char keyVar[ 16 ] = "?";

// Takes the key
static xBool KeyTake( const char *readVar, void *cargo )
{
   ++*( int * )cargo;
   snprintf( keyVar, sizeof( keyVar ), "%s", readVar );

   return T;
}

// Lets the wait state use the key
static xBool KeyPass( const char *readVar, void *cargo )
{
   ( void )readVar;
   ++*( int * )cargo;

   return F;
}

/* ---------------------------------------------------------------------------------------------
   The checks
   --------------------------------------------------------------------------------------------- */

// The drawing, Enter, Esc, Left and Right
static void TestBasic( void )
{
   static const Event enter[] = { KEY( K_ENTER ), END };
   static const Event esc[] = { KEY( K_ESC ), END };
   static const Event left[] = { KEY( K_LEFT ), END };
   static const Event right[] = { KEY( K_RIGHT ), END };
   int                result;

   result = Run( enter, NULL, NIL, NIL );
   Check( "Enter: pierwsza pozycja",                  result == 1 && scriptPos == 1 );
   Check( "pozycje w kolorze standard, do szerokości",
          Line( 2, "Alfa", STANDARD ) && Line( 3, "Beta", STANDARD ) && Line( 5, "Gamma", STANDARD ) );
   Check( "niedostępna w kolorze unselected",         Line( 4, "-----", UNSELECTED ) );
   ReadRow( 2 );
   Check( "poza oknem bez zmian",                     rowChar[ 9 ] == '#' && rowChar[ 20 ] == '#' );
   Check( "kursor wraca",                             SetCursor( -1 ) == SC_NORMAL );

   result = Run( esc, NULL, NIL, NIL );
   Check( "Esc: 0",                                   result == 0 && Line( 2, "Alfa", STANDARD ) );
   Check( "Left: 0",                                  Run( left, NULL, NIL, NIL ) == 0 );
   Check( "Right: 0",                                 Run( right, NULL, NIL, NIL ) == 0 );
}

// The keys without a user function
static void TestKeys( void )
{
   static const Event downDown[] = { KEY( K_DOWN ), KEY( K_DOWN ), KEY( K_ENTER ), END };
   static const Event downUp[] = { KEY( K_DOWN ), KEY( K_DOWN ), KEY( K_UP ), KEY( K_ENTER ), END };
   static const Event up[] = { KEY( K_UP ), KEY( K_ENTER ), END };
   static const Event end[] = { KEY( K_END ), KEY( K_ENTER ), END };
   static const Event endHome[] = { KEY( K_END ), KEY( K_HOME ), KEY( K_ENTER ), END };
   static const Event pgDn[] = { KEY( K_PGDN ), KEY( K_ENTER ), END };
   static const Event pgDn2[] = { KEY( K_PGDN ), KEY( K_PGDN ), KEY( K_ENTER ), END };
   static const Event endPgUp[] = { KEY( K_END ), KEY( K_PGUP ), KEY( K_ENTER ), END };
   static const Event ctrlEnd[] = { KEY( K_CTRL_END ), KEY( K_ENTER ), END };
   static const Event ctrlHome[] = { KEY( K_DOWN ), KEY( K_DOWN ), KEY( K_CTRL_HOME ), KEY( K_ENTER ), END };
   static const Event ctrlPgDn[] = { KEY( K_CTRL_PGDN ), KEY( K_ENTER ), END };
   static const Event ctrlPgUp[] = { KEY( K_CTRL_PGDN ), KEY( K_CTRL_PGUP ), KEY( K_ENTER ), END };

   Check( "Down omija niedostępną",                   Run( downDown, NULL, NIL, NIL ) == 4 );
   Check( "Up omija niedostępną",                     Run( downUp, NULL, NIL, NIL ) == 2 );
   Check( "Up na pierwszej: bez zawijania",           Run( up, NULL, NIL, NIL ) == 1 );
   Check( "End: ostatnia, lista przewinięta",         Run( end, NULL, NIL, NIL ) == 10 && Line( 2, "Eta", STANDARD ) && Line( 5, "Iota", STANDARD ) );
   Check( "Home po End: pierwsza",                    Run( endHome, NULL, NIL, NIL ) == 1 && Line( 2, "Alfa", STANDARD ) );
   Check( "PgDn: strona w dół",                       Run( pgDn, NULL, NIL, NIL ) == 4 && Line( 2, "Gamma", STANDARD ) );
   Check( "PgDn dwa razy",                            Run( pgDn2, NULL, NIL, NIL ) == 7 && Line( 2, "Eta", STANDARD ) );
   Check( "PgUp po End",                              Run( endPgUp, NULL, NIL, NIL ) == 7 && Line( 2, "Gamma", STANDARD ) );
   Check( "Ctrl+End: ostatnia w oknie",               Run( ctrlEnd, NULL, NIL, NIL ) == 4 && Line( 2, "Alfa", STANDARD ) );
   Check( "Ctrl+Home: pierwsza w oknie",              Run( ctrlHome, NULL, NIL, NIL ) == 1 );
   Check( "Ctrl+PgDn: ostatnia",                      Run( ctrlPgDn, NULL, NIL, NIL ) == 10 );
   Check( "Ctrl+PgUp: pierwsza",                      Run( ctrlPgUp, NULL, NIL, NIL ) == 1 && Line( 2, "Alfa", STANDARD ) );
}

// The first letter
static void TestLetters( void )
{
   static const Event e1[] = { KEY( 'e' ), KEY( K_ENTER ), END };
   static const Event e2[] = { KEY( 'e' ), KEY( 'e' ), KEY( K_ENTER ), END };
   static const Event e3[] = { KEY( 'E' ), KEY( 'E' ), KEY( 'E' ), KEY( K_ENTER ), END };
   static const Event polish[] = { KEY( KEY_UNICODE( 0x0142 ) ), KEY( K_ENTER ), END };
   static const Event dash[] = { KEY( '-' ), KEY( K_ENTER ), END };
   static const Event upper[] = { KEY( 'T' ), KEY( K_ENTER ), END };

   Check( "'e': Epsilon, lista przewinięta",          Run( e1, NULL, NIL, NIL ) == 6 && Line( 2, "-----", UNSELECTED ) );
   Check( "'e' dwa razy: Eta",                        Run( e2, NULL, NIL, NIL ) == 7 );
   Check( "'E' trzy razy: od początku, Epsilon",      Run( e3, NULL, NIL, NIL ) == 6 );
   Check( "'ł': Łódź",                                Run( polish, NULL, NIL, NIL ) == 8 );
   Check( "'-': niedostępna, bez zmian",              Run( dash, NULL, NIL, NIL ) == 1 );
   Check( "'T': Theta",                               Run( upper, NULL, NIL, NIL ) == 9 );
   ReadRow( 4 );
   Check( "Łódź w UTF-8",                             rowChar[ 10 ] == 0x141 && rowChar[ 11 ] == 0xF3 && rowChar[ 13 ] == 0x17A );
}

// initial, windowRow, count, no items, no item that can be selected
static void TestArguments( void )
{
   static const Event enter[] = { KEY( K_ENTER ), END };
   static const Event end[] = { KEY( K_END ), KEY( K_ENTER ), END };
   static const char *empty[] = { "Jeden", "", "Trzy", NULL };
   static const char *nothing[] = { NULL };

   Check( "initial 9: lista do końca",                Run( enter, NULL, 9, NIL ) == 9 && Line( 2, "Eta", STANDARD ) );
   Check( "initial niedostępna: pierwsza",            Run( enter, NULL, 3, NIL ) == 1 );
   Check( "initial 0: pierwsza",                      Run( enter, NULL, 0, NIL ) == 1 );
   Check( "initial 99: ostatnia",                     Run( enter, NULL, 99, NIL ) == 10 );
   Check( "windowRow 2",                              Run( enter, NULL, 6, 2 ) == 6 && Line( 2, "Gamma", STANDARD ) );
   Check( "windowRow za duży: ostatni wiersz",        Run( enter, NULL, 6, 9 ) == 6 && Line( 2, "-----", UNSELECTED ) );

   Check( "count 2: End na drugą",                    RunAt( 2, 5, items, 2, selectable, end, NULL, NIL, NIL ) == 2 );
   Check( "count 2: puste wiersze",                   Line( 4, "", STANDARD ) && Line( 5, "", STANDARD ) );
   Check( "pusty tekst kończy listę",                 RunAt( 2, 5, empty, NIL, NULL, end, NULL, NIL, NIL ) == 1 && Line( 3, "", STANDARD ) );

   Check( "brak pozycji: 0, bez klawiszy",            RunAt( 2, 5, nothing, NIL, NULL, enter, NULL, NIL, NIL ) == 0 && scriptPos == 0 );
   Check( "brak pozycji: kursor za oknem",            Row() == 2 && Col() == 20 );
   Check( "items NULL: 0",                            RunAt( 2, 5, NULL, NIL, NULL, enter, NULL, NIL, NIL ) == 0 && scriptPos == 0 );
   Check( "bottom < top: 0",                          RunAt( 5, 2, items, NIL, NULL, enter, NULL, NIL, NIL ) == 0 && scriptPos == 0 );

   Check( "żadna dostępna: 0, bez klawiszy",          RunAt( 2, 5, items, NIL, none, enter, Record, NIL, NIL ) == 0 && scriptPos == 0 );
   Check( "żadna dostępna: AC_NOITEM raz",            callCount == 1 && Called( 0, AC_NOITEM, 0, 0 ) );
   Check( "żadna dostępna: lista narysowana",         Line( 2, "Alfa", UNSELECTED ) && Line( 5, "Gamma", UNSELECTED ) );
}

// The mouse without a user function
static void TestMouse( void )
{
   static const Event unselectable[] = { MOUSE( K_LBUTTONDOWN, 4, 12 ), KEY( K_ENTER ), END };
   static const Event click[] = { MOUSE( K_LBUTTONDOWN, 5, 12 ), KEY( K_ENTER ), END };
   static const Event edge[] = { MOUSE( K_LBUTTONDOWN, 5, 19 ), KEY( K_ENTER ), END };
   static const Event doubleClick[] = { MOUSE( K_LDBLCLK, 3, 15 ), END };
   static const Event outside[] = { MOUSE( K_LBUTTONDOWN, 3, 20 ), KEY( K_ENTER ), END };
   static const Event scrolled[] = { KEY( K_END ), MOUSE( K_LBUTTONDOWN, 2, 10 ), KEY( K_ENTER ), END };

   Check( "klik na niedostępną: nic",                 Run( unselectable, NULL, NIL, NIL ) == 1 );
   Check( "klik na pozycję: podświetlenie",           Run( click, NULL, NIL, NIL ) == 4 );
   Check( "klik w ostatnią kolumnę okna",             Run( edge, NULL, NIL, NIL ) == 4 );
   Check( "dwuklik wybiera",                          Run( doubleClick, NULL, NIL, NIL ) == 2 && scriptPos == 1 );
   Check( "klik poza oknem: nic",                     Run( outside, NULL, NIL, NIL ) == 1 );
   Check( "klik po przewinięciu",                     Run( scrolled, NULL, NIL, NIL ) == 7 );
}

// The user function
static void TestUser( void )
{
   static const Event enter[] = { KEY( K_ENTER ), END };
   static const Event down[] = { KEY( K_DOWN ), KEY( K_ENTER ), END };
   static const Event esc[] = { KEY( K_DOWN ), KEY( K_DOWN ), KEY( K_ESC ), END };
   static const Event up[] = { KEY( K_UP ), KEY( K_ENTER ), END };
   static const Event bottom[] = { KEY( K_CTRL_PGDN ), KEY( K_DOWN ), KEY( K_ENTER ), END };
   static const Event home[] = { KEY( K_DOWN ), KEY( K_HOME ), KEY( K_ENTER ), END };
   static const Event letter[] = { KEY( 'e' ), KEY( K_ENTER ), END };
   static const Event pgDn[] = { KEY( K_PGDN ), KEY( K_ENTER ), END };
   static const Event ctrlEnd[] = { KEY( K_CTRL_END ), KEY( K_ENTER ), END };
   static const Event doubleClick[] = { MOUSE( K_LDBLCLK, 3, 12 ), END };
   static const Event click[] = { MOUSE( K_LBUTTONDOWN, 5, 12 ), KEY( K_ENTER ), END };
   static const Event outside[] = { MOUSE( K_LBUTTONDOWN, 10, 40 ), KEY( K_ENTER ), END };
   int                result;

   result = Run( enter, Record, NIL, NIL );
   Check( "Enter: AC_EXCEPT, AC_SELECT",              result == 1 && callCount == 2 && Called( 1, AC_EXCEPT, 1, 0 ) && calls[ 1 ].key == K_ENTER );
   Check( "na starcie AC_IDLE",                       Called( 0, AC_IDLE, 1, 0 ) );
   Check( "w funkcji: podświetlenie, kursor ukryty",  calls[ 0 ].highlight == 0 && calls[ 0 ].cursor == SC_NONE );
   Check( "cargo",                                    cargoSeen == &cargoValue );
   Check( "po wyborze bez podświetlenia",             Line( 2, "Alfa", STANDARD ) );

   result = Run( down, Record, NIL, NIL );
   Check( "Down: AC_IDLE na drugiej, wiersz 1",       result == 2 && Called( 1, AC_IDLE, 2, 1 ) && calls[ 1 ].highlight == 1 );

   result = Run( esc, Record, NIL, NIL );
   Check( "Esc: AC_EXCEPT, AC_ABORT daje 0",          result == 0 && Called( 2, AC_IDLE, 4, 3 ) && Called( 3, AC_EXCEPT, 4, 3 ) && calls[ 3 ].key == K_ESC );
   Check( "po AC_ABORT bez podświetlenia",            Line( 5, "Gamma", STANDARD ) );

   result = Run( up, Record, NIL, NIL );
   Check( "Up na pierwszej: AC_HITTOP",               result == 1 && Called( 1, AC_HITTOP, 1, 0 ) );

   result = Run( bottom, Record, NIL, NIL );
   Check( "Ctrl+PgDn: AC_IDLE na ostatniej",          result == 10 && Called( 1, AC_IDLE, 10, 3 ) && calls[ 1 ].top == 'E' );
   Check( "Down na ostatniej: AC_HITBOTTOM",          Called( 2, AC_HITBOTTOM, 10, 3 ) );

   result = Run( home, Record, NIL, NIL );
   Check( "Home: AC_EXCEPT, bez ruchu",               result == 2 && Called( 2, AC_EXCEPT, 2, 1 ) && calls[ 2 ].key == K_HOME );

   result = Run( letter, Record, NIL, NIL );
   Check( "litera: AC_EXCEPT, AC_GOTO",               result == 6 && Called( 1, AC_EXCEPT, 1, 0 ) && calls[ 1 ].key == 'e' );
   Check( "po AC_GOTO znów AC_IDLE",                  callCount == 4 && Called( 2, AC_IDLE, 6, 3 ) && Called( 3, AC_EXCEPT, 6, 3 ) );

   Check( "PgDn działa sam",                          Run( pgDn, Record, NIL, NIL ) == 4 && Called( 1, AC_IDLE, 4, 0 ) );
   Check( "Ctrl+End działa sam",                      Run( ctrlEnd, Record, NIL, NIL ) == 4 && Called( 1, AC_IDLE, 4, 3 ) );

   result = Run( doubleClick, Record, NIL, NIL );
   Check( "dwuklik: AC_EXCEPT na klikniętej",         result == 2 && Called( 1, AC_EXCEPT, 2, 1 ) && calls[ 1 ].key == K_LDBLCLK );

   result = Run( click, Record, NIL, NIL );
   Check( "klik: AC_IDLE na klikniętej",              result == 4 && Called( 1, AC_IDLE, 4, 3 ) );

   result = Run( outside, Record, NIL, NIL );
   Check( "klik poza oknem: AC_EXCEPT",               result == 1 && Called( 1, AC_EXCEPT, 1, 0 ) && calls[ 1 ].key == K_LBUTTONDOWN );

   result = Run( enter, GotoIdle, NIL, NIL );
   Check( "AC_GOTO w AC_IDLE: bez pętli",             result == 1 && callCount == 2 && scriptPos == 1 );

   result = Run( enter, AbortNow, 4, NIL );
   Check( "AC_ABORT na starcie: 0, bez klawiszy",     result == 0 && callCount == 1 && scriptPos == 0 );

   result = Run( enter, SelectNow, 4, NIL );
   Check( "AC_SELECT na starcie: initial",            result == 4 && callCount == 1 && scriptPos == 0 );

   result = Run( down, Odd, NIL, NIL );
   Check( "inna wartość: jak AC_CONT",                result == 2 && callCount == 3 );
}

// SetKey(): a block that takes the key keeps it from the menu, one that gives F lets it through
static void TestSetKey( void )
{
   static const Event downEnter[] = { KEY( K_DOWN ), KEY( K_ENTER ), END };
   int                calls = 0;

   SetKey( K_DOWN, KeyTake, &calls );
   Check( "SetKey bierze Down: zostaje pierwsza",     Run( downEnter, NULL, NIL, NIL ) == 1 && calls == 1 && strcmp( keyVar, "" ) == 0 );
   SetKey( K_DOWN, KeyPass, &calls );
   Check( "SetKey z F: Down działa, druga",           Run( downEnter, NULL, NIL, NIL ) == 2 && calls == 2 );
   SetKey( K_DOWN, NULL, NULL );
   Check( "bez SetKey: Down działa",                  Run( downEnter, NULL, NIL, NIL ) == 2 && calls == 2 );
}

int main( void )
{
   char text[ 64 ];

   SetColor( "W/N,N/W,N/N,N/N,W+/N" );
   TestBasic();
   TestKeys();
   TestLetters();
   TestArguments();
   TestMouse();
   TestUser();
   TestSetKey();

   SetColor( "W/N,N/W,N/N,N/N,N/W" );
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
