/*
 * Copyright (c) 2024-2026 xDev-Language
 *
 * Library...: xDev-WTUI
 * File......: ButtonBar.c
 *
 */

// A bar of buttons on the last row of the screen, run from the loop of the program with
// ButtonBarApplyKey(): the mouse lights the button under it, a click or the shortcut key runs it.
// F1 to F8, a separator and F10; F7 disabled; F8 turns F7 on and off. A change of the
// size of the window draws the bar again across the new width. The button that ran is shown in
// the middle of the screen; F10 or Esc leaves.

#include "xdev-wtui.h"
#include "xdev-wtui-classes.h"
#include "xdev-wtui-inkey.h"
#include "xdev-wtui-setcursor.h"

#include <stdio.h>

static ButtonBar *buttonBar;

// Show the button that ran in the middle of the screen
static void OnRun( MenuItem *item )
{
   char text[ 80 ];

   snprintf( text, sizeof( text ), "Wybrano: %-20s id %d", MenuItemGetCaption( item ), MenuItemGetId( item ) );
   SetPos( MaxRow() / 2, 10 );
   DispOut( text, "W+/N" );
}

// Turn the button F7 on and off; the bar is drawn by the loop
static void OnToggle( MenuItem *item )
{
   MenuItem *other = ButtonBarGetItem( buttonBar, 7 );

   MenuItemSetEnabled( other, !MenuItemGetEnabled( other ) );
   OnRun( item );
}

// Clear the screen and show the help on the first rows
static void Screen( void )
{
   char text[ 80 ];

   Scroll( NIL, NIL, NIL, NIL, 0, 0 );
   SetPos( 1, 10 );
   DispOut( "ButtonBar: mysz, klik, klawisze F1..F10; F8 włącza i wyłącza F7", "W/N" );
   snprintf( text, sizeof( text ), "Ekran: %d x %d; zmień rozmiar okna", MaxRow() + 1, MaxCol() + 1 );
   SetPos( 2, 10 );
   DispOut( text, "W/N" );
   SetPos( 3, 10 );
   DispOut( "F10 lub Esc: koniec", "W/N" );
}

int main( void )
{
   MenuItem *item;
   int       key;
   int       id = 0;

   GtSetTitle( "xDev-WTUI ButtonBar" );
   SetCursor( SC_NONE );

   buttonBar = ButtonBarNew( NULL );
   ButtonBarAddItem( buttonBar, MenuItemNewB( "Pomoc", OnRun, K_F1, NULL, 1, NULL ) );
   ButtonBarAddItem( buttonBar, MenuItemNewB( "Zapisz", OnRun, K_F2, NULL, 2, NULL ) );
   ButtonBarAddItem( buttonBar, MenuItemNewB( "Otwórz", OnRun, K_F3, NULL, 3, NULL ) );
   ButtonBarAddItem( buttonBar, MenuItemNewB( "Edycja", OnRun, K_F4, NULL, 4, NULL ) );
   ButtonBarAddItem( buttonBar, MenuItemNewB( "Kopiuj", OnRun, K_F5, NULL, 5, NULL ) );
   ButtonBarAddItem( buttonBar, MenuItemNewB( "Przenieś", OnRun, K_F6, NULL, 6, NULL ) );
   item = MenuItemNewB( "Usuń", OnRun, K_F7, NULL, 7, NULL );
   MenuItemSetEnabled( item, F );
   ButtonBarAddItem( buttonBar, item );
   ButtonBarAddItem( buttonBar, MenuItemNewB( "F7 wł/wył", OnToggle, K_F8, NULL, 8, NULL ) );
   ButtonBarAddItem( buttonBar, MenuItemNewB( MENU_SEPARATOR, NULL, NIL, NULL, NIL, NULL ) );
   ButtonBarAddItem( buttonBar, MenuItemNewB( "Koniec", OnRun, K_F10, NULL, 10, NULL ) );

   Screen();
   ButtonBarDisplay( buttonBar );

   do
   {
      key = Inkey( 0, INKEY_ALL | INKEY_GTEVENT );

      if( key == K_RESIZE )
         Screen();

      if( ButtonBarApplyKey( buttonBar, key, &id ) && id != 0 )
         ButtonBarDisplay( buttonBar );
   }
   while( key != K_ESC && id != 10 );

   ButtonBarFree( buttonBar );
   SetCursor( SC_NORMAL );
   Scroll( NIL, NIL, NIL, NIL, 0, 0 );
   SetPos( 0, 0 );

   return 0;
}
