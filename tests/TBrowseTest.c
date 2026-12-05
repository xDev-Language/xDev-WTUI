/*
 * Copyright (c) 2024-2026 xDev-Language
 *
 * Library...: xDev-WTUI
 * File......: TBrowseTest.c
 *
 */

// The checks of TBColumn and TBrowse: instance variables, columns, styles, keys, the
// stabilization on a table in a C array, the moves, hitTop, hitBottom and HitTest; the keys of
// TBrowseApplyKey() with the mouse, the columns scrolled in a narrow browse and the frozen
// column; what the browse draws: texts and colors, the highlight, colorRect, the color block,
// the picture, refreshing and the separators. The screen cells are read with SaveScreen(), 12
// bytes a cell: the character in two bytes, then the color. The browse draws on the screen while
// the checks run, so the results are kept and shown at the end.

#include "xdev-wtui.h"
#include "xdev-wtui-classes.h"
#include "xdev-wtui-inkey.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PAGE_LINES  20
#define MAX_RESULTS 256
#define ROWS        25
#define CELL_SIZE   12

/* The colors of "W/B,N/W,GR+/B,R/W" */
#define STANDARD    0x17
#define SELECTED    0x70
#define THIRD       0x1E
#define FOURTH      0x74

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

// The character (color F) or the color (color T) of the screen cell at row, col
static int ScreenCell( int row, int col, xBool color )
{
   char                *screen = SaveScreen( row, col, row, col );
   const unsigned char *cell = ( const unsigned char * )screen;
   int                  value = IIF( color, cell[ 2 ], cell[ 0 ] | ( cell[ 1 ] << 8 ) );

   free( screen );

   return value;
}

// T: the screen shows text (ASCII) from row, col
static int ScreenText( int row, int col, const char *text )
{
   for( int i = 0; text[ i ]; ++i )
   {
      if( ScreenCell( row, col + i, F ) != ( unsigned char )text[ i ] )
         return 0;
   }

   return 1;
}

// T: the screen cells of row from col to last have color
static int ScreenColor( int row, int col, int last, int color )
{
   for( ; col <= last; ++col )
   {
      if( ScreenCell( row, col, T ) != color )
         return 0;
   }

   return 1;
}

/* ---------------------------------------------------------------------------------------------
   The data: a table in a C array, the cargo of the browse and of the columns
   --------------------------------------------------------------------------------------------- */

typedef struct
{
   char   names[ ROWS ][ 16 ];
   double amounts[ ROWS ];
   int    current;      /* from 0 */
   int    skips;        /* the calls of the skip block */
} TABLE;

static int Skip( TBrowse *browse, int rows )
{
   TABLE *table = TBrowseGetCargo( browse );
   int    target = table->current + rows;

   ++table->skips;
   target = target < 0 ? 0 : target;
   target = target > ROWS - 1 ? ROWS - 1 : target;
   rows = target - table->current;
   table->current = target;

   return rows;
}

static void GoTop( TBrowse *browse )
{
   ( ( TABLE * )TBrowseGetCargo( browse ) )->current = 0;
}

static void GoBottom( TBrowse *browse )
{
   ( ( TABLE * )TBrowseGetCargo( browse ) )->current = ROWS - 1;
}

static const char *Name( TBColumn *column )
{
   TABLE *table = TBColumnGetCargo( column );

   return table->names[ table->current ];
}

static double Amount( TBColumn *column )
{
   TABLE *table = TBColumnGetCargo( column );

   return table->amounts[ table->current ];
}

static int OrderDate( TBColumn *column )
{
   ( void )column;

   return 0;
}

static xBool Even( TBColumn *column )
{
   TABLE *table = TBColumnGetCargo( column );

   return table->current % 2 == 0;
}

static int keyCalls = 0;

static int KeyCount( TBrowse *browse, int key )
{
   ( void )browse;
   ( void )key;
   ++keyCalls;

   return TBR_CONTINUE;
}

static int KeyOther( TBrowse *browse, int key )
{
   ( void )browse;

   return key == 'x' ? TBR_EXIT : TBR_CONTINUE;
}

static void NoColor( TBColumn *column, const ITEM *value, int colors[ 4 ] )
{
   ( void )column;
   ( void )value;
   ( void )colors;
}

static xBool Always( Get *get )
{
   ( void )get;

   return T;
}

// The color block: amounts of 30 and more in the fourth color
static void HighAmount( TBColumn *column, const ITEM *value, int colors[ 4 ] )
{
   TABLE *table = TBColumnGetCargo( column );

   ( void )value;
   if( table->amounts[ table->current ] >= 30 )
      colors[ 0 ] = 4;
}

/* ---------------------------------------------------------------------------------------------
   TBColumn
   --------------------------------------------------------------------------------------------- */

