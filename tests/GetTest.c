/*
 * Copyright (c) 2024-2026 xDev-Language
 *
 * Library...: xDev-WTUI
 * File......: GetTest.c
 *
 */

// The checks of Get and GetSys: instance variables, the focus and the editing buffer of the four
// types, pictures, editing, moves, HitTest, and ReadModal() with keys given by GtSetKeyRead(). The
// Gets draw on the screen while the checks run, so the results are kept and shown at the end.

#include "xdev-wtui.h"
#include "xdev-wtui-classes.h"
#include "xdev-wtui-inkey.h"
#include "xdev-wtui-set.h"

#include <stdio.h>
#include <string.h>

#define PAGE_LINES  20
#define MAX_RESULTS 256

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
   The keys of ReadModal(): GtSetKeyRead() gives them one by one, then Esc
   --------------------------------------------------------------------------------------------- */

static const int *script;
static int        scriptPos;

static int ScriptKey( int value )
{
   ( void )value;

   return script[ scriptPos ] ? script[ scriptPos++ ] : K_ESC;
}

static void Script( const int *keys )
{
   script = keys;
   scriptPos = 0;
   GtSetKeyRead( ScriptKey );
}

/* ---------------------------------------------------------------------------------------------
   The blocks
   --------------------------------------------------------------------------------------------- */

static int whenCalls = 0;

static xBool Never( Get *get )
{
   ( void )get;
   ++whenCalls;

   return F;
}

static int whenOnce = 0;

// when that counts its calls and lets the Get in
static xBool Counted( Get *get )
{
   ( void )get;
   ++whenOnce;

   return T;
}

static xBool InRange( Get *get )
{
   return RangeCheckN( get, 1, 100 );
}

static int readerCalls = 0;

static void Reader( Get *get, Get *getList[], int count, TopBarMenu *menu, int msgRow, int msgLeft, int msgRight, const char *msgColor )
{
   ++readerCalls;
   GetReader( get, getList, count, menu, msgRow, msgLeft, msgRight, msgColor );
}

/* ---------------------------------------------------------------------------------------------
   The blocks of SetKey()
   --------------------------------------------------------------------------------------------- */

static char keyVar[ 16 ];
static char keyValue[ 16 ];

// Keeps ReadVar() and the variable (the cargo) as the block sees them; takes the key
static xBool KeyKeep( const char *readVar, void *cargo )
{
   snprintf( keyVar, sizeof( keyVar ), "%s", readVar );
   snprintf( keyValue, sizeof( keyValue ), "%s", ( const char * )cargo );

   return T;
}

// Counts its calls in the cargo; lets the Get use the key
static xBool KeyPass( const char *readVar, void *cargo )
{
   ( void )readVar;
   ++*( int * )cargo;

   return F;
}

// Ends the READ
static xBool KeyKill( const char *readVar, void *cargo )
{
   ( void )readVar;
   ( void )cargo;
   ReadKill( T );

   return T;
}

/* ---------------------------------------------------------------------------------------------
   The checks
   --------------------------------------------------------------------------------------------- */

