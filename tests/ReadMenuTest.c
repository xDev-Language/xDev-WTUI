/*
 * Copyright (c) 2024-2026 xDev-Language
 *
 * Library...: xDev-WTUI
 * File......: ReadMenuTest.c
 *
 */

// The checks of the menu of READ: ReadModal() with a top bar menu and two Gets. Alt + the
// accelerator key of a top bar item and a click on the top bar run MenuModal(); a shortcut key of
// the menu runs its item; Esc in the menu; Alt + the accelerator key of a Get and a click on a Get
// while the menu is open go to that Get; a menu item that calls ReadKill(); ReadMenuId() after the
// READ and 0 when the next READ starts; READ with no menu. The keys and the mouse events come from
// GtSetKeyRead(), the mouse position from MSetPos(). The menus draw on the screen while the checks
// run, so the results are kept and shown at the end.

#include "xdev-wtui.h"
#include "xdev-wtui-classes.h"
#include "xdev-wtui-inkey.h"
#include "xdev-wtui-set.h"

#include <stdio.h>
#include <string.h>

#define PAGE_LINES  20
#define MAX_RESULTS 64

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
   The menu and its blocks: the blocks keep what they saw
   --------------------------------------------------------------------------------------------- */

static int runs;
static int lastId;

static void OnRun( MenuItem *item )
{
   ++runs;
   lastId = MenuItemGetId( item );
}

static void OnKill( MenuItem *item )
{
   OnRun( item );
   ReadKill( T );
}

static TopBarMenu *topBar;

// The top bar on row 0: "&Plik" 0-5, "&Edycja" 6-13; Plik opens at rows 1-4, columns 0-10: Nowy
// (id 11), Zakończ (id 12, ReadKill); Edycja opens at rows 1-4 from column 6: Kopiuj (id 21, F3),
// Wklej (id 22)
static void BuildMenu( void )
{
   PopUpMenu *filePop = PopUpNew( NIL, NIL, NIL, NIL, NULL );
   PopUpMenu *editPop = PopUpNew( NIL, NIL, NIL, NIL, NULL );

   PopUpAddItem( filePop, MenuItemNewB( "&Nowy", OnRun, NIL, "Nowy plik", 11, NULL ) );
   PopUpAddItem( filePop, MenuItemNewB( "&Zakończ", OnKill, NIL, "Kończy READ", 12, NULL ) );
   PopUpAddItem( editPop, MenuItemNewB( "&Kopiuj", OnRun, K_F3, "Kopiuje", 21, NULL ) );
   PopUpAddItem( editPop, MenuItemNewB( "&Wklej", OnRun, NIL, "Wkleja", 22, NULL ) );

   topBar = TopBarNew( 0, 0, 79, NULL );
   TopBarAddItem( topBar, MenuItemNewO( "&Plik", filePop, NIL, "Plik", 1, NULL ) );
   TopBarAddItem( topBar, MenuItemNewO( "&Edycja", editPop, NIL, "Edycja", 2, NULL ) );
}

/* ---------------------------------------------------------------------------------------------
   The READ: "&Imię" at row 5, column 10 and "&Miasto" at row 6, column 10, ten characters each
   --------------------------------------------------------------------------------------------- */

static char name[ 11 ];
static char city[ 11 ];

// READ of the two Gets with the events and menu, the message line on the last row; the Gets start
// with "Ala" and ""
static void Run( TopBarMenu *menu, const Event *events )
{
   const GetInstance nameInstance = { .caption = "&Imię", .message = "Imię" };
   const GetInstance cityInstance = { .caption = "&Miasto", .message = "Miasto" };
   Get              *getList[ 2 ];

   snprintf( name, sizeof( name ), "Ala" );
   city[ 0 ] = 0;
   getList[ 0 ] = GetNewC( 5, 10, name, sizeof( name ), "name", &nameInstance );
   getList[ 1 ] = GetNewC( 6, 10, city, sizeof( city ), "city", &cityInstance );
   GetDisplay( getList[ 0 ] );
   GetDisplay( getList[ 1 ] );

   runs = 0;
   lastId = -99;
   script = events;
   scriptPos = 0;
   GtSetKeyRead( ScriptKey );
   ReadModal( getList, 2, 0, menu, MaxRow(), 0, MaxCol(), NULL );
   GtSetKeyRead( NULL );

   GetFree( getList[ 0 ] );
   GetFree( getList[ 1 ] );
}

// T: the text starts with expected and the rest is spaces or nothing
static int Starts( const char *text, const char *expected )
{
   size_t length = strlen( expected );

   if( strncmp( text, expected, length ) != 0 )
      return 0;

   for( text += length; *text; ++text )
   {
      if( *text != ' ' )
         return 0;
   }

   return 1;
}

