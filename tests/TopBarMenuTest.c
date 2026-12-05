/*
 * Copyright (c) 2024-2026 xDev-Language
 *
 * Library...: xDev-WTUI
 * File......: TopBarMenuTest.c
 *
 */

// The checks of TopBarMenu: creating, instance variables with SetCurrent, the default colors,
// adding, inserting, deleting and setting items with current, the columns of the items in
// HitTest, also moved left to end at right, the placing of a submenu by Display, GetAccel with
// Alt + letter and Alt + digit, GetFirst, GetLast, GetNext, GetPrev and Select. The menus draw on
// the screen while the checks run, so the results are kept and shown at the end.

#include "xdev-wtui.h"
#include "xdev-wtui-classes.h"
#include "xdev-wtui-inkey.h"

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

// The block of the items: never called here
static void OnSelect( MenuItem *item )
{
   ( void )item;
}

// A new item with a block
static MenuItem *Item( const char *caption )
{
   return MenuItemNewB( caption, OnSelect, NIL, NULL, NIL, NULL );
}

/* ---------------------------------------------------------------------------------------------
   The checks
   --------------------------------------------------------------------------------------------- */

static void TestNew( void )
{
   int                  cargo = 7;
   const TopBarInstance full = { .colorSpec = "W/B,N/W,GR+/B,GR+/W,N+/B,W/B", .cargo = &cargo };
   TopBarMenu          *topBar;

   Check( "New z NIL: NULL",                         !TopBarNew( NIL, 0, 79, NULL ) && !TopBarNew( 0, NIL, 79, NULL ) && !TopBarNew( 0, 0, NIL, NULL ) );

   topBar = TopBarNew( 0, 2, 70, NULL );
   Check( "row, left, right",                        TopBarGetRow( topBar ) == 0 && TopBarGetLeft( topBar ) == 2 && TopBarGetRight( topBar ) == 70 );
   Check( "bez pozycji: itemCount 0, current 0",     TopBarGetItemCount( topBar ) == 0 && TopBarGetCurrent( topBar ) == 0 );
   Check( "colorSpec przy domyślnym SetColor()",     Same( TopBarGetColorSpec( topBar ), "N/W,W/N,W+/W,W+/N,N+/W,W/N" ) );
   Check( "cargo NULL",                              TopBarGetCargo( topBar ) == NULL );
   Check( "Display pustego",                         TopBarDisplay( topBar ) );

   Check( "SetRow, SetLeft, SetRight",               TopBarSetRow( topBar, 1 ) && TopBarSetLeft( topBar, 0 ) && TopBarSetRight( topBar, 79 )
                                                     && TopBarGetRow( topBar ) == 1 && TopBarGetLeft( topBar ) == 0 && TopBarGetRight( topBar ) == 79 );
   Check( "SetCargo",                                TopBarSetCargo( topBar, &cargo ) && TopBarGetCargo( topBar ) == &cargo );
   Check( "SetColorSpec, NULL: domyślny",            TopBarSetColorSpec( topBar, "W/B,N/W,GR+/B,GR+/W,N+/B,W/B" ) && Same( TopBarGetColorSpec( topBar ), "W/B,N/W,GR+/B,GR+/W,N+/B,W/B" )
                                                     && TopBarSetColorSpec( topBar, NULL ) && Same( TopBarGetColorSpec( topBar ), "N/W,W/N,W+/W,W+/N,N+/W,W/N" ) );
   Check( "SetCurrent bez pozycji: tylko 0",         !TopBarSetCurrent( topBar, 1 ) && TopBarSetCurrent( topBar, 0 ) && TopBarGetCurrent( topBar ) == 0 );
   TopBarFree( topBar );

   topBar = TopBarNew( 0, 0, 79, &full );
   Check( "instance: colorSpec, cargo",              Same( TopBarGetColorSpec( topBar ), "W/B,N/W,GR+/B,GR+/W,N+/B,W/B" ) && TopBarGetCargo( topBar ) == &cargo );
   TopBarFree( topBar );

   SetColor( "W/B,GR+/R,,BG/B,N/W" );
   topBar = TopBarNew( 0, 0, 79, NULL );
   Check( "colorSpec z SetColor(): 5,2,4,2,1,3",     Same( TopBarGetColorSpec( topBar ), "N/W,GR+/R,BG/B,GR+/R,W/B,N/N" ) );
   TopBarFree( topBar );
   SetColor( "W/N,N/W,N/N,N/N,N/W" );

   Check( "Get na NULL",                             TopBarGetRow( NULL ) == 0 && TopBarGetLeft( NULL ) == 0 && TopBarGetRight( NULL ) == 0 && TopBarGetItemCount( NULL ) == 0
                                                     && TopBarGetCurrent( NULL ) == 0 && TopBarGetColorSpec( NULL ) == NULL && TopBarGetCargo( NULL ) == NULL );
   Check( "Set na NULL: F",                          !TopBarSetRow( NULL, 1 ) && !TopBarSetLeft( NULL, 1 ) && !TopBarSetRight( NULL, 1 ) && !TopBarSetCurrent( NULL, 0 )
                                                     && !TopBarSetColorSpec( NULL, NULL ) && !TopBarSetCargo( NULL, NULL ) );
   Check( "metody na NULL: F",                       !TopBarDisplay( NULL ) && !TopBarSelect( NULL, 0 ) );
   Check( "pozycje na NULL",                         !TopBarAddItem( NULL, NULL ) && !TopBarDelItem( NULL, 1 ) && !TopBarInsItem( NULL, 1, NULL ) && !TopBarSetItem( NULL, 1, NULL ) && !TopBarGetItem( NULL, 1 ) );
   Check( "szukanie na NULL: 0",                     TopBarHitTest( NULL, 0, 0 ) == HTNOWHERE && TopBarGetAccel( NULL, K_ALT_P ) == 0
                                                     && TopBarGetFirst( NULL ) == 0 && TopBarGetLast( NULL ) == 0 && TopBarGetNext( NULL ) == 0 && TopBarGetPrev( NULL ) == 0 );
   TopBarFree( NULL );
}

