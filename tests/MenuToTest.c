/*
 * Copyright (c) 2024-2026 xDev-Language
 *
 * Library...: xDev-WTUI
 * File......: MenuToTest.c
 *
 */

// The checks of AtPrompt() and MenuTo(): the four settings of Set() for the menu; the prompts in
// the standard color and the cursor after them; Enter, PgUp, PgDn, Esc, the arrows, Home and End,
// with and without Set( _SET_WRAP ); choice; the first letter (spaces at the start skipped, upper
// and lower case, a Polish one, a digit); the messages of Set( _SET_MESSAGE ), cleared and
// centered with Set( _SET_MCENTER ); Set( _SET_INTENSITY ) off and the cursor; the mouse; the
// highlight left on the screen; a new list started while the menu works. The keys come from
// GtSetKeyRead(), the mouse position from MSetPos(). The screen rows are read with SaveScreen(),
// 12 bytes a cell: the character in two bytes, then the color. The results are kept and shown at
// the end.

#include "xdev-wtui.h"
#include "xdev-wtui-inkey.h"
#include "xdev-wtui-set.h"
#include "xdev-wtui-setcursor.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PAGE_LINES  20
#define MAX_RESULTS 120
#define CELL_SIZE   12

/* The Inkey() value of a Unicode character up to U+FFFF, as the terminal gives it */
#define KEY_UNICODE( c ) ( 0x43000000 | ( c ) )

/* The colors: SetColor( "W/N,N/W" ) */
#define STANDARD    0x07
#define ENHANCED    0x70

/* The row of the messages */
#define MSG_ROW     20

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

// T: the screen at row, col shows text (ASCII) in color
static int Text( int row, int col, const char *text, int color )
{
   ReadRow( row );
   for( int i = 0; text[ i ]; ++i )
   {
      if( rowChar[ col + i ] != ( unsigned char )text[ i ] || rowColor[ col + i ] != color )
         return 0;
   }

   return 1;
}