static void TestColumn( void )
{
   int                    cargo = 7;
   const TBColumnInstance full = { .footing = "Suma", .colSep = "|", .headSep = "=", .footSep = "-", .picture = "@!", .width = 12, .defColor = { 3, 4, 5, 6 },
                                   .colorBlock = NoColor, .preBlock = Always, .postBlock = Always, .cargo = &cargo };
   const TBColumnInstance partial = { .width = -2, .defColor = { 3, 4 } };
   TBColumn              *column = TBColumnNewC( "Nazwa", Name, NULL );
   TBColumn              *empty = TBColumnNewN( NULL, Amount, NULL );
   TBColumn              *styled;
   char                   text[ 16 ] = "Kwota";
   int                    colors[ 4 ] = { 0 };
   const int              newColors[ 4 ] = { 3, 4, 5, 6 };

   Check( "TBColumnNewC: heading, typ C, blok",           Same( TBColumnGetHeading( column ), "Nazwa" ) && TBColumnGetType( column ) == 'C' && TBColumnGetBlockC( column ) == Name );
   Check( "TBColumnNewC: footing \"\", width NIL",        Same( TBColumnGetFooting( column ), "" ) && TBColumnGetWidth( column ) == NIL );
   Check( "TBColumnNewC: separatory i picture NULL",      !TBColumnGetColSep( column ) && !TBColumnGetHeadSep( column ) && !TBColumnGetFootSep( column ) && !TBColumnGetPicture( column ) );
   Check( "TBColumnNewC: defColor { 1, 2, 1, 1 }",        TBColumnGetDefColor( column, colors ) && colors[ 0 ] == 1 && colors[ 1 ] == 2 && colors[ 2 ] == 1 && colors[ 3 ] == 1 );
   Check( "TBColumnNewN( NULL ): heading \"\", typ N",    Same( TBColumnGetHeading( empty ), "" ) && TBColumnGetType( empty ) == 'N' );
   Check( "TBColumnGetBlockN innego typu == NULL",        !TBColumnGetBlockN( column ) && !TBColumnGetBlockD( column ) && !TBColumnGetBlockL( column ) );

   Check( "TBColumnSetHeading kopiuje tekst",             TBColumnSetHeading( empty, text ) && ( strcpy( text, "XX" ), Same( TBColumnGetHeading( empty ), "Kwota" ) ) );
   Check( "TBColumnSetHeading własnym tekstem",           TBColumnSetHeading( empty, TBColumnGetHeading( empty ) ) && Same( TBColumnGetHeading( empty ), "Kwota" ) );
   Check( "TBColumnSetFooting( NULL ) == \"\"",           TBColumnSetFooting( column, "suma" ) && TBColumnSetFooting( column, NULL ) && Same( TBColumnGetFooting( column ), "" ) );
   Check( "TBColumnSetColSep i powrót do NULL",           TBColumnSetColSep( column, "|" ) && Same( TBColumnGetColSep( column ), "|" ) && TBColumnSetColSep( column, NULL ) && !TBColumnGetColSep( column ) );
   Check( "TBColumnSetHeadSep, SetFootSep, SetPicture",   TBColumnSetHeadSep( column, "=" ) && TBColumnSetFootSep( column, "-" ) && TBColumnSetPicture( column, "@!" ) && Same( TBColumnGetHeadSep( column ), "=" ) && Same( TBColumnGetFootSep( column ), "-" ) && Same( TBColumnGetPicture( column ), "@!" ) );
   Check( "TBColumnSetWidth, SetCargo",                   TBColumnSetWidth( column, 12 ) && TBColumnGetWidth( column ) == 12 && TBColumnSetCargo( column, &cargo ) && TBColumnGetCargo( column ) == &cargo );
   Check( "TBColumnSetDefColor",                          TBColumnSetDefColor( column, newColors ) && TBColumnGetDefColor( column, colors ) && colors[ 0 ] == 3 && colors[ 3 ] == 6 );
   Check( "TBColumnSetBlockN zmienia typ na N",           TBColumnSetBlockN( column, Amount ) && TBColumnGetType( column ) == 'N' && TBColumnGetBlockN( column ) == Amount && !TBColumnGetBlockC( column ) );
   Check( "TBColumnSetBlockD i SetBlockL",                TBColumnSetBlockD( column, OrderDate ) && TBColumnGetType( column ) == 'D' && TBColumnSetBlockL( column, Even ) && TBColumnGetType( column ) == 'L' );

   Check( "TBColumnSetStyle: nowy styl odczytany == F",   !TBColumnSetStyle( column, TBC_READWRITE, NIL ) );
   Check( "TBColumnSetStyle: T, potem odczyt T",          TBColumnSetStyle( column, TBC_READWRITE, T ) && TBColumnSetStyle( column, TBC_READWRITE, NIL ) );
   Check( "TBColumnSetStyle: TBC_CUSTOM, F",              TBColumnSetStyle( column, TBC_CUSTOM, T ) && !TBColumnSetStyle( column, TBC_CUSTOM, F ) && TBColumnSetStyle( column, TBC_READWRITE, NIL ) );
   Check( "TBColumnSetStyle: 0 i 4097 == F",              !TBColumnSetStyle( column, 0, T ) && !TBColumnSetStyle( column, 4097, T ) );

   Check( "TBColumn NULL: Get NULL/NIL, Set F",           !TBColumnGetHeading( NULL ) && TBColumnGetWidth( NULL ) == NIL && TBColumnGetType( NULL ) == 0 && !TBColumnSetHeading( NULL, "x" ) && !TBColumnSetBlockC( NULL, Name ) && !TBColumnSetStyle( NULL, 1, T ) );

   styled = TBColumnNewD( "Data", OrderDate, &full );
   Check( "TBColumnNew instance: footing, separatory",    Same( TBColumnGetFooting( styled ), "Suma" ) && Same( TBColumnGetColSep( styled ), "|" ) && Same( TBColumnGetHeadSep( styled ), "=" ) && Same( TBColumnGetFootSep( styled ), "-" ) );
   Check( "TBColumnNew instance: picture, width",         Same( TBColumnGetPicture( styled ), "@!" ) && TBColumnGetWidth( styled ) == 12 && TBColumnGetType( styled ) == 'D' );
   Check( "TBColumnNew instance: defColor 3, 4, 5, 6",    TBColumnGetDefColor( styled, colors ) && colors[ 0 ] == 3 && colors[ 1 ] == 4 && colors[ 2 ] == 5 && colors[ 3 ] == 6 );
   Check( "TBColumnNew instance: bloki, cargo",           TBColumnGetColorBlock( styled ) == NoColor && TBColumnGetPreBlock( styled ) == Always && TBColumnGetPostBlock( styled ) == Always && TBColumnGetCargo( styled ) == &cargo );
   TBColumnFree( styled );
   styled = TBColumnNewL( "Parzysty", Even, &partial );
   Check( "TBColumnNew instance: width < 1 NIL",          TBColumnGetWidth( styled ) == NIL );
   Check( "TBColumnNew instance: defColor 0 domyślny",    TBColumnGetDefColor( styled, colors ) && colors[ 0 ] == 3 && colors[ 1 ] == 4 && colors[ 2 ] == 1 && colors[ 3 ] == 1 );
   TBColumnFree( styled );

   TBColumnFree( column );
   TBColumnFree( empty );
   TBColumnFree( NULL );
}

