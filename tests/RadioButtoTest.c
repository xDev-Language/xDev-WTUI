/*
 * Copyright (c) 2024-2026 xDev-Language
 *
 * Library...: xDev-WTUI
 * File......: RadioButtoTest.c
 *
 */

// The checks of RadioButto: creating, instance variables, the default colors, the style, HitTest,
// IsAccel with ASCII and Polish letters, select with sBlock and the focus with fBlock. The radio
// buttons draw on the screen while the checks run, so the results are kept and shown at the end.

#include "xdev-wtui.h"
#include "xdev-wtui-classes.h"
#include "xdev-wtui-inkey.h"

#include <stdio.h>
#include <string.h>

#define PAGE_LINES  20
#define MAX_RESULTS 128

/* The Inkey() value of a Unicode character up to U+FFFF, as the terminal gives it */
#define KEY_UNICODE( c ) ( 0x43000000 | ( c ) )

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
   The blocks: they count their calls and keep what they saw
   --------------------------------------------------------------------------------------------- */

static int   focusCalls = 0;
static xBool focusSeen = F;
static int   stateCalls = 0;
static xBool stateSeen = F;

static void OnFocus( RadioButto *radioButto )
{
   ++focusCalls;
   focusSeen = RadioButtoGetHasFocus( radioButto );
}

static void OnState( RadioButto *radioButto )
{
   ++stateCalls;
   stateSeen = RadioButtoGetBuffer( radioButto );
}

/* ---------------------------------------------------------------------------------------------
   The checks
   --------------------------------------------------------------------------------------------- */

