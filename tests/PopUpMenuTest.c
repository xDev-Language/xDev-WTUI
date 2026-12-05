/*
 * Copyright (c) 2024-2026 xDev-Language
 *
 * Library...: xDev-WTUI
 * File......: PopUpMenuTest.c
 *
 */

// The checks of PopUpMenu: creating with NIL coordinates, instance variables, the border, the
// default colors, width, adding, inserting, deleting and setting items with current, Open and
// Close with the placing of the menu and of a submenu, Close of nested menus, HitTest, GetAccel
// with a Polish letter, GetShortct, GetFirst, GetLast, GetNext, GetPrev and Select. The menus
// draw on the screen while the checks run, so the results are kept and shown at the end.

#include "xdev-wtui.h"
#include "xdev-wtui-box.h"
#include "xdev-wtui-classes.h"
#include "xdev-wtui-inkey.h"

#include <stdio.h>
#include <string.h>

#define PAGE_LINES  20
#define MAX_RESULTS 128

/* The Inkey() value of a Unicode character up to U+FFFF, as the terminal gives it */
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
   int                 cargo = 7;
   const PopUpInstance full = { .border = B_DOUBLE SEPARATOR_DOUBLE, .colorSpec = "W/B,N/W,GR+/B,GR+/W,N+/B,W/B", .cargo = &cargo };
   const PopUpInstance plain = { .border = "" };
   const PopUpInstance badBorder = { .border = B_SINGLE };
   PopUpMenu          *popUp = PopUpNew( NIL, NIL, NIL, NIL, NULL );

   Check( "New z NIL: top, left, bottom, right NIL", popUp && PopUpGetTop( popUp ) == NIL && PopUpGetLeft( popUp ) == NIL && PopUpGetBottom( popUp ) == NIL && PopUpGetRight( popUp ) == NIL );
   Check( "zamknięte, current 0",                    !PopUpIsOpen( popUp ) && PopUpGetCurrent( popUp ) == 0 );
   Check( "bez pozycji: itemCount 0, width 0",       PopUpGetItemCount( popUp ) == 0 && PopUpGetWidth( popUp ) == 0 );
   Check( "border B_SINGLE SEPARATOR_SINGLE",        Same( PopUpGetBorder( popUp ), B_SINGLE SEPARATOR_SINGLE ) );
   Check( "colorSpec przy domyślnym SetColor()",     Same( PopUpGetColorSpec( popUp ), "N/W,W/N,W+/W,W+/N,N+/W,W/N" ) );
   Check( "cargo NULL",                              PopUpGetCargo( popUp ) == NULL );

   Check( "SetBorder \"\"",                          PopUpSetBorder( popUp, "" ) && Same( PopUpGetBorder( popUp ), "" ) );
   Check( "SetBorder 11 znaków",                     PopUpSetBorder( popUp, B_DOUBLE SEPARATOR_DOUBLE ) && Same( PopUpGetBorder( popUp ), B_DOUBLE SEPARATOR_DOUBLE ) );
   Check( "SetBorder 8 znaków: F, bez zmian",        !PopUpSetBorder( popUp, B_SINGLE ) && Same( PopUpGetBorder( popUp ), B_DOUBLE SEPARATOR_DOUBLE ) );
   Check( "SetBorder NULL: domyślny",                PopUpSetBorder( popUp, NULL ) && Same( PopUpGetBorder( popUp ), B_SINGLE SEPARATOR_SINGLE ) );
   Check( "SetTop, SetLeft, SetBottom, SetRight",    PopUpSetTop( popUp, 2 ) && PopUpSetLeft( popUp, 10 ) && PopUpSetBottom( popUp, 8 ) && PopUpSetRight( popUp, 30 )
                                                     && PopUpGetTop( popUp ) == 2 && PopUpGetLeft( popUp ) == 10 && PopUpGetBottom( popUp ) == 8 && PopUpGetRight( popUp ) == 30 );
   Check( "SetTop NIL",                              PopUpSetTop( popUp, NIL ) && PopUpGetTop( popUp ) == NIL );
   Check( "SetCargo",                                PopUpSetCargo( popUp, &cargo ) && PopUpGetCargo( popUp ) == &cargo );
   Check( "SetColorSpec, NULL: domyślny",            PopUpSetColorSpec( popUp, "W/B,N/W,GR+/B,GR+/W,N+/B,W/B" ) && Same( PopUpGetColorSpec( popUp ), "W/B,N/W,GR+/B,GR+/W,N+/B,W/B" )
                                                     && PopUpSetColorSpec( popUp, NULL ) && Same( PopUpGetColorSpec( popUp ), "N/W,W/N,W+/W,W+/N,N+/W,W/N" ) );
   PopUpFree( popUp );

   popUp = PopUpNew( NIL, NIL, NIL, NIL, &full );
   Check( "instance: border, colorSpec, cargo",      Same( PopUpGetBorder( popUp ), B_DOUBLE SEPARATOR_DOUBLE ) && Same( PopUpGetColorSpec( popUp ), "W/B,N/W,GR+/B,GR+/W,N+/B,W/B" ) && PopUpGetCargo( popUp ) == &cargo );
   PopUpFree( popUp );
   popUp = PopUpNew( NIL, NIL, NIL, NIL, &plain );
   Check( "instance border pusty: bez ramki",        Same( PopUpGetBorder( popUp ), "" ) );
   PopUpFree( popUp );
   popUp = PopUpNew( NIL, NIL, NIL, NIL, &badBorder );
   Check( "instance border 8 znaków: domyślny",      Same( PopUpGetBorder( popUp ), B_SINGLE SEPARATOR_SINGLE ) );
   PopUpFree( popUp );

   SetColor( "W/B,GR+/R,,BG/B,N/W" );
   popUp = PopUpNew( NIL, NIL, NIL, NIL, NULL );
   Check( "colorSpec z SetColor(): 5,2,4,2,1,3",     Same( PopUpGetColorSpec( popUp ), "N/W,GR+/R,BG/B,GR+/R,W/B,N/N" ) );
   PopUpFree( popUp );
   SetColor( "W/N,N/W,N/N,N/N,N/W" );

   Check( "Get na NULL",                             PopUpGetTop( NULL ) == 0 && PopUpGetBorder( NULL ) == NULL && PopUpGetItemCount( NULL ) == 0 && PopUpGetWidth( NULL ) == 0
                                                     && PopUpGetCurrent( NULL ) == 0 && PopUpGetColorSpec( NULL ) == NULL && PopUpGetCargo( NULL ) == NULL );
   Check( "Set na NULL: F",                          !PopUpSetTop( NULL, 1 ) && !PopUpSetBorder( NULL, "" ) && !PopUpSetColorSpec( NULL, NULL ) && !PopUpSetCargo( NULL, NULL ) );
   Check( "metody na NULL: F",                       !PopUpDisplay( NULL ) && !PopUpOpen( NULL ) && !PopUpClose( NULL, NIL ) && !PopUpSelect( NULL, 1 ) && !PopUpIsOpen( NULL ) );
   Check( "pozycje na NULL",                         !PopUpAddItem( NULL, NULL ) && !PopUpDelItem( NULL, 1 ) && !PopUpInsItem( NULL, 1, NULL ) && !PopUpSetItem( NULL, 1, NULL ) && !PopUpGetItem( NULL, 1 ) );
   Check( "szukanie na NULL: 0",                     PopUpHitTest( NULL, 1, 1 ) == HTNOWHERE && PopUpGetAccel( NULL, 'a' ) == 0 && PopUpGetShortct( NULL, K_F2 ) == 0
                                                     && PopUpGetFirst( NULL ) == 0 && PopUpGetLast( NULL ) == 0 && PopUpGetNext( NULL ) == 0 && PopUpGetPrev( NULL ) == 0 );
   PopUpFree( NULL );
}

