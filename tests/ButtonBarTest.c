/*
 * Copyright (c) 2024-2026 xDev-Language
 *
 * Library...: xDev-WTUI
 * File......: ButtonBarTest.c
 *
 */

// The checks of ButtonBar: the new bar and its colors, the items (a submenu refused), the layout
// on the row MaxRow() for 1, 3 and 10 buttons, the drawing (the key labels, the captions without
// '&', cut and filled, the colors, a disabled button, a separator, an empty bar), and
// ButtonBarApplyKey(): a move of the mouse, a click, a click that ends on another button, the
// shortcut keys, K_RESIZE. The screen row is read with SaveScreen(), 12 bytes a cell: the
// character in two bytes, then the color. The mouse position comes from MSetPos(). The results
// are kept and shown at the end.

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
   The screen row MaxRow(): its characters and colors
   --------------------------------------------------------------------------------------------- */

static int rowChar[ 1024 ];
static int rowColor[ 1024 ];

// Read the row MaxRow() into rowChar and rowColor
static void ReadRow( void )
{
   char *screen = SaveScreen( MaxRow(), 0, MaxRow(), MaxCol() );

   for( int col = 0; col <= MaxCol() && col < 1024; ++col )
   {
      const unsigned char *cell = ( const unsigned char * )screen + ( size_t )col * CELL_SIZE;

      rowChar[ col ] = cell[ 0 ] | ( cell[ 1 ] << 8 );
      rowColor[ col ] = cell[ 2 ];
   }

   free( screen );
}

// T: the row from col shows text (ASCII) in color
static int Shows( int col, const char *text, int color )
{
   for( int i = 0; text[ i ]; ++i )
   {
      if( rowChar[ col + i ] != ( unsigned char )text[ i ] || rowColor[ col + i ] != color )
         return 0;
   }

   return 1;
}

// T: the row from col to last is spaces in color
static int Blank( int col, int last, int color )
{
   for( ; col <= last; ++col )
   {
      if( rowChar[ col ] != ' ' || rowColor[ col ] != color )
         return 0;
   }

   return 1;
}

/* ---------------------------------------------------------------------------------------------
   The blocks and the mouse
   --------------------------------------------------------------------------------------------- */

static int runs;
static int lastId;

static void OnRun( MenuItem *item )
{
   ++runs;
   lastId = MenuItemGetId( item );
}

// A block that disables its own button: the bar must not be used after it
static void OnDisable( MenuItem *item )
{
   OnRun( item );
   MenuItemSetEnabled( item, F );
}

// Give a mouse event at row, col to the bar
static xBool Mouse( ButtonBar *buttonBar, int key, int row, int col, int *id )
{
   MSetPos( row, col );

   return ButtonBarApplyKey( buttonBar, key, id );
}

// The first column of the button at position, from 1, when count buttons share the screen width
static int Start( int count, int position )
{
   int total = MaxCol() + 1;
   int extra = total % count;

   return ( position - 1 ) * ( total / count ) + IIF( position - 1 < extra, position - 1, extra );
}

// A bar of count plain buttons with ids 1 to count
static ButtonBar *Plain( int count )
{
   ButtonBar *buttonBar = ButtonBarNew( NULL );
   char       caption[ 16 ];

   for( int i = 1; i <= count; ++i )
   {
      snprintf( caption, sizeof( caption ), "B%d", i );
      ButtonBarAddItem( buttonBar, MenuItemNewB( caption, OnRun, NIL, NULL, i, NULL ) );
   }

   return buttonBar;
}

/* ---------------------------------------------------------------------------------------------
   The checks
   --------------------------------------------------------------------------------------------- */