static void TestItems( void )
{
   TopBarMenu *topBar = TopBarNew( 0, 0, 79, NULL );
   PopUpMenu  *sub = PopUpNew( NIL, NIL, NIL, NIL, NULL );
   MenuItem   *a = Item( "&Plik" );
   MenuItem   *b = Item( "&Edycja" );
   MenuItem   *c = MenuItemNewO( "&Widok", sub, NIL, NULL, NIL, NULL );
   MenuItem   *d = Item( "&Okno" );
   MenuItem   *e = Item( "Pomo&c" );
   MenuItem   *spare = Item( "Zapasowa" );
   MenuItem   *h;
   MenuItem   *k;

   Check( "AddItem NULL: F",                         !TopBarAddItem( topBar, NULL ) && TopBarGetItemCount( topBar ) == 0 );
   TopBarAddItem( topBar, a );
   TopBarAddItem( topBar, b );
   TopBarAddItem( topBar, c );
   Check( "AddItem 3: itemCount 3",                  TopBarGetItemCount( topBar ) == 3 );
   Check( "GetItem 1 i 3",                           TopBarGetItem( topBar, 1 ) == a && TopBarGetItem( topBar, 3 ) == c );
   Check( "GetItem 0 i 4: NULL",                     !TopBarGetItem( topBar, 0 ) && !TopBarGetItem( topBar, 4 ) );
   Check( "InsItem 1",                               TopBarInsItem( topBar, 1, d ) && TopBarGetItem( topBar, 1 ) == d && TopBarGetItemCount( topBar ) == 4 );
   Check( "InsItem 5, 0 i NULL: F",                  !TopBarInsItem( topBar, 5, spare ) && !TopBarInsItem( topBar, 0, spare ) && !TopBarInsItem( topBar, 1, NULL ) );

   // d, a, b, c
   Check( "SetCurrent 3",                            TopBarSetCurrent( topBar, 3 ) && TopBarGetCurrent( topBar ) == 3 );
   TopBarInsItem( topBar, 2, e );
   // d, e, a, b, c
   Check( "InsItem przed current: current 4",        TopBarGetCurrent( topBar ) == 4 && TopBarGetItem( topBar, 4 ) == b );
   TopBarDelItem( topBar, 1 );
   // e, a, b, c
   Check( "DelItem przed current: current 3",        TopBarGetCurrent( topBar ) == 3 && TopBarGetItem( topBar, 3 ) == b );
   TopBarDelItem( topBar, 3 );
   // e, a, c
   Check( "DelItem current: następna",               TopBarGetCurrent( topBar ) == 3 && TopBarGetItem( topBar, 3 ) == c );
   TopBarDelItem( topBar, 3 );
   // e, a
   Check( "DelItem ostatniej current: poprzednia",   TopBarGetCurrent( topBar ) == 2 && TopBarGetItem( topBar, 2 ) == a );
   MenuItemSetEnabled( e, F );
   TopBarDelItem( topBar, 2 );
   // e (disabled)
   Check( "DelItem bez wybieralnych: current 0",     TopBarGetCurrent( topBar ) == 0 && TopBarGetItemCount( topBar ) == 1 );
   Check( "DelItem 0 i 2: F",                        !TopBarDelItem( topBar, 0 ) && !TopBarDelItem( topBar, 2 ) );

   Check( "SetItem",                                 TopBarSetItem( topBar, 1, spare ) && TopBarGetItem( topBar, 1 ) == spare && TopBarGetItemCount( topBar ) == 1 );
   spare = Item( "Zapasowa" );
   Check( "SetItem 2 i NULL: F",                     !TopBarSetItem( topBar, 2, spare ) && !TopBarSetItem( topBar, 1, NULL ) );

   sub = PopUpNew( NIL, NIL, NIL, NIL, NULL );
   h = MenuItemNewO( "&Narzędzia", sub, NIL, NULL, NIL, NULL );
   k = MenuItemNewO( "&Narzędzia i opcje", sub, NIL, NULL, NIL, NULL );
   TopBarAddItem( topBar, h );
   Check( "SetItem: przejęte podmenu zostaje",       TopBarSetItem( topBar, 2, k ) && MenuItemGetPopUp( TopBarGetItem( topBar, 2 ) ) == sub && PopUpAddItem( sub, spare )
                                                     && PopUpGetItemCount( sub ) == 1 );
   TopBarFree( topBar );
}