static void TestItems( void )
{
   PopUpMenu *popUp = PopUpNew( 2, 10, NIL, NIL, NULL );
   PopUpMenu *sub = PopUpNew( NIL, NIL, NIL, NIL, NULL );
   MenuItem  *a = Item( "&Nowy" );
   MenuItem  *b = Item( "&Otwórz" );
   MenuItem  *s = MenuItemNewB( MENU_SEPARATOR, NULL, NIL, NULL, NIL, NULL );
   MenuItem  *c = MenuItemNewO( "&Zapisz jako", sub, NIL, NULL, NIL, NULL );
   MenuItem  *d = Item( "&Drukuj" );
   MenuItem  *e = Item( "&Eksport" );
   MenuItem  *f = Item( "&Format" );
   MenuItem  *spare = Item( "Zapasowa" );
   MenuItem  *h;
   MenuItem  *k;

   Check( "AddItem NULL: F",                         !PopUpAddItem( popUp, NULL ) && PopUpGetItemCount( popUp ) == 0 );
   PopUpAddItem( popUp, a );
   PopUpAddItem( popUp, b );
   PopUpAddItem( popUp, s );
   PopUpAddItem( popUp, c );
   Check( "AddItem 4: itemCount 4",                  PopUpGetItemCount( popUp ) == 4 );
   Check( "width: \"Zapisz jako\" 11 + 3",           PopUpGetWidth( popUp ) == 14 );
   Check( "GetItem 1 i 4",                           PopUpGetItem( popUp, 1 ) == a && PopUpGetItem( popUp, 4 ) == c );
   Check( "GetItem 0 i 5: NULL",                     !PopUpGetItem( popUp, 0 ) && !PopUpGetItem( popUp, 5 ) );

   Check( "InsItem 1",                               PopUpInsItem( popUp, 1, d ) && PopUpGetItem( popUp, 1 ) == d && PopUpGetItemCount( popUp ) == 5 );
   Check( "InsItem 6 i 0: F",                        !PopUpInsItem( popUp, 6, spare ) && !PopUpInsItem( popUp, 0, spare ) && PopUpGetItemCount( popUp ) == 5 );
   Check( "InsItem NULL: F",                         !PopUpInsItem( popUp, 1, NULL ) );

   // d, a, b, s, c
   Check( "Select 3",                                PopUpSelect( popUp, 3 ) && PopUpGetCurrent( popUp ) == 3 );
   PopUpInsItem( popUp, 2, e );
   // d, e, a, b, s, c
   Check( "InsItem przed current: current 4",        PopUpGetCurrent( popUp ) == 4 && PopUpGetItem( popUp, 4 ) == b );
   PopUpDelItem( popUp, 1 );
   // e, a, b, s, c
   Check( "DelItem przed current: current 3",        PopUpGetCurrent( popUp ) == 3 && PopUpGetItem( popUp, 3 ) == b );
   PopUpDelItem( popUp, 5 );
   // e, a, b, s
   Check( "DelItem po current: current 3",           PopUpGetCurrent( popUp ) == 3 && PopUpGetItemCount( popUp ) == 4 );
   PopUpDelItem( popUp, 3 );
   // e, a, s
   Check( "DelItem current: poprzednia, nie separator", PopUpGetCurrent( popUp ) == 2 && PopUpGetItem( popUp, 2 ) == a );
   PopUpDelItem( popUp, 1 );
   // a, s
   PopUpSelect( popUp, 1 );
   PopUpInsItem( popUp, 1, f );
   // f, a, s
   PopUpDelItem( popUp, 2 );
   // f, s
   Check( "DelItem current: następna albo poprzednia", PopUpGetCurrent( popUp ) == 1 && PopUpGetItem( popUp, 1 ) == f );
   PopUpDelItem( popUp, 1 );
   // s
   Check( "DelItem ostatniej wybieralnej: current 0", PopUpGetCurrent( popUp ) == 0 && PopUpGetItemCount( popUp ) == 1 );
   Check( "DelItem 0 i 2: F",                        !PopUpDelItem( popUp, 0 ) && !PopUpDelItem( popUp, 2 ) );

   Check( "SetItem",                                 PopUpSetItem( popUp, 1, spare ) && PopUpGetItem( popUp, 1 ) == spare && PopUpGetItemCount( popUp ) == 1 );
   Check( "SetItem tej samej pozycji",               PopUpSetItem( popUp, 1, spare ) && PopUpGetItem( popUp, 1 ) == spare );
   spare = Item( "Zapasowa" );
   Check( "SetItem 2 i NULL: F",                     !PopUpSetItem( popUp, 2, spare ) && !PopUpSetItem( popUp, 1, NULL ) );

   sub = PopUpNew( NIL, NIL, NIL, NIL, NULL );
   h = MenuItemNewO( "&Więcej", sub, NIL, NULL, NIL, NULL );
   k = MenuItemNewO( "&Więcej opcji", sub, NIL, NULL, NIL, NULL );
   PopUpAddItem( popUp, h );
   Check( "SetItem: przejęte podmenu zostaje",       PopUpSetItem( popUp, 2, k ) && MenuItemGetPopUp( PopUpGetItem( popUp, 2 ) ) == sub && PopUpAddItem( sub, spare )
                                                     && PopUpGetItemCount( sub ) == 1 );
   PopUpFree( popUp );
}

