/*
 * Copyright (c) 2024-2026 xDev-Language
 *
 * Library...: xDev-WTUI
 * File......: SidebarTest.c
 *
 */

// The checks of Sidebar: the new sidebar and its colors, the title, the items and the groups,
// the drawing (the title, the line, the items three rows each, a group with its arrow, the items
// of an open group, a disabled item, a separator, UTF-8), HitTest, and SidebarApplyKey(): a move
// of the mouse, a click that opens a group and chooses an item, the held down color, a double
// click, the keys Up, Down, Home, End, Enter, the scrolling with the keys and the wheel, K_RESIZE.
// The screen rows are read with SaveScreen(), 12 bytes a cell: the character in two bytes, then
// the color. The mouse position comes from MSetPos(). The results are kept and shown at the end.

#include "xdev-wtui.h"
#include "xdev-wtui-classes.h"
#include "xdev-wtui-inkey.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PAGE_LINES  20
#define MAX_RESULTS 128
#define CELL_SIZE   12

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

// T: the row read from col shows text (ASCII) in color
static int Shows( int col, const char *text, int color )
{
   for( int i = 0; text[ i ]; ++i )
   {
      if( rowChar[ col + i ] != ( unsigned char )text[ i ] || rowColor[ col + i ] != color )
         return 0;
   }

   return 1;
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

/* ---------------------------------------------------------------------------------------------
   The blocks, the mouse and the sidebars of the checks
   --------------------------------------------------------------------------------------------- */

static int runs;
static int lastId;

static void OnRun( MenuItem *item )
{
   ++runs;
   lastId = MenuItemGetId( item );
}

// Give a mouse event at row, col to the sidebar
static xBool Mouse( Sidebar *sidebar, int key, int row, int col, int *id )
{
   MSetPos( row, col );

   return SidebarApplyKey( sidebar, key, id );
}

// The middle row of the line, from 1, of a sidebar at row 0 with no scrolling
static int Middle( int line )
{
   return 4 + ( line - 1 ) * 3 + 1;
}

// The sidebar of sidebar.prg at row 0, col 0, 23 columns: START, LISTA SPRZEDAŻY, the group
// EWIDENCJE with two items, Archiwum disabled, a separator, BAZA KONTRAHENTÓW
static Sidebar *Sample( void )
{
   Sidebar   *sidebar = SidebarNew( 0, 0, NIL, "NIP:", NULL );
   PopUpMenu *popUp = PopUpNew( NIL, NIL, NIL, NIL, NULL );
   MenuItem  *item;

   PopUpAddItem( popUp, MenuItemNewB( "Środki trwałe", OnRun, NIL, NULL, 31, NULL ) );
   PopUpAddItem( popUp, MenuItemNewB( "Wyposażenie", OnRun, NIL, NULL, 32, NULL ) );

   SidebarAddItem( sidebar, MenuItemNewB( "START", OnRun, NIL, NULL, 1, NULL ) );
   SidebarAddItem( sidebar, MenuItemNewB( "LISTA SPRZEDAŻY", OnRun, NIL, NULL, 2, NULL ) );
   SidebarAddItem( sidebar, MenuItemNewO( "&EWIDENCJE", popUp, NIL, NULL, 3, NULL ) );
   item = MenuItemNewB( "Archiwum", OnRun, NIL, NULL, 4, NULL );
   MenuItemSetEnabled( item, F );
   SidebarAddItem( sidebar, item );
   SidebarAddItem( sidebar, MenuItemNewB( MENU_SEPARATOR, NULL, NIL, NULL, NIL, NULL ) );
   SidebarAddItem( sidebar, MenuItemNewB( "BAZA KONTRAHENTÓW", OnRun, NIL, NULL, 6, NULL ) );

   return sidebar;
}

/* ---------------------------------------------------------------------------------------------
   The checks
   --------------------------------------------------------------------------------------------- */

static void TestNew( void )
{
   int                   cargo = 0;
   const SidebarInstance full = { .colorSpec = "W/R,N/W,W+/R,GR+/R,N+/R", .cargo = &cargo };
   Sidebar              *sidebar = SidebarNew( 0, 0, NIL, "NIP:", NULL );

   Check( "ekran co najmniej 24 wiersze",               MaxRow() >= 23 );
   Check( "New: obiekt, 0 pozycji, Active i Current 0", sidebar && SidebarGetItemCount( sidebar ) == 0 && SidebarGetActive( sidebar ) == 0 && SidebarGetCurrent( sidebar ) == 0 );
   Check( "New: tytuł",                                 Same( SidebarGetTitle( sidebar ), "NIP:" ) );
   Check( "New: kolory domyślne",                       Same( SidebarGetColorSpec( sidebar ), "W+/B,N/BG,B/W,W+/B,N+/B" ) );
   Check( "SetColorSpec",                               SidebarSetColorSpec( sidebar, "W/R,N/W,W+/R,GR+/R,N+/R" ) && Same( SidebarGetColorSpec( sidebar ), "W/R,N/W,W+/R,GR+/R,N+/R" ) );
   Check( "SetColorSpec NULL: domyślne",                SidebarSetColorSpec( sidebar, NULL ) && Same( SidebarGetColorSpec( sidebar ), "W+/B,N/BG,B/W,W+/B,N+/B" ) );
   Check( "SetTitle i SetTitle NULL",                   SidebarSetTitle( sidebar, "Firma" ) && Same( SidebarGetTitle( sidebar ), "Firma" ) && SidebarSetTitle( sidebar, NULL ) && Same( SidebarGetTitle( sidebar ), "" ) );
   Check( "Cargo",                                      SidebarGetCargo( sidebar ) == NULL && SidebarSetCargo( sidebar, &cargo ) && SidebarGetCargo( sidebar ) == &cargo );
   SidebarFree( sidebar );

   sidebar = SidebarNew( 0, 0, NIL, "NIP:", &full );
   Check( "instance: colorSpec, cargo",                 Same( SidebarGetColorSpec( sidebar ), "W/R,N/W,W+/R,GR+/R,N+/R" ) && SidebarGetCargo( sidebar ) == &cargo );
   SidebarFree( sidebar );

   Check( "New z row NIL, col NIL, width 0: NULL",      !SidebarNew( NIL, 0, 10, "", NULL ) && !SidebarNew( 0, NIL, 10, "", NULL ) && !SidebarNew( 0, 0, 0, "", NULL ) );
   sidebar = SidebarNew( 0, 0, 10, NULL, NULL );
   Check( "New z title NULL: pusty",                    Same( SidebarGetTitle( sidebar ), "" ) );
   SidebarFree( sidebar );

   SetColor( "W/B,GR+/R,,,BG/B" );
   sidebar = SidebarNew( 0, 0, NIL, NULL, NULL );
   Check( "New z innym SetColor: części 5,2,1,5,4",     Same( SidebarGetColorSpec( sidebar ), "BG/B,GR+/R,W/B,BG/B,N/N" ) );
   SidebarFree( sidebar );
   SetColor( "W/N,N/W,N/N,N/N,N/W" );

   SidebarFree( NULL );
   Check( "NULL: gettery 0/NULL, settery F",            SidebarGetActive( NULL ) == 0 && !SidebarGetCargo( NULL ) && !SidebarGetColorSpec( NULL ) && SidebarGetCurrent( NULL ) == 0 && !SidebarGetTitle( NULL ) && SidebarGetItemCount( NULL ) == 0 && !SidebarSetCargo( NULL, NULL ) && !SidebarSetColorSpec( NULL, NULL ) && !SidebarSetTitle( NULL, NULL ) );
   Check( "NULL: AddItem, Display, HitTest, ApplyKey",  !SidebarAddItem( NULL, NULL ) && !SidebarDisplay( NULL ) && SidebarHitTest( NULL, 5, 0 ) == HTNOWHERE && !SidebarApplyKey( NULL, K_ENTER, NULL ) );
}

static void TestItems( void )
{
   Sidebar  *sidebar = Sample();
   MenuItem *first = SidebarGetItem( sidebar, 1 );

   Check( "AddItem: 6 pozycji, grupa się liczy raz",    SidebarGetItemCount( sidebar ) == 6 );
   Check( "AddItem NULL: F",                            !SidebarAddItem( sidebar, NULL ) && SidebarGetItemCount( sidebar ) == 6 );
   Check( "GetItem 1 i 3 (grupa z podmenu)",            first && MenuItemGetId( first ) == 1 && MenuItemIsPopUp( SidebarGetItem( sidebar, 3 ) ) );
   Check( "GetItem 0 i 7: NULL",                        !SidebarGetItem( sidebar, 0 ) && !SidebarGetItem( sidebar, 7 ) );
   for( int i = 7; i <= 20; ++i )
      SidebarAddItem( sidebar, MenuItemNewB( "X", OnRun, NIL, NULL, i, NULL ) );

   Check( "AddItem ponad 8: 20 pozycji",                SidebarGetItemCount( sidebar ) == 20 && MenuItemGetId( SidebarGetItem( sidebar, 20 ) ) == 20 );
   SidebarFree( sidebar );
}

static void TestDisplay( void )
{
   Sidebar *sidebar = Sample();

   Scroll( NIL, NIL, NIL, NIL, 0, 0 );
   Check( "Display: T",                                 SidebarDisplay( sidebar ) );
   ReadRow( 0 );
   Check( "wiersz 0: pusty W+/B na 23 kolumny",         Fill( 0, 22, ' ', 0x1F ) && rowColor[ 23 ] == 0x07 );
   ReadRow( 1 );
   Check( "tytuł NIP: od kolumny 2",                    Fill( 0, 1, ' ', 0x1F ) && Shows( 2, "NIP:", 0x1F ) && Fill( 6, 22, ' ', 0x1F ) );
   ReadRow( 3 );
   Check( "linia pod tytułem na całą szerokość",        Fill( 0, 22, 0x2500, 0x1F ) && rowChar[ 23 ] == ' ' );
   ReadRow( 4 );
   Check( "START: górny wiersz pusty",                  Fill( 0, 22, ' ', 0x1F ) );
   ReadRow( Middle( 1 ) );
   Check( "START od kolumny 2",                         Fill( 0, 1, ' ', 0x1F ) && Shows( 2, "START", 0x1F ) && Fill( 7, 22, ' ', 0x1F ) );
   ReadRow( Middle( 2 ) );
   Check( "LISTA SPRZEDAŻY z Ż (UTF-8)",                Shows( 2, "LISTA SPRZEDA", 0x1F ) && rowChar[ 15 ] == 0x017B && rowChar[ 16 ] == 'Y' );
   ReadRow( Middle( 3 ) );
   Check( "grupa: EWIDENCJE bez & i ▾ zamknięta",       Shows( 2, "EWIDENCJE", 0x1F ) && rowChar[ 20 ] == 0x25BE && rowChar[ 21 ] == ' ' );
   ReadRow( Middle( 4 ) );
   Check( "wyłączona: Archiwum N+/B",                   Shows( 2, "Archiwum", 0x18 ) && Fill( 0, 1, ' ', 0x18 ) );
   ReadRow( Middle( 5 ) );
   Check( "separator: linia W+/B",                      Fill( 0, 22, 0x2500, 0x1F ) );
   ReadRow( Middle( 6 ) );
   Check( "BAZA KONTRAHENTÓW z Ó",                      Shows( 2, "BAZA KONTRAHENT", 0x1F ) && rowChar[ 17 ] == 0x00D3 );
   ReadRow( MaxRow() );
   Check( "pod listą pusto do MaxRow()",                MaxRow() < Middle( 6 ) + 2 || Fill( 0, 22, ' ', 0x1F ) );

   Check( "HitTest: tytuł i linia HTNOWHERE",           SidebarHitTest( sidebar, 0, 0 ) == HTNOWHERE && SidebarHitTest( sidebar, 3, 5 ) == HTNOWHERE );
   Check( "HitTest: linia 1 w wierszach 4..6",          SidebarHitTest( sidebar, 4, 0 ) == 1 && SidebarHitTest( sidebar, 6, 22 ) == 1 && SidebarHitTest( sidebar, 7, 0 ) == 2 );
   Check( "HitTest: poza kolumnami HTNOWHERE",          SidebarHitTest( sidebar, 5, 23 ) == HTNOWHERE && SidebarHitTest( sidebar, 5, -1 ) == HTNOWHERE );
   Check( "HitTest: pod ostatnią linią HTNOWHERE",      SidebarHitTest( sidebar, Middle( 6 ) + 1, 0 ) == 6 && SidebarHitTest( sidebar, Middle( 6 ) + 2, 0 ) == HTNOWHERE );
   SidebarFree( sidebar );

   Scroll( NIL, NIL, NIL, NIL, 0, 0 );
   sidebar = SidebarNew( 2, 10, 8, "Bardzo długi tytuł", NULL );
   SidebarAddItem( sidebar, MenuItemNewB( "Długa pozycja", OnRun, NIL, NULL, 1, NULL ) );
   SidebarDisplay( sidebar );
   ReadRow( 3 );
   Check( "tytuł przycięty do szerokości",              Shows( 12, "Bardzo", 0x1F ) && rowColor[ 18 ] != 0x1F );
   ReadRow( 2 + 4 + 1 );
   Check( "pozycja przycięta, kolumna 10",              Fill( 10, 11, ' ', 0x1F ) && rowChar[ 12 ] == 'D' && rowChar[ 13 ] == 0x0142 && Shows( 14, "uga", 0x1F ) && rowChar[ 17 ] == ' ' && rowColor[ 18 ] != 0x1F );
   Check( "HitTest z kolumną 10 i wierszem 2",          SidebarHitTest( sidebar, 6, 9 ) == HTNOWHERE && SidebarHitTest( sidebar, 6, 10 ) == 1 && SidebarHitTest( sidebar, 5, 10 ) == HTNOWHERE );
   SidebarFree( sidebar );
}

static void TestMouse( void )
{
   Sidebar *sidebar = Sample();
   int      id;

   Scroll( NIL, NIL, NIL, NIL, 0, 0 );
   SidebarDisplay( sidebar );
   runs = 0;

   Check( "ruch nad START: F, current 1",               !Mouse( sidebar, K_MOUSEMOVE, Middle( 1 ), 3, &id ) && SidebarGetCurrent( sidebar ) == 1 && id == 0 );
   ReadRow( Middle( 1 ) );
   Check( "ruch nad START: kolor N/BG",                 Shows( 2, "START", 0x30 ) && Fill( 0, 1, ' ', 0x30 ) && Fill( 7, 22, ' ', 0x30 ) );
   Check( "ruch nad wyłączoną: current 0",              !Mouse( sidebar, K_MOUSEMOVE, Middle( 4 ), 3, &id ) && SidebarGetCurrent( sidebar ) == 0 );
   Check( "ruch poza paskiem: current 0",               !Mouse( sidebar, K_MOUSEMOVE, Middle( 1 ), 40, &id ) && SidebarGetCurrent( sidebar ) == 0 );
   ReadRow( Middle( 1 ) );
   Check( "po zejściu: START zwykły",                   Shows( 2, "START", 0x1F ) );

   Check( "klik grupy: F, nic nie wykonane",            !Mouse( sidebar, K_LBUTTONDOWN, Middle( 3 ), 3, &id ) && runs == 0 && id == 0 && SidebarGetCurrent( sidebar ) == 3 );
   ReadRow( Middle( 3 ) );
   Check( "grupa otwarta: ▴, kolor wciśnięty B/W",     Shows( 2, "EWIDENCJE", 0x71 ) && rowChar[ 20 ] == 0x25B4 );
   ReadRow( Middle( 4 ) );
   Check( "pozycja grupy: ▸ Środki trwałe od kol. 3",  rowChar[ 3 ] == 0x25B8 && rowChar[ 4 ] == ' ' && rowChar[ 5 ] == 0x015A && Shows( 6, "rodki", 0x1F ) );
   ReadRow( Middle( 6 ) );
   Check( "Archiwum przesunięte na linię 6",            Shows( 2, "Archiwum", 0x18 ) );
   Check( "w górę: F, kolor pod myszą",                 !Mouse( sidebar, K_LBUTTONUP, Middle( 3 ), 3, &id ) );
   ReadRow( Middle( 3 ) );
   Check( "po puszczeniu: EWIDENCJE N/BG",              Shows( 2, "EWIDENCJE", 0x30 ) );
   Check( "dwuklik grupy: zostaje otwarta",             !Mouse( sidebar, K_LDBLCLK, Middle( 3 ), 3, &id ) && SidebarHitTest( sidebar, Middle( 5 ), 3 ) == 5 && Mouse( sidebar, K_LBUTTONUP, Middle( 3 ), 3, &id ) == F );
   ReadRow( Middle( 3 ) );
   Check( "dwuklik grupy: ▴",                           rowChar[ 20 ] == 0x25B4 );

   Check( "klik Wyposażenie: T, id 32, blok",           Mouse( sidebar, K_LBUTTONDOWN, Middle( 5 ), 8, &id ) && id == 32 && runs == 1 && lastId == 32 );
   Check( "Active 4: START, LISTA, Środki, Wyposażenie", SidebarGetActive( sidebar ) == 4 );
   ReadRow( Middle( 5 ) );
   Check( "wciśnięta: kolor B/W",                       rowColor[ 5 ] == 0x71 );
   Mouse( sidebar, K_LBUTTONUP, Middle( 5 ), 8, &id );
   Check( "dwuklik pozycji: wybrana drugi raz",         Mouse( sidebar, K_LDBLCLK, Middle( 5 ), 8, &id ) && id == 32 && runs == 2 );
   Check( "klik wyłączonej: F, nic",                    !Mouse( sidebar, K_LBUTTONDOWN, Middle( 6 ), 3, &id ) && runs == 2 && id == 0 );
   Check( "klik separatora i tytułu: F",                !Mouse( sidebar, K_LBUTTONDOWN, Middle( 7 ), 3, &id ) && !Mouse( sidebar, K_LBUTTONDOWN, 1, 3, &id ) && runs == 2 );
   Check( "End i Enter na BAZA: Active 7",              !SidebarApplyKey( sidebar, K_END, &id ) && SidebarApplyKey( sidebar, K_ENTER, &id ) && id == 6 && SidebarGetActive( sidebar ) == 7 );
   Check( "Home: lista od początku",                    !SidebarApplyKey( sidebar, K_HOME, &id ) && SidebarHitTest( sidebar, Middle( 1 ), 0 ) == 1 );

   Check( "klik grupy znowu: zamknięta",                !Mouse( sidebar, K_LBUTTONDOWN, Middle( 3 ), 3, &id ) && SidebarHitTest( sidebar, Middle( 4 ), 3 ) == 4 );
   ReadRow( Middle( 4 ) );
   Check( "po zamknięciu: Archiwum na linii 4",         Shows( 2, "Archiwum", 0x18 ) );
   SidebarFree( sidebar );
}

static void TestKeys( void )
{
   Sidebar *sidebar = Sample();
   int      id;

   SidebarDisplay( sidebar );
   runs = 0;

   Check( "Home: current 1, F",                         !SidebarApplyKey( sidebar, K_HOME, &id ) && SidebarGetCurrent( sidebar ) == 1 && id == 0 );
   ReadRow( Middle( 1 ) );
   Check( "Home: START podświetlony",                   Shows( 2, "START", 0x30 ) );
   SidebarApplyKey( sidebar, K_DOWN, &id );
   SidebarApplyKey( sidebar, K_DOWN, &id );
   Check( "Down, Down: grupa (3)",                      SidebarGetCurrent( sidebar ) == 3 );
   Check( "Down: pomija wyłączoną i separator",         !SidebarApplyKey( sidebar, K_DOWN, &id ) && SidebarGetCurrent( sidebar ) == 6 );
   Check( "Down na końcu: znowu 1",                     !SidebarApplyKey( sidebar, K_DOWN, &id ) && SidebarGetCurrent( sidebar ) == 1 );
   Check( "Up na początku: ostatnia (6)",               !SidebarApplyKey( sidebar, K_UP, &id ) && SidebarGetCurrent( sidebar ) == 6 );
   Check( "End: 6",                                     !SidebarApplyKey( sidebar, K_HOME, &id ) && !SidebarApplyKey( sidebar, K_END, &id ) && SidebarGetCurrent( sidebar ) == 6 );
   Check( "Enter na BAZA: T, id 6, Active 7",           SidebarApplyKey( sidebar, K_ENTER, &id ) && id == 6 && runs == 1 && SidebarGetActive( sidebar ) == 7 );

   SidebarApplyKey( sidebar, K_UP, &id );
   Check( "Enter na grupie: F, otwarta",                SidebarGetCurrent( sidebar ) == 3 && !SidebarApplyKey( sidebar, K_ENTER, &id ) && id == 0 && SidebarHitTest( sidebar, Middle( 5 ), 0 ) == 5 );
   Check( "Down do pozycji grupy, Enter: id 31",        !SidebarApplyKey( sidebar, K_DOWN, &id ) && SidebarApplyKey( sidebar, K_ENTER, &id ) && id == 31 && SidebarGetActive( sidebar ) == 3 );
   Check( "inny klawisz: F, id 0",                      !SidebarApplyKey( sidebar, 'a', &id ) && id == 0 && SidebarGetCurrent( sidebar ) == 4 );
   Check( "K_RESIZE: F, current zostaje",               !SidebarApplyKey( sidebar, K_RESIZE, &id ) && SidebarGetCurrent( sidebar ) == 4 );
   ReadRow( Middle( 4 ) );
   Check( "K_RESIZE: pasek narysowany",                 rowChar[ 3 ] == 0x25B8 && rowColor[ 3 ] == 0x30 );
   Check( "id NULL: Enter działa",                      SidebarApplyKey( sidebar, K_ENTER, NULL ) && runs == 3 );
   SidebarFree( sidebar );
}

static void TestScroll( void )
{
   int      top = MaxRow() - 9;
   Sidebar *sidebar = SidebarNew( top, 0, 20, "Lista", NULL );
   char     caption[ 16 ];
   int      id;

   for( int i = 1; i <= 5; ++i )
   {
      snprintf( caption, sizeof( caption ), "Pozycja %d", i );
      SidebarAddItem( sidebar, MenuItemNewB( caption, OnRun, NIL, NULL, i, NULL ) );
   }

   Scroll( NIL, NIL, NIL, NIL, 0, 0 );
   SidebarDisplay( sidebar );
   Check( "2 linie widoczne: 1 i 2",                    SidebarHitTest( sidebar, top + 4, 0 ) == 1 && SidebarHitTest( sidebar, top + 7, 0 ) == 2 && SidebarHitTest( sidebar, top + 10, 0 ) == HTNOWHERE );
   SidebarApplyKey( sidebar, K_END, &id );
   ReadRow( top + 8 );
   Check( "End: lista przewinięta, 5 na dole",          SidebarHitTest( sidebar, top + 4, 0 ) == 4 && Shows( 2, "Pozycja 5", 0x30 ) );
   SidebarApplyKey( sidebar, K_HOME, &id );
   Check( "Home: znowu od 1",                           SidebarHitTest( sidebar, top + 4, 0 ) == 1 );
   SidebarApplyKey( sidebar, K_DOWN, &id );
   SidebarApplyKey( sidebar, K_DOWN, &id );
   Check( "Down, Down: 3 na dole",                      SidebarGetCurrent( sidebar ) == 3 && SidebarHitTest( sidebar, top + 4, 0 ) == 2 );

   Check( "kółko w tył nad liniami: o jedną",           !Mouse( sidebar, K_MWBACKWARD, top + 5, 2, &id ) && SidebarHitTest( sidebar, top + 4, 0 ) == 3 );
   Check( "kółko: current pod myszą",                   SidebarGetCurrent( sidebar ) == 3 );
   for( int i = 0; i < 5; ++i )
      Mouse( sidebar, K_MWBACKWARD, top + 5, 2, &id );

   Check( "kółko w tył do końca: 4 i 5",                SidebarHitTest( sidebar, top + 4, 0 ) == 4 && SidebarHitTest( sidebar, top + 7, 0 ) == 5 );
   Check( "kółko w przód: o jedną",                     !Mouse( sidebar, K_MWFORWARD, top + 5, 2, &id ) && SidebarHitTest( sidebar, top + 4, 0 ) == 3 );
   Check( "kółko poza liniami: nic",                    !Mouse( sidebar, K_MWFORWARD, top + 1, 2, &id ) && SidebarHitTest( sidebar, top + 4, 0 ) == 3 );
   for( int i = 0; i < 5; ++i )
      Mouse( sidebar, K_MWFORWARD, top + 5, 2, &id );

   ReadRow( top + 5 );
   Check( "kółko w przód do początku: Pozycja 1",       SidebarHitTest( sidebar, top + 4, 0 ) == 1 && Shows( 2, "Pozycja 1", 0x30 ) );
   SidebarFree( sidebar );
}

int main( void )
{
   char text[ 64 ];

   SetColor( "W/N,N/W,N/N,N/N,N/W" );
   Scroll( NIL, NIL, NIL, NIL, 0, 0 );
   TestNew();
   TestItems();
   TestDisplay();
   TestMouse();
   TestKeys();
   TestScroll();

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