/* ---------------------------------------------------------------------------------------------
   TBrowse without the screen
   --------------------------------------------------------------------------------------------- */

static void TestBrowse( void )
{
   const TBrowseInstance style = { .colorSpec = "W/B,N/W", .border = "", .colSep = " | ", .message = "msg", .freeze = 1, .rowPos = 3, .colPos = 2, .goTopBlock = GoTop, .goBottomBlock = GoBottom, .skipBlock = Skip };
   TBrowse              *browse = TBrowseNew( NIL, NIL, NIL, NIL, NULL );
   TBrowse              *styled = TBrowseNew( 1, 2, 10, 40, &style );
   const TBrowseInstance badBorder = { .border = "1234" };
   TBrowse              *bordered;
   TBColumn             *a = TBColumnNewC( "A", Name, NULL );
   TBColumn             *b = TBColumnNewC( "B", Name, NULL );
   TBColumn             *c = TBColumnNewC( "C", Name, NULL );
   TBColumn             *old;
   int                   cargo = 1;

   Check( "TBrowseNew( NIL... ): cały ekran",             TBrowseGetNTop( browse ) == 0 && TBrowseGetNLeft( browse ) == 0 && TBrowseGetNBottom( browse ) == MaxRow() && TBrowseGetNRight( browse ) == MaxCol() );
   Check( "TBrowseNew: domyślne teksty",                  Same( TBrowseGetColSep( browse ), " " ) && Same( TBrowseGetBorder( browse ), "" ) && Same( TBrowseGetHeadSep( browse ), "" ) && Same( TBrowseGetMessage( browse ), "" ) && Same( TBrowseGetColorSpec( browse ), SetColor( NULL ) ) );
   Check( "TBrowseNew: autoLite T, rowPos 1, colPos 1",   TBrowseGetAutoLite( browse ) && TBrowseGetRowPos( browse ) == 1 && TBrowseGetColPos( browse ) == 1 && TBrowseGetColCount( browse ) == 0 );
   Check( "TBrowseNew: instance",                         TBrowseGetNTop( styled ) == 1 && TBrowseGetNRight( styled ) == 40 && Same( TBrowseGetColSep( styled ), " | " ) && Same( TBrowseGetColorSpec( styled ), "W/B,N/W" ) && TBrowseGetFreeze( styled ) == 1 && Same( TBrowseGetMessage( styled ), "msg" ) );
   Check( "TBrowseNew: instance rowPos, colPos, bloki",   TBrowseGetRowPos( styled ) == 3 && TBrowseGetColPos( styled ) == 2 && TBrowseGetGoTopBlock( styled ) == GoTop && TBrowseGetGoBottomBlock( styled ) == GoBottom && TBrowseGetSkipBlock( styled ) == Skip );

   Check( "TBrowseSet...: teksty, cargo, liczby",         TBrowseSetBorder( browse, "12345678" ) && Same( TBrowseGetBorder( browse ), "12345678" ) && TBrowseSetCargo( browse, &cargo ) && TBrowseGetCargo( browse ) == &cargo && TBrowseSetFreeze( browse, 2 ) && TBrowseGetFreeze( browse ) == 2 );
   Check( "TBrowseSetBorder 4 znaki == F, bez zmiany",    !TBrowseSetBorder( browse, "1234" ) && Same( TBrowseGetBorder( browse ), "12345678" ) );
   Check( "TBrowseSetBorder \"\" i NULL: brak ramki",      TBrowseSetBorder( browse, "" ) && Same( TBrowseGetBorder( browse ), "" ) && TBrowseSetBorder( browse, "12345678" ) && TBrowseSetBorder( browse, NULL ) && Same( TBrowseGetBorder( browse ), "" ) );
   bordered = TBrowseNew( NIL, NIL, NIL, NIL, &badBorder );
   Check( "TBrowseNew ramka 4 znaki: brak ramki",         Same( TBrowseGetBorder( bordered ), "" ) );
   TBrowseFree( bordered );
   Check( "TBrowseSetColSep( NULL ) == \" \"",            TBrowseSetColSep( browse, "|" ) && TBrowseSetColSep( browse, NULL ) && Same( TBrowseGetColSep( browse ), " " ) );
   Check( "TBrowseSetNTop...NRight",                      TBrowseSetNTop( browse, 3 ) && TBrowseSetNLeft( browse, 4 ) && TBrowseSetNBottom( browse, 5 ) && TBrowseSetNRight( browse, 6 ) && TBrowseGetNTop( browse ) == 3 && TBrowseGetNRight( browse ) == 6 );
   Check( "TBrowseSet...Block",                           TBrowseSetSkipBlock( browse, Skip ) && TBrowseGetSkipBlock( browse ) == Skip && TBrowseSetGoTopBlock( browse, GoTop ) && TBrowseGetGoTopBlock( browse ) == GoTop && TBrowseSetGoBottomBlock( browse, GoBottom ) && TBrowseGetGoBottomBlock( browse ) == GoBottom );

   Check( "TBrowseAddColumn: A, C",                       TBrowseAddColumn( browse, a ) && TBrowseAddColumn( browse, c ) && TBrowseGetColCount( browse ) == 2 );
   Check( "TBrowseInsColumn( 2, B ): A, B, C",            TBrowseInsColumn( browse, 2, b ) && TBrowseGetColumn( browse, 1 ) == a && TBrowseGetColumn( browse, 2 ) == b && TBrowseGetColumn( browse, 3 ) == c );
   Check( "TBrowseInsColumn poza zakresem == F",          !TBrowseInsColumn( browse, 5, a ) && !TBrowseInsColumn( browse, 0, a ) && !TBrowseInsColumn( browse, 1, NULL ) );
   Check( "TBrowseGetColumn poza zakresem == NULL",       !TBrowseGetColumn( browse, 0 ) && !TBrowseGetColumn( browse, 4 ) );
   old = TBrowseDelColumn( browse, 2 );
   Check( "TBrowseDelColumn( 2 ) oddaje B: A, C",         old == b && TBrowseGetColCount( browse ) == 2 && TBrowseGetColumn( browse, 2 ) == c );
   Check( "TBrowseDelColumn poza zakresem == NULL",       !TBrowseDelColumn( browse, 3 ) && !TBrowseDelColumn( browse, 0 ) );
   old = TBrowseSetColumn( browse, 1, b );
   Check( "TBrowseSetColumn( 1, B ) oddaje A: B, C",      old == a && TBrowseGetColumn( browse, 1 ) == b );
   Check( "TBrowseSetColumn poza zakresem == NULL",       !TBrowseSetColumn( browse, 3, a ) && !TBrowseSetColumn( browse, 1, NULL ) );
   TBColumnFree( a );

   Check( "TBrowseGetKey: klawisze domyślne",             TBrowseGetKey( browse, K_DOWN ) && TBrowseGetKey( browse, K_ESC ) && TBrowseGetKey( browse, K_LBUTTONDOWN ) && !TBrowseGetKey( browse, K_F2 ) );
   Check( "TBrowseApplyKey( K_ESC ) == TBR_EXIT",         TBrowseApplyKey( browse, K_ESC ) == TBR_EXIT );
   Check( "TBrowseApplyKey( K_F2 ) == TBR_EXCEPTION",     TBrowseApplyKey( browse, K_F2 ) == TBR_EXCEPTION );
   Check( "TBrowseSetKey nowy klawisz oddaje NULL",       TBrowseSetKey( browse, K_F2, KeyCount ) == NULL && TBrowseApplyKey( browse, K_F2 ) == TBR_CONTINUE && keyCalls == 1 );
   Check( "TBrowseSetKey podmiana oddaje poprzedni",      TBrowseSetKey( browse, K_F2, KeyOther ) == KeyCount && TBrowseGetKey( browse, K_F2 ) == KeyOther );
   Check( "TBrowseSetKey( NULL ) usuwa klawisz",          TBrowseSetKey( browse, K_F2, NULL ) == KeyOther && !TBrowseGetKey( browse, K_F2 ) && TBrowseApplyKey( browse, K_F2 ) == TBR_EXCEPTION );
   Check( "Klawisz 0 bierze klawisze spoza słownika",     TBrowseSetKey( browse, 0, KeyOther ) == NULL && TBrowseApplyKey( browse, 'x' ) == TBR_EXIT && TBrowseApplyKey( browse, 'y' ) == TBR_CONTINUE );

   Check( "TBrowseSetStyle: nowy F, T, odczyt T",         !TBrowseSetStyle( browse, TBR_MODIFY, NIL ) && TBrowseSetStyle( browse, TBR_MODIFY, T ) && TBrowseSetStyle( browse, TBR_MODIFY, NIL ) );
   Check( "TBrowseSetStyle: TBR_CUSTOM, 0 i 4097 == F",    TBrowseSetStyle( browse, TBR_CUSTOM, T ) && !TBrowseSetStyle( browse, 0, T ) && !TBrowseSetStyle( browse, 4097, T ) );

   Check( "TBrowse NULL: Get 0/NULL, Set i metody F",     TBrowseGetColCount( NULL ) == 0 && !TBrowseGetColorSpec( NULL ) && !TBrowseSetNTop( NULL, 1 ) && !TBrowseAddColumn( NULL, c ) && !TBrowseStabilize( NULL ) && !TBrowseForceStable( NULL ) && !TBrowseDown( NULL ) && TBrowseApplyKey( NULL, K_DOWN ) == TBR_EXCEPTION && TBrowseHitTest( NULL, 0, 0 ) == HTNOWHERE );

   TBrowseFree( browse );
   TBrowseFree( styled );
   TBrowseFree( NULL );
}