static void TestOpen( void )
{
   PopUpMenu *popUp = PopUpNew( NIL, NIL, NIL, NIL, NULL );
   PopUpMenu *sub = PopUpNew( NIL, NIL, NIL, NIL, NULL );
   int        width;

   PopUpAddItem( popUp, Item( "&Plik" ) );
   PopUpAddItem( popUp, MenuItemNewB( MENU_SEPARATOR, NULL, NIL, NULL, NIL, NULL ) );
   PopUpAddItem( popUp, MenuItemNewO( "&Więcej", sub, NIL, NULL, NIL, NULL ) );
   PopUpAddItem( sub, Item( "&Jeden" ) );
   PopUpAddItem( sub, Item( "&Dwa" ) );
   width = PopUpGetWidth( popUp );
   Check( "width: \"Więcej\" 6 + 3",                 width == 9 );

   Check( "Display zamkniętego: nic",                PopUpDisplay( popUp ) && !PopUpIsOpen( popUp ) && PopUpGetTop( popUp ) == NIL );
   Check( "HitTest zamkniętego: HTNOWHERE",          PopUpHitTest( popUp, 0, 0 ) == HTNOWHERE );
   Check( "Open",                                    PopUpOpen( popUp ) && PopUpIsOpen( popUp ) );
   Check( "Open: na środku ekranu",                  PopUpGetTop( popUp ) == ( MaxRow() + 1 - 5 ) / 2 && PopUpGetLeft( popUp ) == ( MaxCol() + 1 - ( width + 2 ) ) / 2 );
   Check( "Open: bottom i right z pozycji",          PopUpGetBottom( popUp ) == PopUpGetTop( popUp ) + 4 && PopUpGetRight( popUp ) == PopUpGetLeft( popUp ) + width + 1 );
   Check( "Open drugi raz: nic",                     PopUpOpen( popUp ) && PopUpIsOpen( popUp ) );
   Check( "Display otwartego",                       PopUpDisplay( popUp ) );
   Check( "podmenu: top wiersz pozycji, left za menu", PopUpGetTop( sub ) == PopUpGetTop( popUp ) + 3 && PopUpGetLeft( sub ) == PopUpGetRight( popUp ) + 1
                                                     && PopUpGetBottom( sub ) == NIL && PopUpGetRight( sub ) == NIL );
   Check( "Close",                                   PopUpClose( popUp, NIL ) && !PopUpIsOpen( popUp ) && PopUpGetCurrent( popUp ) == 0 );
   Check( "Close zamkniętego: nic",                  PopUpClose( popUp, NIL ) && !PopUpIsOpen( popUp ) );

   PopUpSetTop( popUp, NIL );
   PopUpSetLeft( popUp, NIL );
   PopUpSetBottom( popUp, 20 );
   PopUpSetRight( popUp, 60 );
   PopUpOpen( popUp );
   Check( "Open z bottom i right",                   PopUpGetTop( popUp ) == 16 && PopUpGetLeft( popUp ) == 60 - width - 1 && PopUpGetBottom( popUp ) == 20 && PopUpGetRight( popUp ) == 60 );
   PopUpClose( popUp, NIL );

   PopUpSetTop( popUp, MaxRow() - 1 );
   PopUpSetLeft( popUp, MaxCol() - 2 );
   PopUpOpen( popUp );
   Check( "Open przy krawędzi: zostaje na ekranie",  PopUpGetBottom( popUp ) == MaxRow() && PopUpGetRight( popUp ) == MaxCol() );
   PopUpClose( popUp, NIL );

   PopUpSetTop( popUp, 2 );
   PopUpSetLeft( popUp, 10 );
   PopUpOpen( popUp );
   // rows 2 to 6, columns 10 to 20
   Check( "HitTest pozycji 1 i 3",                   PopUpHitTest( popUp, 3, 12 ) == 1 && PopUpHitTest( popUp, 5, 19 ) == 3 );
   Check( "HitTest separatora: HTSEPARATOR",         PopUpHitTest( popUp, 4, 15 ) == HTSEPARATOR );
   Check( "HitTest rogów",                           PopUpHitTest( popUp, 2, 10 ) == HTTOPLEFT && PopUpHitTest( popUp, 2, 20 ) == HTTOPRIGHT
                                                     && PopUpHitTest( popUp, 6, 10 ) == HTBOTTOMLEFT && PopUpHitTest( popUp, 6, 20 ) == HTBOTTOMRIGHT );
   Check( "HitTest boków",                           PopUpHitTest( popUp, 2, 15 ) == HTTOP && PopUpHitTest( popUp, 6, 15 ) == HTBOTTOM
                                                     && PopUpHitTest( popUp, 4, 10 ) == HTLEFT && PopUpHitTest( popUp, 4, 20 ) == HTRIGHT );
   Check( "HitTest poza menu: HTNOWHERE",            PopUpHitTest( popUp, 10, 15 ) == HTNOWHERE && PopUpHitTest( popUp, 4, 21 ) == HTNOWHERE );

   PopUpSelect( popUp, 3 );
   PopUpDisplay( popUp );
   PopUpOpen( sub );
   Check( "podmenu otwarte obok",                    PopUpIsOpen( sub ) && PopUpGetTop( sub ) == 5 && PopUpGetLeft( sub ) == 21 );
   Check( "Close F: podmenu zostaje otwarte",        PopUpClose( popUp, F ) && !PopUpIsOpen( popUp ) && PopUpIsOpen( sub ) );
   PopUpClose( sub, NIL );

   PopUpOpen( popUp );
   PopUpSelect( popUp, 3 );
   PopUpDisplay( popUp );
   PopUpOpen( sub );
   PopUpSelect( sub, 2 );
   Check( "Close NIL: zamyka też podmenu",           PopUpClose( popUp, NIL ) && !PopUpIsOpen( popUp ) && !PopUpIsOpen( sub ) && PopUpGetCurrent( sub ) == 0 );

   PopUpSetBorder( popUp, "" );
   Check( "Open i Display z border \"\"",            PopUpOpen( popUp ) && PopUpDisplay( popUp ) && PopUpHitTest( popUp, 4, 15 ) == HTSEPARATOR );
   PopUpClose( popUp, NIL );
   PopUpFree( popUp );
}

