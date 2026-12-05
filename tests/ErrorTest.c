/*
 * Copyright (c) 2024-2026 xDev-Language
 *
 * Library...: xDev-WTUI
 * File......: ErrorTest.c
 *
 */

// The checks of Error: the values of ErrorNew(), the NULL object, the instance variables, args
// as an array kept by reference, the texts copied, NIL for the codes, the values that are
// refused. The results are shown at the end.

#include "xdev-wtui.h"
#include "xdev-wtui-classes.h"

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
   The checks
   --------------------------------------------------------------------------------------------- */

static void TestNew( void )
{
   int                 cargo = 0;
   ITEM               *array = ItemArrayNew( 2 );
   ITEM               *number = ItemPutNI( ItemNew( NULL ), 7 );
   const ErrorInstance full = { .args = array, .canDefault = T, .canRetry = T, .canSubstitute = T, .cargo = &cargo, .description = "Open error", .filename = "dane.dbf",
                                .genCode = EG_OPEN, .operation = "USE", .osCode = 2, .subCode = 1001, .subSystem = "BASE", .tries = 1 };
   const ErrorInstance odd = { .args = number, .genCode = NIL, .osCode = NIL, .subCode = NIL, .tries = -3 };
   Error              *error = ErrorNew( NULL );

   Check( "New: obiekt",                             error != NULL );
   Check( "New: args NIL",                           ErrorGetArgs( error ) == NULL );
   Check( "New: canDefault, canRetry, canSubst. F",  !ErrorGetCanDefault( error ) && !ErrorGetCanRetry( error ) && !ErrorGetCanSubstitute( error ) );
   Check( "New: cargo NULL",                         ErrorGetCargo( error ) == NULL );
   Check( "New: description, filename \"\"",         Same( ErrorGetDescription( error ), "" ) && Same( ErrorGetFilename( error ), "" ) );
   Check( "New: operation, subSystem \"\"",          Same( ErrorGetOperation( error ), "" ) && Same( ErrorGetSubSystem( error ), "" ) );
   Check( "New: genCode, osCode, subCode 0",         ErrorGetGenCode( error ) == 0 && ErrorGetOsCode( error ) == 0 && ErrorGetSubCode( error ) == 0 );
   Check( "New: tries 0, severity ES_ERROR",         ErrorGetTries( error ) == 0 && ErrorGetSeverity( error ) == ES_ERROR );
   ErrorFree( error );

   error = ErrorNew( &full );
   Check( "instance: args, canDefault, canRetry",    ItemType( ErrorGetArgs( error ) ) == IT_ARRAY && ArrayLen( ErrorGetArgs( error ) ) == 2 && ErrorGetArgs( error ) != array && ErrorGetCanDefault( error ) && ErrorGetCanRetry( error ) );
   Check( "instance: canSubstitute, cargo",          ErrorGetCanSubstitute( error ) && ErrorGetCargo( error ) == &cargo );
   Check( "instance: description, filename",         Same( ErrorGetDescription( error ), "Open error" ) && Same( ErrorGetFilename( error ), "dane.dbf" ) );
   Check( "instance: genCode, operation, osCode",    ErrorGetGenCode( error ) == EG_OPEN && Same( ErrorGetOperation( error ), "USE" ) && ErrorGetOsCode( error ) == 2 );
   Check( "instance: subCode, subSystem, tries",     ErrorGetSubCode( error ) == 1001 && Same( ErrorGetSubSystem( error ), "BASE" ) && ErrorGetTries( error ) == 1 );
   Check( "instance: severity ES_ERROR",             ErrorGetSeverity( error ) == ES_ERROR );
   ErrorFree( error );
   error = ErrorNew( &odd );
   Check( "instance args liczba: NIL",               ErrorGetArgs( error ) == NULL );
   Check( "instance NIL: genCode, osCode, subCode 0", ErrorGetGenCode( error ) == 0 && ErrorGetOsCode( error ) == 0 && ErrorGetSubCode( error ) == 0 );
   Check( "instance tries ujemne: 0",                ErrorGetTries( error ) == 0 );
   ErrorFree( error );
   ItemRelease( array );
   ItemRelease( number );
   ErrorFree( NULL );
   Check( "Free NULL: bez błędu",                    1 );
}