/* ---------------------------------------------------------------------------------------------
   The checks
   --------------------------------------------------------------------------------------------- */

static void TestKeys( void )
{
   static const Event altMenu[] = { KEY( K_ALT_P ), KEY( K_DOWN ), KEY( K_ENTER ), END };
   static const Event shortcut[] = { KEY( K_F3 ), END };
   static const Event escMenu[] = { KEY( K_ALT_E ), KEY( K_ESC ), END };
   static const Event nothing[] = { END };

   Run( topBar, altMenu );
   Check( "Alt+P, Down, Enter: Nowy wykonany",        runs == 1 && lastId == 11 );
   Check( "Alt+P: ReadMenuId 11 po READ",             ReadMenuId() == 11 );
   Check( "Alt+P: READ trwa do Esc",                  scriptPos == 3 );

   Run( topBar, nothing );
   Check( "Następny READ: ReadMenuId 0",              ReadMenuId() == 0 && runs == 0 );

   Run( topBar, shortcut );
   Check( "F3: skrót menu wykonuje Kopiuj",           runs == 1 && lastId == 21 );
   Check( "F3: ReadMenuId 0 (skrót go nie zmienia)",  ReadMenuId() == 0 );
   Check( "F3: Get bez zmian",                        Starts( name, "Ala" ) );

   Run( topBar, escMenu );
   Check( "Alt+E, Esc: nic nie wykonane",             runs == 0 );
   Check( "Alt+E, Esc: ReadMenuId -1",                ReadMenuId() == -1 );
}

static void TestGets( void )
{
   static const Event accel[] = { KEY( K_ALT_P ), KEY( K_DOWN ), KEY( K_ALT_M ), KEY( 'X' ), KEY( K_ENTER ), END };
   static const Event click[] = { KEY( K_ALT_P ), KEY( K_DOWN ), MOUSE( K_LBUTTONDOWN, 6, 12 ), KEY( 'Y' ), KEY( K_ENTER ), END };
   static const Event kill[] = { KEY( K_ALT_P ), KEY( K_DOWN ), KEY( K_DOWN ), KEY( K_ENTER ), END };

   Run( topBar, accel );
   Check( "Alt+M w menu: menu kończy się, -1",        ReadMenuId() == -1 && runs == 0 );
   Check( "Alt+M w menu: READ idzie do Miasto",       Starts( city, "X" ) && Starts( name, "Ala" ) );
   Check( "Alt+M w menu: Enter kończy READ",          scriptPos == 5 );

   Run( topBar, click );
   Check( "Klik w Get w menu: -1",                    ReadMenuId() == -1 && runs == 0 );
   Check( "Klik w Get w menu: READ idzie do Miasto",  Starts( city, "Y" ) && Starts( name, "Ala" ) );
   Check( "Klik w Get w menu: Enter kończy READ",     scriptPos == 5 );

   Run( topBar, kill );
   Check( "Zakończ: ReadKill z bloku, id 12",         runs == 1 && lastId == 12 && ReadMenuId() == 12 );
   Check( "Zakończ: READ kończy się bez Esc",         scriptPos == 4 );
}

static void TestMouse( void )
{
   static const Event clickBar[] = { MOUSE( K_LBUTTONDOWN, 0, 8 ), KEY( K_ENTER ), KEY( K_ENTER ), END };
   static const Event clickOut[] = { MOUSE( K_LBUTTONDOWN, 20, 40 ), END };

   Run( topBar, clickBar );
   Check( "Klik w Edycja, Enter, Enter: Kopiuj",      runs == 1 && lastId == 21 && ReadMenuId() == 21 );
   Check( "Klik w Edycja: READ trwa do Esc",          scriptPos == 3 );

   Run( topBar, clickOut );
   Check( "Klik poza paskiem i Getami: bez menu",     runs == 0 && ReadMenuId() == 0 );
}

static void TestNoMenu( void )
{
   static const Event keys[] = { KEY( K_ALT_P ), KEY( K_F3 ), MOUSE( K_LBUTTONDOWN, 0, 8 ), END };

   Run( NULL, keys );
   Check( "Bez menu: Alt+P, F3, klik nic nie robią",  runs == 0 && ReadMenuId() == 0 && Starts( name, "Ala" ) );
}

int main( void )
{
   char text[ 64 ];
   int  mask;

   SetColor( "W/N,N/W,N/N,N/N,N/W" );
   Scroll( NIL, NIL, NIL, NIL, 0, 0 );
   mask = Set( _SET_EVENTMASK, INKEY_ALL );
   BuildMenu();
   TestKeys();
   TestGets();
   TestMouse();
   TestNoMenu();
   TopBarFree( topBar );
   Set( _SET_EVENTMASK, mask );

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
