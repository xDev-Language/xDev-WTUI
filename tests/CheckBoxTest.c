/*
 * Copyright (c) 2024-2026 xDev-Language
 *
 * Library...: xDev-WTUI
 * File......: CheckBoxTest.c
 *
 */

// The checks of CheckBox: creating, instance variables, the default colors, the style, select
// with sBlock, the focus with fBlock and the cursor, and HitTest. The check boxes draw on the
// screen while the checks run, so the results are kept and shown at the end.

#include "xdev-wtui.h"
#include "xdev-wtui-classes.h"
#include "xdev-wtui-setcursor.h"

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
   The blocks: they count their calls and keep what they saw
   --------------------------------------------------------------------------------------------- */

static int   focusCalls = 0;
static xBool focusSeen = F;
static int   stateCalls = 0;
static xBool stateSeen = F;

static void OnFocus( CheckBox *checkBox )
{
   ++focusCalls;
   focusSeen = CheckBoxGetHasFocus( checkBox );
}

static void OnState( CheckBox *checkBox )
{
   ++stateCalls;
   stateSeen = CheckBoxGetBuffer( checkBox );
}

/* ---------------------------------------------------------------------------------------------
   The checks
   --------------------------------------------------------------------------------------------- */

static void TestNew( void )
{
   int                    cargo = 7;
   const CheckBoxInstance full = { .buffer = T, .colorSpec = "W/B,W+/B,W/B,R/B", .message = "Stan", .style = "<X->", .fBlock = OnFocus, .sBlock = OnState, .cargo = &cargo };
   const CheckBoxInstance badStyle = { .style = "[X]" };
   CheckBox              *checkBox;

   Check( "New z row NIL: NULL",                     CheckBoxNew( NIL, 1, "x", NULL ) == NULL );
   Check( "New z col NIL: NULL",                     CheckBoxNew( 1, NIL, "x", NULL ) == NULL );

   checkBox = CheckBoxNew( 2, 10, "&Żonaty", NULL );
   Check( "row 2, col 10",                           CheckBoxGetRow( checkBox ) == 2 && CheckBoxGetCol( checkBox ) == 10 );
   Check( "caption",                                 Same( CheckBoxGetCaption( checkBox ), "&Żonaty" ) );
   Check( "capRow 2, capCol col + 4",                CheckBoxGetCapRow( checkBox ) == 2 && CheckBoxGetCapCol( checkBox ) == 14 );
   Check( "odznaczony, bez fokusu",                  !CheckBoxGetBuffer( checkBox ) && !CheckBoxGetHasFocus( checkBox ) );
   Check( "typeOut zawsze F",                        !CheckBoxGetTypeOut( checkBox ) );
   Check( "message \"\"",                            Same( CheckBoxGetMessage( checkBox ), "" ) );
   Check( "style \"[√ ]\"",                          Same( CheckBoxGetStyle( checkBox ), "[√ ]" ) );
   Check( "colorSpec przy domyślnym SetColor()",     Same( CheckBoxGetColorSpec( checkBox ), "W/N,W+/N,W/N,W+/N" ) );
   Check( "bez bloków",                              !CheckBoxGetFBlock( checkBox ) && !CheckBoxGetSBlock( checkBox ) );

   Check( "SetStyle 4 znaki z UTF-8",                CheckBoxSetStyle( checkBox, "<X->" ) && Same( CheckBoxGetStyle( checkBox ), "<X->" ) );
   Check( "SetStyle 3 znaki: F, bez zmian",          !CheckBoxSetStyle( checkBox, "[X]" ) && Same( CheckBoxGetStyle( checkBox ), "<X->" ) );
   Check( "SetStyle NULL: domyślny",                 CheckBoxSetStyle( checkBox, NULL ) && Same( CheckBoxGetStyle( checkBox ), "[√ ]" ) );
   Check( "SetStyle \"(•○)\"",                       CheckBoxSetStyle( checkBox, "(•○)" ) );
   Check( "SetCaption NULL: \"\"",                   CheckBoxSetCaption( checkBox, NULL ) && Same( CheckBoxGetCaption( checkBox ), "" ) );
   Check( "SetMessage",                              CheckBoxSetMessage( checkBox, "Stan cywilny" ) && Same( CheckBoxGetMessage( checkBox ), "Stan cywilny" ) );
   Check( "SetCargo",                                CheckBoxSetCargo( checkBox, &cargo ) && CheckBoxGetCargo( checkBox ) == &cargo );
   Check( "SetRow, SetCol, SetCapRow, SetCapCol",    CheckBoxSetRow( checkBox, 3 ) && CheckBoxSetCol( checkBox, 5 ) && CheckBoxSetCapRow( checkBox, 4 ) && CheckBoxSetCapCol( checkBox, 6 )
                                                     && CheckBoxGetRow( checkBox ) == 3 && CheckBoxGetCol( checkBox ) == 5 && CheckBoxGetCapRow( checkBox ) == 4 && CheckBoxGetCapCol( checkBox ) == 6 );
   Check( "SetColorSpec",                            CheckBoxSetColorSpec( checkBox, "W/B,W+/B,W/B,R/B" ) && Same( CheckBoxGetColorSpec( checkBox ), "W/B,W+/B,W/B,R/B" ) );
   Check( "SetColorSpec NULL: domyślny",             CheckBoxSetColorSpec( checkBox, NULL ) && Same( CheckBoxGetColorSpec( checkBox ), "W/N,W+/N,W/N,W+/N" ) );
   CheckBoxFree( checkBox );

   checkBox = CheckBoxNew( 2, 10, "x", &full );
   Check( "instance: buffer, colorSpec, message",    CheckBoxGetBuffer( checkBox ) && Same( CheckBoxGetColorSpec( checkBox ), "W/B,W+/B,W/B,R/B" ) && Same( CheckBoxGetMessage( checkBox ), "Stan" ) );
   Check( "instance: style, bloki, cargo",           Same( CheckBoxGetStyle( checkBox ), "<X->" ) && CheckBoxGetFBlock( checkBox ) == OnFocus && CheckBoxGetSBlock( checkBox ) == OnState && CheckBoxGetCargo( checkBox ) == &cargo );
   CheckBoxFree( checkBox );
   checkBox = CheckBoxNew( 2, 10, "x", &badStyle );
   Check( "instance style 3 znaki: domyślny",        Same( CheckBoxGetStyle( checkBox ), "[√ ]" ) );
   CheckBoxFree( checkBox );

   SetColor( "W/B,GR+/R,,BG/B,N/W" );
   checkBox = CheckBoxNew( 2, 10, "x", NULL );
   Check( "colorSpec z SetColor(): 5, 2, 1, 4",      Same( CheckBoxGetColorSpec( checkBox ), "N/W,GR+/R,W/B,BG/B" ) );
   CheckBoxFree( checkBox );
   SetColor( "W/N,N/W,N/N,N/N,N/W" );

   Check( "Get na NULL",                             CheckBoxGetRow( NULL ) == 0 && CheckBoxGetCaption( NULL ) == NULL && !CheckBoxGetBuffer( NULL ) );
   Check( "Set na NULL: F",                          !CheckBoxSetRow( NULL, 1 ) && !CheckBoxSetStyle( NULL, "[X ]" ) );
   Check( "metody na NULL: F",                       !CheckBoxDisplay( NULL ) && !CheckBoxSelect( NULL, T ) && !CheckBoxSetFocus( NULL ) && !CheckBoxKillFocus( NULL ) );
   Check( "HitTest na NULL: HTNOWHERE",              CheckBoxHitTest( NULL, 1, 1 ) == HTNOWHERE );
   CheckBoxFree( NULL );
}