static void TestNew( void )
{
   char               name[ 11 ] = "Jan";
   double             amount = 0;
   const GetInstance  instance = { .picture = "@!", .reader = Reader, .caption = "&Imię", .message = "Wpisz imię" };
   Get               *get;

   Check( "GetNewN( NULL ) to NULL",                  GetNewN( 1, 1, NULL, "x", NULL ) == NULL );
   Check( "GetNewC( NULL ) to NULL",                  GetNewC( 1, 1, NULL, 10, "x", NULL ) == NULL );

   get = GetNewC( 2, 10, name, sizeof( name ), "name", &instance );
   Check( "type C",                                   GetGetType( get ) == 'C' );
   Check( "row 2, col 10",                            GetGetRow( get ) == 2 && GetGetCol( get ) == 10 );
   Check( "name",                                     Same( GetGetName( get ), "name" ) );
   Check( "picture @!",                               Same( GetGetPicture( get ), "@!" ) );
   Check( "caption, capCol 10 - 4 - 1",               Same( GetGetCaption( get ), "&Imię" ) && GetGetCapCol( get ) == 5 && GetGetCapRow( get ) == 2 );
   Check( "message",                                  Same( GetGetMessage( get ), "Wpisz imię" ) );
   Check( "reader z instance",                        GetGetReader( get ) == Reader );
   Check( "colorSpec z SetColor()",                   GetGetColorSpec( get ) && *GetGetColorSpec( get ) );
   Check( "exitState GE_NOEXIT",                      GetGetExitState( get ) == GE_NOEXIT );
   Check( "bez fokusu: pos i decPos NIL",             GetGetPos( get ) == NIL && GetGetDecPos( get ) == NIL );
   Check( "bez fokusu: hasFocus F, buffer NULL",      !GetGetHasFocus( get ) && GetGetBuffer( get ) == NULL );
   Check( "bez fokusu: SetBuffer F",                  !GetSetBuffer( get, "x" ) );
   Check( "SetPicture NULL: bez picture",             GetSetPicture( get, NULL ) && GetGetPicture( get ) == NULL );
   Check( "SetColorSpec",                             GetSetColorSpec( get, "W/B,N/W" ) && Same( GetGetColorSpec( get ), "W/B,N/W" ) );
   Check( "Set na NULL to F",                         !GetSetRow( NULL, 1 ) && !GetSetName( NULL, "x" ) );
   Check( "Get na NULL",                              GetGetType( NULL ) == 'U' && GetGetPos( NULL ) == NIL );
   Check( "metody na NULL to F",                      !GetSetFocus( NULL ) && !GetDisplay( NULL ) && !GetInsert( NULL, "a" ) );
   GetFree( get );

   get = GetNewN( NIL, NIL, &amount, NULL, NULL );
   Check( "NIL row/col: pozycja kursora",             GetGetRow( get ) == Row() && GetGetCol( get ) == Col() );
   Check( "name NULL: \"\"",                          Same( GetGetName( get ), "" ) );
   Check( "instance NULL: reader NULL",               GetGetReader( get ) == NULL );
   Check( "VarGetC innego typu: NULL",                GetVarGetC( get ) == NULL && !GetVarPutC( get, "x" ) );
   GetFree( get );
   GetFree( NULL );
}

