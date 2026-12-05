/*
 * Copyright (c) 2024-2026 xDev-Language
 *
 * Library...: xDev-WTUI
 * File......: MenuModalTest.c
 *
 */

// The checks of MenuModal() and IsShortCut() on a top bar with submenus: the result (the id of
// the item that ran, -1 for Esc, 0), the blocks that ran, Down, Up, Left and Right around the
// ends, Enter, Esc, the separator and the disabled items skipped, a submenu of a submenu, the
// accelerator keys, Alt + the accelerator key of the top bar, the shortcut keys, the first key
// with selection 0, the mouse (a click, moving with the button down, moving without a button
// over items, levels and disabled items, the button up, a click outside), the cursor of the
// caller in the blocks and after MenuModal(). The keys and the mouse events come from
// GtSetKeyRead(), the mouse position from MSetPos(). The menus draw on the screen while the
// checks run, so the results are kept and shown at the end.

#include "xdev-wtui.h"
#include "xdev-wtui-classes.h"
#include "xdev-wtui-inkey.h"
#include "xdev-wtui-set.h"
#include "xdev-wtui-setcursor.h"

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
   The menu and its block: the block keeps what it saw
   --------------------------------------------------------------------------------------------- */

static int runs;
static int lastId;
static int cursorInBlock;
static int rowInBlock;
static int colInBlock;

static void OnRun( MenuItem *item )
{
   ++runs;
   lastId = MenuItemGetId( item );
   cursorInBlock = SetCursor( -1 );
   rowInBlock = Row();
   colInBlock = Col();
}

static TopBarMenu *topBar;
static PopUpMenu  *filePop;
static PopUpMenu  *editPop;
static PopUpMenu  *exportPop;

// The top bar on row 0: "&Plik" 0-5, "&Edycja" 6-13, "&Widok" 14-20 (disabled), "&Koniec" 21-28;
// Plik opens below at rows 1-8, columns 0-11: Nowy 2, Otwórz 3, separator 4, Eksport 5, Zapisz 6,
// Zamknij 7 (disabled); Eksport opens at rows 5-8, columns 12-19: PDF 6, HTML 7
static void BuildMenu( void )
{
   MenuItem *item;

   exportPop = PopUpNew( NIL, NIL, NIL, NIL, NULL );
   PopUpAddItem( exportPop, MenuItemNewB( "&PDF", OnRun, K_F5, "Eksport do PDF", 141, NULL ) );
   PopUpAddItem( exportPop, MenuItemNewB( "&HTML", OnRun, NIL, "Eksport do HTML", 142, NULL ) );

   filePop = PopUpNew( NIL, NIL, NIL, NIL, NULL );
   PopUpAddItem( filePop, MenuItemNewB( "&Nowy", OnRun, K_CTRL_N, "Nowy plik", 11, NULL ) );
   PopUpAddItem( filePop, MenuItemNewB( "&Otwórz", OnRun, NIL, "Otwiera plik", 12, NULL ) );
   PopUpAddItem( filePop, MenuItemNewB( MENU_SEPARATOR, NULL, NIL, NULL, NIL, NULL ) );
   PopUpAddItem( filePop, MenuItemNewO( "&Eksport", exportPop, K_F7, "Eksport", 14, NULL ) );
   PopUpAddItem( filePop, MenuItemNewB( "&Zapisz", OnRun, NIL, "Zapisuje, menu zostaje", 0, NULL ) );
   item = MenuItemNewB( "Za&mknij", OnRun, K_F6, "Zamyka plik", 16, NULL );
   MenuItemSetEnabled( item, F );
   PopUpAddItem( filePop, item );

   editPop = PopUpNew( NIL, NIL, NIL, NIL, NULL );
   PopUpAddItem( editPop, MenuItemNewB( "&Kopiuj", OnRun, K_F3, "Kopiuje", 21, NULL ) );
   PopUpAddItem( editPop, MenuItemNewB( "&Wklej", OnRun, NIL, "Wkleja", 22, NULL ) );

   topBar = TopBarNew( 0, 0, 79, NULL );
   TopBarAddItem( topBar, MenuItemNewO( "&Plik", filePop, NIL, "Plik", 1, NULL ) );
   TopBarAddItem( topBar, MenuItemNewO( "&Edycja", editPop, NIL, "Edycja", 2, NULL ) );
   item = MenuItemNewB( "&Widok", OnRun, K_F8, "Widok", 3, NULL );
   MenuItemSetEnabled( item, F );
   TopBarAddItem( topBar, item );
   TopBarAddItem( topBar, MenuItemNewB( "&Koniec", OnRun, K_F10, "Koniec programu", 40, NULL ) );
}