static void TestSelect( void )
{
   PopUpMenu *popUp = PopUpNew( 2, 10, NIL, NIL, NULL );
   PopUpMenu *empty = PopUpNew( 2, 10, NIL, NIL, NULL );
   MenuItem  *disabled = Item( "&Otwórz" );

   PopUpAddItem( popUp, MenuItemNewB( "&Nowy", OnSelect, K_CTRL_N, NULL, NIL, NULL ) );
   PopUpAddItem( popUp, MenuItemNewB( MENU_SEPARATOR, NULL, NIL, NULL, NIL, NULL ) );
   MenuItemSetEnabled( disabled, F );
   PopUpAddItem( popUp, disabled );
   PopUpAddItem( popUp, Item( "&Łącz" ) );
   PopUpAddItem( popUp, MenuItemNewB( "&Koniec", OnSelect, K_F2, NULL, NIL, NULL ) );
   PopUpAddItem( empty, MenuItemNewB( MENU_SEPARATOR, NULL, NIL, NULL, NIL, NULL ) );

   Check( "GetFirst 1, GetLast 5",                   PopUpGetFirst( popUp ) == 1 && PopUpGetLast( popUp ) == 5 );
   Check( "current 0: GetNext 1, GetPrev 0",         PopUpGetNext( popUp ) == 1 && PopUpGetPrev( popUp ) == 0 );
   Check( "GetNext z 1: pomija separator i wyłączoną", PopUpSelect( popUp, 1 ) && PopUpGetNext( popUp ) == 4 && PopUpGetCurrent( popUp ) == 1 );
   Check( "GetPrev z 4: pomija wyłączoną i separator", PopUpSelect( popUp, 4 ) && PopUpGetPrev( popUp ) == 1 );
   Check( "GetNext z ostatniej: 0",                  PopUpSelect( popUp, 5 ) && PopUpGetNext( popUp ) == 0 );
   Check( "GetPrev z pierwszej: 0",                  PopUpSelect( popUp, 1 ) && PopUpGetPrev( popUp ) == 0 );
   Check( "Select separatora: F, bez zmian",         !PopUpSelect( popUp, 2 ) && PopUpGetCurrent( popUp ) == 1 );
   Check( "Select wyłączonej: F",                    !PopUpSelect( popUp, 3 ) && PopUpGetCurrent( popUp ) == 1 );
   Check( "Select 6 i -1: F",                        !PopUpSelect( popUp, 6 ) && !PopUpSelect( popUp, -1 ) && PopUpGetCurrent( popUp ) == 1 );
   Check( "Select 0: brak wyboru",                   PopUpSelect( popUp, 0 ) && PopUpGetCurrent( popUp ) == 0 );
   Check( "bez wybieralnych: GetFirst i GetLast 0",  PopUpGetFirst( empty ) == 0 && PopUpGetLast( empty ) == 0 && PopUpGetNext( empty ) == 0 );

   Check( "GetAccel 'n' i 'N'",                      PopUpGetAccel( popUp, 'n' ) == 1 && PopUpGetAccel( popUp, 'N' ) == 1 );
   Check( "GetAccel wyłączonej: 3",                  PopUpGetAccel( popUp, 'o' ) == 3 );
   Check( "GetAccel 'ł' i 'Ł'",                      PopUpGetAccel( popUp, KEY_UNICODE( 0x0142 ) ) == 4 && PopUpGetAccel( popUp, KEY_UNICODE( 0x0141 ) ) == 4 );
   Check( "GetAccel bez akceleratora: 0",            PopUpGetAccel( popUp, 'x' ) == 0 );
   Check( "GetShortct Ctrl+N i F2",                  PopUpGetShortct( popUp, K_CTRL_N ) == 1 && PopUpGetShortct( popUp, K_F2 ) == 5 );
   Check( "GetShortct 0 i bez skrótu: 0",            PopUpGetShortct( popUp, 0 ) == 0 && PopUpGetShortct( popUp, 'z' ) == 0 );

   PopUpOpen( popUp );
   PopUpSelect( popUp, 4 );
   Check( "Display z wybraną pozycją",               PopUpDisplay( popUp ) && PopUpGetCurrent( popUp ) == 4 );
   PopUpClose( popUp, NIL );

   PopUpFree( empty );
   PopUpFree( popUp );
}

int main( void )
{
   char text[ 64 ];

   SetColor( "W/N,N/W,N/N,N/N,N/W" );
   Scroll( NIL, NIL, NIL, NIL, 0, 0 );
   TestNew();
   TestItems();
   TestOpen();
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