/* ---------------------------------------------------------------------------------------------
   TBrowse on the screen: rows 2 to 11, a heading line, 9 data rows, 25 records
   --------------------------------------------------------------------------------------------- */

static void TestStabilize( void )
{
   static TABLE          table;
   const TBrowseInstance style = { .colorSpec = "W/B,N/W", .cargo = &table };
   TBrowse              *browse;
   TBColumn             *name;
   TBColumn             *amount;
   TBColumn             *even;
   int                   steps = 0;

   for( int i = 0; i < ROWS; ++i )
   {
      snprintf( table.names[ i ], sizeof( table.names[ i ] ), "Wiersz %d", i + 1 );
      table.amounts[ i ] = i * 10;
   }

   Scroll( NIL, NIL, NIL, NIL, 0, 0 );
   browse = TBrowseNew( 2, 0, 11, 40, &style );
   TBrowseSetSkipBlock( browse, Skip );
   TBrowseSetGoTopBlock( browse, GoTop );
   TBrowseSetGoBottomBlock( browse, GoBottom );
   name = TBColumnNewC( "Nazwa", Name, NULL );
   amount = TBColumnNewN( "Kwota", Amount, NULL );
   even = TBColumnNewL( "Parz.", Even, NULL );
   TBColumnSetCargo( name, &table );
   TBColumnSetCargo( amount, &table );
   TBColumnSetCargo( even, &table );
   TBColumnSetWidth( name, 12 );
   TBrowseAddColumn( browse, name );
   TBrowseAddColumn( browse, amount );
   TBrowseAddColumn( browse, even );

   Check( "Przed stabilizacją: stable F, HitTest NOWHERE", !TBrowseGetStable( browse ) && TBrowseHitTest( browse, 3, 1 ) == HTNOWHERE );
   while( !TBrowseStabilize( browse ) )
      ++steps;

   Check( "Stabilize: krok na wiersz, potem T",           steps == 9 && TBrowseGetStable( browse ) );
   Check( "rowCount 9 (10 wierszy - nagłówek)",           TBrowseGetRowCount( browse ) == 9 );
   Check( "Po stabilizacji: rowPos 1, rekord 1",          TBrowseGetRowPos( browse ) == 1 && table.current == 0 );
   Check( "TBrowseColWidth: 12, 10, 5",                   TBrowseColWidth( browse, 1 ) == 12 && TBrowseColWidth( browse, 2 ) == 10 && TBrowseColWidth( browse, 3 ) == 5 && TBrowseColWidth( browse, 4 ) == 0 );
   Check( "leftVisible 1, rightVisible 3",                TBrowseGetLeftVisible( browse ) == 1 && TBrowseGetRightVisible( browse ) == 3 );

   TBrowseDown( browse );
   TBrowseDown( browse );
   TBrowseDown( browse );
   Check( "TBrowseDown x3: niestabilny przed stabilizacją", !TBrowseGetStable( browse ) );
   TBrowseForceStable( browse );
   Check( "TBrowseDown x3: rowPos 4, rekord 4",           TBrowseGetRowPos( browse ) == 4 && table.current == 3 );

   TBrowsePageDown( browse );
   TBrowseForceStable( browse );
   Check( "TBrowsePageDown: rowPos 4, rekord 13",         TBrowseGetRowPos( browse ) == 4 && table.current == 12 );

   TBrowsePageUp( browse );
   TBrowseForceStable( browse );
   Check( "TBrowsePageUp: rowPos 4, rekord 4",            TBrowseGetRowPos( browse ) == 4 && table.current == 3 );

   TBrowseGoBottom( browse );
   TBrowseForceStable( browse );
   Check( "TBrowseGoBottom: rowPos 9, rekord 25",         TBrowseGetRowPos( browse ) == 9 && table.current == ROWS - 1 );
   TBrowseDown( browse );
   TBrowseForceStable( browse );
   Check( "Down na końcu: hitBottom T, rekord 25",        TBrowseGetHitBottom( browse ) && !TBrowseGetHitTop( browse ) && table.current == ROWS - 1 );

   TBrowseGoTop( browse );
   TBrowseForceStable( browse );
   Check( "TBrowseGoTop: rowPos 1, rekord 1, hitBottom F", TBrowseGetRowPos( browse ) == 1 && table.current == 0 && !TBrowseGetHitBottom( browse ) );
   TBrowseUp( browse );
   TBrowseForceStable( browse );
   Check( "Up na początku: hitTop T, rekord 1",           TBrowseGetHitTop( browse ) && table.current == 0 );

   TBrowseRight( browse );
   TBrowseForceStable( browse );
   Check( "TBrowseRight: colPos 2",                       TBrowseGetColPos( browse ) == 2 );
   TBrowseEnd( browse );
   TBrowseForceStable( browse );
   Check( "TBrowseEnd: colPos 3",                         TBrowseGetColPos( browse ) == 3 );
   TBrowseRight( browse );
   TBrowseForceStable( browse );
   Check( "TBrowseRight na końcu: colPos 3",              TBrowseGetColPos( browse ) == 3 );
   TBrowseHome( browse );
   TBrowseForceStable( browse );
   Check( "TBrowseHome: colPos 1",                        TBrowseGetColPos( browse ) == 1 );

   Check( "HitTest: nagłówek == HTHEADING",               TBrowseHitTest( browse, 2, 1 ) == HTHEADING );
   Check( "HitTest: wiersz 3, kolumna 2 == HTCELL",       TBrowseHitTest( browse, 5, 22 ) == HTCELL && TBrowseGetMRowPos( browse ) == 3 && TBrowseGetMColPos( browse ) == 2 );
   Check( "HitTest: separator == HTCOLSEP",               TBrowseHitTest( browse, 5, 18 ) == HTCOLSEP );
   Check( "HitTest: poza TBrowse == HTNOWHERE",           TBrowseHitTest( browse, 20, 1 ) == HTNOWHERE && TBrowseHitTest( browse, 5, 50 ) == HTNOWHERE );

   table.skips = 0;
   TBrowseRefreshAll( browse );
   Check( "TBrowseRefreshAll: niestabilny",               !TBrowseGetStable( browse ) );
   TBrowseForceStable( browse );
   Check( "TBrowseRefreshAll: wiersze czytane ponownie",  table.skips > 0 && TBrowseGetStable( browse ) && table.current == 0 );

   Check( "TBrowseSetNBottom: mniej wierszy",             TBrowseSetNBottom( browse, 6 ) && !TBrowseGetStable( browse ) );
   TBrowseForceStable( browse );
   Check( "rowCount 4 po zmianie nBottom",                TBrowseGetRowCount( browse ) == 4 );

   TBColumnSetHeading( amount, "Kwota\nw zł" );
   TBrowseConfigure( browse );
   TBrowseForceStable( browse );
   Check( "Nagłówek z \\n: rowCount 3",                   TBrowseGetRowCount( browse ) == 3 );

   TBrowseFree( browse );
   Scroll( NIL, NIL, NIL, NIL, 0, 0 );
   SetPos( 0, 0 );
}