// MenuModal() with the events, the message line on the last row, the cursor of the caller at
// 10, 5 and shown
static int Run( int selection, const Event *events )
{
   int result;

   runs = 0;
   lastId = -99;
   script = events;
   scriptPos = 0;
   SetPos( 10, 5 );
   SetCursor( SC_NORMAL );
   GtSetKeyRead( ScriptKey );
   result = MenuModal( topBar, selection, MaxRow(), 0, MaxCol(), NULL, NULL, 0 );
   GtSetKeyRead( NULL );

   return result;
}

// T when no submenu is open
static int AllClosed( void )
{
   return !PopUpIsOpen( filePop ) && !PopUpIsOpen( editPop ) && !PopUpIsOpen( exportPop );
}

/* ---------------------------------------------------------------------------------------------
   The checks
   --------------------------------------------------------------------------------------------- */

static void TestKeys( void )
{
   static const Event down[] = { KEY( K_DOWN ), KEY( K_ENTER ), END };
   static const Event second[] = { KEY( K_DOWN ), KEY( K_DOWN ), KEY( K_ENTER ), END };
   static const Event upAround[] = { KEY( K_DOWN ), KEY( K_UP ), KEY( K_ENTER ), END };
   static const Event subSub[] = { KEY( K_DOWN ), KEY( K_DOWN ), KEY( K_DOWN ), KEY( K_ENTER ), KEY( K_ENTER ), END };
   static const Event escChain[] = { KEY( K_DOWN ), KEY( K_DOWN ), KEY( K_DOWN ), KEY( K_ENTER ), KEY( K_ESC ), KEY( K_ESC ), KEY( K_ESC ), KEY( K_DOWN ), END };
   static const Event right[] = { KEY( K_DOWN ), KEY( K_RIGHT ), KEY( K_ENTER ), END };
   static const Event rightBar[] = { KEY( K_RIGHT ), KEY( K_ENTER ), END };
   static const Event leftBar[] = { KEY( K_LEFT ), KEY( K_ENTER ), END };
   int result;

   Check( "MenuModal NULL: 0",                       MenuModal( NULL, 1, NIL, NIL, NIL, NULL, NULL, 0 ) == 0 );

   result = Run( 1, down );
   Check( "Down, Enter: Nowy, id 11",                result == 11 && lastId == 11 && runs == 1 );
   Check( "po końcu: podmenu zamknięte",             AllClosed() );
   Check( "blok: kursor i pozycja wołającego",       cursorInBlock == SC_NORMAL && rowInBlock == 10 && colInBlock == 5 );
   Check( "po końcu: kursor i pozycja wołającego",   SetCursor( -1 ) == SC_NORMAL && Row() == 10 && Col() == 5 );

   result = Run( 1, second );
   Check( "Down, Down, Enter: Otwórz, id 12",        result == 12 && lastId == 12 );

   result = Run( 1, upAround );
   Check( "Up z pierwszej: ostatnia włączona, id 0", lastId == 0 && runs == 1 );
   Check( "id 0: menu dalej, Esc: -1",               result == -1 );

   result = Run( 1, subSub );
   Check( "Down pomija separator, podmenu podmenu",  result == 141 && lastId == 141 );

   result = Run( 1, escChain );
   Check( "Esc zamyka poziomy, na pasku -1",         result == -1 && runs == 0 && scriptPos == 7 && AllClosed() );

   result = Run( 1, right );
   Check( "Right: Edycja z podmenu",                 result == 21 && lastId == 21 );

   result = Run( 2, rightBar );
   Check( "Right na pasku pomija wyłączoną",         result == 40 && lastId == 40 );

   result = Run( 1, leftBar );
   Check( "Left z pierwszej: ostatnia",              result == 40 );
}

