/*
 * Copyright (c) 2024-2026 xDev-Language
 *
 * Library...: xDev-WTUI
 * File......: RadioGroupTest.c
 *
 */

// The checks of RadioGroup: creating, instance variables, the boxes, the default colors, adding,
// inserting and deleting radio buttons with buffer and typeOut, select, nextItem and prevItem
// around the ends, getAccel, hitTest, setColor, setStyle, and the focus with fBlock and the
// cursor. The radio groups draw on the screen while the checks run, so the results are kept and
// shown at the end.

#include "xdev-wtui.h"
#include "xdev-wtui-box.h"
#include "xdev-wtui-classes.h"
#include "xdev-wtui-inkey.h"
#include "xdev-wtui-setcursor.h"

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

// T: only the radio button at selected (from 1; 0: none) of the radio group is selected
static int OnlySelected( RadioGroup *radioGroup, int selected )
{
   for( int i = 1; i <= RadioGroupGetItemCount( radioGroup ); ++i )
   {
      if( RadioButtoGetBuffer( RadioGroupGetItem( radioGroup, i ) ) != ( i == selected ) )
         return 0;
   }

   return RadioGroupGetBuffer( radioGroup ) == selected;
}

/* ---------------------------------------------------------------------------------------------
   The block: it counts its calls and keeps what it saw
   --------------------------------------------------------------------------------------------- */

static int   focusCalls = 0;
static xBool focusSeen = F;

static void OnFocus( RadioGroup *radioGroup )
{
   ++focusCalls;
   focusSeen = RadioGroupGetHasFocus( radioGroup );
}

/* ---------------------------------------------------------------------------------------------
   The checks
   --------------------------------------------------------------------------------------------- */

