/*
 * Copyright (c) 2024-2026 xDev-Language
 *
 * Library...: xDev-WTUI
 * File......: TBrowse.c
 *
 */

// A browse of a table in a C array: columns of type C, D, L and N, a frozen first column, a
// heading of two lines, footings, separators and a color block (negative amounts in red).
// The keys go through TBrowseApplyKey(): arrows, Home, End, PgUp, PgDn, Ctrl+PgUp, Ctrl+PgDn,
// Ctrl+Home, Ctrl+End, Ctrl+Left and Ctrl+Right move, the left mouse button picks a cell, Enter
// (a key of the program, TBrowseSetKey()) changes "paid"; Esc ends.

#include "xdev-wtui.h"
#include "xdev-wtui-box.h"
#include "xdev-wtui-classes.h"
#include "xdev-wtui-inkey.h"

#include <stdio.h>

#define ROWS 60

typedef struct
{
   char   name[ 32 ];
   char   city[ 32 ];
   char   note[ 48 ];
   int    date;
   xBool  paid;
   double amount;
} RECORD;

typedef struct
{
   RECORD *records;
   int     count;
   int     current;  /* the record where the browse is, from 0 */
} TABLE;

static const char *cities[] = { "Kraków", "Gdańsk", "Łódź", "Poznań", "Wrocław", "Zakopane" };

/* ---------------------------------------------------------------------------------------------
   The blocks of the data source: the data comes from the cargo of the browse
   --------------------------------------------------------------------------------------------- */

static int Skip( TBrowse *browse, int rows )
{
   TABLE *table = TBrowseGetCargo( browse );
   int    target = table->current + rows;

   target = target < 0 ? 0 : target;
   target = target > table->count - 1 ? table->count - 1 : target;
   rows = target - table->current;
   table->current = target;

   return rows;
}

static void GoTop( TBrowse *browse )
{
   TABLE *table = TBrowseGetCargo( browse );

   table->current = 0;
}

static void GoBottom( TBrowse *browse )
{
   TABLE *table = TBrowseGetCargo( browse );

   table->current = table->count - 1;
}

/* ---------------------------------------------------------------------------------------------
   The blocks of the columns: the data comes from the cargo of the column
   --------------------------------------------------------------------------------------------- */

static RECORD *Current( TBColumn *column )
{
   TABLE *table = TBColumnGetCargo( column );

   return &table->records[ table->current ];
}

static const char *Number( TBColumn *column )
{
   static char text[ 8 ];
   TABLE      *table = TBColumnGetCargo( column );

   snprintf( text, sizeof( text ), "%3d", table->current + 1 );

   return text;
}

static const char *Name( TBColumn *column )
{
   return Current( column )->name;
}

static const char *City( TBColumn *column )
{
   return Current( column )->city;
}

static const char *Note( TBColumn *column )
{
   return Current( column )->note;
}

static int OrderDate( TBColumn *column )
{
   return Current( column )->date;
}

static xBool Paid( TBColumn *column )
{
   return Current( column )->paid;
}

static double Amount( TBColumn *column )
{
   return Current( column )->amount;
}

// Negative amounts in the color 3 of the colorSpec, selected in the color 4
static void AmountColor( TBColumn *column, const ITEM *value, int colors[ 4 ] )
{
   ( void )column;

   if( ItemGetND( value ) < 0 )
   {
      colors[ 0 ] = 3;
      colors[ 1 ] = 4;
   }
}

// Enter, a key of the program: change "paid" of the current record and draw its row again
static int TogglePaid( TBrowse *browse, int key )
{
   TABLE *table = TBrowseGetCargo( browse );

   ( void )key;
   table->records[ table->current ].paid = !table->records[ table->current ].paid;
   TBrowseRefreshCurrent( browse );

   return TBR_CONTINUE;
}

/* ---------------------------------------------------------------------------------------------
   The program
   --------------------------------------------------------------------------------------------- */