static void TestNew( void )
{
   int                     cargo = 0;
   const ButtonBarInstance full = { .colorSpec = "W/B,GR+/B,R/B,R+/B,N+/B", .cargo = &cargo };
   ButtonBar              *buttonBar = ButtonBarNew( NULL );

   Check( "New: obiekt, 0 przycisków, current 0",      buttonBar && ButtonBarGetItemCount( buttonBar ) == 0 && ButtonBarGetCurrent( buttonBar ) == 0 );
   Check( "New: kolory domyślne",                      Same( ButtonBarGetColorSpec( buttonBar ), "N/BG,N/W,W/N,W+/N,N+/BG" ) );
   Check( "SetColorSpec",                              ButtonBarSetColorSpec( buttonBar, "W/B,GR+/B,R/B,R+/B,N+/B" ) && Same( ButtonBarGetColorSpec( buttonBar ), "W/B,GR+/B,R/B,R+/B,N+/B" ) );
   Check( "SetColorSpec NULL: domyślne",               ButtonBarSetColorSpec( buttonBar, NULL ) && Same( ButtonBarGetColorSpec( buttonBar ), "N/BG,N/W,W/N,W+/N,N+/BG" ) );
   Check( "Cargo",                                     ButtonBarGetCargo( buttonBar ) == NULL && ButtonBarSetCargo( buttonBar, &cargo ) && ButtonBarGetCargo( buttonBar ) == &cargo );
   ButtonBarFree( buttonBar );

   buttonBar = ButtonBarNew( &full );
   Check( "instance: colorSpec, cargo",                Same( ButtonBarGetColorSpec( buttonBar ), "W/B,GR+/B,R/B,R+/B,N+/B" ) && ButtonBarGetCargo( buttonBar ) == &cargo );
   ButtonBarFree( buttonBar );

   SetColor( "W/B,GR+/R,,,BG/B" );
   buttonBar = ButtonBarNew( NULL );
   Check( "New z innym SetColor: części 5,2,1,2,4",    Same( ButtonBarGetColorSpec( buttonBar ), "BG/B,GR+/R,W/B,GR+/R,N/N" ) );
   ButtonBarFree( buttonBar );
   SetColor( "W/N,N/W,N/N,N/N,N/W" );

   ButtonBarFree( NULL );
   Check( "NULL: gettery 0/NULL, settery F",           !ButtonBarGetCargo( NULL ) && !ButtonBarGetColorSpec( NULL ) && ButtonBarGetCurrent( NULL ) == 0 && ButtonBarGetItemCount( NULL ) == 0 && !ButtonBarSetCargo( NULL, NULL ) && !ButtonBarSetColorSpec( NULL, NULL ) );
   Check( "NULL: Display F, HitTest, ApplyKey",        !ButtonBarDisplay( NULL ) && ButtonBarHitTest( NULL, MaxRow(), 0 ) == HTNOWHERE && !ButtonBarApplyKey( NULL, K_F1, NULL ) && ButtonBarGetShortct( NULL, K_F1 ) == 0 );
}

static void TestItems( void )
{
   ButtonBar *buttonBar = ButtonBarNew( NULL );
   PopUpMenu *popUp = PopUpNew( NIL, NIL, NIL, NIL, NULL );
   MenuItem  *first = MenuItemNewB( "&Pomoc", OnRun, K_F1, NULL, 1, NULL );
   MenuItem  *sub;

   PopUpAddItem( popUp, MenuItemNewB( "X", OnRun, NIL, NULL, 9, NULL ) );
   sub = MenuItemNewO( "&Plik", popUp, NIL, NULL, 2, NULL );

   Check( "AddItem: T",                                ButtonBarAddItem( buttonBar, first ) && ButtonBarGetItemCount( buttonBar ) == 1 );
   Check( "AddItem NULL: F",                           !ButtonBarAddItem( buttonBar, NULL ) );
   Check( "AddItem z podmenu: F, bez zmian",           !ButtonBarAddItem( buttonBar, sub ) && ButtonBarGetItemCount( buttonBar ) == 1 );
   MenuItemFree( sub );
   for( int i = 2; i <= 12; ++i )
      ButtonBarAddItem( buttonBar, MenuItemNewB( "B", OnRun, NIL, NULL, i, NULL ) );

   Check( "AddItem ponad 8: 12 przycisków",            ButtonBarGetItemCount( buttonBar ) == 12 );
   Check( "GetItem 1 i 12",                            ButtonBarGetItem( buttonBar, 1 ) == first && MenuItemGetId( ButtonBarGetItem( buttonBar, 12 ) ) == 12 );
   Check( "GetItem 0 i 13: NULL",                      !ButtonBarGetItem( buttonBar, 0 ) && !ButtonBarGetItem( buttonBar, 13 ) );
   ButtonBarFree( buttonBar );
}