static void TestNew( void )
{
   int                      cargo = 7;
   const RadioGroupInstance full = { .caption = "&Stan", .colorSpec = "W/B,W+/B,R/B", .coldBox = "", .hotBox = B_SINGLE, .message = "Stan cywilny", .fBlock = OnFocus, .cargo = &cargo };
   const RadioGroupInstance badBox = { .coldBox = "+-+", .hotBox = "1234567" };
   RadioGroup              *radioGroup;

   Check( "New z NIL: NULL",                         !RadioGroupNew( NIL, 1, 5, 20, NULL ) && !RadioGroupNew( 1, NIL, 5, 20, NULL ) && !RadioGroupNew( 1, 1, NIL, 20, NULL ) && !RadioGroupNew( 1, 1, 5, NIL, NULL ) );

   radioGroup = RadioGroupNew( 2, 5, 7, 30, NULL );
   Check( "top, left, bottom, right",                RadioGroupGetTop( radioGroup ) == 2 && RadioGroupGetLeft( radioGroup ) == 5 && RadioGroupGetBottom( radioGroup ) == 7 && RadioGroupGetRight( radioGroup ) == 30 );
   Check( "caption \"\", capRow top, capCol left + 2", Same( RadioGroupGetCaption( radioGroup ), "" ) && RadioGroupGetCapRow( radioGroup ) == 2 && RadioGroupGetCapCol( radioGroup ) == 7 );
   Check( "message \"\"",                            Same( RadioGroupGetMessage( radioGroup ), "" ) );
   Check( "coldBox B_SINGLE, hotBox B_DOUBLE",       Same( RadioGroupGetColdBox( radioGroup ), B_SINGLE ) && Same( RadioGroupGetHotBox( radioGroup ), B_DOUBLE ) );
   Check( "colorSpec przy domyślnym SetColor()",     Same( RadioGroupGetColorSpec( radioGroup ), "W/N,W/N,W+/N" ) );
   Check( "bez przycisków: buffer 0, typeOut T",     RadioGroupGetItemCount( radioGroup ) == 0 && RadioGroupGetBuffer( radioGroup ) == 0 && RadioGroupGetTypeOut( radioGroup ) );
   Check( "bez fokusu, bez fBlock",                  !RadioGroupGetHasFocus( radioGroup ) && !RadioGroupGetFBlock( radioGroup ) );

   Check( "SetColdBox \"\"",                         RadioGroupSetColdBox( radioGroup, "" ) && Same( RadioGroupGetColdBox( radioGroup ), "" ) );
   Check( "SetColdBox 9 znaków",                     RadioGroupSetColdBox( radioGroup, "┌─┐│┘─└│ " ) && Same( RadioGroupGetColdBox( radioGroup ), "┌─┐│┘─└│ " ) );
   Check( "SetColdBox 5 znaków: F, bez zmian",       !RadioGroupSetColdBox( radioGroup, "┌─┐│┘" ) && Same( RadioGroupGetColdBox( radioGroup ), "┌─┐│┘─└│ " ) );
   Check( "SetColdBox NULL: B_SINGLE",               RadioGroupSetColdBox( radioGroup, NULL ) && Same( RadioGroupGetColdBox( radioGroup ), B_SINGLE ) );
   Check( "SetHotBox B_SINGLE, NULL: B_DOUBLE",      RadioGroupSetHotBox( radioGroup, B_SINGLE ) && Same( RadioGroupGetHotBox( radioGroup ), B_SINGLE )
                                                     && RadioGroupSetHotBox( radioGroup, NULL ) && Same( RadioGroupGetHotBox( radioGroup ), B_DOUBLE ) );
   Check( "SetCaption, SetMessage",                  RadioGroupSetCaption( radioGroup, "&Stan" ) && Same( RadioGroupGetCaption( radioGroup ), "&Stan" )
                                                     && RadioGroupSetMessage( radioGroup, "Stan cywilny" ) && Same( RadioGroupGetMessage( radioGroup ), "Stan cywilny" ) );
   Check( "SetCaption NULL: \"\"",                   RadioGroupSetCaption( radioGroup, NULL ) && Same( RadioGroupGetCaption( radioGroup ), "" ) );
   Check( "SetCargo",                                RadioGroupSetCargo( radioGroup, &cargo ) && RadioGroupGetCargo( radioGroup ) == &cargo );
   Check( "SetTop, SetLeft, SetBottom, SetRight",    RadioGroupSetTop( radioGroup, 1 ) && RadioGroupSetLeft( radioGroup, 2 ) && RadioGroupSetBottom( radioGroup, 8 ) && RadioGroupSetRight( radioGroup, 40 )
                                                     && RadioGroupGetTop( radioGroup ) == 1 && RadioGroupGetLeft( radioGroup ) == 2 && RadioGroupGetBottom( radioGroup ) == 8 && RadioGroupGetRight( radioGroup ) == 40 );
   Check( "SetCapRow, SetCapCol",                    RadioGroupSetCapRow( radioGroup, 3 ) && RadioGroupSetCapCol( radioGroup, 9 ) && RadioGroupGetCapRow( radioGroup ) == 3 && RadioGroupGetCapCol( radioGroup ) == 9 );
   Check( "SetColorSpec, NULL: domyślny",            RadioGroupSetColorSpec( radioGroup, "W/B,W+/B,R/B" ) && Same( RadioGroupGetColorSpec( radioGroup ), "W/B,W+/B,R/B" )
                                                     && RadioGroupSetColorSpec( radioGroup, NULL ) && Same( RadioGroupGetColorSpec( radioGroup ), "W/N,W/N,W+/N" ) );
   RadioGroupFree( radioGroup );

   radioGroup = RadioGroupNew( 2, 5, 7, 30, &full );
   Check( "instance: caption, colorSpec, message",   Same( RadioGroupGetCaption( radioGroup ), "&Stan" ) && Same( RadioGroupGetColorSpec( radioGroup ), "W/B,W+/B,R/B" ) && Same( RadioGroupGetMessage( radioGroup ), "Stan cywilny" ) );
   Check( "instance: coldBox, hotBox",               Same( RadioGroupGetColdBox( radioGroup ), "" ) && Same( RadioGroupGetHotBox( radioGroup ), B_SINGLE ) );
   Check( "instance: fBlock, cargo",                 RadioGroupGetFBlock( radioGroup ) == OnFocus && RadioGroupGetCargo( radioGroup ) == &cargo );
   RadioGroupFree( radioGroup );
   radioGroup = RadioGroupNew( 2, 5, 7, 30, &badBox );
   Check( "instance zła ramka: domyślne",            Same( RadioGroupGetColdBox( radioGroup ), B_SINGLE ) && Same( RadioGroupGetHotBox( radioGroup ), B_DOUBLE ) );
   RadioGroupFree( radioGroup );

   SetColor( "W/B,GR+/R,,BG/B,N/W" );
   radioGroup = RadioGroupNew( 2, 5, 7, 30, NULL );
   Check( "colorSpec z SetColor(): 3, 1, 4",         Same( RadioGroupGetColorSpec( radioGroup ), "N/N,W/B,BG/B" ) );
   RadioGroupFree( radioGroup );
   SetColor( "W/N,N/W,N/N,N/N,N/W" );

   Check( "Get na NULL",                             RadioGroupGetTop( NULL ) == 0 && RadioGroupGetCaption( NULL ) == NULL && RadioGroupGetItemCount( NULL ) == 0 && !RadioGroupGetTypeOut( NULL ) );
   Check( "Set na NULL: F",                          !RadioGroupSetTop( NULL, 1 ) && !RadioGroupSetColdBox( NULL, "" ) );
   Check( "metody na NULL: F",                       !RadioGroupDisplay( NULL ) && !RadioGroupSelect( NULL, 1 ) && !RadioGroupSetFocus( NULL ) && !RadioGroupKillFocus( NULL )
                                                     && !RadioGroupNextItem( NULL ) && !RadioGroupPrevItem( NULL ) && !RadioGroupSetColor( NULL, NULL ) && !RadioGroupSetStyle( NULL, NULL ) );
   Check( "przyciski na NULL",                       !RadioGroupAddItem( NULL, NULL ) && !RadioGroupDelItem( NULL, 1 ) && !RadioGroupInsItem( NULL, 1, NULL ) && !RadioGroupGetItem( NULL, 1 ) );
   Check( "HitTest i GetAccel na NULL",              RadioGroupHitTest( NULL, 1, 1 ) == HTNOWHERE && RadioGroupGetAccel( NULL, 'a' ) == 0 );
   RadioGroupFree( NULL );
}