/* ---------------------------------------------------------------------------------------------
   A browse of the table from row 2 to bottom and column 0 to right: Nazwa (width 12), Kwota
   (width 10) and Parz. (width 5); one heading line, so the data starts on row 3
   --------------------------------------------------------------------------------------------- */

static TBrowse *TableBrowse( TABLE *table, int bottom, int right, TBColumn *columns[ 3 ] )
{
   const TBrowseInstance style = { .colorSpec = "W/B,N/W,GR+/B,R/W", .cargo = table, .skipBlock = Skip, .goTopBlock = GoTop, .goBottomBlock = GoBottom };
   TBrowse              *browse;

   memset( table, 0, sizeof( *table ) );
   for( int i = 0; i < ROWS; ++i )
   {
      snprintf( table->names[ i ], sizeof( table->names[ i ] ), "Wiersz %d", i + 1 );
      table->amounts[ i ] = i * 10;
   }

   Scroll( NIL, NIL, NIL, NIL, 0, 0 );
   browse = TBrowseNew( 2, 0, bottom, right, &style );
   columns[ 0 ] = TBColumnNewC( "Nazwa", Name, NULL );
   columns[ 1 ] = TBColumnNewN( "Kwota", Amount, NULL );
   columns[ 2 ] = TBColumnNewL( "Parz.", Even, NULL );
   for( int i = 0; i < 3; ++i )
   {
      TBColumnSetCargo( columns[ i ], table );
      TBrowseAddColumn( browse, columns[ i ] );
   }

   TBColumnSetWidth( columns[ 0 ], 12 );
   TBrowseForceStable( browse );

   return browse;
}