static void TestText( void )
{
   char               name[ 11 ] = "Jan";
   char               note[ 21 ] = "Ala ma kota";
   const GetInstance  upper = { .picture = "@!" };
   Get               *get = GetNewC( 3, 10, name, sizeof( name ), "name", &upper );

   Check( "SetFocus",                                 GetSetFocus( get ) && GetGetHasFocus( get ) );
   Check( "buffer z @!: \"JAN       \"",              Same( GetGetBuffer( get ), "JAN       " ) );
   Check( "pos 1, clear F",                           GetGetPos( get ) == 1 && !GetGetClear( get ) );
   Check( "originalC",                                Same( GetGetOriginalC( get ), "Jan" ) );
   GetOverStrike( get, "k" );
   Check( "OverStrike k z @!: \"KAN       \", pos 2", Same( GetGetBuffer( get ), "KAN       " ) && GetGetPos( get ) == 2 );
   Check( "changed T",                                GetGetChanged( get ) );
   GetInsert( get, "ł" );
   Check( "Insert ł z @!: \"KŁAN      \"",            Same( GetGetBuffer( get ), "KŁAN      " ) );
   Check( "UnTransformC",                             Same( GetUnTransformC( get ), "KŁAN      " ) );
   GetAssign( get );
   Check( "Assign: zmienna \"KŁAN     \" (10 bajtów)", Same( name, "KŁAN     " ) );
   GetUndo( get );
   Check( "Undo: zmienna \"Jan\"",                    Same( name, "Jan" ) && !GetGetChanged( get ) );
   Check( "Undo: buffer \"JAN       \"",              Same( GetGetBuffer( get ), "JAN       " ) );
   GetOverStrike( get, "1" );
   Check( "@! przyjmuje cyfrę",                       !GetGetRejected( get ) );
   GetKillFocus( get );
   Check( "KillFocus: buffer NULL, pos NIL",          GetGetBuffer( get ) == NULL && GetGetPos( get ) == NIL );
   GetFree( get );

   get = GetNewC( 4, 10, note, sizeof( note ), "note", NULL );
   GetSetFocus( get );
   GetEnd( get );
   Check( "End: za \"kota\", pos 12",                 GetGetPos( get ) == 12 );
   GetHome( get );
   Check( "Home: pos 1",                              GetGetPos( get ) == 1 );
   GetWordRight( get );
   Check( "WordRight: pos 5",                         GetGetPos( get ) == 5 );
   GetWordLeft( get );
   Check( "WordLeft: pos 1",                          GetGetPos( get ) == 1 );
   GetLeft( get );
   Check( "Left na początku: typeOut",                GetGetTypeOut( get ) && GetGetPos( get ) == 1 );
   GetRight( get );
   Check( "Right: pos 2, typeOut F",                  GetGetPos( get ) == 2 && !GetGetTypeOut( get ) );
   GetDelete( get );
   Check( "Delete: \"Aa ma kota\"",                   Same( GetUnTransformC( get ), "Aa ma kota          " ) );
   GetBackspace( get );
   Check( "Backspace: \"a ma kota\"",                 Same( GetUnTransformC( get ), "a ma kota           " ) && GetGetPos( get ) == 1 );
   GetDelWordRight( get );
   Check( "DelWordRight: \"ma kota\"",                Same( GetUnTransformC( get ), "ma kota             " ) );
   GetWordRight( get );
   GetDelEnd( get );
   Check( "DelEnd: \"ma \"",                          Same( GetUnTransformC( get ), "ma                  " ) );
   Check( "SetBuffer z fokusem",                      GetSetBuffer( get, "Ola" ) && Same( GetGetBuffer( get ), "Ola                 " ) );
   GetAssign( get );
   Check( "Assign po SetBuffer",                      Same( note, "Ola                 " ) );
   GetKillFocus( get );
   GetFree( get );
}

static void TestPicture( void )
{
   char               code[ 7 ] = "ab12";
   char               phone[ 10 ] = "123456789";
   const GetInstance  plain = { .picture = "!!-99" };
   const GetInstance  mask = { .picture = "@R !!-99" };
   const GetInstance  remain = { .picture = "@R 999-999-999" };
   Get               *get = GetNewC( 5, 10, code, sizeof( code ), "code", &plain );

   GetSetFocus( get );
   Check( "!!-99 bez @R: '-' zastępuje znak, \"AB-2 \"", Same( GetGetBuffer( get ), "AB-2 " ) );
   GetKillFocus( get );
   GetFree( get );

   get = GetNewC( 5, 10, code, sizeof( code ), "code", &mask );
   GetSetFocus( get );
   Check( "@R !!-99: buffer \"AB-12\"",               Same( GetGetBuffer( get ), "AB-12" ) );
   GetEnd( get );
   GetHome( get );
   GetRight( get );
   GetRight( get );
   Check( "Right przeskakuje '-': pos 4",             GetGetPos( get ) == 4 );
   GetOverStrike( get, "x" );
   Check( "9 odrzuca literę",                         GetGetRejected( get ) && Same( GetGetBuffer( get ), "AB-12" ) );
   GetOverStrike( get, "7" );
   Check( "9 przyjmuje cyfrę",                        !GetGetRejected( get ) && Same( GetGetBuffer( get ), "AB-72" ) );
   GetKillFocus( get );
   GetFree( get );

   get = GetNewC( 6, 10, phone, sizeof( phone ), "phone", &remain );
   GetSetFocus( get );
   Check( "@R 999-999-999: \"123-456-789\"",          Same( GetGetBuffer( get ), "123-456-789" ) );
   Check( "@R: UnTransformC bez '-'",                 Same( GetUnTransformC( get ), "123456789" ) );
   GetOverStrike( get, "9" );
   GetAssign( get );
   Check( "@R: Assign \"923456789\"",                 Same( phone, "923456789" ) );
   GetKillFocus( get );
   GetFree( get );
}