static void TestAccel( void )
{
   static const Event accel[] = { KEY( K_DOWN ), KEY( 'o' ), END };
   static const Event accelUpper[] = { KEY( K_DOWN ), KEY( 'O' ), END };
   static const Event accelSub[] = { KEY( K_DOWN ), KEY( 'e' ), KEY( 'h' ), END };
   static const Event altBar[] = { KEY( K_DOWN ), KEY( K_ALT_E ), KEY( K_ENTER ), END };
   static const Event altRun[] = { KEY( K_ALT_K ), END };
   static const Event disabled[] = { KEY( K_DOWN ), KEY( 'm' ), KEY( K_ESC ), KEY( K_ESC ), KEY( K_DOWN ), END };
   static const Event shortcut[] = { KEY( K_F5 ), END };
   static const Event firstShortcut[] = { KEY( K_CTRL_N ), END };
   static const Event firstAlt[] = { KEY( K_ALT_E ), KEY( K_DOWN ), KEY( K_ENTER ), END };
   static const Event firstOther[] = { KEY( 'x' ), KEY( K_DOWN ), KEY( K_ENTER ), END };
   static const Event none[] = { END };
   int result;

   result = Run( 1, accel );
   Check( "akcelerator 'o' w podmenu: id 12",        result == 12 );
   result = Run( 1, accelUpper );
   Check( "akcelerator 'O': id 12",                  result == 12 );
   result = Run( 1, accelSub );
   Check( "akcelerator otwiera podmenu: 'e', 'h'",   result == 142 );
   result = Run( 1, altBar );
   Check( "Alt+E z podmenu: Edycja",                 result == 21 );
   result = Run( 1, altRun );
   Check( "Alt+K na pasku: Koniec od razu",          result == 40 && runs == 1 );
   result = Run( 1, disabled );
   Check( "akcelerator wyłączonej: nic",             result == -1 && runs == 0 && scriptPos == 4 );
   result = Run( 1, shortcut );
   Check( "skrót F5 w podmenu podmenu: id 141",      result == 141 && runs == 1 && AllClosed() );

   result = Run( 0, firstShortcut );
   Check( "selection 0, skrót Ctrl+N: od razu 11",   result == 11 && scriptPos == 1 && SetCursor( -1 ) == SC_NORMAL );
   result = Run( 0, firstAlt );
   Check( "selection 0, Alt+E: Edycja",              result == 21 );
   result = Run( 0, firstOther );
   Check( "selection 0, inny klawisz: pierwsza",     result == 11 );
   result = Run( 3, none );
   Check( "selection wyłączonej: 0, bez klawiszy",   result == 0 && scriptPos == 0 && runs == 0 );
   result = Run( 9, none );
   Check( "selection poza paskiem: 0",               result == 0 && scriptPos == 0 );
}

static void TestMouse( void )
{
   static const Event click[] = { MOUSE( K_LBUTTONDOWN, 0, 2 ), MOUSE( K_LBUTTONUP, 0, 2 ), MOUSE( K_LBUTTONDOWN, 3, 4 ), MOUSE( K_LBUTTONUP, 3, 4 ), END };
   static const Event drag[] = { MOUSE( K_LBUTTONDOWN, 0, 2 ), MOUSE( K_MOUSEMOVE, 3, 3 ), MOUSE( K_MOUSEMOVE, 5, 3 ), MOUSE( K_MOUSEMOVE, 7, 14 ), MOUSE( K_LBUTTONUP, 7, 14 ), END };
   static const Event outside[] = { MOUSE( K_LBUTTONDOWN, 0, 2 ), MOUSE( K_LBUTTONUP, 0, 2 ), MOUSE( K_LBUTTONDOWN, 20, 40 ), MOUSE( K_LBUTTONUP, 20, 40 ), KEY( K_ESC ), KEY( K_DOWN ), END };
   static const Event first[] = { MOUSE( K_LBUTTONDOWN, 0, 8 ), KEY( K_DOWN ), KEY( K_ENTER ), END };
   static const Event toggle[] = { MOUSE( K_LBUTTONDOWN, 0, 2 ), MOUSE( K_LBUTTONUP, 0, 2 ), MOUSE( K_LBUTTONDOWN, 0, 2 ), MOUSE( K_LBUTTONUP, 0, 2 ), KEY( K_ESC ), KEY( K_DOWN ), END };
   static const Event moveUp[] = { MOUSE( K_MOUSEMOVE, 3, 3 ), KEY( K_DOWN ), KEY( K_ENTER ), END };
   static const Event hoverItem[] = { KEY( K_DOWN ), MOUSE( K_MOUSEMOVE, 3, 3 ), KEY( K_ENTER ), END };
   static const Event hoverBar[] = { KEY( K_DOWN ), MOUSE( K_MOUSEMOVE, 0, 8 ), KEY( K_ENTER ), END };
   static const Event hoverClosed[] = { MOUSE( K_MOUSEMOVE, 0, 8 ), KEY( K_ENTER ), END };
   static const Event hoverDisabled[] = { KEY( K_DOWN ), MOUSE( K_MOUSEMOVE, 7, 3 ), MOUSE( K_MOUSEMOVE, 0, 16 ), KEY( K_ENTER ), END };
   static const Event hoverSub[] = { KEY( K_DOWN ), MOUSE( K_MOUSEMOVE, 5, 3 ), MOUSE( K_MOUSEMOVE, 7, 14 ), KEY( K_ENTER ), END };
   int result;

   result = Run( 1, click );
   Check( "klik Plik, klik Otwórz: id 12",           result == 12 && lastId == 12 );
   result = Run( 1, drag );
   Check( "ciągnięcie do HTML w podmenu podmenu",    result == 142 && lastId == 142 && runs == 1 );
   result = Run( 1, outside );
   Check( "klik poza menu zamyka podmenu",           result == -1 && scriptPos == 5 && runs == 0 );
   result = Run( 0, first );
   Check( "selection 0, klik Edycja",                result == 21 );
   result = Run( 1, toggle );
   Check( "drugi klik w Plik zamyka podmenu",        result == -1 && scriptPos == 5 && runs == 0 );
   result = Run( 1, moveUp );
   Check( "ruch poza menu: nic",                     result == 11 );
   result = Run( 1, hoverItem );
   Check( "hover Otwórz w Plik, Enter: id 12",       result == 12 && lastId == 12 );
   result = Run( 1, hoverBar );
   Check( "hover Edycja przy otwartym Plik: id 21",  result == 21 && lastId == 21 );
   result = Run( 1, hoverClosed );
   Check( "hover Edycja, podmenu zamknięte: id 21",  result == 21 && lastId == 21 );
   result = Run( 1, hoverDisabled );
   Check( "hover wyłączonych Zamknij, Widok: id 11", result == 11 && lastId == 11 );
   result = Run( 1, hoverSub );
   Check( "hover Eksport, potem HTML: id 142",       result == 142 && lastId == 142 && runs == 1 );
}

