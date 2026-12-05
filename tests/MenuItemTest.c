/*
 * Copyright (c) 2024-2026 xDev-Language
 *
 * Library...: xDev-WTUI
 * File......: MenuItemTest.c
 *
 */

// The checks of MenuItem: both constructors, a separator, the cases that give NULL, the instance
// variables, SetBlock and SetPopUp with the submenu owned by the item, a caption that makes a
// separator, and IsPopUp. The results are shown at the end.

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

/* ---------------------------------------------------------------------------------------------
   The blocks: they are only compared, never called here
   --------------------------------------------------------------------------------------------- */

static void OnOpen( MenuItem *item )
{
   ( void )item;
}

static void OnClose( MenuItem *item )
{
   ( void )item;
}

/* ---------------------------------------------------------------------------------------------
   The checks
   --------------------------------------------------------------------------------------------- */

static void TestNew( void )
{
   int                    cargo = 7;
   const MenuItemInstance full = { .checked = T, .style = "*>", .cargo = &cargo };
   const MenuItemInstance badStyle = { .style = "√" };
   MenuItem              *item;
   PopUpMenu             *popUp;

   Check( "NewB z caption NULL: NULL",               !MenuItemNewB( NULL, OnOpen, NIL, NULL, NIL, NULL ) );
   Check( "NewB bez bloku: NULL",                    !MenuItemNewB( "&Otwórz", NULL, NIL, NULL, NIL, NULL ) );
   Check( "NewO bez podmenu: NULL",                  !MenuItemNewO( "&Plik", NULL, NIL, NULL, NIL, NULL ) );

   item = MenuItemNewB( "&Otwórz", OnOpen, K_F2, "Otwiera plik", 5, NULL );
   Check( "NewB: caption, block",                    Same( MenuItemGetCaption( item ), "&Otwórz" ) && MenuItemGetBlock( item ) == OnOpen );
   Check( "NewB: shortcut, message, id",             MenuItemGetShortcut( item ) == K_F2 && Same( MenuItemGetMessage( item ), "Otwiera plik" ) && MenuItemGetId( item ) == 5 );
   Check( "NewB: enabled T, checked F",              MenuItemGetEnabled( item ) && !MenuItemGetChecked( item ) );
   Check( "NewB: style \"√►\", cargo NULL",          Same( MenuItemGetStyle( item ), "√►" ) && MenuItemGetCargo( item ) == NULL );
   Check( "NewB: bez podmenu, IsPopUp F",            MenuItemGetPopUp( item ) == NULL && !MenuItemIsPopUp( item ) );
   MenuItemFree( item );

   item = MenuItemNewB( "Zamknij", OnClose, NIL, NULL, NIL, NULL );
   Check( "NewB z NIL i NULL: 0, \"\", 0",           MenuItemGetShortcut( item ) == 0 && Same( MenuItemGetMessage( item ), "" ) && MenuItemGetId( item ) == 0 );
   MenuItemFree( item );

   item = MenuItemNewB( MENU_SEPARATOR, NULL, NIL, NULL, NIL, NULL );
   Check( "separator bez bloku",                     item && Same( MenuItemGetCaption( item ), MENU_SEPARATOR ) );
   Check( "separator: enabled F",                    !MenuItemGetEnabled( item ) );
   MenuItemFree( item );

   item = MenuItemNewB( MENU_SEPARATOR, OnOpen, NIL, NULL, NIL, NULL );
   Check( "separator: blok pominięty",               item && MenuItemGetBlock( item ) == NULL && !MenuItemGetEnabled( item ) );
   MenuItemFree( item );

   item = MenuItemNewO( MENU_SEPARATOR, NULL, NIL, NULL, NIL, NULL );
   Check( "NewO separator bez podmenu",              item && !MenuItemIsPopUp( item ) && !MenuItemGetEnabled( item ) );
   MenuItemFree( item );

   popUp = PopUpNew( NIL, NIL, NIL, NIL, NULL );
   Check( "NewO separator z podmenu == NULL",        MenuItemNewO( MENU_SEPARATOR, popUp, NIL, NULL, NIL, NULL ) == NULL );
   item = MenuItemNewO( "&Edycja", popUp, NIL, "Menu edycji", 3, NULL );
   Check( "NewO: podmenu, IsPopUp T",                MenuItemGetPopUp( item ) == popUp && MenuItemIsPopUp( item ) );
   Check( "NewO: block NULL, enabled T",             MenuItemGetBlock( item ) == NULL && MenuItemGetEnabled( item ) );
   Check( "NewO: message, id",                       Same( MenuItemGetMessage( item ), "Menu edycji" ) && MenuItemGetId( item ) == 3 );
   MenuItemFree( item );

   item = MenuItemNewB( "&Otwórz", OnOpen, NIL, NULL, NIL, &full );
   Check( "instance: checked, style, cargo",         MenuItemGetChecked( item ) && Same( MenuItemGetStyle( item ), "*>" ) && MenuItemGetCargo( item ) == &cargo );
   MenuItemFree( item );
   item = MenuItemNewB( "&Otwórz", OnOpen, NIL, NULL, NIL, &badStyle );
   Check( "instance style 1 znak: domyślny",         Same( MenuItemGetStyle( item ), "√►" ) );
   MenuItemFree( item );
}