static void TestNull( void )
{
   int cargo = 0;

   Check( "Get… NULL: NULL, F, 0",                   ErrorGetArgs( NULL ) == NULL && !ErrorGetCanDefault( NULL ) && !ErrorGetCanRetry( NULL ) && !ErrorGetCanSubstitute( NULL ) && ErrorGetCargo( NULL ) == NULL );
   Check( "Get… NULL: teksty NULL",                  !ErrorGetDescription( NULL ) && !ErrorGetFilename( NULL ) && !ErrorGetOperation( NULL ) && !ErrorGetSubSystem( NULL ) );
   Check( "Get… NULL: kody 0",                       ErrorGetGenCode( NULL ) == 0 && ErrorGetOsCode( NULL ) == 0 && ErrorGetSeverity( NULL ) == 0 && ErrorGetSubCode( NULL ) == 0 && ErrorGetTries( NULL ) == 0 );
   Check( "Set… NULL: F (1)",                        !ErrorSetArgs( NULL, NULL ) && !ErrorSetCanDefault( NULL, T ) && !ErrorSetCanRetry( NULL, T ) && !ErrorSetCanSubstitute( NULL, T ) && !ErrorSetCargo( NULL, &cargo ) );
   Check( "Set… NULL: F (2)",                        !ErrorSetDescription( NULL, "x" ) && !ErrorSetFilename( NULL, "x" ) && !ErrorSetOperation( NULL, "x" ) && !ErrorSetSubSystem( NULL, "x" ) );
   Check( "Set… NULL: F (3)",                        !ErrorSetGenCode( NULL, 1 ) && !ErrorSetOsCode( NULL, 1 ) && !ErrorSetSeverity( NULL, ES_WARNING ) && !ErrorSetSubCode( NULL, 1 ) && !ErrorSetTries( NULL, 1 ) );
}

static void TestArgs( void )
{
   Error *error = ErrorNew( NULL );
   ITEM  *array = ItemArrayNew( 2 );
   ITEM  *nil = ItemNew( NULL );
   ITEM  *number = ItemPutNI( ItemNew( NULL ), 7 );

   ArraySetNI( array, 1, 10 );
   ArraySetC( array, 2, "abc" );

   Check( "SetArgs tablica: T",                      ErrorSetArgs( error, array ) );
   Check( "GetArgs: tablica 2 elementy",             ItemType( ErrorGetArgs( error ) ) == IT_ARRAY && ArrayLen( ErrorGetArgs( error ) ) == 2 );
   Check( "GetArgs: elementy 10, \"abc\"",           ArrayGetNI( ErrorGetArgs( error ), 1 ) == 10 && Same( ArrayGetCPtr( ErrorGetArgs( error ), 2 ), "abc" ) );
   Check( "GetArgs: własny ITEM, nie ten sam",       ErrorGetArgs( error ) != array );

   ArraySetNI( array, 1, 20 );
   Check( "Args przez referencję: zmiana widoczna",  ArrayGetNI( ErrorGetArgs( error ), 1 ) == 20 );

   ItemRelease( array );
   Check( "Args po ItemRelease źródła: zostaje",     ArrayLen( ErrorGetArgs( error ) ) == 2 && ArrayGetNI( ErrorGetArgs( error ), 1 ) == 20 );

   Check( "SetArgs liczba: F",                       !ErrorSetArgs( error, number ) );
   Check( "SetArgs liczba: args bez zmian",          ArrayLen( ErrorGetArgs( error ) ) == 2 );

   Check( "SetArgs item NIL: T, args NIL",           ErrorSetArgs( error, nil ) && ErrorGetArgs( error ) == NULL );

   array = ItemArrayNew( 1 );
   ErrorSetArgs( error, array );
   ItemRelease( array );
   Check( "SetArgs NULL: T, args NIL",               ErrorSetArgs( error, NULL ) && ErrorGetArgs( error ) == NULL );

   ItemRelease( nil );
   ItemRelease( number );
   ErrorFree( error );
}