static void TestDisplay( void )
{
   TopBarMenu *topBar = TopBarNew( 0, 0, 79, NULL );
   TopBarMenu *narrow = TopBarNew( 2, 0, 9, NULL );
   PopUpMenu  *sub = PopUpNew( NIL, NIL, NIL, NIL, NULL );
   PopUpMenu  *narrowSub = PopUpNew( NIL, NIL, NIL, NIL, NULL );

   // "&Plik" 0-5, "&Edycja" 6-13, "&Widok" 14-20, "Pomo&c" 21-27
   TopBarAddItem( topBar, Item( "&Plik" ) );
   TopBarAddItem( topBar, MenuItemNewO( "&Edycja", sub, NIL, NULL, NIL, NULL ) );
   TopBarAddItem( topBar, Item( "&Widok" ) );
   TopBarAddItem( topBar, Item( "Pomo&c" ) );
   PopUpAddItem( sub, Item( "&Kopiuj" ) );

   Check( "HitTest pozycji 1",                       TopBarHitTest( topBar, 0, 0 ) == 1 && TopBarHitTest( topBar, 0, 5 ) == 1 );
   Check( "HitTest pozycji 2",                       TopBarHitTest( topBar, 0, 6 ) == 2 && TopBarHitTest( topBar, 0, 13 ) == 2 );
   Check( "HitTest pozycji 3 i 4",                   TopBarHitTest( topBar, 0, 14 ) == 3 && TopBarHitTest( topBar, 0, 20 ) == 3 && TopBarHitTest( topBar, 0, 21 ) == 4 && TopBarHitTest( topBar, 0, 27 ) == 4 );
   Check( "HitTest za pozycjami: HTNOWHERE",         TopBarHitTest( topBar, 0, 28 ) == HTNOWHERE && TopBarHitTest( topBar, 0, 79 ) == HTNOWHERE );
   Check( "HitTest innego wiersza: HTNOWHERE",       TopBarHitTest( topBar, 1, 0 ) == HTNOWHERE );

   TopBarSetCurrent( topBar, 2 );
   Check( "Display",                                 TopBarDisplay( topBar ) );
   Check( "podmenu pod pozycją",                     PopUpGetTop( sub ) == 1 && PopUpGetLeft( sub ) == 6 && PopUpGetBottom( sub ) == NIL && PopUpGetRight( sub ) == NIL );
   Check( "podmenu otwiera się pod pozycją",         PopUpOpen( sub ) && PopUpGetTop( sub ) == 1 && PopUpGetLeft( sub ) == 6 && PopUpClose( sub, NIL ) );

   // "&Plik" 0-5, "&Edycja" moved left to 2-9
   TopBarAddItem( narrow, Item( "&Plik" ) );
   TopBarAddItem( narrow, MenuItemNewO( "&Edycja", narrowSub, NIL, NULL, NIL, NULL ) );
   PopUpAddItem( narrowSub, Item( "&Kopiuj" ) );
   Check( "HitTest przy right: pozycja przesunięta", TopBarHitTest( narrow, 2, 1 ) == 1 && TopBarHitTest( narrow, 2, 9 ) == 2 && TopBarHitTest( narrow, 2, 10 ) == HTNOWHERE );
   Check( "Display przesuniętej, podmenu od 2",      TopBarDisplay( narrow ) && PopUpGetTop( narrowSub ) == 3 && PopUpGetLeft( narrowSub ) == 2 );

   TopBarFree( narrow );
   TopBarFree( topBar );
}