static TBColumn *AddColumn( TBrowse *browse, TBColumn *column, TABLE *table )
{
   TBColumnSetCargo( column, table );
   TBrowseAddColumn( browse, column );

   return column;
}

static void Status( TBrowse *browse, TABLE *table )
{
   char text[ 128 ];

   snprintf( text, sizeof( text ), " Rekord %2d z %d   rowPos %2d   colPos %d   hitTop %s   hitBottom %s ",
             table->current + 1, table->count, TBrowseGetRowPos( browse ), TBrowseGetColPos( browse ),
             TBrowseGetHitTop( browse ) ? "T" : "F", TBrowseGetHitBottom( browse ) ? "T" : "F" );
   DevPos( MaxRow(), 0 );
   DevOut( text, "N/W" );
}

int main( void )
{
   static RECORD         records[ ROWS ];
   TABLE                 table = { records, ROWS, 0 };
   const TBrowseInstance style = { .colorSpec = "W/B,N/W,R+/B,R+/W", .border = B_DOUBLE, .colSep = " │ ", .headSep = "═╤═", .footSep = "═╧═", .freeze = 1, .cargo = &table };
   TBrowse              *browse;
   TBColumn             *column;

   GtSetTitle( "xDev-WTUI TBrowse" );

   for( int i = 0; i < ROWS; ++i )
   {
      snprintf( records[ i ].name, sizeof( records[ i ].name ), "Klient numer %d", i + 1 );
      snprintf( records[ i ].city, sizeof( records[ i ].city ), "%s", cities[ i % 6 ] );
      snprintf( records[ i ].note, sizeof( records[ i ].note ), "Uwaga do zamówienia %d", ( i + 1 ) * 7 );
      records[ i ].date = Date() - i * 3;
      records[ i ].paid = i % 3 != 0;
      records[ i ].amount = ( i % 4 == 1 ) ? -( i * 12.5 ) : i * 101.25;
   }

   SetColor( "W/N" );
   Scroll( 0, 0, MaxRow(), MaxCol(), 0, 0 );
   DevPos( 0, 1 );
   DevOut( "TBrowse: strzałki, Home, End, PgUp, PgDn, Ctrl+PgUp/PgDn, Ctrl+Home/End, Ctrl+Left/Right, mysz, Enter, Esc", NULL );

   browse = TBrowseNew( 2, 1, MaxRow() - 2, MaxCol() - 1, &style );
   TBrowseSetSkipBlock( browse, Skip );
   TBrowseSetGoTopBlock( browse, GoTop );
   TBrowseSetGoBottomBlock( browse, GoBottom );

   AddColumn( browse, TBColumnNewC( "Nr", Number, NULL ), &table );
   AddColumn( browse, TBColumnNewC( "Nazwa klienta", Name, NULL ), &table );
   AddColumn( browse, TBColumnNewC( "Miasto", City, NULL ), &table );
   AddColumn( browse, TBColumnNewD( "Data", OrderDate, NULL ), &table );
   AddColumn( browse, TBColumnNewL( "Zapł.", Paid, NULL ), &table );
   column = AddColumn( browse, TBColumnNewN( "Kwota\nw zł", Amount, NULL ), &table );
   TBColumnSetWidth( column, 12 );
   TBColumnSetPicture( column, "999,999.99" );
   TBColumnSetFooting( column, "suma" );
   TBColumnSetColorBlock( column, AmountColor );
   column = AddColumn( browse, TBColumnNewC( "Uwagi", Note, NULL ), &table );
   TBColumnSetWidth( column, 30 );
   TBColumnSetFooting( column, "koniec" );

   TBrowseSetKey( browse, K_ENTER, TogglePaid );

   for( ;; )
   {
      TBrowseForceStable( browse );
      Status( browse, &table );
      TBrowseHilite( browse );

      if( TBrowseApplyKey( browse, Inkey( 0, INKEY_KEYBOARD | INKEY_LDOWN ) ) == TBR_EXIT )
         break;
   }

   TBrowseFree( browse );

   return 0;
}