// T: the cursor is on rowPos, colPos and the table on record (from 0)
static int CursorAt( TBrowse *browse, const TABLE *table, int rowPos, int colPos, int record )
{
   return TBrowseGetRowPos( browse ) == rowPos && TBrowseGetColPos( browse ) == colPos && table->current == record;
}

// T: the visible columns are left to right
static int Visible( TBrowse *browse, int left, int right )
{
   return TBrowseGetLeftVisible( browse ) == left && TBrowseGetRightVisible( browse ) == right;
}

// TBrowseApplyKey(), then the stabilization; T when the key gives TBR_CONTINUE
static int Key( TBrowse *browse, int key )
{
   int result = TBrowseApplyKey( browse, key );

   TBrowseForceStable( browse );

   return result == TBR_CONTINUE;
}

/* ---------------------------------------------------------------------------------------------
   The keys and the mouse: a browse 21 columns wide shows Nazwa alone or Kwota with Parz.
   --------------------------------------------------------------------------------------------- */

static void TestKeys( void )
{
   static TABLE table;
   TBColumn    *columns[ 3 ];
   TBrowse     *browse = TableBrowse( &table, 11, 20, columns );

   Check( "Wąski TBrowse: widać tylko kolumnę 1",         CursorAt( browse, &table, 1, 1, 0 ) && Visible( browse, 1, 1 ) );
   Check( "K_DOWN x2: rowPos 3, rekord 3",                Key( browse, K_DOWN ) && Key( browse, K_DOWN ) && CursorAt( browse, &table, 3, 1, 2 ) );
   Check( "K_UP: rowPos 2, rekord 2",                     Key( browse, K_UP ) && CursorAt( browse, &table, 2, 1, 1 ) );
   Check( "K_PGDN: rowPos 2, rekord 11",                  Key( browse, K_PGDN ) && CursorAt( browse, &table, 2, 1, 10 ) );
   Check( "K_PGUP: rowPos 2, rekord 2",                   Key( browse, K_PGUP ) && CursorAt( browse, &table, 2, 1, 1 ) );
   Check( "K_CTRL_PGDN: rowPos 9, rekord 25",             Key( browse, K_CTRL_PGDN ) && CursorAt( browse, &table, 9, 1, ROWS - 1 ) );
   Check( "K_CTRL_PGUP: rowPos 1, rekord 1",              Key( browse, K_CTRL_PGUP ) && CursorAt( browse, &table, 1, 1, 0 ) );

   Check( "K_RIGHT: colPos 2, widać kolumny 2-3",         Key( browse, K_RIGHT ) && TBrowseGetColPos( browse ) == 2 && Visible( browse, 2, 3 ) );
   Check( "K_END: colPos 3 (ostatnia widoczna)",          Key( browse, K_END ) && TBrowseGetColPos( browse ) == 3 && Visible( browse, 2, 3 ) );
   Check( "K_HOME: colPos 2 (pierwsza widoczna)",         Key( browse, K_HOME ) && TBrowseGetColPos( browse ) == 2 );
   Check( "K_LEFT x1: colPos 1, widać kolumnę 1",         Key( browse, K_LEFT ) && TBrowseGetColPos( browse ) == 1 && Visible( browse, 1, 1 ) );
   Check( "K_CTRL_END: colPos 3, widać kolumny 2-3",      Key( browse, K_CTRL_END ) && TBrowseGetColPos( browse ) == 3 && Visible( browse, 2, 3 ) );
   Check( "K_CTRL_HOME: colPos 1, widać kolumnę 1",       Key( browse, K_CTRL_HOME ) && TBrowseGetColPos( browse ) == 1 && Visible( browse, 1, 1 ) );
   Check( "K_CTRL_RIGHT: widok w prawo, colPos 2",        Key( browse, K_CTRL_RIGHT ) && TBrowseGetColPos( browse ) == 2 && Visible( browse, 2, 3 ) );
   Check( "K_CTRL_LEFT: widok w lewo, colPos 1",          Key( browse, K_CTRL_LEFT ) && TBrowseGetColPos( browse ) == 1 && Visible( browse, 1, 1 ) );
   Check( "TBrowseLeft na początku: colPos 1",            TBrowseLeft( browse ) && TBrowseForceStable( browse ) && TBrowseGetColPos( browse ) == 1 );

   MSetPos( 6, 8 );
   Check( "Klik w komórkę: rowPos 4, rekord 4",           Key( browse, K_LBUTTONDOWN ) && CursorAt( browse, &table, 4, 1, 3 ) );
   MSetPos( 2, 8 );
   Check( "Klik w nagłówek: TBR_EXCEPTION",               TBrowseApplyKey( browse, K_LBUTTONDOWN ) == TBR_EXCEPTION && CursorAt( browse, &table, 4, 1, 3 ) );

   // 26 columns wide with Nazwa frozen: Nazwa and one of the other two
   TBrowseSetNRight( browse, 25 );
   TBrowseSetFreeze( browse, 1 );
   TBrowseForceStable( browse );
   Check( "freeze 1: widać kolumny 1 i 2",                TBrowseGetLeftVisible( browse ) == 2 && TBrowseGetRightVisible( browse ) == 2 && TBrowseHitTest( browse, 3, 5 ) == HTCELL && TBrowseGetMColPos( browse ) == 1 );
   Check( "freeze 1, K_CTRL_RIGHT: kolumny 1 i 3",        Key( browse, K_CTRL_RIGHT ) && Visible( browse, 3, 3 ) && TBrowseGetColPos( browse ) == 1 && TBrowseHitTest( browse, 3, 5 ) == HTCELL && TBrowseGetMColPos( browse ) == 1 );
   Check( "freeze 1, K_CTRL_LEFT: z powrotem 1 i 2",      Key( browse, K_CTRL_LEFT ) && Visible( browse, 2, 2 ) );
   Check( "freeze 1, K_CTRL_LEFT dalej bez zmian",        Key( browse, K_CTRL_LEFT ) && Visible( browse, 2, 2 ) );
   Check( "freeze 1, K_RIGHT x2: colPos 3",               Key( browse, K_RIGHT ) && Key( browse, K_RIGHT ) && TBrowseGetColPos( browse ) == 3 && Visible( browse, 3, 3 ) );

   TBrowseFree( browse );
}

