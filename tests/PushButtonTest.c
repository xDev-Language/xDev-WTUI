/*
 * Copyright (c) 2024-2026 xDev-Language
 *
 * Library...: xDev-WTUI
 * File......: PushButtonTest.c
 *
 */

// The checks of PushButton: creating, instance variables, the default colors, the style, HitTest
// with the three styles, the focus with fBlock and the cursor, and select with sBlock and the
// wait for the key to be released, with keys given by GtSetKeyRead(). The push buttons draw on
// the screen while the checks run, so the results are kept and shown at the end.

#include "xdev-wtui.h"
#include "xdev-wtui-classes.h"
#include "xdev-wtui-inkey.h"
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
   The keys: GtSetKeyRead() gives them one by one, then 0 (no key)
   --------------------------------------------------------------------------------------------- */

static const int *script;
static int        scriptPos;

static int ScriptKey( int value )
{
   ( void )value;

   return script[ scriptPos ] ? script[ scriptPos++ ] : 0;
}

static void Script( const int *keys )
{
   script = keys;
   scriptPos = 0;
   GtSetKeyRead( ScriptKey );
}

/* ---------------------------------------------------------------------------------------------
   The blocks: they count their calls and keep what they saw
   --------------------------------------------------------------------------------------------- */

static int   focusCalls = 0;
static xBool focusSeen = F;
static int   pushCalls = 0;
static xBool pushSeen = F;

static void OnFocus( PushButton *pushButton )
{
   ++focusCalls;
   focusSeen = PushButtonGetHasFocus( pushButton );
}

static void OnPush( PushButton *pushButton )
{
   ++pushCalls;
   pushSeen = PushButtonGetBuffer( pushButton );
}

/* ---------------------------------------------------------------------------------------------
   The checks
   --------------------------------------------------------------------------------------------- */