static void TestItems( void )
{
   RadioGroup *radioGroup = RadioGroupNew( 2, 5, 7, 30, NULL );
   RadioButto *first = RadioButtoNew( 3, 7, "Pierwszy", NULL );
   RadioButto *second = RadioButtoNew( 4, 7, "Drugi", NULL );
   RadioButto *third = RadioButtoNew( 5, 7, "Trzeci", NULL );
   RadioButto *zero = RadioButtoNew( 6, 7, "Zerowy", NULL );
   RadioButto *spare = RadioButtoNew( 6, 7, "Zapasowy", NULL );

   Check( "AddItem NULL: F",                         !RadioGroupAddItem( radioGroup, NULL ) && RadioGroupGetItemCount( radioGroup ) == 0 );
   RadioGroupAddItem( radioGroup, first );
   RadioGroupAddItem( radioGroup, second );
   RadioGroupAddItem( radioGroup, third );
   Check( "AddItem 3: itemCount 3, typeOut F",       RadioGroupGetItemCount( radioGroup ) == 3 && !RadioGroupGetTypeOut( radioGroup ) );
   Check( "GetItem 1, 2, 3",                         RadioGroupGetItem( radioGroup, 1 ) == first && RadioGroupGetItem( radioGroup, 2 ) == second && RadioGroupGetItem( radioGroup, 3 ) == third );
   Check( "GetItem 0 i 4: NULL",                     !RadioGroupGetItem( radioGroup, 0 ) && !RadioGroupGetItem( radioGroup, 4 ) );

   Check( "Select 2 bez fokusu",                     RadioGroupSelect( radioGroup, 2 ) && OnlySelected( radioGroup, 2 ) );
   Check( "Select 4: F, bez zmian",                  !RadioGroupSelect( radioGroup, 4 ) && OnlySelected( radioGroup, 2 ) );
   Check( "Select 0: F",                             !RadioGroupSelect( radioGroup, 0 ) );

   Check( "InsItem 1: przesuwa, buffer 3",           RadioGroupInsItem( radioGroup, 1, zero ) && RadioGroupGetItemCount( radioGroup ) == 4 && RadioGroupGetBuffer( radioGroup ) == 3 );
   Check( "InsItem 1: kolejność",                    RadioGroupGetItem( radioGroup, 1 ) == zero && RadioGroupGetItem( radioGroup, 3 ) == second && OnlySelected( radioGroup, 3 ) );
   Check( "InsItem 5 (za końcem): F",                !RadioGroupInsItem( radioGroup, 5, spare ) && RadioGroupGetItemCount( radioGroup ) == 4 );
   Check( "InsItem NULL: F",                         !RadioGroupInsItem( radioGroup, 1, NULL ) );
   Check( "InsItem 4 po zaznaczonym: buffer 3",      RadioGroupInsItem( radioGroup, 4, spare ) && RadioGroupGetBuffer( radioGroup ) == 3 && RadioGroupGetItem( radioGroup, 4 ) == spare );

   Check( "DelItem 1 przed zaznaczonym: buffer 2",   RadioGroupDelItem( radioGroup, 1 ) && RadioGroupGetItemCount( radioGroup ) == 4 && RadioGroupGetBuffer( radioGroup ) == 2 );
   Check( "DelItem 1: kolejność",                    RadioGroupGetItem( radioGroup, 1 ) == first && RadioGroupGetItem( radioGroup, 2 ) == second && OnlySelected( radioGroup, 2 ) );
   Check( "DelItem 3 po zaznaczonym: buffer 2",      RadioGroupDelItem( radioGroup, 3 ) && RadioGroupGetBuffer( radioGroup ) == 2 && RadioGroupGetItem( radioGroup, 3 ) == third );
   Check( "DelItem 2 zaznaczony: buffer 0",          RadioGroupDelItem( radioGroup, 2 ) && RadioGroupGetItemCount( radioGroup ) == 2 && RadioGroupGetBuffer( radioGroup ) == 0 );
   Check( "DelItem 9 i 0: F",                        !RadioGroupDelItem( radioGroup, 9 ) && !RadioGroupDelItem( radioGroup, 0 ) );
   RadioGroupDelItem( radioGroup, 1 );
   RadioGroupDelItem( radioGroup, 1 );
   Check( "DelItem wszystkich: typeOut T",           RadioGroupGetItemCount( radioGroup ) == 0 && RadioGroupGetTypeOut( radioGroup ) );
   RadioGroupFree( radioGroup );
}