static void TestLayout( void )
{
   ButtonBar *buttonBar = ButtonBarNew( NULL );
   int        row = MaxRow();
   int        ok;

   Check( "pusty pasek: HitTest HTNOWHERE",            ButtonBarHitTest( buttonBar, row, 0 ) == HTNOWHERE );
   ButtonBarFree( buttonBar );

   buttonBar = Plain( 1 );
   Check( "1 przycisk: od 0 do MaxCol()",              ButtonBarHitTest( buttonBar, row, 0 ) == 1 && ButtonBarHitTest( buttonBar, row, MaxCol() ) == 1 );
   Check( "1 przycisk: poza wierszem i kolumnami",     ButtonBarHitTest( buttonBar, row - 1, 0 ) == HTNOWHERE && ButtonBarHitTest( buttonBar, row, -1 ) == HTNOWHERE && ButtonBarHitTest( buttonBar, row, MaxCol() + 1 ) == HTNOWHERE );
   ButtonBarFree( buttonBar );

   for( int count = 3; count <= 10; count += 7 )
   {
      char name[ 64 ];

      buttonBar = Plain( count );
      ok = ButtonBarHitTest( buttonBar, row, MaxCol() ) == count;
      for( int position = 1; position <= count; ++position )
      {
         ok = ok && ButtonBarHitTest( buttonBar, row, Start( count, position ) ) == position;
         if( position > 1 )
            ok = ok && ButtonBarHitTest( buttonBar, row, Start( count, position ) - 1 ) == position - 1;
      }

      snprintf( name, sizeof( name ), "%d przycisków: granice, ostatni do MaxCol()", count );
      Check( name, ok );

      ok = 1;
      for( int position = 2; position <= count; ++position )
      {
         int width = Start( count, position ) - Start( count, position - 1 );
         int next = position < count ? Start( count, position + 1 ) - Start( count, position ) : MaxCol() + 1 - Start( count, position );

         ok = ok && width >= next && width - next <= 1;
      }

      snprintf( name, sizeof( name ), "%d przycisków: szerokości równe, reszta z przodu", count );
      Check( name, ok );
      ButtonBarFree( buttonBar );
   }
}