static void TestVariables( void )
{
   int        cargo = 7;
   MenuItem  *item = MenuItemNewB( "&Nowy", OnOpen, NIL, NULL, NIL, NULL );
   PopUpMenu *popUp = PopUpNew( NIL, NIL, NIL, NIL, NULL );
   PopUpMenu *spare = PopUpNew( NIL, NIL, NIL, NIL, NULL );

   Check( "SetCaption",                              MenuItemSetCaption( item, "&Nowy plik" ) && Same( MenuItemGetCaption( item ), "&Nowy plik" ) );
   Check( "SetCaption NULL: \"\"",                   MenuItemSetCaption( item, NULL ) && Same( MenuItemGetCaption( item ), "" ) );
   MenuItemSetCaption( item, "&Nowy" );
   Check( "SetCargo",                                MenuItemSetCargo( item, &cargo ) && MenuItemGetCargo( item ) == &cargo );
   Check( "SetChecked",                              MenuItemSetChecked( item, T ) && MenuItemGetChecked( item ) );
   Check( "SetEnabled",                              MenuItemSetEnabled( item, F ) && !MenuItemGetEnabled( item ) && MenuItemSetEnabled( item, T ) && MenuItemGetEnabled( item ) );
   Check( "SetId",                                   MenuItemSetId( item, 42 ) && MenuItemGetId( item ) == 42 );
   Check( "SetMessage, NULL: \"\"",                  MenuItemSetMessage( item, "Nowy dokument" ) && Same( MenuItemGetMessage( item ), "Nowy dokument" )
                                                     && MenuItemSetMessage( item, NULL ) && Same( MenuItemGetMessage( item ), "" ) );
   Check( "SetShortcut",                             MenuItemSetShortcut( item, K_CTRL_N ) && MenuItemGetShortcut( item ) == K_CTRL_N );
   Check( "SetStyle 2 znaki UTF-8",                  MenuItemSetStyle( item, "✓→" ) && Same( MenuItemGetStyle( item ), "✓→" ) );
   Check( "SetStyle 3 znaki: F, bez zmian",          !MenuItemSetStyle( item, "*>>" ) && Same( MenuItemGetStyle( item ), "✓→" ) );
   Check( "SetStyle 1 znak: F",                      !MenuItemSetStyle( item, "*" ) );
   Check( "SetStyle NULL: \"√►\"",                   MenuItemSetStyle( item, NULL ) && Same( MenuItemGetStyle( item ), "√►" ) );

   Check( "SetBlock NULL: F, bez zmian",             !MenuItemSetBlock( item, NULL ) && MenuItemGetBlock( item ) == OnOpen );
   Check( "SetPopUp NULL: F, bez zmian",             !MenuItemSetPopUp( item, NULL ) && !MenuItemIsPopUp( item ) );
   Check( "SetPopUp: podmenu, block NULL",           MenuItemSetPopUp( item, popUp ) && MenuItemGetPopUp( item ) == popUp && MenuItemIsPopUp( item ) && MenuItemGetBlock( item ) == NULL );
   Check( "SetPopUp to samo podmenu: zostaje",       MenuItemSetPopUp( item, popUp ) && MenuItemGetPopUp( item ) == popUp && PopUpGetItemCount( popUp ) == 0 );
   Check( "SetBlock: blok, podmenu zwolnione",       MenuItemSetBlock( item, OnClose ) && MenuItemGetBlock( item ) == OnClose && MenuItemGetPopUp( item ) == NULL && !MenuItemIsPopUp( item ) );

   popUp = PopUpNew( NIL, NIL, NIL, NIL, NULL );
   MenuItemSetPopUp( item, popUp );
   Check( "SetCaption MENU_SEPARATOR: separator",    MenuItemSetCaption( item, MENU_SEPARATOR ) && !MenuItemGetEnabled( item ) );
   Check( "separator: bez bloku i podmenu",          MenuItemGetBlock( item ) == NULL && MenuItemGetPopUp( item ) == NULL );
   Check( "separator: SetBlock F",                   !MenuItemSetBlock( item, OnOpen ) && MenuItemGetBlock( item ) == NULL );
   Check( "separator: SetPopUp F, podmenu u nas",    !MenuItemSetPopUp( item, spare ) && MenuItemGetPopUp( item ) == NULL );
   PopUpFree( spare );
   MenuItemFree( item );

   Check( "Get na NULL",                             MenuItemGetCaption( NULL ) == NULL && MenuItemGetBlock( NULL ) == NULL && MenuItemGetPopUp( NULL ) == NULL
                                                     && MenuItemGetId( NULL ) == 0 && MenuItemGetShortcut( NULL ) == 0 && !MenuItemGetEnabled( NULL ) && !MenuItemGetChecked( NULL )
                                                     && MenuItemGetMessage( NULL ) == NULL && MenuItemGetStyle( NULL ) == NULL && MenuItemGetCargo( NULL ) == NULL );
   Check( "Set na NULL: F",                          !MenuItemSetCaption( NULL, "x" ) && !MenuItemSetBlock( NULL, OnOpen ) && !MenuItemSetPopUp( NULL, NULL ) && !MenuItemSetStyle( NULL, NULL )
                                                     && !MenuItemSetChecked( NULL, T ) && !MenuItemSetEnabled( NULL, T ) && !MenuItemSetId( NULL, 1 ) && !MenuItemSetShortcut( NULL, 1 )
                                                     && !MenuItemSetMessage( NULL, NULL ) && !MenuItemSetCargo( NULL, NULL ) );
   Check( "IsPopUp na NULL: F",                      !MenuItemIsPopUp( NULL ) );
   MenuItemFree( NULL );
}

int main( void )
{
   char text[ 64 ];

   SetColor( "W/N,N/W,N/N,N/N,N/W" );
   Scroll( NIL, NIL, NIL, NIL, 0, 0 );
   TestNew();
   TestVariables();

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
