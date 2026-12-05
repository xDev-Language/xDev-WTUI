/*
 * Copyright (c) 2024-2026 xDev-Language
 *
 * Library...: xDev-WTUI
 * File......: AChoice.c
 *
 */

// A pop-up menu of AChoice() in a frame with more items than rows, two lines that cannot be
// selected, and a user function: it shows the description of the highlighted item on the last
// row, Enter and a double click choose, the first letter goes to the next item with it, Esc and a
// click outside the menu give up. The chosen item is shown and the menu starts again on it; Esc
// leaves.

#include "xdev-wtui.h"
#include "xdev-wtui-achoice.h"
#include "xdev-wtui-box.h"
#include "xdev-wtui-inkey.h"

#include <stdio.h>

static const char *items[] = { "Faktury sprzedaży", "Faktury zakupu", "Kasa fiskalna", "────────────────",
                               "Środki trwałe", "Wyposażenie", "Przebiegi pojazdów", "────────────────",
                               "Kontrahenci", "Rozliczenia", "Deklaracje", "Lista JPK", "Ustawienia", NULL };

static const xBool selectable[] = { T, T, T, F, T, T, T, F, T, T, T, T, T };

static const char *descriptions[] = { "Wystawione faktury", "Otrzymane faktury", "Raporty z kasy",
                                      "", "Ewidencja środków trwałych", "Ewidencja wyposażenia",
                                      "Kilometrówka", "", "Baza kontrahentów", "Płatności i rozrachunki",
                                      "VAT, PIT, CIT", "Pliki JPK", "Ustawienia programu" };

// Show the description of the highlighted item on the last row and answer the keys
static int UserFunction( int mode, int current, int rowPos, void *cargo )
{
   char text[ 80 ];

   ( void )rowPos;
   ( void )cargo;
   snprintf( text, sizeof( text ), " %-40s", current > 0 ? descriptions[ current - 1 ] : "" );
   SetPos( MaxRow(), 0 );
   DispOut( text, "N/BG" );

   switch( mode )
   {
   case AC_HITTOP:
   case AC_HITBOTTOM:
      Tone( 440, 1 );
      break;

   case AC_EXCEPT:
      switch( LastKey() )
      {
      case K_ENTER:
      case K_LDBLCLK:
         return AC_SELECT;

      case K_ESC:
      case K_LBUTTONDOWN:
         return AC_ABORT;
      }

      return AC_GOTO;
   }

   return AC_CONT;
}

int main( void )
{
   char text[ 80 ];
   int  choice = 1;

   GtSetTitle( "xDev-WTUI AChoice" );
   SetColor( "W+/B,N/BG,N/N,N/N,W/B" );
   Scroll( NIL, NIL, NIL, NIL, 0, 0 );
   SetPos( 1, 4 );
   DispOut( "AChoice: Up, Down, PgUp, PgDn, Ctrl+Home, Ctrl+End, Ctrl+PgUp, Ctrl+PgDn,", "W/N" );
   SetPos( 2, 4 );
   DispOut( "pierwsza litera, Enter, dwuklik; Esc albo klik obok: koniec", "W/N" );
   DispBox( 4, 4, 13, 25, B_SINGLE, "W+/B" );

   while( ( choice = AChoice( 5, 5, 12, 24, items, NIL, selectable, UserFunction, choice, NIL, NULL ) ) != 0 )
   {
      snprintf( text, sizeof( text ), "Wybrano %2d: %-30s", choice, items[ choice - 1 ] );
      SetPos( 15, 4 );
      DispOut( text, "W/N" );
   }

   SetColor( "W/N,N/W,N/N,N/N,N/W" );
   Scroll( NIL, NIL, NIL, NIL, 0, 0 );
   SetPos( 0, 0 );

   return 0;
}