/* ---------------------------------------------------------------------------------------------
   What the browse draws: 41 columns wide, the columns in the middle: Nazwa from column 6,
   separator 18, Kwota 19 to 28 (numbers to the right), separator 29, Parz. 30 to 34 ("T" or "F"
   in column 32); the heading on row 2, the data on rows 3 to 8
   --------------------------------------------------------------------------------------------- */

static void TestDisplay( void )
{
   static TABLE  table;
   static const int rect[ 4 ] = { 2, 1, 2, 3 };
   static const int colors[ 2 ] = { 3, 4 };
   TBColumn     *columns[ 3 ];
   TBrowse      *browse = TableBrowse( &table, 8, 40, columns );

   Check( "Nagłówek \"Nazwa\" od kolumny 6",                ScreenText( 2, 6, "Nazwa" ) && ScreenColor( 2, 6, 10, STANDARD ) );
   Check( "Wiersz 1: \"Wiersz 1\" podświetlony",            ScreenText( 3, 6, "Wiersz 1" ) && ScreenColor( 3, 6, 17, SELECTED ) );
   Check( "Separator kolumn w kolumnie 18",               ScreenCell( 3, 18, F ) == ' ' && ScreenCell( 3, 18, T ) == STANDARD );
   Check( "Kwota do prawej: \"0\" i \"10\"",                  ScreenCell( 3, 28, F ) == '0' && ScreenText( 4, 27, "10" ) && ScreenColor( 4, 19, 28, STANDARD ) );
   Check( "Parz. na środku: \"T\" i \"F\" w kolumnie 32",     ScreenCell( 3, 32, F ) == 'T' && ScreenCell( 4, 32, F ) == 'F' );
   Check( "Kursor na podświetlonej komórce",              Row() == 3 && Col() == 6 );

   Check( "TBrowseDeHilite: kolor zwykły",                TBrowseDeHilite( browse ) && ScreenColor( 3, 6, 17, STANDARD ) );
   Check( "TBrowseHilite: znów podświetlona",             TBrowseHilite( browse ) && ScreenColor( 3, 6, 17, SELECTED ) && Row() == 3 && Col() == 6 );

   Check( "TBrowseColorRect: wiersz 2 w kolorze 3",       TBrowseColorRect( browse, rect, colors ) && TBrowseForceStable( browse ) && ScreenColor( 4, 6, 17, THIRD ) && ScreenColor( 4, 19, 28, THIRD ) && ScreenColor( 3, 6, 17, SELECTED ) );

   TBColumnSetColorBlock( columns[ 1 ], HighAmount );
   TBrowseRefreshAll( browse );
   TBrowseForceStable( browse );
   Check( "colorBlock: kwota 30 w kolorze 4, 0 zwykła",   ScreenColor( 6, 19, 28, FOURTH ) && ScreenColor( 3, 19, 28, STANDARD ) && ScreenColor( 4, 6, 17, STANDARD ) );

   TBColumnSetPicture( columns[ 0 ], "@!" );
   TBrowseConfigure( browse );
   TBrowseForceStable( browse );
   Check( "picture \"@!\": \"WIERSZ 1\"",                   ScreenText( 3, 6, "WIERSZ 1" ) && ScreenText( 4, 6, "WIERSZ 2" ) );

   snprintf( table.names[ 0 ], sizeof( table.names[ 0 ] ), "Nowy" );
   snprintf( table.names[ 1 ], sizeof( table.names[ 1 ] ), "Inny" );
   TBrowseRefreshCurrent( browse );
   TBrowseForceStable( browse );
   Check( "TBrowseRefreshCurrent: tylko bieżący wiersz",  ScreenText( 3, 6, "NOWY    " ) && ScreenText( 4, 6, "WIERSZ 2" ) );

   DispOutAt( 2, 6, "XXXXX", NULL );
   table.skips = 0;
   TBrowseInvalidate( browse );
   TBrowseForceStable( browse );
   Check( "TBrowseInvalidate: rysuje bez czytania",       ScreenText( 2, 6, "Nazwa" ) && ScreenText( 4, 6, "WIERSZ 2" ) && table.skips == 0 );

   Check( "TBrowseSetAutoLite( F ): bez podświetlenia",   TBrowseSetAutoLite( browse, F ) && TBrowseForceStable( browse ) && !TBrowseGetAutoLite( browse ) && ScreenColor( 3, 6, 17, STANDARD ) );
   TBrowseSetAutoLite( browse, T );
   TBrowseSetRowPos( browse, 3 );
   TBrowseSetColPos( browse, 2 );
   TBrowseForceStable( browse );
   Check( "SetRowPos 3, SetColPos 2: komórka 5, 19",      CursorAt( browse, &table, 3, 2, 2 ) && ScreenColor( 5, 19, 28, SELECTED ) && ScreenColor( 3, 6, 17, STANDARD ) && Row() == 5 && Col() == 19 );

   Check( "TBrowseSetColorSpec \"W/N,N/W\"",                TBrowseSetColorSpec( browse, "W/N,N/W" ) && TBrowseForceStable( browse ) && ScreenColor( 2, 6, 10, 0x07 ) && ScreenColor( 5, 19, 28, SELECTED ) );

   Check( "TBrowseSetMessage",                            TBrowseSetMessage( browse, "Wybierz" ) && Same( TBrowseGetMessage( browse ), "Wybierz" ) && TBrowseSetMessage( browse, NULL ) && Same( TBrowseGetMessage( browse ), "" ) );
   Check( "TBColumnSetPreBlock i SetPostBlock",           TBColumnSetPreBlock( columns[ 0 ], Always ) && TBColumnGetPreBlock( columns[ 0 ] ) == Always && TBColumnSetPostBlock( columns[ 0 ], Always ) && TBColumnGetPostBlock( columns[ 0 ] ) == Always );

   Check( "TBrowseSetHeadSep i SetFootSep",               TBrowseSetHeadSep( browse, "═" ) && TBrowseSetFootSep( browse, "-" ) && Same( TBrowseGetHeadSep( browse ), "═" ) && Same( TBrowseGetFootSep( browse ), "-" ) );
   TBrowseForceStable( browse );
   Check( "Separatory: rowCount 4 (6 - 2 linie)",         TBrowseGetRowCount( browse ) == 4 );
   Check( "headSep '═' w wierszu 3 na całej szerokości",  ScreenCell( 3, 0, F ) == 0x2550 && ScreenCell( 3, 18, F ) == 0x2550 && ScreenCell( 3, 40, F ) == 0x2550 );
   Check( "footSep '-' w wierszu 8",                      ScreenCell( 8, 0, F ) == '-' && ScreenCell( 8, 40, F ) == '-' );
   Check( "TBrowseSetFootSep( NULL ) == \"\"",              TBrowseSetFootSep( browse, NULL ) && Same( TBrowseGetFootSep( browse ), "" ) && TBrowseForceStable( browse ) && TBrowseGetRowCount( browse ) == 5 );

   Check( "TBrowse NULL: nowe metody F",                  !TBrowseHilite( NULL ) && !TBrowseDeHilite( NULL ) && !TBrowseColorRect( NULL, rect, colors ) && !TBrowseInvalidate( NULL ) && !TBrowseRefreshCurrent( NULL ) && !TBrowsePanLeft( NULL ) && !TBrowsePanRight( NULL ) && !TBrowsePanHome( NULL ) && !TBrowsePanEnd( NULL ) && !TBrowseLeft( NULL ) && !TBrowseSetAutoLite( NULL, T ) && !TBrowseSetRowPos( NULL, 1 ) && !TBrowseSetColPos( NULL, 1 ) );

   TBrowseFree( browse );
   Scroll( NIL, NIL, NIL, NIL, 0, 0 );
   SetPos( 0, 0 );
}

int main( void )
{
   char text[ 64 ];

   TestColumn();
   TestBrowse();
   TestStabilize();
   TestKeys();
   TestDisplay();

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
