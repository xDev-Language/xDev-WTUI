/*
 * Copyright (c) 2024-2026 xDev-Language
 *
 * Library...: xDev-WTUI
 * File......: Menu.c
 *
 */

// A top bar menu with submenus, a submenu of a submenu, separators, a disabled item, a checked
// item, shortcut keys and messages on the last row, run by MenuModal(). The keys: arrows, Enter,
// Esc, the accelerator keys, Alt + the accelerator key of the top bar, the shortcut keys F2, F3,
// F5 and Ctrl+N, the mouse. The item that ran is shown in the middle of the screen; Koniec or Esc
// on the top bar leaves.

#include "xdev-wtui.h"
#include "xdev-wtui-classes.h"
#include "xdev-wtui-inkey.h"

#include <stdio.h>

// Show the item that ran in the middle of the screen
static void OnRun( MenuItem *item )
{
   char text[ 80 ];

   snprintf( text, sizeof( text ), "Wybrano: %-30s id %d", MenuItemGetCaption( item ), MenuItemGetId( item ) );
   SetPos( 12, 10 );
   DispOut( text, "W+/B" );
}

// Turn the check mark of the item on and off
static void OnCheck( MenuItem *item )
{
   MenuItemSetChecked( item, !MenuItemGetChecked( item ) );
   OnRun( item );
}

int main( void )
{
   TopBarMenu *topBar;
   PopUpMenu  *filePop;
   PopUpMenu  *exportPop;
   PopUpMenu  *editPop;
   PopUpMenu  *viewPop;
   MenuItem   *item;
   int         result;
   char        text[ 40 ];

   GtSetTitle( "xDev-WTUI Menu" );
   SetColor( "W/B,N/W,W/B,W/B,N/W" );
   Scroll( NIL, NIL, NIL, NIL, 0, 0 );

   exportPop = PopUpNew( NIL, NIL, NIL, NIL, NULL );
   PopUpAddItem( exportPop, MenuItemNewB( "&PDF", OnRun, K_F5, "Eksport do PDF (F5)", 141, NULL ) );
   PopUpAddItem( exportPop, MenuItemNewB( "&HTML", OnRun, NIL, "Eksport do HTML", 142, NULL ) );
   PopUpAddItem( exportPop, MenuItemNewB( "&Tekst", OnRun, NIL, "Eksport do pliku tekstowego", 143, NULL ) );

   filePop = PopUpNew( NIL, NIL, NIL, NIL, NULL );
   PopUpAddItem( filePop, MenuItemNewB( "&Nowy", OnRun, K_CTRL_N, "Nowy plik (Ctrl+N)", 0, NULL ) );
   PopUpAddItem( filePop, MenuItemNewB( "&Otwórz…", OnRun, K_F3, "Otwiera plik (F3)", 0, NULL ) );
   PopUpAddItem( filePop, MenuItemNewB( "&Zapisz", OnRun, K_F2, "Zapisuje plik (F2)", 0, NULL ) );
   PopUpAddItem( filePop, MenuItemNewB( MENU_SEPARATOR, NULL, NIL, NULL, NIL, NULL ) );
   PopUpAddItem( filePop, MenuItemNewO( "&Eksport", exportPop, NIL, "Eksport do innego formatu", 0, NULL ) );
   item = MenuItemNewB( "&Drukuj", OnRun, NIL, "Drukowanie: wyłączone", 0, NULL );
   MenuItemSetEnabled( item, F );
   PopUpAddItem( filePop, item );
   PopUpAddItem( filePop, MenuItemNewB( MENU_SEPARATOR, NULL, NIL, NULL, NIL, NULL ) );
   PopUpAddItem( filePop, MenuItemNewB( "&Koniec", OnRun, NIL, "Kończy program", 99, NULL ) );

   editPop = PopUpNew( NIL, NIL, NIL, NIL, NULL );
   PopUpAddItem( editPop, MenuItemNewB( "&Wytnij", OnRun, NIL, "Wycina zaznaczenie", 0, NULL ) );
   PopUpAddItem( editPop, MenuItemNewB( "&Kopiuj", OnRun, NIL, "Kopiuje zaznaczenie", 0, NULL ) );
   PopUpAddItem( editPop, MenuItemNewB( "W&klej", OnRun, NIL, "Wkleja ze schowka", 0, NULL ) );

   viewPop = PopUpNew( NIL, NIL, NIL, NIL, NULL );
   item = MenuItemNewB( "&Pasek stanu", OnCheck, NIL, "Włącza i wyłącza pasek stanu", 0, NULL );
   MenuItemSetChecked( item, T );
   PopUpAddItem( viewPop, item );
   PopUpAddItem( viewPop, MenuItemNewB( "&Linijka", OnCheck, NIL, "Włącza i wyłącza linijkę", 0, NULL ) );

   topBar = TopBarNew( 0, 0, MaxCol(), NULL );
   TopBarAddItem( topBar, MenuItemNewO( "&Plik", filePop, NIL, "Operacje na plikach", 0, NULL ) );
   TopBarAddItem( topBar, MenuItemNewO( "&Edycja", editPop, NIL, "Schowek", 0, NULL ) );
   TopBarAddItem( topBar, MenuItemNewO( "&Widok", viewPop, NIL, "Wygląd okna", 0, NULL ) );
   TopBarAddItem( topBar, MenuItemNewB( "P&omoc", OnRun, NIL, "Pomoc: tylko komunikat", 0, NULL ) );

   SetPos( 10, 10 );
   DispOut( "Strzałki, Enter, Esc, Alt+litera, F2, F3, F5, Ctrl+N, mysz", NULL );
   result = MenuModal( topBar, 1, MaxRow(), 0, MaxCol(), "N/W", NULL, 0 );

   snprintf( text, sizeof( text ), "MenuModal(): %d", result );
   SetPos( 14, 10 );
   DispOut( text, "GR+/B" );
   SetPos( MaxRow(), 0 );
   DispOut( "Naciśnij klawisz: koniec", "N/W" );
   Inkey( 0, NIL );

   TopBarFree( topBar );

   return 0;
}