static void TestNumber( void )
{
   double             amount = 12.5;
   const GetInstance  instance = { .picture = "999.99" };
   Get               *get = GetNewN( 7, 10, &amount, "amount", &instance );

   GetSetFocus( get );
   Check( "N 999.99: buffer \" 12.50\"",              Same( GetGetBuffer( get ), " 12.50" ) );
   Check( "N: decPos 4, clear T",                     GetGetDecPos( get ) == 4 && GetGetClear( get ) );
   Check( "N: originalN",                             GetGetOriginalN( get ) == 12.5 );
   GetOverStrike( get, "7" );
   Check( "N: pierwsza cyfra czyści pole",            GetUnTransformN( get ) == 7 );
   GetOverStrike( get, "x" );
   Check( "N: litera odrzucona",                      GetGetRejected( get ) );
   GetToDecPos( get );
   Check( "N: ToDecPos \"  7.00\", pos 5",            GetGetPos( get ) == 5 && Same( GetGetBuffer( get ), "  7.00" ) );
   GetOverStrike( get, "2" );
   GetOverStrike( get, "5" );
   Check( "N: 7.25",                                  GetUnTransformN( get ) == 7.25 );
   GetAssign( get );
   Check( "N: Assign 7.25",                           amount == 7.25 );
   GetReset( get );
   Check( "N: Reset, buffer \"  7.25\"",              Same( GetGetBuffer( get ), "  7.25" ) );
   GetUndo( get );
   Check( "N: Undo 12.5",                             amount == 12.5 );
   GetKillFocus( get );
   GetFree( get );
}

static void TestDateLogical( void )
{
   int    date = 0;
   xBool  paid = F;
   Get   *get = GetNewD( 8, 10, &date, "date", NULL );

   SetC( _SET_DATEFORMAT, "dd.mm.yyyy" );
   GetSetFocus( get );
   Check( "D pusta: \"  .  .    \"",                  Same( GetGetBuffer( get ), "  .  .    " ) );
   Check( "D pusta: badDate F",                       !GetGetBadDate( get ) );
   for( const char *p = "24122026"; *p; ++p )
   {
      char digit[ 2 ] = { *p, 0 };

      GetOverStrike( get, digit );
   }

   Check( "D: \"24.12.2026\"",                        Same( GetGetBuffer( get ), "24.12.2026" ) );
   Check( "D: UnTransformD",                          GetUnTransformD( get ) == CToD( "24.12.2026" ) );
   GetOverStrike( get, "a" );
   Check( "D: litera odrzucona",                      GetGetRejected( get ) );
   GetHome( get );
   GetOverStrike( get, "3" );
   Check( "D: 34.12.2026 to badDate",                 GetGetBadDate( get ) );
   GetHome( get );
   GetOverStrike( get, "0" );
   GetAssign( get );
   Check( "D: Assign 04.12.2026",                     date == CToD( "04.12.2026" ) && !GetGetBadDate( get ) );
   GetKillFocus( get );
   GetFree( get );
   SetC( _SET_DATEFORMAT, "mm/dd/yy" );

   get = GetNewL( 9, 10, &paid, "paid", NULL );
   GetSetFocus( get );
   Check( "L: buffer \"F\"",                          Same( GetGetBuffer( get ), "F" ) );
   GetOverStrike( get, "x" );
   Check( "L: x odrzucone",                           GetGetRejected( get ) );
   GetOverStrike( get, "t" );
   Check( "L: t to \"T\"",                            Same( GetGetBuffer( get ), "T" ) );
   GetAssign( get );
   Check( "L: Assign T",                              paid == T );
   GetKillFocus( get );
   GetFree( get );
}

