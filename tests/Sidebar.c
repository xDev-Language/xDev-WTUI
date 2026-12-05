/*
 * Copyright (c) 2024-2026 xDev-Language
 *
 * Library...: xDev-WTUI
 * File......: Sidebar.c
 *
 */

// A menu at the side of the screen with the items of sidebar.prg of xDev and the group EWIDENCJE
// with three items of its own, run from the loop of the program with SidebarApplyKey(): the mouse
// lights the line under it, a click chooses it, the wheel scrolls; Up, Down, Home, End, Enter.
// A change of the size of the window draws the sidebar again down to the new last row. The item
// that was chosen is shown on the right; Esc leaves.

#include "xdev-wtui.h"
#include "xdev-wtui-classes.h"
#include "xdev-wtui-inkey.h"
#include "xdev-wtui-setcursor.h"

#include <stdio.h>

static Sidebar *sidebar;

// Show the item that was chosen on the right of the sidebar
static void OnRun( MenuItem *item )
{
   char text[ 80 ];

   snprintf( text, sizeof( text ), "%-30s active %2d, id %2d", MenuItemGetCaption( item ), SidebarGetActive( sidebar ), MenuItemGetId( item ) );
   SetPos( 1, 25 );
   DispOut( text, "W/N" );
}

// Clear the screen and show the help on the right of the sidebar
static void Screen( void )
{
   char text[ 80 ];

   Scroll( NIL, NIL, NIL, NIL, 0, 0 );
   SetPos( 4, 25 );
   DispOut( "Sidebar: mysz, kółko, klik; Up, Down, Home, End, Enter", "W/N" );
   snprintf( text, sizeof( text ), "Ekran: %d x %d; zmień rozmiar okna", MaxRow() + 1, MaxCol() + 1 );
   SetPos( 5, 25 );
   DispOut( text, "W/N" );
   SetPos( 6, 25 );
   DispOut( "Esc: koniec", "W/N" );
}

int main( void )
{
   PopUpMenu *popUp = PopUpNew( NIL, NIL, NIL, NIL, NULL );
   MenuItem  *item;
   int        key;

   GtSetTitle( "xDev-WTUI Sidebar" );
   SetCursor( SC_NONE );

   PopUpAddItem( popUp, MenuItemNewB( "Środki trwałe", OnRun, NIL, NULL, 61, NULL ) );
   PopUpAddItem( popUp, MenuItemNewB( "Wyposażenie", OnRun, NIL, NULL, 62, NULL ) );
   PopUpAddItem( popUp, MenuItemNewB( "Przebiegi pojazdów", OnRun, NIL, NULL, 63, NULL ) );

   sidebar = SidebarNew( 0, 0, 23, "NIP:", NULL );
   SidebarAddItem( sidebar, MenuItemNewB( "START", OnRun, NIL, NULL, 1, NULL ) );
   SidebarAddItem( sidebar, MenuItemNewB( "LISTA SPRZEDAŻY", OnRun, NIL, NULL, 2, NULL ) );
   SidebarAddItem( sidebar, MenuItemNewB( "LISTA ZAKUPU", OnRun, NIL, NULL, 3, NULL ) );
   SidebarAddItem( sidebar, MenuItemNewB( "LISTA KASA FISKALNA", OnRun, NIL, NULL, 4, NULL ) );
   SidebarAddItem( sidebar, MenuItemNewB( "ROZLICZENIA", OnRun, NIL, NULL, 5, NULL ) );
   SidebarAddItem( sidebar, MenuItemNewO( "EWIDENCJE", popUp, NIL, NULL, 6, NULL ) );
   item = MenuItemNewB( "LISTA JPK", OnRun, NIL, NULL, 7, NULL );
   MenuItemSetEnabled( item, F );
   SidebarAddItem( sidebar, item );
   SidebarAddItem( sidebar, MenuItemNewB( "BAZA KONTRAHENTÓW", OnRun, NIL, NULL, 8, NULL ) );

   Screen();
   SidebarDisplay( sidebar );

   do
   {
      key = Inkey( 0, INKEY_ALL | INKEY_MWHEEL | INKEY_GTEVENT );

      if( key == K_RESIZE )
         Screen();

      SidebarApplyKey( sidebar, key, NULL );
   }
   while( key != K_ESC && key != K_CLOSE );

   SidebarFree( sidebar );
   SetCursor( SC_NORMAL );
   Scroll( NIL, NIL, NIL, NIL, 0, 0 );
   SetPos( 0, 0 );

   return 0;
}