static void TestMethods( void )
{
   CheckBox *checkBox = CheckBoxNew( 5, 10, "&Zgoda", NULL );
   int       cursor;

   CheckBoxSetSBlock( checkBox, OnState );
   CheckBoxSetFBlock( checkBox, OnFocus );
   Check( "Display",                                 CheckBoxDisplay( checkBox ) );

   CheckBoxSelect( checkBox, NIL );
   Check( "Select NIL: zaznaczony, sBlock 1 raz",    CheckBoxGetBuffer( checkBox ) && stateCalls == 1 && stateSeen );
   CheckBoxSelect( checkBox, T );
   Check( "Select T gdy zaznaczony: bez sBlock",     CheckBoxGetBuffer( checkBox ) && stateCalls == 1 );
   CheckBoxSelect( checkBox, F );
   Check( "Select F: odznaczony, sBlock 2 razy",     !CheckBoxGetBuffer( checkBox ) && stateCalls == 2 && !stateSeen );
   CheckBoxSelect( checkBox, NIL );
   Check( "Select NIL drugi raz: zaznaczony",        CheckBoxGetBuffer( checkBox ) && stateCalls == 3 );

   SetCursor( SC_NORMAL );
   CheckBoxSetFocus( checkBox );
   Check( "SetFocus: hasFocus, fBlock z fokusem",    CheckBoxGetHasFocus( checkBox ) && focusCalls == 1 && focusSeen );
   cursor = SetCursor( NIL );
   Check( "SetFocus: kursor ukryty",                 cursor == SC_NONE );
   CheckBoxSetFocus( checkBox );
   Check( "SetFocus drugi raz: bez fBlock",          focusCalls == 1 );
   CheckBoxKillFocus( checkBox );
   Check( "KillFocus: bez fokusu, fBlock bez fokusu", !CheckBoxGetHasFocus( checkBox ) && focusCalls == 2 && !focusSeen );
   cursor = SetCursor( NIL );
   Check( "KillFocus: kursor wraca",                 cursor == SC_NORMAL );
   CheckBoxKillFocus( checkBox );
   Check( "KillFocus drugi raz: bez fBlock",         focusCalls == 2 );

   Check( "HitTest na polu: HTCLIENT",               CheckBoxHitTest( checkBox, 5, 10 ) == HTCLIENT && CheckBoxHitTest( checkBox, 5, 12 ) == HTCLIENT );
   Check( "HitTest za polem: HTNOWHERE",             CheckBoxHitTest( checkBox, 5, 13 ) == HTNOWHERE );
   Check( "HitTest na caption: HTCAPTION",           CheckBoxHitTest( checkBox, 5, 14 ) == HTCAPTION && CheckBoxHitTest( checkBox, 5, 18 ) == HTCAPTION );
   Check( "HitTest za caption (bez &): HTNOWHERE",   CheckBoxHitTest( checkBox, 5, 19 ) == HTNOWHERE );
   Check( "HitTest w innym wierszu",                 CheckBoxHitTest( checkBox, 6, 11 ) == HTNOWHERE );

   CheckBoxSetCaption( checkBox, "" );
   Check( "HitTest bez caption: HTNOWHERE",          CheckBoxHitTest( checkBox, 5, 14 ) == HTNOWHERE );
   CheckBoxFree( checkBox );
}

int main( void )
{
   char text[ 64 ];

   SetColor( "W/N,N/W,N/N,N/N,N/W" );
   Scroll( NIL, NIL, NIL, NIL, 0, 0 );
   TestNew();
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