static void TestNew( void )
{
   int                      cargo = 7;
   const RadioButtoInstance full = { .colorSpec = "W/B,W+/B,N/W,GR+/W,W/B,R/B,R/W", .style = "<X->", .fBlock = OnFocus, .sBlock = OnState, .cargo = &cargo };
   const RadioButtoInstance badStyle = { .style = "(*)" };
   RadioButto              *radioButto;

   Check( "New z row NIL: NULL",                     RadioButtoNew( NIL, 1, "x", NULL ) == NULL );
   Check( "New z col NIL: NULL",                     RadioButtoNew( 1, NIL, "x", NULL ) == NULL );

   radioButto = RadioButtoNew( 2, 10, "&Żonaty", NULL );
   Check( "row 2, col 10",                           RadioButtoGetRow( radioButto ) == 2 && RadioButtoGetCol( radioButto ) == 10 );
   Check( "caption",                                 Same( RadioButtoGetCaption( radioButto ), "&Żonaty" ) );
   Check( "capRow 2, capCol col + 4",                RadioButtoGetCapRow( radioButto ) == 2 && RadioButtoGetCapCol( radioButto ) == 14 );
   Check( "niezaznaczony, bez fokusu",               !RadioButtoGetBuffer( radioButto ) && !RadioButtoGetHasFocus( radioButto ) );
   Check( "style \"(* )\"",                          Same( RadioButtoGetStyle( radioButto ), "(* )" ) );
   Check( "colorSpec przy domyślnym SetColor()",     Same( RadioButtoGetColorSpec( radioButto ), "W/N,W+/N,W+/N,N/W,W/N,W/N,W+/N" ) );
   Check( "bez bloków",                              !RadioButtoGetFBlock( radioButto ) && !RadioButtoGetSBlock( radioButto ) );

   Check( "SetStyle 4 znaki z UTF-8",                RadioButtoSetStyle( radioButto, "(•○)" ) && Same( RadioButtoGetStyle( radioButto ), "(•○)" ) );
   Check( "SetStyle 3 znaki: F, bez zmian",          !RadioButtoSetStyle( radioButto, "(*)" ) && Same( RadioButtoGetStyle( radioButto ), "(•○)" ) );
   Check( "SetStyle NULL: domyślny",                 RadioButtoSetStyle( radioButto, NULL ) && Same( RadioButtoGetStyle( radioButto ), "(* )" ) );
   Check( "SetCaption NULL: \"\"",                   RadioButtoSetCaption( radioButto, NULL ) && Same( RadioButtoGetCaption( radioButto ), "" ) );
   Check( "SetCargo",                                RadioButtoSetCargo( radioButto, &cargo ) && RadioButtoGetCargo( radioButto ) == &cargo );
   Check( "SetRow, SetCol, SetCapRow, SetCapCol",    RadioButtoSetRow( radioButto, 3 ) && RadioButtoSetCol( radioButto, 5 ) && RadioButtoSetCapRow( radioButto, 4 ) && RadioButtoSetCapCol( radioButto, 6 )
                                                     && RadioButtoGetRow( radioButto ) == 3 && RadioButtoGetCol( radioButto ) == 5 && RadioButtoGetCapRow( radioButto ) == 4 && RadioButtoGetCapCol( radioButto ) == 6 );
   Check( "SetColorSpec",                            RadioButtoSetColorSpec( radioButto, "W/B,W+/B,N/W,GR+/W,W/B,R/B,R/W" ) && Same( RadioButtoGetColorSpec( radioButto ), "W/B,W+/B,N/W,GR+/W,W/B,R/B,R/W" ) );
   Check( "SetColorSpec NULL: domyślny",             RadioButtoSetColorSpec( radioButto, NULL ) && Same( RadioButtoGetColorSpec( radioButto ), "W/N,W+/N,W+/N,N/W,W/N,W/N,W+/N" ) );
   RadioButtoFree( radioButto );

   radioButto = RadioButtoNew( 2, 10, "x", &full );
   Check( "instance: colorSpec, style",              Same( RadioButtoGetColorSpec( radioButto ), "W/B,W+/B,N/W,GR+/W,W/B,R/B,R/W" ) && Same( RadioButtoGetStyle( radioButto ), "<X->" ) );
   Check( "instance: bloki, cargo",                  RadioButtoGetFBlock( radioButto ) == OnFocus && RadioButtoGetSBlock( radioButto ) == OnState && RadioButtoGetCargo( radioButto ) == &cargo );
   RadioButtoFree( radioButto );
   radioButto = RadioButtoNew( 2, 10, "x", &badStyle );
   Check( "instance style 3 znaki: domyślny",        Same( RadioButtoGetStyle( radioButto ), "(* )" ) );
   RadioButtoFree( radioButto );

   SetColor( "W/B,GR+/R,,BG/B,N/W" );
   radioButto = RadioButtoNew( 2, 10, "x", NULL );
   Check( "colorSpec z SetColor(): 5, 5, 2, 2, 1, 1, 4", Same( RadioButtoGetColorSpec( radioButto ), "N/W,N/W,GR+/R,GR+/R,W/B,W/B,BG/B" ) );
   RadioButtoFree( radioButto );
   SetColor( "W/N,N/W,N/N,N/N,N/W" );

   Check( "Get na NULL",                             RadioButtoGetRow( NULL ) == 0 && RadioButtoGetCaption( NULL ) == NULL && !RadioButtoGetBuffer( NULL ) );
   Check( "Set na NULL: F",                          !RadioButtoSetRow( NULL, 1 ) && !RadioButtoSetStyle( NULL, "(* )" ) );
   Check( "metody na NULL: F",                       !RadioButtoDisplay( NULL ) && !RadioButtoSelect( NULL, T ) && !RadioButtoSetFocus( NULL ) && !RadioButtoKillFocus( NULL ) );
   Check( "HitTest i IsAccel na NULL",               RadioButtoHitTest( NULL, 1, 1 ) == HTNOWHERE && !RadioButtoIsAccel( NULL, 'a' ) );
   RadioButtoFree( NULL );
}