static void TestMethods( void )
{
   RadioGroup *radioGroup = RadioGroupNew( 2, 5, 7, 30, NULL );
   int         cursor;

   RadioGroupSetCaption( radioGroup, "&Stan" );
   RadioGroupSetFBlock( radioGroup, OnFocus );
   RadioGroupAddItem( radioGroup, RadioButtoNew( 3, 7, "&Wolny", NULL ) );
   RadioGroupAddItem( radioGroup, RadioButtoNew( 4, 7, "&Żonaty", NULL ) );
   RadioGroupAddItem( radioGroup, RadioButtoNew( 5, 7, "&Rozwiedziony", NULL ) );
   Check( "Display",                                 RadioGroupDisplay( radioGroup ) );

   RadioGroupNextItem( radioGroup );
   RadioGroupPrevItem( radioGroup );
   Check( "Next i Prev bez fokusu: nic",             OnlySelected( radioGroup, 0 ) );

   SetCursor( SC_NORMAL );
   RadioGroupSetFocus( radioGroup );
   Check( "SetFocus: hasFocus, fBlock z fokusem",    RadioGroupGetHasFocus( radioGroup ) && focusCalls == 1 && focusSeen );
   Check( "SetFocus: przyciski z fokusem",           RadioButtoGetHasFocus( RadioGroupGetItem( radioGroup, 1 ) ) && RadioButtoGetHasFocus( RadioGroupGetItem( radioGroup, 3 ) ) );
   cursor = SetCursor( NIL );
   Check( "SetFocus: kursor ukryty",                 cursor == SC_NONE );
   RadioGroupSetFocus( radioGroup );
   Check( "SetFocus drugi raz: bez fBlock",          focusCalls == 1 );

   RadioGroupNextItem( radioGroup );
   Check( "Next bez zaznaczenia: 1",                 OnlySelected( radioGroup, 1 ) );
   RadioGroupNextItem( radioGroup );
   RadioGroupNextItem( radioGroup );
   Check( "Next, Next: 3",                           OnlySelected( radioGroup, 3 ) );
   RadioGroupNextItem( radioGroup );
   Check( "Next za ostatnim: 1",                     OnlySelected( radioGroup, 1 ) );
   RadioGroupPrevItem( radioGroup );
   Check( "Prev przed pierwszym: 3",                 OnlySelected( radioGroup, 3 ) );
   RadioGroupPrevItem( radioGroup );
   Check( "Prev: 2",                                 OnlySelected( radioGroup, 2 ) );

   Check( "GetAccel 'w' i 'R'",                      RadioGroupGetAccel( radioGroup, 'w' ) == 1 && RadioGroupGetAccel( radioGroup, 'R' ) == 3 );
   Check( "GetAccel 'Ż': 2",                         RadioGroupGetAccel( radioGroup, KEY_UNICODE( 0x17B ) ) == 2 );
   Check( "GetAccel 'x': 0",                         RadioGroupGetAccel( radioGroup, 'x' ) == 0 );

   Check( "HitTest rogi",                            RadioGroupHitTest( radioGroup, 2, 5 ) == HTTOPLEFT && RadioGroupHitTest( radioGroup, 2, 30 ) == HTTOPRIGHT
                                                     && RadioGroupHitTest( radioGroup, 7, 5 ) == HTBOTTOMLEFT && RadioGroupHitTest( radioGroup, 7, 30 ) == HTBOTTOMRIGHT );
   Check( "HitTest boki",                            RadioGroupHitTest( radioGroup, 2, 20 ) == HTTOP && RadioGroupHitTest( radioGroup, 7, 20 ) == HTBOTTOM
                                                     && RadioGroupHitTest( radioGroup, 4, 5 ) == HTLEFT && RadioGroupHitTest( radioGroup, 4, 30 ) == HTRIGHT );
   Check( "HitTest caption na ramce: HTCAPTION",     RadioGroupHitTest( radioGroup, 2, 7 ) == HTCAPTION && RadioGroupHitTest( radioGroup, 2, 10 ) == HTCAPTION );
   Check( "HitTest za caption: HTTOP",               RadioGroupHitTest( radioGroup, 2, 11 ) == HTTOP );
   Check( "HitTest przyciski: 1, 2, 3",              RadioGroupHitTest( radioGroup, 3, 7 ) == 1 && RadioGroupHitTest( radioGroup, 4, 12 ) == 2 && RadioGroupHitTest( radioGroup, 5, 9 ) == 3 );
   Check( "HitTest w środku: HTCLIENT",              RadioGroupHitTest( radioGroup, 6, 10 ) == HTCLIENT && RadioGroupHitTest( radioGroup, 3, 25 ) == HTCLIENT );
   Check( "HitTest poza: HTNOWHERE",                 RadioGroupHitTest( radioGroup, 8, 10 ) == HTNOWHERE && RadioGroupHitTest( radioGroup, 4, 31 ) == HTNOWHERE );

   Check( "SetStyle wszystkim",                      RadioGroupSetStyle( radioGroup, "(•○)" ) && Same( RadioButtoGetStyle( RadioGroupGetItem( radioGroup, 1 ) ), "(•○)" )
                                                     && Same( RadioButtoGetStyle( RadioGroupGetItem( radioGroup, 3 ) ), "(•○)" ) );
   Check( "SetStyle 3 znaki: F, bez zmian",          !RadioGroupSetStyle( radioGroup, "(*)" ) && Same( RadioButtoGetStyle( RadioGroupGetItem( radioGroup, 2 ) ), "(•○)" ) );
   Check( "SetStyle NULL: \"(* )\"",                 RadioGroupSetStyle( radioGroup, NULL ) && Same( RadioButtoGetStyle( RadioGroupGetItem( radioGroup, 2 ) ), "(* )" ) );
   Check( "SetColor wszystkim",                      RadioGroupSetColor( radioGroup, "W/B,W+/B,N/W,GR+/W,W/B,R/B,R/W" )
                                                     && Same( RadioButtoGetColorSpec( RadioGroupGetItem( radioGroup, 1 ) ), "W/B,W+/B,N/W,GR+/W,W/B,R/B,R/W" )
                                                     && Same( RadioButtoGetColorSpec( RadioGroupGetItem( radioGroup, 3 ) ), "W/B,W+/B,N/W,GR+/W,W/B,R/B,R/W" ) );
   Check( "SetColor NULL: domyślne",                 RadioGroupSetColor( radioGroup, NULL ) && Same( RadioButtoGetColorSpec( RadioGroupGetItem( radioGroup, 2 ) ), "W/N,W+/N,W+/N,N/W,W/N,W/N,W+/N" ) );

   RadioGroupKillFocus( radioGroup );
   Check( "KillFocus: bez fokusu, fBlock bez fokusu", !RadioGroupGetHasFocus( radioGroup ) && focusCalls == 2 && !focusSeen );
   Check( "KillFocus: przyciski bez fokusu",         !RadioButtoGetHasFocus( RadioGroupGetItem( radioGroup, 1 ) ) && !RadioButtoGetHasFocus( RadioGroupGetItem( radioGroup, 3 ) ) );
   cursor = SetCursor( NIL );
   Check( "KillFocus: kursor wraca",                 cursor == SC_NORMAL );
   RadioGroupKillFocus( radioGroup );
   Check( "KillFocus drugi raz: bez fBlock",         focusCalls == 2 );
   Check( "zaznaczenie zostaje: 2",                  OnlySelected( radioGroup, 2 ) );

   RadioGroupSetColdBox( radioGroup, "" );
   RadioGroupSetHotBox( radioGroup, "" );
   Check( "HitTest bez ramek: róg to HTCLIENT",      RadioGroupHitTest( radioGroup, 2, 5 ) == HTCLIENT && RadioGroupHitTest( radioGroup, 7, 30 ) == HTCLIENT );
   Check( "Display bez ramek",                       RadioGroupDisplay( radioGroup ) );
   RadioGroupFree( radioGroup );
}

int main( void )
{
   char text[ 64 ];

   SetColor( "W/N,N/W,N/N,N/N,N/W" );
   Scroll( NIL, NIL, NIL, NIL, 0, 0 );
   TestNew();
   TestItems();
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
