/*
 * Copyright (c) 2024-2026 xDev-Language
 *
 * Library...: xDev-WTUI
 * File......: Transform.c
 *
 */

// The checks of TransformC(), TransformD(), TransformL() and TransformN(): templates, functions
// and the numbers with no template, with Set( _SET_DECIMALS ) and Set( _SET_FIXED ).

#include "xdev-wtui.h"
#include "xdev-wtui-set.h"

#include <stdio.h>
#include <string.h>

#define PAGE_LINES 20

static int failures = 0;
static int lines = 0;

// Pause after a full page and start the next one on a clear screen
static void Page( void )
{
   if( lines < PAGE_LINES )
      return;

   SetPos( MaxRow(), 0 );
   DispOut( "Naciśnij klawisz: następna strona", "N/W" );
   Inkey( 0, NIL );
   Scroll( NIL, NIL, NIL, NIL, 0, 0 );
   SetPos( 0, 0 );
   lines = 0;
}

// Display the result of one check: the call, the result and, when wrong, the expected text
static void Check( const char *call, const char *result, const char *expected )
{
   char  text[ 256 ];
   xBool passed = strcmp( result, expected ) == 0;

   Page();
   if( passed )
      snprintf( text, sizeof( text ), "OK   %s == \"%s\"", call, result );
   else
      snprintf( text, sizeof( text ), "BŁĄD %s == \"%s\", oczekiwane \"%s\"", call, result, expected );

   QOut( text );
   ++lines;
   if( !passed )
      ++failures;
}

static void TestText( void )
{
   Check( "TransformC( \"to upper\", \"@!\" )",            TransformC( "to upper", "@!" ), "TO UPPER" );
   Check( "TransformC( \"zażółć\", \"@!\" )",              TransformC( "zażółć", "@!" ), "ZAŻÓŁĆ" );
   Check( "TransformC( \"ąćęłńóśźż\", \"@!\" )",        TransformC( "ąćęłńóśźż", "@!" ), "ĄĆĘŁŃÓŚŹŻ" );
   Check( "TransformC( \"abc\", \"!!!\" )",                TransformC( "abc", "!!!" ), "ABC" );
   Check( "TransformC( \"abc\", \"!XX\" )",                TransformC( "abc", "!XX" ), "Abc" );
   Check( "TransformC( \"abcdef\", \"XX\" )",              TransformC( "abcdef", "XX" ), "ab" );
   Check( "TransformC( \"1234567890\", \"@R 999-999-9999\" )", TransformC( "1234567890", "@R 999-999-9999" ), "123-456-7890" );
   Check( "TransformC( \"12345678\", \"@R 99/99/9999\" )", TransformC( "12345678", "@R 99/99/9999" ), "12/34/5678" );
   Check( "TransformC( \"abcdef\", \"@S3\" )",             TransformC( "abcdef", "@S3" ), "abc" );
   Check( "TransformC( \"abc\", NULL )",                   TransformC( "abc", NULL ), "abc" );
   Check( "TransformC( \"abc\", \"\" )",                   TransformC( "abc", "" ), "abc" );
   Check( "TransformC( NULL, \"@!\" )",                    TransformC( NULL, "@!" ), "" );
}

