/*
 * Copyright (c) 2024-2026 xDev-Language
 *
 * Library...: xDev-WTUI
 * File......: Get.c
 *
 */

// A form with READ: Gets of type C, D, L and N with captions, pictures, a WHEN and a VALID block
// and messages on the last row. The keys: arrows, Tab, Enter, Home, End, Ins, Ctrl+U (undo),
// Ctrl+Y, Ctrl+T, Alt+letter of a caption, the mouse; PgDn or Ctrl+W saves, Esc leaves.

#include "xdev-wtui.h"
#include "xdev-wtui-classes.h"
#include "xdev-wtui-set.h"

#include <stdio.h>

// The macros of this program, not of the library: #var gives the name of the variable, like
// @ row, col GET var in xBase; a text takes the size of its array
#define GET_C( row, col, var, instance ) GetNewC( row, col, var, sizeof( var ), #var, instance )
#define GET_D( row, col, var, instance ) GetNewD( row, col, &var, #var, instance )
#define GET_L( row, col, var, instance ) GetNewL( row, col, &var, #var, instance )
#define GET_N( row, col, var, instance ) GetNewN( row, col, &var, #var, instance )

#define GETS 6

static xBool member = F;

// VALID: the amount between 0 and 99 999
static xBool AmountValid( Get *get )
{
   return RangeCheckN( get, 0, 99999 );
}

// VALID: the date of birth not after today
static xBool BirthValid( Get *get )
{
   return RangeCheckD( get, CToD( "01.01.1900" ), Date() );
}

// WHEN: the number of the card only for a member
static xBool CardWhen( Get *get )
{
   ( void )get;

   return member;
}

int main( void )
{
   char               firstName[ 21 ] = "";
   char               lastName[ 31 ] = "";
   int                birth = 0;
   double             amount = 0;
   char               card[ 10 ] = "";
   const GetInstance  firstInstance = { .picture = "@!", .caption = "&Imię:", .message = "Imię wielkimi literami" };
   const GetInstance  lastInstance = { .caption = "&Nazwisko:", .message = "Nazwisko, do 30 znaków" };
   const GetInstance  birthInstance = { .caption = "&Data urodzenia:", .postBlock = BirthValid, .message = "dd.mm.rrrr, nie później niż dziś" };
   const GetInstance  amountInstance = { .picture = "@E 99,999.99", .caption = "&Kwota:", .postBlock = AmountValid, .message = "Od 0 do 99 999" };
   const GetInstance  memberInstance = { .picture = "Y", .caption = "&Członek:", .message = "T lub N" };
   const GetInstance  cardInstance = { .picture = "@R 999-999-999", .caption = "Nr &karty:", .preBlock = CardWhen, .message = "Tylko dla członka" };
   Get               *getList[ GETS ];
   xBool              updated;

   GtSetTitle( "xDev-WTUI Get" );
   SetC( _SET_DATEFORMAT, "dd.mm.yyyy" );
   SetColor( "W/B,N/W,,,W+/B" );
   Scroll( 0, 0, MaxRow(), MaxCol(), 0, 0 );
   DevPos( 1, 2 );
   DevOut( "Formularz: Tab/Enter dalej, strzałki, Alt+litera, mysz; PgDn zapisuje, Esc wychodzi", NULL );

   getList[ 0 ] = GET_C( 4, 22, firstName, &firstInstance );
   getList[ 1 ] = GET_C( 6, 22, lastName, &lastInstance );
   getList[ 2 ] = GET_D( 8, 22, birth, &birthInstance );
   getList[ 3 ] = GET_N( 10, 22, amount, &amountInstance );
   getList[ 4 ] = GET_L( 12, 22, member, &memberInstance );
   getList[ 5 ] = GET_C( 14, 22, card, &cardInstance );

   for( int i = 0; i < GETS; ++i )
      GetDisplay( getList[ i ] );

   updated = ReadModal( getList, GETS, 0, NULL, MaxRow(), 0, MaxCol(), "N/W" );

   for( int i = 0; i < GETS; ++i )
      GetFree( getList[ i ] );

   Scroll( 0, 0, MaxRow(), MaxCol(), 0, 0 );
   DevPos( 1, 2 );
   DevOut( updated ? "Zapisane (Updated() = T):" : "Bez zmian (Updated() = F):", NULL );
   DevPos( 3, 4 );
   DevOut( "Imię:      ", NULL );
   DevOut( firstName, NULL );
   DevPos( 4, 4 );
   DevOut( "Nazwisko:  ", NULL );
   DevOut( lastName, NULL );
   DevPos( 5, 4 );
   DevOut( "Urodzony:  ", NULL );
   DevOut( DToC( birth ), NULL );
   DevPos( 6, 4 );
   DevOut( "Kwota:     ", NULL );
   DevOutPictN( amount, "@E 99,999.99", NULL );
   DevPos( 7, 4 );
   DevOut( "Członek:   ", NULL );
   DevOutPictL( member, "Y", NULL );
   DevPos( 8, 4 );
   DevOut( "Nr karty:  ", NULL );
   DevOutPictC( card, "@R 999-999-999", NULL );
   DevPos( 10, 2 );
   DevOut( "Naciśnij klawisz", NULL );
   Inkey( 0, NIL );

   return 0;
}