static void TestDisplay( void )
{
   ButtonBar *buttonBar = ButtonBarNew( NULL );
   MenuItem  *item;
   int        s;

   Check( "pusty pasek: Display T",                    ButtonBarDisplay( buttonBar ) );
   ReadRow();
   Check( "pusty pasek: wiersz spacji N/BG",           Blank( 0, MaxCol(), 0x30 ) );

   ButtonBarAddItem( buttonBar, MenuItemNewB( "&Pomoc", OnRun, K_F1, NULL, 1, NULL ) );
   ButtonBarAddItem( buttonBar, MenuItemNewB( "Faktura", OnRun, K_F5, NULL, 5, NULL ) );
   ButtonBarAddItem( buttonBar, MenuItemNewB( "Nowy", OnRun, K_CTRL_N, NULL, 14, NULL ) );
   ButtonBarAddItem( buttonBar, MenuItemNewB( "Info", OnRun, NIL, NULL, 20, NULL ) );
   item = MenuItemNewB( "Exit", OnRun, K_F10, NULL, 10, NULL );
   MenuItemSetEnabled( item, F );
   ButtonBarAddItem( buttonBar, item );
   ButtonBarAddItem( buttonBar, MenuItemNewB( MENU_SEPARATOR, NULL, NIL, NULL, NIL, NULL ) );
   ButtonBarAddItem( buttonBar, MenuItemNewB( "F12", OnRun, K_F12, NULL, 12, NULL ) );
   ButtonBarDisplay( buttonBar );
   ReadRow();

   Check( "F1 W/N, potem Pomoc N/BG bez &",            Shows( 0, "F1", 0x07 ) && Shows( 2, "Pomoc", 0x30 ) );
   Check( "Pomoc dopełniona spacjami do przycisku 2",  Blank( 7, Start( 7, 2 ) - 1, 0x30 ) );
   Check( "F5 i Faktura",                              Shows( Start( 7, 2 ), "F5", 0x07 ) && Shows( Start( 7, 2 ) + 2, "Faktura", 0x30 ) );
   Check( "^N i Nowy",                                 Shows( Start( 7, 3 ), "^N", 0x07 ) && Shows( Start( 7, 3 ) + 2, "Nowy", 0x30 ) );
   Check( "bez skrótu: bez etykiety",                  Shows( Start( 7, 4 ), "Info", 0x30 ) );
   Check( "wyłączony: F10 i Exit N+/BG",               Shows( Start( 7, 5 ), "F10", 0x38 ) && Shows( Start( 7, 5 ) + 3, "Exit", 0x38 ) );
   Check( "separator: puste miejsce N/BG",             Blank( Start( 7, 6 ), Start( 7, 7 ) - 1, 0x30 ) );
   Check( "F12 do końca wiersza",                      Shows( Start( 7, 7 ), "F12", 0x07 ) && Shows( Start( 7, 7 ) + 3, "F12", 0x30 ) && rowColor[ MaxCol() ] == 0x30 );
   ButtonBarFree( buttonBar );

   buttonBar = ButtonBarNew( NULL );
   for( int i = 1; i <= 10; ++i )
      ButtonBarAddItem( buttonBar, MenuItemNewB( "Bardzo długi opis przycisku", OnRun, IIF( i == 1, K_F1, -( i - 1 ) ), NULL, i, NULL ) );

   ButtonBarDisplay( buttonBar );
   ReadRow();
   s = Start( 10, 2 );
   Check( "10 przycisków: tekst przycięty do pola",    rowChar[ s - 1 ] != ' ' && Shows( s, "F2", 0x07 ) && Shows( s + 2, "Ba", 0x30 ) );
   Check( "10 przycisków: UTF-8 ł w polu",             Start( 10, 2 ) - Start( 10, 1 ) < 11 || rowChar[ 2 + 8 ] == 0x0142 );
   ButtonBarFree( buttonBar );
}