static void TestAccel( void )
{
   RadioButto *radioButto = RadioButtoNew( 4, 10, "&Tak", NULL );

   Check( "IsAccel 't' i 'T'",                       RadioButtoIsAccel( radioButto, 't' ) && RadioButtoIsAccel( radioButto, 'T' ) );
   Check( "IsAccel 'a': F",                          !RadioButtoIsAccel( radioButto, 'a' ) );
   Check( "IsAccel K_ENTER: F",                      !RadioButtoIsAccel( radioButto, K_ENTER ) );

   Check( "klawisz Unicode daje \"ż\"",              Same( GtKeyChar( KEY_UNICODE( 0x17C ) ), "ż" ) );
   RadioButtoSetCaption( radioButto, "&Żonaty" );
   Check( "IsAccel 'ż' i 'Ż' przy \"&Żonaty\"",      RadioButtoIsAccel( radioButto, KEY_UNICODE( 0x17C ) ) && RadioButtoIsAccel( radioButto, KEY_UNICODE( 0x17B ) ) );
   Check( "IsAccel 'z': F przy \"&Żonaty\"",         !RadioButtoIsAccel( radioButto, 'z' ) );

   RadioButtoSetCaption( radioButto, "Bez skrótu" );
   Check( "IsAccel bez '&': F",                      !RadioButtoIsAccel( radioButto, 'b' ) );
   RadioButtoSetCaption( radioButto, "Koniec&" );
   Check( "IsAccel z '&' na końcu: F",               !RadioButtoIsAccel( radioButto, 'k' ) );
   RadioButtoFree( radioButto );
}

static void TestMethods( void )
{
   RadioButto *radioButto = RadioButtoNew( 6, 10, "&Wolny", NULL );

   RadioButtoSetSBlock( radioButto, OnState );
   RadioButtoSetFBlock( radioButto, OnFocus );
   Check( "Display",                                 RadioButtoDisplay( radioButto ) );

   RadioButtoSelect( radioButto, NIL );
   Check( "Select NIL: zaznaczony, sBlock 1 raz",    RadioButtoGetBuffer( radioButto ) && stateCalls == 1 && stateSeen );
   RadioButtoSelect( radioButto, T );
   Check( "Select T gdy zaznaczony: bez sBlock",     RadioButtoGetBuffer( radioButto ) && stateCalls == 1 );
   RadioButtoSelect( radioButto, F );
   Check( "Select F: odznaczony, sBlock 2 razy",     !RadioButtoGetBuffer( radioButto ) && stateCalls == 2 && !stateSeen );
   RadioButtoSelect( radioButto, F );
   Check( "Select F gdy odznaczony: bez sBlock",     stateCalls == 2 );

   RadioButtoSetFocus( radioButto );
   Check( "SetFocus: hasFocus, fBlock z fokusem",    RadioButtoGetHasFocus( radioButto ) && focusCalls == 1 && focusSeen );
   RadioButtoSetFocus( radioButto );
   Check( "SetFocus drugi raz: bez fBlock",          focusCalls == 1 );
   RadioButtoKillFocus( radioButto );
   Check( "KillFocus: bez fokusu, fBlock bez fokusu", !RadioButtoGetHasFocus( radioButto ) && focusCalls == 2 && !focusSeen );
   RadioButtoKillFocus( radioButto );
   Check( "KillFocus drugi raz: bez fBlock",         focusCalls == 2 );

   Check( "HitTest na przycisku: HTCLIENT",          RadioButtoHitTest( radioButto, 6, 10 ) == HTCLIENT && RadioButtoHitTest( radioButto, 6, 12 ) == HTCLIENT );
   Check( "HitTest za przyciskiem: HTNOWHERE",       RadioButtoHitTest( radioButto, 6, 13 ) == HTNOWHERE );
   Check( "HitTest na caption: HTCAPTION",           RadioButtoHitTest( radioButto, 6, 14 ) == HTCAPTION && RadioButtoHitTest( radioButto, 6, 18 ) == HTCAPTION );
   Check( "HitTest za caption (bez &): HTNOWHERE",   RadioButtoHitTest( radioButto, 6, 19 ) == HTNOWHERE );
   Check( "HitTest w innym wierszu",                 RadioButtoHitTest( radioButto, 7, 11 ) == HTNOWHERE );

   RadioButtoSetCaption( radioButto, "" );
   Check( "HitTest bez caption: HTNOWHERE",          RadioButtoHitTest( radioButto, 6, 14 ) == HTNOWHERE );
   RadioButtoFree( radioButto );
}

int main( void )
{
   char text[ 64 ];

   SetColor( "W/N,N/W,N/N,N/N,N/W" );
   Scroll( NIL, NIL, NIL, NIL, 0, 0 );
   TestNew();
   TestAccel();
   TestMethods();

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