static void TestSelect( void )
{
   TopBarMenu *topBar = TopBarNew( 0, 0, 79, NULL );
   TopBarMenu *empty = TopBarNew( 0, 0, 79, NULL );
   MenuItem   *disabled = Item( "&Widok" );

   TopBarAddItem( topBar, Item( "&Plik" ) );
   TopBarAddItem( topBar, Item( "&Edycja" ) );
   MenuItemSetEnabled( disabled, F );
   TopBarAddItem( topBar, disabled );
   TopBarAddItem( topBar, Item( "Pomo&c" ) );
   TopBarAddItem( topBar, Item( "&2 Raport" ) );
   TopBarAddItem( empty, MenuItemNewB( MENU_SEPARATOR, NULL, NIL, NULL, NIL, NULL ) );

   Check( "GetFirst 1, GetLast 5",                   TopBarGetFirst( topBar ) == 1 && TopBarGetLast( topBar ) == 5 );
   Check( "current 0: GetNext 1, GetPrev 0",         TopBarGetNext( topBar ) == 1 && TopBarGetPrev( topBar ) == 0 );
   Check( "GetNext z 2: pomija wyłączoną",           TopBarSelect( topBar, 2 ) && TopBarGetNext( topBar ) == 4 && TopBarGetCurrent( topBar ) == 2 );
   Check( "GetPrev z 4: pomija wyłączoną",           TopBarSelect( topBar, 4 ) && TopBarGetPrev( topBar ) == 2 );
   Check( "GetNext z ostatniej: 0",                  TopBarSelect( topBar, 5 ) && TopBarGetNext( topBar ) == 0 );
   Check( "GetPrev z pierwszej: 0",                  TopBarSelect( topBar, 1 ) && TopBarGetPrev( topBar ) == 0 );
   Check( "Select wyłączonej: F, bez zmian",         !TopBarSelect( topBar, 3 ) && TopBarGetCurrent( topBar ) == 1 );
   Check( "Select 6 i -1: F",                        !TopBarSelect( topBar, 6 ) && !TopBarSelect( topBar, -1 ) && TopBarGetCurrent( topBar ) == 1 );
   Check( "Select 0: brak wyboru",                   TopBarSelect( topBar, 0 ) && TopBarGetCurrent( topBar ) == 0 );
   Check( "SetCurrent jak Select",                   TopBarSetCurrent( topBar, 5 ) && TopBarGetCurrent( topBar ) == 5 && !TopBarSetCurrent( topBar, 3 ) && TopBarGetCurrent( topBar ) == 5 );
   Check( "bez wybieralnych: GetFirst i GetLast 0",  TopBarGetFirst( empty ) == 0 && TopBarGetLast( empty ) == 0 && TopBarGetNext( empty ) == 0 );

   Check( "GetAccel Alt+P i Alt+E",                  TopBarGetAccel( topBar, K_ALT_P ) == 1 && TopBarGetAccel( topBar, K_ALT_E ) == 2 );
   Check( "GetAccel wyłączonej: 3",                  TopBarGetAccel( topBar, K_ALT_W ) == 3 );
   Check( "GetAccel litery w środku: Alt+C",         TopBarGetAccel( topBar, K_ALT_C ) == 4 );
   Check( "GetAccel Alt+2",                          TopBarGetAccel( topBar, K_ALT_2 ) == 5 );
   Check( "GetAccel bez Alt: 0",                     TopBarGetAccel( topBar, 'p' ) == 0 && TopBarGetAccel( topBar, 'P' ) == 0 );
   Check( "GetAccel bez akceleratora: 0",            TopBarGetAccel( topBar, K_ALT_X ) == 0 && TopBarGetAccel( topBar, K_ALT_1 ) == 0 );

   TopBarSelect( topBar, 4 );
   Check( "Display z wybraną pozycją",               TopBarDisplay( topBar ) && TopBarGetCurrent( topBar ) == 4 );

   TopBarFree( empty );
   TopBarFree( topBar );
}

int main( void )
{
   char text[ 64 ];

   SetColor( "W/N,N/W,N/N,N/N,N/W" );
   Scroll( NIL, NIL, NIL, NIL, 0, 0 );
   TestNew();
   TestItems();
   TestDisplay();
   TestSelect();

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