// T: the screen at row from col to last shows spaces in color
static int Blank( int row, int col, int last, int color )
{
   ReadRow( row );
   for( ; col <= last; ++col )
   {
      if( rowChar[ col ] != ' ' || rowColor[ col ] != color )
         return 0;
   }

   return 1;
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

/* Not a key: two new prompts are given with AtPrompt() while the menu works, then the next
   event is read */
#define NESTED              -1

static const Event *script;
static int          scriptPos;
static int          cursorSeen;   /* SetCursor() at the first key */

static int ScriptKey( int value )
{
   const Event *event;

   if( scriptPos == 0 )
      cursorSeen = SetCursor( -1 );

   if( !script[ scriptPos ].key )
      return K_ESC;

   event = &script[ scriptPos++ ];
   if( event->key == NESTED )
   {
      AtPrompt( 12, 10, "Jeden", NULL );
      AtPrompt( 13, 10, "Dwa", NULL );

      return ScriptKey( value );
   }

   if( event->row != NIL )
      MSetPos( event->row, event->col );

   return event->key;
}

// MenuTo( choice ) with the events
static int Menu( const Event *events, int choice )
{
   int result;

   script = events;
   scriptPos = 0;
   cursorSeen = -99;
   GtSetKeyRead( ScriptKey );
   result = MenuTo( choice );
   GtSetKeyRead( NULL );

   return result;
}

// The three prompts of the example of the documentation on a clear screen, the cursor shown, then
// MenuTo( choice ) with the events
static int Run( const Event *events, int choice )
{
   Scroll( NIL, NIL, NIL, NIL, 0, 0 );
   SetCursor( SC_NORMAL );
   AtPrompt( 6, 10, "Add", "New Acct" );
   AtPrompt( 7, 10, "Edit", "Change Acct" );
   AtPrompt( 9, 10, "Quit", "Return" );

   return Menu( events, choice );
}

// T: prompt n of Run() is in the enhanced color and the others in the standard one; n 0: all in
// the standard one
static int Highlight( int n )
{
   return Text( 6, 10, "Add", IIF( n == 1, ENHANCED, STANDARD ) ) &&
          Text( 7, 10, "Edit", IIF( n == 2, ENHANCED, STANDARD ) ) &&
          Text( 9, 10, "Quit", IIF( n == 3, ENHANCED, STANDARD ) );
}

// Six prompts for the first letter on a clear screen, then MenuTo() with the events
static int RunLetters( const Event *events )
{
   Scroll( NIL, NIL, NIL, NIL, 0, 0 );
   AtPrompt( 2, 10, "Alfa", NULL );
   AtPrompt( 3, 10, "Edycja", NULL );
   AtPrompt( 4, 10, "Eksport", NULL );
   AtPrompt( 5, 10, "  Xeno", NULL );
   AtPrompt( 6, 10, "Łódź", NULL );
   AtPrompt( 7, 10, " 1 : jeden", NULL );

   return Menu( events, NIL );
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

// The four settings of Set() for the menu: the defaults and the old values
static void TestSet( void )
{
   Check( "Set: domyślnie INTENSITY T, WRAP F",       Set( _SET_INTENSITY, NIL ) == 1 && Set( _SET_WRAP, NIL ) == 0 );
   Check( "Set: domyślnie MESSAGE 0, MCENTER F",      Set( _SET_MESSAGE, NIL ) == 0 && Set( _SET_MCENTER, NIL ) == 0 );
   Check( "Set( _SET_WRAP ): stare wartości",         Set( _SET_WRAP, T ) == 0 && Set( _SET_WRAP, F ) == 1 && Set( _SET_WRAP, NIL ) == 0 );
   Check( "Set( _SET_MESSAGE ): ujemny pominięty",    Set( _SET_MESSAGE, 5 ) == 0 && Set( _SET_MESSAGE, -1 ) == 5 && Set( _SET_MESSAGE, 0 ) == 5 );
   Check( "Set( _SET_MCENTER ): 7 jak T",             Set( _SET_MCENTER, 7 ) == 0 && Set( _SET_MCENTER, F ) == 1 );
   Check( "Set( _SET_INTENSITY ): stare wartości",    Set( _SET_INTENSITY, F ) == 1 && Set( _SET_INTENSITY, T ) == 0 );
}

// AtPrompt(): the color, the cursor, UTF-8, NULL; MenuTo() without prompts
static void TestAtPrompt( void )
{
   static const Event endEnter[] = { KEY( K_END ), KEY( K_ENTER ), END };
   static const Event enter[] = { KEY( K_ENTER ), END };

   Scroll( NIL, NIL, NIL, NIL, 0, 0 );
   AtPrompt( 3, 5, "Plik", NULL );
   Check( "AtPrompt: kolor standardowy",              Text( 3, 5, "Plik", STANDARD ) );
   Check( "AtPrompt: kursor za tekstem",              Row() == 3 && Col() == 9 );

   AtPrompt( Row(), Col() + 2, "Łódź", NULL );
   ReadRow( 3 );
   Check( "AtPrompt( Row(), Col() + 2 ): UTF-8",      rowChar[ 11 ] == 0x141 && rowChar[ 12 ] == 0xF3 && rowChar[ 14 ] == 0x17A && Col() == 15 );

   ColorSelect( 1 );
   AtPrompt( 4, 5, "Edycja", NULL );
   ColorSelect( 0 );
   Check( "AtPrompt po ColorSelect( 1 ): standardowy", Text( 4, 5, "Edycja", STANDARD ) );

   AtPrompt( 5, 5, NULL, NULL );
   Check( "NULL jako \"\": ostatnia z czterech",      Menu( endEnter, NIL ) == 4 && scriptPos == 2 && Text( 3, 5, "Plik", STANDARD ) );
   Check( "po MenuTo lista pusta: 0, bez klawiszy",   Menu( enter, 1 ) == 0 && scriptPos == 0 );
   Check( "bez pozycji: kursor w MaxRow() - 1, 0",    Row() == MaxRow() - 1 && Col() == 0 );
}

// The keys, choice and Set( _SET_WRAP )
static void TestKeys( void )
{
   static const Event enter[] = { KEY( K_ENTER ), END };
   static const Event down2[] = { KEY( K_DOWN ), KEY( K_DOWN ), KEY( K_ENTER ), END };
   static const Event down3[] = { KEY( K_DOWN ), KEY( K_DOWN ), KEY( K_DOWN ), KEY( K_ENTER ), END };
   static const Event right[] = { KEY( K_RIGHT ), KEY( K_ENTER ), END };
   static const Event up[] = { KEY( K_UP ), KEY( K_ENTER ), END };
   static const Event left[] = { KEY( K_LEFT ), KEY( K_ENTER ), END };
   static const Event end[] = { KEY( K_END ), KEY( K_ENTER ), END };
   static const Event endHome[] = { KEY( K_END ), KEY( K_HOME ), KEY( K_ENTER ), END };
   static const Event endDown[] = { KEY( K_END ), KEY( K_DOWN ), KEY( K_ENTER ), END };
   static const Event pgUp[] = { KEY( K_DOWN ), KEY( K_PGUP ), END };
   static const Event pgDn[] = { KEY( K_END ), KEY( K_PGDN ), END };
   static const Event esc[] = { KEY( K_DOWN ), KEY( K_ESC ), END };
   static const Event other[] = { KEY( K_TAB ), KEY( K_F1 ), KEY( K_ENTER ), END };

   Check( "Enter: pierwsza przy choice NIL",          Run( enter, NIL ) == 1 && scriptPos == 1 );
   Check( "podświetlenie zostaje na wybranej",        Highlight( 1 ) );
   Check( "choice 2: start na drugiej",               Run( enter, 2 ) == 2 && Highlight( 2 ) );
   Check( "choice 0 i -5: pierwsza",                  Run( enter, 0 ) == 1 && Run( enter, -5 ) == 1 );
   Check( "choice 99: ostatnia",                      Run( enter, 99 ) == 3 && Highlight( 3 ) );
   Check( "Down dwa razy: trzecia",                   Run( down2, NIL ) == 3 && Highlight( 3 ) );
   Check( "Right: następna",                          Run( right, NIL ) == 2 );
   Check( "Down na ostatniej: bez zawijania",         Run( down3, NIL ) == 3 );
   Check( "Up na pierwszej: bez zawijania",           Run( up, NIL ) == 1 );
   Check( "Left: poprzednia",                         Run( left, 3 ) == 2 && Highlight( 2 ) );
   Check( "End: ostatnia",                            Run( end, NIL ) == 3 );
   Check( "Home po End: pierwsza",                    Run( endHome, NIL ) == 1 && Highlight( 1 ) );
   Check( "PgUp wybiera",                             Run( pgUp, NIL ) == 2 && scriptPos == 2 );
   Check( "PgDn wybiera",                             Run( pgDn, NIL ) == 3 && scriptPos == 2 );
   Check( "Esc: 0, podświetlenie zostaje",            Run( esc, NIL ) == 0 && Highlight( 2 ) );
   Check( "Tab i F1: bez zmian",                      Run( other, NIL ) == 1 && scriptPos == 3 );

   Set( _SET_WRAP, T );
   Check( "WRAP: Up na pierwszej daje ostatnią",      Run( up, NIL ) == 3 && Highlight( 3 ) );
   Check( "WRAP: Down na ostatniej daje pierwszą",    Run( endDown, NIL ) == 1 && Highlight( 1 ) );
   Set( _SET_WRAP, F );
}

// The first letter
static void TestLetters( void )
{
   static const Event e[] = { KEY( 'e' ), END };
   static const Event eUpper[] = { KEY( 'E' ), END };
   static const Event x[] = { KEY( 'x' ), END };
   static const Event polish[] = { KEY( KEY_UNICODE( 0x0142 ) ), END };
   static const Event polishUpper[] = { KEY( KEY_UNICODE( 0x0141 ) ), END };
   static const Event digit[] = { KEY( '1' ), END };
   static const Event none[] = { KEY( 'z' ), KEY( ' ' ), KEY( K_ENTER ), END };

   Check( "'e': pierwsza na E, od razu wybór",        RunLetters( e ) == 2 && scriptPos == 1 );
   Check( "'e': podświetlenie przeniesione",          Text( 3, 10, "Edycja", ENHANCED ) && Text( 2, 10, "Alfa", STANDARD ) );
   Check( "'E': ta sama",                             RunLetters( eUpper ) == 2 );
   Check( "'x': spacje na początku pominięte",        RunLetters( x ) == 4 );
   Check( "'ł': Łódź",                                RunLetters( polish ) == 5 );
   Check( "'Ł': Łódź",                                RunLetters( polishUpper ) == 5 );
   Check( "'1': \" 1 : jeden\"",                      RunLetters( digit ) == 6 );
   Check( "'z' i spacja: bez zmian",                  RunLetters( none ) == 1 && scriptPos == 3 );
}

// The messages: Set( _SET_MESSAGE ) and Set( _SET_MCENTER )
static void TestMessages( void )
{
   static const Event enter[] = { KEY( K_ENTER ), END };
   static const Event down[] = { KEY( K_DOWN ), KEY( K_ENTER ), END };
   static const Event down2[] = { KEY( K_DOWN ), KEY( K_DOWN ), KEY( K_ENTER ), END };
   int                col;
   int                last;

   Run( enter, NIL );
   Check( "MESSAGE 0: bez komunikatu",                Blank( 0, 0, MaxCol(), STANDARD ) && Blank( MSG_ROW, 0, MaxCol(), STANDARD ) );

   Set( _SET_MESSAGE, MSG_ROW );
   Check( "komunikat pierwszej w kolumnie 0",         Run( enter, NIL ) == 1 && Text( MSG_ROW, 0, "New Acct", STANDARD ) );
   Run( down2, NIL );
   Check( "krótszy komunikat czyści dłuższy",         Text( MSG_ROW, 0, "Return", STANDARD ) && Blank( MSG_ROW, 6, MaxCol(), STANDARD ) );

   Set( _SET_MCENTER, T );
   Run( enter, NIL );
   col = ( MaxCol() - 8 ) / 2;
   Check( "MCENTER: komunikat na środku",             Text( MSG_ROW, col, "New Acct", STANDARD ) && Blank( MSG_ROW, 0, col - 1, STANDARD ) );
   Run( down2, NIL );
   col = ( MaxCol() - 6 ) / 2;
   last = col + 6;
   Check( "MCENTER: stary komunikat wyczyszczony",
          Blank( MSG_ROW, 0, col - 1, STANDARD ) && Text( MSG_ROW, col, "Return", STANDARD ) && Blank( MSG_ROW, last, MaxCol(), STANDARD ) );
   Set( _SET_MCENTER, F );

   Scroll( NIL, NIL, NIL, NIL, 0, 0 );
   AtPrompt( 6, 10, "Jeden", "Komunikat" );
   AtPrompt( 7, 10, "Dwa", NULL );
   Check( "pozycja bez komunikatu czyści wiersz",     Menu( down, NIL ) == 2 && Blank( MSG_ROW, 0, MaxCol(), STANDARD ) );
   Set( _SET_MESSAGE, 0 );
}

// The colors of SetColor(), Set( _SET_INTENSITY ) and the cursor
static void TestColors( void )
{
   static const Event enter[] = { KEY( K_ENTER ), END };
   static const Event down[] = { KEY( K_DOWN ), KEY( K_ENTER ), END };

   Check( "kursor ukryty w menu",                     Run( enter, NIL ) == 1 && cursorSeen == SC_NONE );
   Check( "kursor wraca po menu",                     SetCursor( -1 ) == SC_NORMAL );
   Check( "po menu kursor w MaxRow() - 1, 0",         Row() == MaxRow() - 1 && Col() == 0 );

   Set( _SET_INTENSITY, F );
   Check( "INTENSITY F: bez koloru podświetlenia",    Run( down, NIL ) == 2 && Highlight( 0 ) );
   Check( "INTENSITY F: kursor widoczny w menu",      cursorSeen == SC_NORMAL );
   Set( _SET_INTENSITY, T );

   SetColor( "GR+/B,W+/R" );
   Run( down, NIL );
   Check( "kolory z SetColor()",                      Text( 6, 10, "Add", 0x1E ) && Text( 7, 10, "Edit", 0x4F ) );
   SetColor( "W/N,N/W" );
}

// The mouse
static void TestMouse( void )
{
   static const Event click[] = { MOUSE( K_LBUTTONDOWN, 9, 11 ), KEY( K_ENTER ), END };
   static const Event lastChar[] = { MOUSE( K_LBUTTONDOWN, 7, 13 ), KEY( K_ENTER ), END };
   static const Event after[] = { MOUSE( K_LBUTTONDOWN, 7, 14 ), KEY( K_ENTER ), END };
   static const Event before[] = { MOUSE( K_LBUTTONDOWN, 7, 9 ), KEY( K_ENTER ), END };
   static const Event emptyRow[] = { MOUSE( K_LBUTTONDOWN, 8, 10 ), KEY( K_ENTER ), END };
   static const Event doubleClick[] = { MOUSE( K_LDBLCLK, 7, 10 ), END };
   static const Event doubleOutside[] = { MOUSE( K_LDBLCLK, 8, 10 ), KEY( K_ENTER ), END };
   static const Event polish[] = { MOUSE( K_LBUTTONDOWN, 6, 13 ), KEY( K_ENTER ), END };

   Check( "klik na pozycji: przesuwa",                Run( click, NIL ) == 3 && scriptPos == 2 && Highlight( 3 ) );
   Check( "klik na ostatnim znaku",                   Run( lastChar, NIL ) == 2 );
   Check( "klik za tekstem: nic",                     Run( after, NIL ) == 1 );
   Check( "klik przed tekstem: nic",                  Run( before, NIL ) == 1 );
   Check( "klik w pustym wierszu: nic",               Run( emptyRow, NIL ) == 1 );
   Check( "dwuklik na pozycji: wybór",                Run( doubleClick, NIL ) == 2 && scriptPos == 1 && Highlight( 2 ) );
   Check( "dwuklik poza pozycjami: nic",              Run( doubleOutside, NIL ) == 1 && scriptPos == 2 );
   Check( "klik na ostatniej literze \"Łódź\"",       RunLetters( polish ) == 5 );
}

// AtPrompt() while the menu works starts a new list
static void TestNested( void )
{
   static const Event nested[] = { KEY( K_DOWN ), KEY( NESTED ), KEY( K_ENTER ), END };
   static const Event downEnter[] = { KEY( K_DOWN ), KEY( K_ENTER ), END };

   Check( "AtPrompt w trakcie: menu działa dalej",    Run( nested, NIL ) == 2 && Highlight( 2 ) );
   Check( "nowa lista dla następnego MenuTo",         Menu( downEnter, NIL ) == 2 && Text( 13, 10, "Dwa", ENHANCED ) );
   Check( "potem lista pusta",                        Menu( downEnter, NIL ) == 0 && scriptPos == 0 );
}

// SetKey(): a block that takes the key keeps it from the menu, one that gives F lets it through
static void TestSetKey( void )
{
   static const Event downEnter[] = { KEY( K_DOWN ), KEY( K_ENTER ), END };
   int                calls = 0;

   SetKey( K_DOWN, KeyTake, &calls );
   Check( "SetKey bierze Down: zostaje Add",          Run( downEnter, NIL ) == 1 && calls == 1 && strcmp( keyVar, "" ) == 0 );
   SetKey( K_DOWN, KeyPass, &calls );
   Check( "SetKey z F: Down działa, Edit",            Run( downEnter, NIL ) == 2 && calls == 2 );
   SetKey( K_DOWN, NULL, NULL );
   Check( "bez SetKey: Down działa",                  Run( downEnter, NIL ) == 2 && calls == 2 );
}

int main( void )
{
   char text[ 64 ];

   TestSet();

   SetColor( "W/N,N/W" );
   TestAtPrompt();
   TestKeys();
   TestLetters();
   TestMessages();
   TestColors();
   TestMouse();
   TestNested();
   TestSetKey();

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