static void TestNew( void )
{
   int                      cargo = 7;
   const PushButtonInstance full = { .colorSpec = "W/B,W+/B,N/W,R/B", .message = "Koniec", .style = "«»", .fBlock = OnFocus, .sBlock = OnPush, .cargo = &cargo };
   const PushButtonInstance plain = { .style = "" };
   const PushButtonInstance badStyle = { .style = "[x]" };
   PushButton              *pushButton;

   Check( "New z row NIL: NULL",                     PushButtonNew( NIL, 1, "x", NULL ) == NULL );
   Check( "New z col NIL: NULL",                     PushButtonNew( 1, NIL, "x", NULL ) == NULL );

   pushButton = PushButtonNew( 2, 10, "&Żegnaj", NULL );
   Check( "row 2, col 10",                           PushButtonGetRow( pushButton ) == 2 && PushButtonGetCol( pushButton ) == 10 );
   Check( "caption",                                 Same( PushButtonGetCaption( pushButton ), "&Żegnaj" ) );
   Check( "niewciśnięty, bez fokusu",                !PushButtonGetBuffer( pushButton ) && !PushButtonGetHasFocus( pushButton ) );
   Check( "typeOut zawsze F",                        !PushButtonGetTypeOut( pushButton ) );
   Check( "message \"\"",                            Same( PushButtonGetMessage( pushButton ), "" ) );
   Check( "style \"<>\"",                            Same( PushButtonGetStyle( pushButton ), "<>" ) );
   Check( "colorSpec przy domyślnym SetColor()",     Same( PushButtonGetColorSpec( pushButton ), "W/N,N/W,W+/N,W+/N" ) );
   Check( "bez bloków",                              !PushButtonGetFBlock( pushButton ) && !PushButtonGetSBlock( pushButton ) );

   Check( "SetStyle \"\"",                           PushButtonSetStyle( pushButton, "" ) && Same( PushButtonGetStyle( pushButton ), "" ) );
   Check( "SetStyle 2 znaki z UTF-8",                PushButtonSetStyle( pushButton, "«»" ) && Same( PushButtonGetStyle( pushButton ), "«»" ) );
   Check( "SetStyle 8 znaków ramki",                 PushButtonSetStyle( pushButton, "┌─┐│┘─└│" ) && Same( PushButtonGetStyle( pushButton ), "┌─┐│┘─└│" ) );
   Check( "SetStyle 3 znaki: F, bez zmian",          !PushButtonSetStyle( pushButton, "[x]" ) && Same( PushButtonGetStyle( pushButton ), "┌─┐│┘─└│" ) );
   Check( "SetStyle 7 znaków: F",                    !PushButtonSetStyle( pushButton, "┌─┐│┘─└" ) );
   Check( "SetStyle NULL: domyślny",                 PushButtonSetStyle( pushButton, NULL ) && Same( PushButtonGetStyle( pushButton ), "<>" ) );
   Check( "SetCaption NULL: \"\"",                   PushButtonSetCaption( pushButton, NULL ) && Same( PushButtonGetCaption( pushButton ), "" ) );
   Check( "SetMessage",                              PushButtonSetMessage( pushButton, "Koniec pracy" ) && Same( PushButtonGetMessage( pushButton ), "Koniec pracy" ) );
   Check( "SetCargo",                                PushButtonSetCargo( pushButton, &cargo ) && PushButtonGetCargo( pushButton ) == &cargo );
   Check( "SetRow, SetCol",                          PushButtonSetRow( pushButton, 3 ) && PushButtonSetCol( pushButton, 5 )
                                                     && PushButtonGetRow( pushButton ) == 3 && PushButtonGetCol( pushButton ) == 5 );
   Check( "SetColorSpec",                            PushButtonSetColorSpec( pushButton, "W/B,W+/B,N/W,R/B" ) && Same( PushButtonGetColorSpec( pushButton ), "W/B,W+/B,N/W,R/B" ) );
   Check( "SetColorSpec NULL: domyślny",             PushButtonSetColorSpec( pushButton, NULL ) && Same( PushButtonGetColorSpec( pushButton ), "W/N,N/W,W+/N,W+/N" ) );
   PushButtonFree( pushButton );

   pushButton = PushButtonNew( 2, 10, "x", &full );
   Check( "instance: colorSpec, message, style",     Same( PushButtonGetColorSpec( pushButton ), "W/B,W+/B,N/W,R/B" ) && Same( PushButtonGetMessage( pushButton ), "Koniec" ) && Same( PushButtonGetStyle( pushButton ), "«»" ) );
   Check( "instance: bloki, cargo",                  PushButtonGetFBlock( pushButton ) == OnFocus && PushButtonGetSBlock( pushButton ) == OnPush && PushButtonGetCargo( pushButton ) == &cargo );
   PushButtonFree( pushButton );
   pushButton = PushButtonNew( 2, 10, "x", &plain );
   Check( "instance style pusty: sam napis",         Same( PushButtonGetStyle( pushButton ), "" ) );
   PushButtonFree( pushButton );
   pushButton = PushButtonNew( 2, 10, "x", &badStyle );
   Check( "instance style 3 znaki: domyślny",        Same( PushButtonGetStyle( pushButton ), "<>" ) );
   PushButtonFree( pushButton );

   SetColor( "W/B,GR+/R,,BG/B,N/W" );
   pushButton = PushButtonNew( 2, 10, "x", NULL );
   Check( "colorSpec z SetColor(): 5, 2, 2, 4",      Same( PushButtonGetColorSpec( pushButton ), "N/W,GR+/R,GR+/R,BG/B" ) );
   PushButtonFree( pushButton );
   SetColor( "W/N,N/W,N/N,N/N,N/W" );

   Check( "Get na NULL",                             PushButtonGetRow( NULL ) == 0 && PushButtonGetCaption( NULL ) == NULL && !PushButtonGetBuffer( NULL ) );
   Check( "Set na NULL: F",                          !PushButtonSetRow( NULL, 1 ) && !PushButtonSetStyle( NULL, "<>" ) );
   Check( "metody na NULL: F",                       !PushButtonDisplay( NULL ) && !PushButtonSelect( NULL, NIL ) && !PushButtonSetFocus( NULL ) && !PushButtonKillFocus( NULL ) );
   Check( "HitTest na NULL: HTNOWHERE",              PushButtonHitTest( NULL, 1, 1 ) == HTNOWHERE );
   PushButtonFree( NULL );
}