static void TestVariables( void )
{
   Error *error = ErrorNew( NULL );
   int    cargo = 0;
   char   text[ 16 ];

   Check( "SetCanDefault T",                         ErrorSetCanDefault( error, T ) && ErrorGetCanDefault( error ) );
   Check( "SetCanRetry T",                           ErrorSetCanRetry( error, T ) && ErrorGetCanRetry( error ) );
   Check( "SetCanSubstitute T (bez wykluczania)",    ErrorSetCanSubstitute( error, T ) && ErrorGetCanSubstitute( error ) && ErrorGetCanDefault( error ) && ErrorGetCanRetry( error ) );
   Check( "SetCanDefault 5: T",                      ErrorSetCanDefault( error, 5 ) && ErrorGetCanDefault( error ) == T );
   Check( "SetCanRetry F",                           ErrorSetCanRetry( error, F ) && !ErrorGetCanRetry( error ) );
   Check( "SetCargo",                                ErrorSetCargo( error, &cargo ) && ErrorGetCargo( error ) == &cargo );

   snprintf( text, sizeof( text ), "Zero" );
   Check( "SetDescription: kopia",                   ErrorSetDescription( error, text ) && Same( ErrorGetDescription( error ), "Zero" ) );
   text[ 0 ] = 'X';
   Check( "SetDescription: kopia niezależna",        Same( ErrorGetDescription( error ), "Zero" ) );
   Check( "SetDescription: własny tekst",            ErrorSetDescription( error, ErrorGetDescription( error ) ) && Same( ErrorGetDescription( error ), "Zero" ) );
   Check( "SetDescription NULL: \"\"",               ErrorSetDescription( error, NULL ) && Same( ErrorGetDescription( error ), "" ) );
   Check( "SetFilename UTF-8",                       ErrorSetFilename( error, "żółw.dbf" ) && Same( ErrorGetFilename( error ), "żółw.dbf" ) );
   Check( "SetFilename NULL: \"\"",                  ErrorSetFilename( error, NULL ) && Same( ErrorGetFilename( error ), "" ) );
   Check( "SetOperation",                            ErrorSetOperation( error, "/" ) && Same( ErrorGetOperation( error ), "/" ) );
   Check( "SetOperation NULL: \"\"",                 ErrorSetOperation( error, NULL ) && Same( ErrorGetOperation( error ), "" ) );
   Check( "SetSubSystem",                            ErrorSetSubSystem( error, "BASE" ) && Same( ErrorGetSubSystem( error ), "BASE" ) );
   Check( "SetSubSystem NULL: \"\"",                 ErrorSetSubSystem( error, NULL ) && Same( ErrorGetSubSystem( error ), "" ) );

   Check( "SetGenCode EG_ZERODIV",                   ErrorSetGenCode( error, EG_ZERODIV ) && ErrorGetGenCode( error ) == EG_ZERODIV );
   Check( "SetGenCode NIL: 0",                       ErrorSetGenCode( error, NIL ) && ErrorGetGenCode( error ) == 0 );
   Check( "SetOsCode 32",                            ErrorSetOsCode( error, 32 ) && ErrorGetOsCode( error ) == 32 );
   Check( "SetOsCode NIL: 0",                        ErrorSetOsCode( error, NIL ) && ErrorGetOsCode( error ) == 0 );
   Check( "SetSubCode 1340",                         ErrorSetSubCode( error, 1340 ) && ErrorGetSubCode( error ) == 1340 );
   Check( "SetSubCode -1",                           ErrorSetSubCode( error, -1 ) && ErrorGetSubCode( error ) == -1 );
   Check( "SetSubCode NIL: 0",                       ErrorSetSubCode( error, NIL ) && ErrorGetSubCode( error ) == 0 );

   Check( "SetSeverity ES_WHOCARES",                 ErrorSetSeverity( error, ES_WHOCARES ) && ErrorGetSeverity( error ) == ES_WHOCARES );
   Check( "SetSeverity ES_CATASTROPHIC",             ErrorSetSeverity( error, ES_CATASTROPHIC ) && ErrorGetSeverity( error ) == ES_CATASTROPHIC );
   Check( "SetSeverity 4: F, bez zmian",             !ErrorSetSeverity( error, 4 ) && ErrorGetSeverity( error ) == ES_CATASTROPHIC );
   Check( "SetSeverity -1: F",                       !ErrorSetSeverity( error, -1 ) && ErrorGetSeverity( error ) == ES_CATASTROPHIC );
   Check( "SetSeverity NIL: F",                      !ErrorSetSeverity( error, NIL ) && ErrorGetSeverity( error ) == ES_CATASTROPHIC );

   Check( "SetTries 3",                              ErrorSetTries( error, 3 ) && ErrorGetTries( error ) == 3 );
   Check( "SetTries -1: F, bez zmian",               !ErrorSetTries( error, -1 ) && ErrorGetTries( error ) == 3 );
   Check( "SetTries NIL: 0",                         ErrorSetTries( error, NIL ) && ErrorGetTries( error ) == 0 );

   ErrorFree( error );
}

static void TestConstants( void )
{
   Check( "ES_: 0, 1, 2, 3",                         ES_WHOCARES == 0 && ES_WARNING == 1 && ES_ERROR == 2 && ES_CATASTROPHIC == 3 );
   Check( "EG_: ARG 1, ZERODIV 5, MEM 11",           EG_ARG == 1 && EG_ZERODIV == 5 && EG_MEM == 11 );
   Check( "EG_: OPEN 21, PRINT 25, LOCK 41",         EG_OPEN == 21 && EG_PRINT == 25 && EG_LOCK == 41 );
}

int main( void )
{
   char text[ 64 ];

   SetColor( "W/N,N/W,N/N,N/N,N/W" );
   Scroll( NIL, NIL, NIL, NIL, 0, 0 );
   TestNew();
   TestNull();
   TestArgs();
   TestVariables();
   TestConstants();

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