static void TestNumber( void )
{
   Check( "TransformN( 123456, \"$999,999\" )",            TransformN( 123456, "$999,999" ), "$123,456" );
   Check( "TransformN( 1234.5, \"9,999.99\" )",            TransformN( 1234.5, "9,999.99" ), "1,234.50" );
   Check( "TransformN( 1234.5, \"@E 9,999.99\" )",         TransformN( 1234.5, "@E 9,999.99" ), "1.234,50" );
   Check( "TransformN( 12, \"999\" )",                     TransformN( 12, "999" ), " 12" );
   Check( "TransformN( -12, \"999\" )",                    TransformN( -12, "999" ), "-12" );
   Check( "TransformN( 12.345, \"99.99\" )",               TransformN( 12.345, "99.99" ), "12.35" );
   Check( "TransformN( 0.5, \".99\" )",                    TransformN( 0.5, ".99" ), ".50" );
   Check( "TransformN( 1234, \"99\" )",                    TransformN( 1234, "99" ), "**" );
   Check( "TransformN( 12, \"***9\" )",                    TransformN( 12, "***9" ), "**12" );
   Check( "TransformN( 0, \"@Z 999\" )",                   TransformN( 0, "@Z 999" ), "   " );
   Check( "TransformN( 5, \"@Z 999\" )",                   TransformN( 5, "@Z 999" ), "  5" );
   Check( "TransformN( 12, \"@B 9999\" )",                 TransformN( 12, "@B 9999" ), "12  " );
   Check( "TransformN( 5, \"@C 9\" )",                     TransformN( 5, "@C 9" ), "5 CR" );
   Check( "TransformN( -5, \"@X 9\" )",                    TransformN( -5, "@X 9" ), "5 DB" );
   Check( "TransformN( -5, \"@( 999\" )",                  TransformN( -5, "@( 999" ), "( 5)" );
   Check( "TransformN( -5, \"@) 999\" )",                  TransformN( -5, "@) 999" ), " (5)" );
   Check( "TransformN( 12, NULL )",                        TransformN( 12, NULL ), "        12" );
   Check( "TransformN( 12.5, NULL )",                      TransformN( 12.5, NULL ), "        12.50" );
   Check( "TransformN( -12.5, NULL )",                     TransformN( -12.5, NULL ), "       -12.50" );
   Check( "TransformN( 1234.5, \"@E\" )",                  TransformN( 1234.5, "@E" ), "      1234,50" );

   Check( "Set( _SET_DECIMALS ) domyślnie 2",              Set( _SET_DECIMALS, 4 ) == 2 ? "2" : "?", "2" );
   Check( "DECIMALS 4: TransformN( 12.5, NULL )",          TransformN( 12.5, NULL ), "        12.5000" );
   Set( _SET_DECIMALS, 2 );
   Check( "Set( _SET_FIXED ) domyślnie F",                 Set( _SET_FIXED, T ) == 0 ? "F" : "T", "F" );
   Check( "FIXED: TransformN( 12, NULL )",                 TransformN( 12, NULL ), "        12.00" );
   Set( _SET_FIXED, F );
   Check( "Bez FIXED: TransformN( 12, NULL )",             TransformN( 12, NULL ), "        12" );
}

static void TestLogical( void )
{
   Check( "TransformL( T, NULL )",                         TransformL( T, NULL ), "T" );
   Check( "TransformL( F, \"L\" )",                        TransformL( F, "L" ), "F" );
   Check( "TransformL( T, \"Y\" )",                        TransformL( T, "Y" ), "Y" );
   Check( "TransformL( F, \"Y\" )",                        TransformL( F, "Y" ), "N" );
   Check( "TransformL( T, \"@R [L]\" )",                   TransformL( T, "@R [L]" ), "[T]" );
}

static void TestDate( void )
{
   int  date = CToD( "12/31/26" );
   char empty[ 16 ];

   snprintf( empty, sizeof( empty ), "%s", DToC( 0 ) );
   Check( "TransformD( CToD( \"12/31/26\" ), NULL )",      TransformD( date, NULL ), "12/31/26" );
   Check( "TransformD( CToD( \"12/31/26\" ), \"@E\" )",    TransformD( date, "@E" ), "31/12/26" );
   Check( "TransformD( CToD( \"12/31/26\" ), \"@D\" )",    TransformD( date, "@D" ), "12/31/26" );
   Check( "TransformD( 0, NULL ) == DToC( 0 )",            TransformD( 0, NULL ), empty );
}

int main( void )
{
   char text[ 64 ];

   TestText();
   TestNumber();
   TestLogical();
   TestDate();

   Page();
   snprintf( text, sizeof( text ), "%s: %d błędów", IIF( failures, "BŁĄD", "OK" ), failures );
   QOut( text );

   SetPos( MaxRow(), 0 );
   DispOut( "Naciśnij klawisz: koniec", "N/W" );
   Inkey( 0, NIL );

   return IIF( failures, 1, 0 );
}