// The event that MenuModal() left in the keyboard buffer, taken out of it; 0: none
static int LeftEvent( void )
{
   int oldMask = Set( _SET_EVENTMASK, INKEY_ALL | INKEY_GTEVENT );
   int key = NextKey();

   if( key )
      Inkey( 0, INKEY_ALL | INKEY_GTEVENT );

   Set( _SET_EVENTMASK, oldMask );

   return key;
}

static void TestWindow( void )
{
   static const Event resize[] = { KEY( K_DOWN ), KEY( K_RESIZE ), KEY( K_ENTER ), END };
   static const Event resizeFirst[] = { KEY( K_RESIZE ), END };
   static const Event closeButton[] = { KEY( K_CLOSE ), END };
   static const Event focus[] = { KEY( K_GOTFOCUS ), KEY( K_DOWN ), KEY( K_LOSTFOCUS ), KEY( K_ENTER ), END };
   int result;

   result = Run( 1, resize );
   Check( "K_RESIZE w podmenu: -1, podmenu zamknięte", result == -1 && runs == 0 && AllClosed() );
   Check( "K_RESIZE wraca do bufora",                 LeftEvent() == K_RESIZE );

   result = Run( 0, resizeFirst );
   Check( "K_RESIZE przed wyborem pozycji: -1",       result == -1 && LeftEvent() == K_RESIZE );

   result = Run( 1, closeButton );
   Check( "K_CLOSE: -1 i wraca do bufora",            result == -1 && LeftEvent() == K_CLOSE );

   result = Run( 1, focus );
   Check( "K_GOTFOCUS i K_LOSTFOCUS pominięte",       result == 11 && LeftEvent() == 0 );
}

static void TestShortCut( void )
{
   int id = -99;

   Check( "IsShortCut F3: Kopiuj, id 21",            IsShortCut( topBar, K_F3, &id ) && id == 21 && lastId == 21 && PopUpGetCurrent( editPop ) == 1 );
   Check( "IsShortCut F10 na pasku: id 40",          IsShortCut( topBar, K_F10, &id ) && id == 40 && TopBarGetCurrent( topBar ) == 4 );
   Check( "IsShortCut id NULL",                      IsShortCut( topBar, K_CTRL_N, NULL ) && lastId == 11 );
   id = -99;
   Check( "IsShortCut wyłączonej F6: F",             !IsShortCut( topBar, K_F6, &id ) && id == -99 );
   Check( "IsShortCut wyłączonej na pasku F8: F",    !IsShortCut( topBar, K_F8, &id ) && id == -99 );
   Check( "IsShortCut pozycji z podmenu F7: F",      !IsShortCut( topBar, K_F7, &id ) && id == -99 );
   Check( "IsShortCut bez skrótu: F",                !IsShortCut( topBar, 'z', &id ) && !IsShortCut( topBar, 0, &id ) && id == -99 );
   Check( "IsShortCut NULL: F",                      !IsShortCut( NULL, K_F3, &id ) );
}

int main( void )
{
   char text[ 64 ];

   SetColor( "W/N,N/W,N/N,N/N,N/W" );
   Scroll( NIL, NIL, NIL, NIL, 0, 0 );
   BuildMenu();
   TestKeys();
   TestAccel();
   TestMouse();
   TestWindow();
   TestShortCut();
   TopBarFree( topBar );

   SetCursor( SC_NONE );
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