static void TestDisplay( void )
{
   char               name[ 6 ] = "Ewa";
   const GetInstance  instance = { .caption = "&Imię", .colorSpec = "W/B,N/W,W/N,R/N" };
   Get               *get = GetNewC( 10, 10, name, sizeof( name ), "name", &instance );

   GetDisplay( get );
   Check( "HitTest na polu: HTCLIENT",                GetHitTest( get, 10, 12 ) == HTCLIENT );
   Check( "HitTest za polem: HTNOWHERE",              GetHitTest( get, 10, 15 ) == HTNOWHERE );
   Check( "HitTest na caption: HTCAPTION",            GetHitTest( get, 10, 6 ) == HTCAPTION );
   Check( "HitTest w innym wierszu",                  GetHitTest( get, 11, 12 ) == HTNOWHERE );
   GetFree( get );
}

static void TestRead( void )
{
   static const int  keysEdit[] = { 'E', 'l', 'a', K_ENTER, '4', '2', K_ENTER, 0 };
   static const int  keysEsc[] = { 'X', K_ESC, 0 };
   static const int  keysUp[] = { K_DOWN, K_UP, 'Z', K_PGDN, 0 };
   static const int  keysRange[] = { '5', '0', '0', K_ENTER, K_CTRL_U, '5', '0', K_ENTER, 0 };
   char              name[ 11 ] = "Jan";
   double            age = 30;
   double            hidden = 1;
   const GetInstance never = { .preBlock = Never };
   const GetInstance range = { .picture = "999", .postBlock = InRange };
   Get              *getList[ 3 ];
   xBool             updated;

   getList[ 0 ] = GetNewC( 12, 10, name, sizeof( name ), "name", NULL );
   getList[ 1 ] = GetNewN( 13, 10, &hidden, "hidden", &never );
   getList[ 2 ] = GetNewN( 14, 10, &age, "age", NULL );
   for( int i = 0; i < 3; ++i )
      GetDisplay( getList[ i ] );

   Script( keysEdit );
   updated = ReadModal( getList, 3, 0, NULL, NIL, NIL, NIL, NULL );
   Check( "READ: zmienna C \"Ela       \"",           Same( name, "Ela       " ) );
   Check( "READ: when F pomija Get",                  hidden == 1 && whenCalls > 0 );
   Check( "READ: zmienna N 42",                       age == 42 );
   Check( "READ: wynik T, Updated() T",               updated && Updated() );
   Check( "READ: po READ ReadVar() \"\"",             Same( ReadVar(), "" ) );

   Script( keysEsc );
   updated = ReadModal( getList, 3, 0, NULL, NIL, NIL, NIL, NULL );
   Check( "Esc: zmienna bez zmian",                   Same( name, "Ela       " ) );
   Check( "Esc: wynik F, exitState GE_ESCAPE",        !updated && GetGetExitState( getList[ 0 ] ) == GE_ESCAPE );

   GetSetReader( getList[ 0 ], Reader );
   Script( keysUp );
   updated = ReadModal( getList, 3, 0, NULL, NIL, NIL, NIL, NULL );
   Check( "Down, Up, PgDn: \"Zla       \"",           Same( name, "Zla       " ) && updated );
   Check( "własny reader wołany 2 razy",              readerCalls == 2 );
   GetSetReader( getList[ 0 ], NULL );

   Set( _SET_SCOREBOARD, F );
   GetFree( getList[ 2 ] );
   getList[ 2 ] = GetNewN( 14, 10, &age, "age", &range );
   GetDisplay( getList[ 2 ] );
   Script( keysRange );
   updated = ReadModal( getList, 3, 3, NULL, NIL, NIL, NIL, NULL );
   Check( "RangeCheck: 500 odrzucone, 50 przyjęte",   age == 50 );
   Set( _SET_SCOREBOARD, T );

   GtSetKeyRead( NULL );
   for( int i = 0; i < 3; ++i )
      GetFree( getList[ i ] );

   Check( "ReadInsert",                               !ReadInsert( T ) && ReadInsert( F ) );
   Check( "ReadExit",                                 !ReadExit( T ) && ReadExit( F ) );
   Check( "ReadModal z 0 Getów: F",                   !ReadModal( getList, 0, 0, NULL, NIL, NIL, NIL, NULL ) );
}