static void TestHitTest( void )
{
   PushButton *pushButton = PushButtonNew( 5, 10, "&Ok", NULL );

   /* "<>": "<Ok>" in columns 10 to 13 */
   Check( "HitTest \"<>\" na nawiasach: HTCLIENT",   PushButtonHitTest( pushButton, 5, 10 ) == HTCLIENT && PushButtonHitTest( pushButton, 5, 13 ) == HTCLIENT );
   Check( "HitTest \"<>\" na caption: HTCLIENT",     PushButtonHitTest( pushButton, 5, 11 ) == HTCLIENT );
   Check( "HitTest \"<>\" obok: HTNOWHERE",          PushButtonHitTest( pushButton, 5, 9 ) == HTNOWHERE && PushButtonHitTest( pushButton, 5, 14 ) == HTNOWHERE );
   Check( "HitTest \"<>\" w innym wierszu",          PushButtonHitTest( pushButton, 6, 11 ) == HTNOWHERE );

   /* "": "Ok" in columns 10 and 11 */
   PushButtonSetStyle( pushButton, "" );
   Check( "HitTest \"\" na caption: HTCLIENT",       PushButtonHitTest( pushButton, 5, 10 ) == HTCLIENT && PushButtonHitTest( pushButton, 5, 11 ) == HTCLIENT );
   Check( "HitTest \"\" za caption: HTNOWHERE",      PushButtonHitTest( pushButton, 5, 12 ) == HTNOWHERE );

   /* A box: rows 5 to 7, columns 10 to 13 */
   PushButtonSetStyle( pushButton, "┌─┐│┘─└│" );
   Check( "HitTest ramka: rogi górne",               PushButtonHitTest( pushButton, 5, 10 ) == HTTOPLEFT && PushButtonHitTest( pushButton, 5, 13 ) == HTTOPRIGHT );
   Check( "HitTest ramka: góra",                     PushButtonHitTest( pushButton, 5, 11 ) == HTTOP && PushButtonHitTest( pushButton, 5, 12 ) == HTTOP );
   Check( "HitTest ramka: boki",                     PushButtonHitTest( pushButton, 6, 10 ) == HTLEFT && PushButtonHitTest( pushButton, 6, 13 ) == HTRIGHT );
   Check( "HitTest ramka: środek HTCLIENT",          PushButtonHitTest( pushButton, 6, 11 ) == HTCLIENT && PushButtonHitTest( pushButton, 6, 12 ) == HTCLIENT );
   Check( "HitTest ramka: rogi dolne",               PushButtonHitTest( pushButton, 7, 10 ) == HTBOTTOMLEFT && PushButtonHitTest( pushButton, 7, 13 ) == HTBOTTOMRIGHT );
   Check( "HitTest ramka: dół",                      PushButtonHitTest( pushButton, 7, 12 ) == HTBOTTOM );
   Check( "HitTest ramka: poza",                     PushButtonHitTest( pushButton, 8, 11 ) == HTNOWHERE && PushButtonHitTest( pushButton, 6, 14 ) == HTNOWHERE );
   Check( "Display z ramką",                         PushButtonDisplay( pushButton ) );

   PushButtonSetStyle( pushButton, "" );
   PushButtonSetCaption( pushButton, "" );
   Check( "HitTest bez stylu i caption: HTNOWHERE",  PushButtonHitTest( pushButton, 5, 10 ) == HTNOWHERE );
   PushButtonFree( pushButton );
}

static void TestMethods( void )
{
   static const int spaces[] = { K_SPACE, K_SPACE, 'x', 0 };
   PushButton *pushButton = PushButtonNew( 10, 10, "&Zapisz", NULL );
   int         cursor;

   PushButtonSetSBlock( pushButton, OnPush );
   PushButtonSetFBlock( pushButton, OnFocus );
   Check( "Display",                                 PushButtonDisplay( pushButton ) );

   PushButtonSelect( pushButton, NIL );
   Check( "Select bez fokusu: nic",                  pushCalls == 0 && !PushButtonGetBuffer( pushButton ) );

   SetCursor( SC_NORMAL );
   PushButtonSetFocus( pushButton );
   Check( "SetFocus: hasFocus, fBlock z fokusem",    PushButtonGetHasFocus( pushButton ) && focusCalls == 1 && focusSeen );
   cursor = SetCursor( NIL );
   Check( "SetFocus: kursor ukryty",                 cursor == SC_NONE );
   PushButtonSetFocus( pushButton );
   Check( "SetFocus drugi raz: bez fBlock",          focusCalls == 1 );

   PushButtonSelect( pushButton, NIL );
   Check( "Select NIL: sBlock 1 raz, buffer T w nim", pushCalls == 1 && pushSeen );
   Check( "Select NIL: potem buffer F",              !PushButtonGetBuffer( pushButton ) );

   PushButtonSelect( pushButton, K_RETURN );
   Check( "Select K_RETURN: sBlock 2 razy",          pushCalls == 2 && pushSeen && !PushButtonGetBuffer( pushButton ) );

   PushButtonSelect( pushButton, K_LBUTTONDOWN );
   Check( "Select mysz bez wciśnięcia: od razu",     pushCalls == 3 && !PushButtonGetBuffer( pushButton ) );

   Script( spaces );
   PushButtonSelect( pushButton, K_SPACE );
   Check( "Select Spacja: sBlock 4 razy",            pushCalls == 4 && !PushButtonGetBuffer( pushButton ) );
   Check( "Select Spacja: powtórzenia zjedzone",     scriptPos == 3 );
   Check( "Select Spacja: 'x' wraca do bufora",      Inkey( NIL, NIL ) == 'x' );
   Check( "Select Spacja: bufor potem pusty",        Inkey( NIL, NIL ) == 0 );
   GtSetKeyRead( NULL );

   PushButtonKillFocus( pushButton );
   Check( "KillFocus: bez fokusu, fBlock bez fokusu", !PushButtonGetHasFocus( pushButton ) && focusCalls == 2 && !focusSeen );
   cursor = SetCursor( NIL );
   Check( "KillFocus: kursor wraca",                 cursor == SC_NORMAL );
   PushButtonKillFocus( pushButton );
   Check( "KillFocus drugi raz: bez fBlock",         focusCalls == 2 );
   PushButtonFree( pushButton );
}

int main( void )
{
   char text[ 64 ];

   SetColor( "W/N,N/W,N/N,N/N,N/W" );
   Scroll( NIL, NIL, NIL, NIL, 0, 0 );
   TestNew();
   TestHitTest();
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