static void TestApplyKey( void )
{
   ButtonBar *buttonBar = ButtonBarNew( NULL );
   MenuItem  *item;
   int        row = MaxRow();
   int        id;

   ButtonBarAddItem( buttonBar, MenuItemNewB( "&Pomoc", OnRun, K_F1, NULL, 1, NULL ) );
   ButtonBarAddItem( buttonBar, MenuItemNewB( "Faktura", OnRun, K_F5, NULL, 5, NULL ) );
   item = MenuItemNewB( "Exit", OnRun, K_F10, NULL, 10, NULL );
   MenuItemSetEnabled( item, F );
   ButtonBarAddItem( buttonBar, item );
   ButtonBarAddItem( buttonBar, MenuItemNewB( "Off", OnDisable, K_F9, NULL, 9, NULL ) );
   ButtonBarDisplay( buttonBar );
   runs = 0;

   Check( "ruch nad Faktura: T, current 2",            Mouse( buttonBar, K_MOUSEMOVE, row, Start( 4, 2 ) + 1, &id ) && ButtonBarGetCurrent( buttonBar ) == 2 && id == 0 );
   ReadRow();
   Check( "ruch nad Faktura: kolory 4 i 2",            Shows( Start( 4, 2 ), "F5", 0x0F ) && Shows( Start( 4, 2 ) + 2, "Faktura", 0x70 ) );
   Check( "ruch nad Faktura: Pomoc zwykła",            Shows( 0, "F1", 0x07 ) && Shows( 2, "Pomoc", 0x30 ) );
   Check( "ruch nad wyłączonym: T, current 0",         Mouse( buttonBar, K_MOUSEMOVE, row, Start( 4, 3 ), &id ) && ButtonBarGetCurrent( buttonBar ) == 0 );
   Check( "ruch poza paskiem: F, current 0",           !Mouse( buttonBar, K_MOUSEMOVE, row - 1, 0, &id ) && ButtonBarGetCurrent( buttonBar ) == 0 );
   ReadRow();
   Check( "po zejściu: Faktura zwykła",                Shows( Start( 4, 2 ) + 2, "Faktura", 0x30 ) );

   Check( "klik Pomoc w dół: T, nic nie wykonane",     Mouse( buttonBar, K_LBUTTONDOWN, row, 1, &id ) && runs == 0 && ButtonBarGetCurrent( buttonBar ) == 1 );
   Check( "klik Pomoc w górę: T, id 1",                Mouse( buttonBar, K_LBUTTONUP, row, 1, &id ) && runs == 1 && lastId == 1 && id == 1 );
   Check( "w dół na Pomoc, w górę na Faktura: nic",    Mouse( buttonBar, K_LBUTTONDOWN, row, 1, &id ) && Mouse( buttonBar, K_LBUTTONUP, row, Start( 4, 2 ), &id ) && runs == 1 && id == 0 );
   Check( "samo w górę na Faktura: nic",               Mouse( buttonBar, K_LBUTTONUP, row, Start( 4, 2 ), &id ) && runs == 1 && id == 0 );
   Check( "klik wyłączonego Exit: nic",                Mouse( buttonBar, K_LBUTTONDOWN, row, Start( 4, 3 ), &id ) && Mouse( buttonBar, K_LBUTTONUP, row, Start( 4, 3 ), &id ) && runs == 1 && id == 0 );
   Check( "w dół poza paskiem: F",                     !Mouse( buttonBar, K_LBUTTONDOWN, 0, 0, &id ) && !Mouse( buttonBar, K_LBUTTONUP, 0, 0, &id ) && runs == 1 );
   Check( "dwuklik jak w dół: id 5",                   Mouse( buttonBar, K_LDBLCLK, row, Start( 4, 2 ), &id ) && Mouse( buttonBar, K_LBUTTONUP, row, Start( 4, 2 ), &id ) && id == 5 && runs == 2 );

   Check( "F5: T, id 5",                               ButtonBarApplyKey( buttonBar, K_F5, &id ) && id == 5 && runs == 3 );
   Check( "F10 wyłączony: F, nic",                     !ButtonBarApplyKey( buttonBar, K_F10, &id ) && id == 0 && runs == 3 );
   Check( "inny klawisz: F, id 0",                     !ButtonBarApplyKey( buttonBar, 'a', &id ) && id == 0 );
   Check( "id NULL: F1 działa",                        ButtonBarApplyKey( buttonBar, K_F1, NULL ) && runs == 4 );
   Check( "GetShortct: F5 2, F10 0, 0 0",              ButtonBarGetShortct( buttonBar, K_F5 ) == 2 && ButtonBarGetShortct( buttonBar, K_F10 ) == 0 && ButtonBarGetShortct( buttonBar, 0 ) == 0 );
   Check( "blok wyłącza swój przycisk: id 9",          ButtonBarApplyKey( buttonBar, K_F9, &id ) && id == 9 && !MenuItemGetEnabled( ButtonBarGetItem( buttonBar, 4 ) ) );
   Check( "potem F9: F",                               !ButtonBarApplyKey( buttonBar, K_F9, &id ) && runs == 5 );

   MSetPos( row, Start( 4, 2 ) );
   Check( "K_RESIZE: F, current pod myszą",            !ButtonBarApplyKey( buttonBar, K_RESIZE, &id ) && ButtonBarGetCurrent( buttonBar ) == 2 );
   ReadRow();
   Check( "K_RESIZE: pasek narysowany",                Shows( 0, "F1", 0x07 ) && Shows( Start( 4, 2 ) + 2, "Faktura", 0x70 ) );
   ButtonBarFree( buttonBar );
}

int main( void )
{
   char text[ 64 ];

   SetColor( "W/N,N/W,N/N,N/N,N/W" );
   Scroll( NIL, NIL, NIL, NIL, 0, 0 );
   TestNew();
   TestItems();
   TestLayout();
   TestDisplay();
   TestApplyKey();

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