// Alt + the accelerator letter: the preBlock of the chosen Get runs once
static void TestWhenOnce( void )
{
   static const int  keys[] = { K_ALT_W, '7', K_PGDN, 0 };
   char              name[ 6 ] = "";
   double            age = 0;
   const GetInstance counted = { .caption = "&Wiek", .preBlock = Counted };
   Get              *getList[ 2 ];

   getList[ 0 ] = GetNewC( 12, 10, name, sizeof( name ), "name", NULL );
   getList[ 1 ] = GetNewN( 13, 10, &age, "age", &counted );
   Script( keys );
   ReadModal( getList, 2, 0, NULL, NIL, NIL, NIL, NULL );
   Check( "Alt+W: preBlock wołany raz",               whenOnce == 1 && age == 7 );
   GtSetKeyRead( NULL );
   GetFree( getList[ 0 ] );
   GetFree( getList[ 1 ] );
}

static void TestSetKey( void )
{
   static const int keysKeep[] = { 'A', 'b', K_F2, K_ENTER, 0 };
   static const int keysPass[] = { 'q', K_ENTER, 0 };
   static const int keysKill[] = { 'Z', K_F4, 'Y', K_ENTER, 0 };
   char             name[ 6 ] = "";
   int              passes = 0;
   Get             *get = GetNewC( 12, 10, name, sizeof( name ), "name", NULL );
   xBool            updated;

   GetDisplay( get );
   SetKey( K_F2, KeyKeep, name );
   Script( keysKeep );
   updated = ReadModal( &get, 1, 0, NULL, NIL, NIL, NIL, NULL );
   Check( "SetKey: blok dostaje ReadVar() \"NAME\"",  Same( keyVar, "NAME" ) );
   Check( "SetKey: bufor w zmiennej przed blokiem",   Same( keyValue, "Ab   " ) );
   Check( "SetKey: F2 nie wpisany, wynik T",          Same( name, "Ab   " ) && updated );
   SetKey( K_F2, NULL, NULL );

   SetKey( 'q', KeyPass, &passes );
   Script( keysPass );
   ReadModal( &get, 1, 0, NULL, NIL, NIL, NIL, NULL );
   Check( "SetKey: blok z F puszcza klawisz dalej",   passes == 1 && Same( name, "qb   " ) );
   SetKey( 'q', NULL, NULL );

   SetKey( K_F4, KeyKill, NULL );
   Script( keysKill );
   updated = ReadModal( &get, 1, 0, NULL, NIL, NIL, NIL, NULL );
   Check( "SetKey: ReadKill w bloku kończy READ",     Same( name, "Zb   " ) && scriptPos == 2 && updated );
   SetKey( K_F4, NULL, NULL );

   GtSetKeyRead( NULL );
   GetFree( get );
}

int main( void )
{
   char text[ 64 ];

   SetColor( "W/N,N/W,,,W/B" );
   Scroll( NIL, NIL, NIL, NIL, 0, 0 );
   TestNew();
   TestText();
   TestPicture();
   TestNumber();
   TestDateLogical();
   TestDisplay();
   TestRead();
   TestSetKey();
   TestWhenOnce();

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
