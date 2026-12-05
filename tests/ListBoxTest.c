/*
 * Copyright (c) 2024-2026 xDev-Language
 *
 * Library...: xDev-WTUI
 * File......: ListBoxTest.c
 *
 */

// The checks of ListBox: creating, instance variables, the default colors, the scroll bar,
// adding, inserting and deleting items with buffer, topItem and typeOut, getting and setting
// items, FindText, Scroll, Select, NextItem and PrevItem with the list moving, HitTest of a plain
// and a drop-down list, Open and Close, and the focus with fBlock and the cursor. Dragging the
// thumb needs a mouse, so it is not checked. The list boxes draw on the screen while the checks
// run, so the results are kept and shown at the end.

#include "xdev-wtui.h"
#include "xdev-wtui-box.h"
#include "xdev-wtui-classes.h"
#include "xdev-wtui-set.h"
#include "xdev-wtui-setcursor.h"

#include <stdio.h>
#include <string.h>

#define PAGE_LINES  20
#define MAX_RESULTS 160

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
static int   stateSeen = 0;

static void OnFocus( ListBox *listBox )
{
   ++focusCalls;
   focusSeen = ListBoxGetHasFocus( listBox );
}

static void OnState( ListBox *listBox )
{
   ++stateCalls;
   stateSeen = ListBoxGetBuffer( listBox );
}

/* ---------------------------------------------------------------------------------------------
   The checks
   --------------------------------------------------------------------------------------------- */

static void TestNew( void )
{
   int                   cargo = 7;
   const ListBoxInstance full = { .caption = "&Lista", .colorSpec = "W/B,W+/B,W/B,N/W,W/B,W/B,R/B", .coldBox = "", .hotBox = B_SINGLE, .message = "Wybierz", .fBlock = OnFocus, .sBlock = OnState, .cargo = &cargo };
   const ListBoxInstance badBox = { .coldBox = "+-+", .hotBox = "1234567" };
   ListBox              *listBox;
   ScrollBar            *first;
   ScrollBar            *second;
   ScrollBar            *across;

   Check( "New z NIL: NULL",                         !ListBoxNew( NIL, 10, 8, 30, F, NULL ) && !ListBoxNew( 2, NIL, 8, 30, F, NULL ) && !ListBoxNew( 2, 10, NIL, 30, F, NULL ) && !ListBoxNew( 2, 10, 8, NIL, F, NULL ) );

   listBox = ListBoxNew( 2, 10, 8, 30, NIL, NULL );
   Check( "top, left, bottom, right",                ListBoxGetTop( listBox ) == 2 && ListBoxGetLeft( listBox ) == 10 && ListBoxGetBottom( listBox ) == 8 && ListBoxGetRight( listBox ) == 30 );
   Check( "caption \"\" w top, left",                Same( ListBoxGetCaption( listBox ), "" ) && ListBoxGetCapRow( listBox ) == 2 && ListBoxGetCapCol( listBox ) == 10 );
   Check( "message \"\"",                            Same( ListBoxGetMessage( listBox ), "" ) );
   Check( "coldBox B_SINGLE, hotBox B_DOUBLE",       Same( ListBoxGetColdBox( listBox ), B_SINGLE ) && Same( ListBoxGetHotBox( listBox ), B_DOUBLE ) );
   Check( "bez pozycji: buffer, topItem 0, typeOut", ListBoxGetItemCount( listBox ) == 0 && ListBoxGetBuffer( listBox ) == 0 && ListBoxGetTopItem( listBox ) == 0 && ListBoxGetTypeOut( listBox ) );
   Check( "dropDown NIL: zwykła, otwarta",           !ListBoxGetDropDown( listBox ) && ListBoxGetIsOpen( listBox ) );
   Check( "bez fokusu, bloków i paska",              !ListBoxGetHasFocus( listBox ) && !ListBoxGetFBlock( listBox ) && !ListBoxGetSBlock( listBox ) && !ListBoxGetVScroll( listBox ) );
   Check( "colorSpec 7 kolorów",                     Same( ListBoxGetColorSpec( listBox ), "W/N,W+/N,W+/N,N/W,W/N,W/N,W+/N" ) );

   Check( "SetColdBox 5 znaków: F",                  !ListBoxSetColdBox( listBox, "┌─┐│┘" ) && Same( ListBoxGetColdBox( listBox ), B_SINGLE ) );
   Check( "SetColdBox \"\", NULL: B_SINGLE",         ListBoxSetColdBox( listBox, "" ) && Same( ListBoxGetColdBox( listBox ), "" )
                                                     && ListBoxSetColdBox( listBox, NULL ) && Same( ListBoxGetColdBox( listBox ), B_SINGLE ) );
   Check( "SetHotBox B_SINGLE, NULL: B_DOUBLE",      ListBoxSetHotBox( listBox, B_SINGLE ) && ListBoxSetHotBox( listBox, NULL ) && Same( ListBoxGetHotBox( listBox ), B_DOUBLE ) );
   Check( "SetCaption, SetMessage, SetCargo",        ListBoxSetCaption( listBox, "&Lista" ) && Same( ListBoxGetCaption( listBox ), "&Lista" )
                                                     && ListBoxSetMessage( listBox, "Wybierz" ) && Same( ListBoxGetMessage( listBox ), "Wybierz" )
                                                     && ListBoxSetCargo( listBox, &cargo ) && ListBoxGetCargo( listBox ) == &cargo );
   Check( "SetTop, SetLeft, SetBottom, SetRight",    ListBoxSetTop( listBox, 3 ) && ListBoxSetLeft( listBox, 11 ) && ListBoxSetBottom( listBox, 9 ) && ListBoxSetRight( listBox, 31 )
                                                     && ListBoxGetTop( listBox ) == 3 && ListBoxGetLeft( listBox ) == 11 && ListBoxGetBottom( listBox ) == 9 && ListBoxGetRight( listBox ) == 31 );
   Check( "SetCapRow, SetCapCol",                    ListBoxSetCapRow( listBox, 1 ) && ListBoxSetCapCol( listBox, 12 ) && ListBoxGetCapRow( listBox ) == 1 && ListBoxGetCapCol( listBox ) == 12 );
   Check( "SetColorSpec, NULL: domyślny",            ListBoxSetColorSpec( listBox, "W/B,W+/B,W/B,N/W,W/B,W/B,R/B" ) && Same( ListBoxGetColorSpec( listBox ), "W/B,W+/B,W/B,N/W,W/B,W/B,R/B" )
                                                     && ListBoxSetColorSpec( listBox, NULL ) && Same( ListBoxGetColorSpec( listBox ), "W/N,W+/N,W+/N,N/W,W/N,W/N,W+/N" ) );
   Check( "SetTopItem bez pozycji: F",               !ListBoxSetTopItem( listBox, 1 ) );

   across = ScrollBarNew( 1, 20, 1, NULL, SCROLL_HORIZONTAL, NULL );
   Check( "SetVScroll poziomy: F",                   !ListBoxSetVScroll( listBox, across ) && !ListBoxGetVScroll( listBox ) );
   ScrollBarFree( across );
   first = ScrollBarNew( 3, 9, 31, NULL, NIL, NULL );
   second = ScrollBarNew( 3, 9, 31, NULL, NIL, NULL );
   Check( "SetVScroll pionowy",                      ListBoxSetVScroll( listBox, first ) && ListBoxGetVScroll( listBox ) == first );
   Check( "SetVScroll drugi: stary zwolniony",       ListBoxSetVScroll( listBox, second ) && ListBoxGetVScroll( listBox ) == second );
   Check( "SetVScroll NULL: bez paska",              ListBoxSetVScroll( listBox, NULL ) && !ListBoxGetVScroll( listBox ) );
   ListBoxFree( listBox );

   listBox = ListBoxNew( 2, 10, 8, 30, F, &full );
   Check( "instance: caption, colorSpec, message",   Same( ListBoxGetCaption( listBox ), "&Lista" ) && Same( ListBoxGetColorSpec( listBox ), "W/B,W+/B,W/B,N/W,W/B,W/B,R/B" ) && Same( ListBoxGetMessage( listBox ), "Wybierz" ) );
   Check( "instance: coldBox, hotBox",               Same( ListBoxGetColdBox( listBox ), "" ) && Same( ListBoxGetHotBox( listBox ), B_SINGLE ) );
   Check( "instance: fBlock, sBlock, cargo",         ListBoxGetFBlock( listBox ) == OnFocus && ListBoxGetSBlock( listBox ) == OnState && ListBoxGetCargo( listBox ) == &cargo );
   ListBoxFree( listBox );
   listBox = ListBoxNew( 2, 10, 8, 30, F, &badBox );
   Check( "instance zła ramka: domyślne",            Same( ListBoxGetColdBox( listBox ), B_SINGLE ) && Same( ListBoxGetHotBox( listBox ), B_DOUBLE ) );
   ListBoxFree( listBox );

   listBox = ListBoxNew( 2, 10, 8, 30, T, NULL );
   Check( "dropDown: zamknięta",                     ListBoxGetDropDown( listBox ) && !ListBoxGetIsOpen( listBox ) );
   Check( "dropDown: colorSpec 8 kolorów",           Same( ListBoxGetColorSpec( listBox ), "W/N,W+/N,W+/N,N/W,W/N,W/N,W+/N,W/N" ) );
   ListBoxFree( listBox );

   SetColor( "W/B,GR+/R,,BG/B,N/W" );
   listBox = ListBoxNew( 2, 10, 8, 30, F, NULL );
   Check( "colorSpec z SetColor(): 5,5,5,2,3,1,4",   Same( ListBoxGetColorSpec( listBox ), "N/W,N/W,N/W,GR+/R,N/N,W/B,BG/B" ) );
   ListBoxFree( listBox );
   listBox = ListBoxNew( 2, 10, 8, 30, T, NULL );
   Check( "dropDown z SetColor(): ósmy 1",           Same( ListBoxGetColorSpec( listBox ), "N/W,N/W,N/W,GR+/R,N/N,W/B,BG/B,W/B" ) );
   ListBoxFree( listBox );
   SetColor( "W/N,N/W,N/N,N/N,N/W" );

   Check( "Get na NULL",                             ListBoxGetTop( NULL ) == 0 && ListBoxGetCaption( NULL ) == NULL && ListBoxGetItemCount( NULL ) == 0 && !ListBoxGetIsOpen( NULL ) );
   Check( "Set na NULL: F",                          !ListBoxSetTop( NULL, 1 ) && !ListBoxSetVScroll( NULL, NULL ) && !ListBoxSetTopItem( NULL, 1 ) );
   Check( "metody na NULL: F",                       !ListBoxDisplay( NULL ) && !ListBoxOpen( NULL ) && !ListBoxClose( NULL ) && !ListBoxSelect( NULL, 1 )
                                                     && !ListBoxSetFocus( NULL ) && !ListBoxKillFocus( NULL ) && !ListBoxNextItem( NULL ) && !ListBoxPrevItem( NULL ) && !ListBoxScroll( NULL, HTSCROLLUNITINC ) );
   Check( "pozycje na NULL",                         !ListBoxAddItem( NULL, "x", NULL ) && !ListBoxDelItem( NULL, 1 ) && !ListBoxInsItem( NULL, 1, "x", NULL )
                                                     && !ListBoxGetText( NULL, 1 ) && !ListBoxGetData( NULL, 1 ) && !ListBoxGetItem( NULL, 1 ).text );
   Check( "HitTest i FindText na NULL",              ListBoxHitTest( NULL, 1, 1 ) == HTNOWHERE && ListBoxFindText( NULL, "x", NIL, NIL, NIL ) == 0 );
   ListBoxFree( NULL );
}

static void TestItems( void )
{
   ListBox    *listBox = ListBoxNew( 2, 10, 8, 30, F, NULL );
   ListBoxItem item;

   Check( "AddItem NULL: F",                         !ListBoxAddItem( listBox, NULL, "x" ) && ListBoxGetItemCount( listBox ) == 0 );
   ListBoxAddItem( listBox, "Jeden", "1" );
   ListBoxAddItem( listBox, "Dwa", "2" );
   ListBoxAddItem( listBox, "Trzy", NULL );
   Check( "AddItem 3: itemCount, topItem 1",         ListBoxGetItemCount( listBox ) == 3 && ListBoxGetTopItem( listBox ) == 1 && !ListBoxGetTypeOut( listBox ) );
   Check( "GetText, GetData",                        Same( ListBoxGetText( listBox, 2 ), "Dwa" ) && Same( ListBoxGetData( listBox, 2 ), "2" ) && !ListBoxGetData( listBox, 3 ) );
   item = ListBoxGetItem( listBox, 1 );
   Check( "GetItem 1",                               Same( item.text, "Jeden" ) && Same( item.data, "1" ) );
   item = ListBoxGetItem( listBox, 4 );
   Check( "GetItem 4 i GetText 0: NULL",             !item.text && !item.data && !ListBoxGetText( listBox, 0 ) );

   Check( "Select 2 bez fokusu",                     ListBoxSelect( listBox, 2 ) && ListBoxGetBuffer( listBox ) == 2 );
   Check( "Select 9: F, bez zmian",                  !ListBoxSelect( listBox, 9 ) && ListBoxGetBuffer( listBox ) == 2 );

   Check( "InsItem 1: buffer 3",                     ListBoxInsItem( listBox, 1, "Zero", "0" ) && ListBoxGetItemCount( listBox ) == 4 && ListBoxGetBuffer( listBox ) == 3 );
   Check( "InsItem 1: kolejność",                    Same( ListBoxGetText( listBox, 1 ), "Zero" ) && Same( ListBoxGetText( listBox, 3 ), "Dwa" ) );
   Check( "InsItem 5 i NULL: F",                     !ListBoxInsItem( listBox, 5, "Pięć", NULL ) && !ListBoxInsItem( listBox, 1, NULL, NULL ) && ListBoxGetItemCount( listBox ) == 4 );

   Check( "SetText",                                 ListBoxSetText( listBox, 1, "Zerowy" ) && Same( ListBoxGetText( listBox, 1 ), "Zerowy" ) );
   Check( "SetText własnym tekstem",                 ListBoxSetText( listBox, 1, ListBoxGetText( listBox, 1 ) ) && Same( ListBoxGetText( listBox, 1 ), "Zerowy" ) );
   Check( "SetText NULL i poza listą: F",            !ListBoxSetText( listBox, 1, NULL ) && !ListBoxSetText( listBox, 5, "x" ) );
   Check( "SetData NULL",                            ListBoxSetData( listBox, 1, NULL ) && !ListBoxGetData( listBox, 1 ) );
   item.text = "Cztery";
   item.data = "4";
   Check( "SetItem 4",                               ListBoxSetItem( listBox, 4, item ) && Same( ListBoxGetText( listBox, 4 ), "Cztery" ) && Same( ListBoxGetData( listBox, 4 ), "4" ) );
   item.text = NULL;
   Check( "SetItem z text NULL: F",                  !ListBoxSetItem( listBox, 4, item ) && Same( ListBoxGetText( listBox, 4 ), "Cztery" ) );

   /* Zerowy, Jeden, Dwa (selected), Cztery */
   Check( "DelItem 1 przed zaznaczoną: buffer 2",    ListBoxDelItem( listBox, 1 ) && ListBoxGetItemCount( listBox ) == 3 && ListBoxGetBuffer( listBox ) == 2 && Same( ListBoxGetText( listBox, 2 ), "Dwa" ) );
   Check( "DelItem zaznaczonej: następna",           ListBoxDelItem( listBox, 2 ) && ListBoxGetBuffer( listBox ) == 2 && Same( ListBoxGetText( listBox, 2 ), "Cztery" ) );
   Check( "DelItem zaznaczonej ostatniej: 1",        ListBoxDelItem( listBox, 2 ) && ListBoxGetBuffer( listBox ) == 1 && ListBoxGetItemCount( listBox ) == 1 );
   Check( "DelItem 9 i 0: F",                        !ListBoxDelItem( listBox, 9 ) && !ListBoxDelItem( listBox, 0 ) );
   Check( "DelItem ostatniej: pusta",                ListBoxDelItem( listBox, 1 ) && ListBoxGetItemCount( listBox ) == 0 && ListBoxGetBuffer( listBox ) == 0
                                                     && ListBoxGetTopItem( listBox ) == 0 && ListBoxGetTypeOut( listBox ) );
   ListBoxFree( listBox );
}

static void TestFind( void )
{
   ListBox *listBox = ListBoxNew( 2, 10, 8, 30, F, NULL );
   int      exact;

   ListBoxAddItem( listBox, "Żonaty", NULL );
   ListBoxAddItem( listBox, "żaba", NULL );
   ListBoxAddItem( listBox, "Wolny", NULL );
   ListBoxAddItem( listBox, "Wolna", NULL );
   ListBoxAddItem( listBox, "Rozwiedziony", NULL );

   Check( "FindText \"Wol\": 3",                     ListBoxFindText( listBox, "Wol", NIL, NIL, F ) == 3 );
   Check( "FindText \"Wol\" od 4: 4",                ListBoxFindText( listBox, "Wol", 4, NIL, F ) == 4 );
   Check( "FindText \"Wol\" od 5: od początku 3",    ListBoxFindText( listBox, "Wol", 5, NIL, F ) == 3 );
   Check( "FindText \"wol\" z wielkością: 0",        ListBoxFindText( listBox, "wol", NIL, NIL, F ) == 0 );
   Check( "FindText \"wol\" bez wielkości: 3",       ListBoxFindText( listBox, "wol", NIL, F, F ) == 3 );
   Check( "FindText exact \"Wol\": 0",               ListBoxFindText( listBox, "Wol", NIL, NIL, T ) == 0 );
   Check( "FindText exact \"Wolna\": 4",             ListBoxFindText( listBox, "Wolna", NIL, NIL, T ) == 4 );
   Check( "FindText \"żonaty\" bez wielkości: 1",    ListBoxFindText( listBox, "żonaty", NIL, F, T ) == 1 );
   Check( "FindText \"ŻA\" bez wielkości: 2",        ListBoxFindText( listBox, "ŻA", NIL, F, F ) == 2 );
   Check( "FindText \"Wolnyx\": 0",                  ListBoxFindText( listBox, "Wolnyx", NIL, NIL, F ) == 0 );
   Check( "FindText \"\": 1, NULL: 0",               ListBoxFindText( listBox, "", NIL, NIL, F ) == 1 && ListBoxFindText( listBox, NULL, NIL, NIL, F ) == 0 );

   exact = Set( _SET_EXACT, T );
   Check( "FindText exact NIL przy SET EXACT ON",    ListBoxFindText( listBox, "Wol", NIL, NIL, NIL ) == 0 );
   Set( _SET_EXACT, F );
   Check( "FindText exact NIL przy SET EXACT OFF",   ListBoxFindText( listBox, "Wol", NIL, NIL, NIL ) == 3 );
   Set( _SET_EXACT, exact );
   ListBoxFree( listBox );
}

static void TestScroll( void )
{
   ListBox   *listBox = ListBoxNew( 2, 10, 8, 30, F, NULL );    /* 5 rows of items: 3 to 7 */
   ScrollBar *scrollBar = ScrollBarNew( 2, 8, 30, NULL, NIL, NULL );
   char       text[ 16 ];
   int        cursor;

   ListBoxSetVScroll( listBox, scrollBar );
   ListBoxSetSBlock( listBox, OnState );
   ListBoxSetFBlock( listBox, OnFocus );
   for( int i = 1; i <= 12; ++i )
   {
      snprintf( text, sizeof( text ), "Pozycja %d", i );
      ListBoxAddItem( listBox, text, NULL );
   }

   Check( "pasek: total 8, current 1",               ScrollBarGetTotal( scrollBar ) == 8 && ScrollBarGetCurrent( scrollBar ) == 1 );
   Check( "Display",                                 ListBoxDisplay( listBox ) );

   ListBoxScroll( listBox, HTSCROLLUNITINC );
   Check( "Scroll UNITINC: topItem 2, current 2",    ListBoxGetTopItem( listBox ) == 2 && ScrollBarGetCurrent( scrollBar ) == 2 );
   ListBoxScroll( listBox, HTSCROLLBLOCKINC );
   Check( "Scroll BLOCKINC: 7",                      ListBoxGetTopItem( listBox ) == 7 );
   ListBoxScroll( listBox, HTSCROLLBLOCKINC );
   Check( "Scroll BLOCKINC do końca: 8",             ListBoxGetTopItem( listBox ) == 8 && ScrollBarGetCurrent( scrollBar ) == 8 );
   ListBoxScroll( listBox, HTSCROLLUNITINC );
   Check( "Scroll UNITINC na końcu: 8",              ListBoxGetTopItem( listBox ) == 8 );
   ListBoxScroll( listBox, HTSCROLLBLOCKDEC );
   ListBoxScroll( listBox, HTSCROLLBLOCKDEC );
   Check( "Scroll BLOCKDEC 2 razy: 1",               ListBoxGetTopItem( listBox ) == 1 );
   ListBoxScroll( listBox, HTSCROLLUNITDEC );
   Check( "Scroll UNITDEC na początku: 1",           ListBoxGetTopItem( listBox ) == 1 );
   Check( "Scroll innej wartości: bez zmian",        ListBoxScroll( listBox, HTCLIENT ) && ListBoxGetTopItem( listBox ) == 1 );
   Check( "Scroll nie zaznacza",                     ListBoxGetBuffer( listBox ) == 0 && stateCalls == 0 );

   ListBoxSelect( listBox, 10 );
   Check( "Select 10: topItem 6, sBlock",            ListBoxGetBuffer( listBox ) == 10 && ListBoxGetTopItem( listBox ) == 6 && stateCalls == 1 && stateSeen == 10 );
   ListBoxSelect( listBox, 10 );
   Check( "Select 10 drugi raz: bez sBlock",         stateCalls == 1 );
   ListBoxSelect( listBox, 2 );
   Check( "Select 2: topItem 2",                     ListBoxGetTopItem( listBox ) == 2 && stateCalls == 2 );

   ListBoxNextItem( listBox );
   Check( "NextItem bez fokusu: nic",                ListBoxGetBuffer( listBox ) == 2 && stateCalls == 2 );

   SetCursor( SC_NORMAL );
   ListBoxSetFocus( listBox );
   Check( "SetFocus: hasFocus, fBlock z fokusem",    ListBoxGetHasFocus( listBox ) && focusCalls == 1 && focusSeen );
   cursor = SetCursor( NIL );
   Check( "SetFocus: kursor ukryty",                 cursor == SC_NONE );

   for( int i = 0; i < 5; ++i )
      ListBoxNextItem( listBox );
   Check( "NextItem 5 razy: 7, topItem 3",           ListBoxGetBuffer( listBox ) == 7 && ListBoxGetTopItem( listBox ) == 3 && stateCalls == 7 );
   for( int i = 0; i < 6; ++i )
      ListBoxPrevItem( listBox );
   Check( "PrevItem 6 razy: 1, topItem 1",           ListBoxGetBuffer( listBox ) == 1 && ListBoxGetTopItem( listBox ) == 1 && stateCalls == 13 );
   ListBoxPrevItem( listBox );
   Check( "PrevItem na pierwszej: nic",              ListBoxGetBuffer( listBox ) == 1 && stateCalls == 13 );
   ListBoxSelect( listBox, 12 );
   ListBoxNextItem( listBox );
   Check( "NextItem na ostatniej: nic",              ListBoxGetBuffer( listBox ) == 12 && ListBoxGetTopItem( listBox ) == 8 && stateCalls == 14 );

   /* The box 2 to 8, 10 to 30; the scroll bar on column 30, its thumb at row 7; topItem 8 */
   Check( "HitTest pasek: strzałki",                 ListBoxHitTest( listBox, 2, 30 ) == HTSCROLLUNITDEC && ListBoxHitTest( listBox, 8, 30 ) == HTSCROLLUNITINC );
   Check( "HitTest pasek: suwak i przed nim",        ListBoxHitTest( listBox, 7, 30 ) == HTSCROLLTHUMBDRAG && ListBoxHitTest( listBox, 4, 30 ) == HTSCROLLBLOCKDEC );
   Check( "HitTest ramka",                           ListBoxHitTest( listBox, 2, 10 ) == HTTOPLEFT && ListBoxHitTest( listBox, 5, 10 ) == HTLEFT && ListBoxHitTest( listBox, 8, 15 ) == HTBOTTOM );
   Check( "HitTest pozycje 8 i 12",                  ListBoxHitTest( listBox, 3, 15 ) == 8 && ListBoxHitTest( listBox, 7, 15 ) == 12 );
   Check( "HitTest poza",                            ListBoxHitTest( listBox, 9, 15 ) == HTNOWHERE && ListBoxHitTest( listBox, 5, 31 ) == HTNOWHERE );
   ListBoxSetCaption( listBox, "&Lista" );
   Check( "HitTest caption na ramce",                ListBoxHitTest( listBox, 2, 10 ) == HTCAPTION && ListBoxHitTest( listBox, 2, 14 ) == HTCAPTION );
   Check( "HitTest za caption: HTTOP",               ListBoxHitTest( listBox, 2, 15 ) == HTTOP );

   Check( "SetTopItem 4: current 4",                 ListBoxSetTopItem( listBox, 4 ) && ListBoxGetTopItem( listBox ) == 4 && ScrollBarGetCurrent( scrollBar ) == 4 );
   Check( "SetTopItem 13: F",                        !ListBoxSetTopItem( listBox, 13 ) && ListBoxGetTopItem( listBox ) == 4 );

   ListBoxKillFocus( listBox );
   Check( "KillFocus: bez fokusu, fBlock bez fokusu", !ListBoxGetHasFocus( listBox ) && focusCalls == 2 && !focusSeen );
   cursor = SetCursor( NIL );
   Check( "KillFocus: kursor wraca",                 cursor == SC_NORMAL );
   ListBoxKillFocus( listBox );
   Check( "KillFocus drugi raz: bez fBlock",         focusCalls == 2 );
   ListBoxFree( listBox );
}

static void TestRows( void )
{
   ListBox *listBox = ListBoxNew( 10, 40, 16, 60, F, NULL );    /* 5 rows of items: 11 to 15 */

   ListBoxAddItem( listBox, "Jeden", NULL );
   ListBoxAddItem( listBox, "Dwa", NULL );
   ListBoxAddItem( listBox, "Trzy", NULL );
   Check( "Display z pustymi wierszami",             ListBoxDisplay( listBox ) );
   Check( "HitTest ostatnia pozycja: 3",             ListBoxHitTest( listBox, 13, 45 ) == 3 );
   Check( "HitTest pusty wiersz: HTCLIENT",          ListBoxHitTest( listBox, 14, 45 ) == HTCLIENT );

   ListBoxSetColdBox( listBox, "" );
   ListBoxSetHotBox( listBox, "" );
   Check( "bez ramek: Display",                      ListBoxDisplay( listBox ) );
   Check( "bez ramek: pierwszy wiersz to 1",         ListBoxHitTest( listBox, 10, 45 ) == 1 && ListBoxHitTest( listBox, 10, 40 ) == 1 );
   Check( "bez ramek: puste wiersze HTCLIENT",       ListBoxHitTest( listBox, 13, 45 ) == HTCLIENT && ListBoxHitTest( listBox, 16, 60 ) == HTCLIENT );
   Check( "bez ramek: poza",                         ListBoxHitTest( listBox, 17, 45 ) == HTNOWHERE );

   Check( "Close zwykłej listy: nic",                ListBoxClose( listBox ) && ListBoxGetIsOpen( listBox ) );
   ListBoxFree( listBox );
}

static void TestDropDown( void )
{
   ListBox *listBox = ListBoxNew( 2, 40, 8, 60, T, NULL );       /* the list 3 to 8: 4 rows of items */

   ListBoxAddItem( listBox, "Alfa", NULL );
   ListBoxAddItem( listBox, "Beta", NULL );
   ListBoxAddItem( listBox, "Gamma", NULL );
   ListBoxSelect( listBox, 2 );
   Check( "zamknięta: Display",                      ListBoxDisplay( listBox ) );
   Check( "zamknięta: górny wiersz HTCLIENT",        ListBoxHitTest( listBox, 2, 45 ) == HTCLIENT );
   Check( "zamknięta: przycisk HTDROPBUTTON",        ListBoxHitTest( listBox, 2, 60 ) == HTDROPBUTTON );
   Check( "zamknięta: pod nią HTNOWHERE",            ListBoxHitTest( listBox, 4, 45 ) == HTNOWHERE );

   Check( "Open",                                    ListBoxOpen( listBox ) && ListBoxGetIsOpen( listBox ) );
   Check( "otwarta: ramka od wiersza 3",             ListBoxHitTest( listBox, 3, 40 ) == HTTOPLEFT && ListBoxHitTest( listBox, 8, 45 ) == HTBOTTOM );
   Check( "otwarta: pozycje 1 do 3",                 ListBoxHitTest( listBox, 4, 45 ) == 1 && ListBoxHitTest( listBox, 6, 45 ) == 3 );
   Check( "otwarta: pusty wiersz HTCLIENT",          ListBoxHitTest( listBox, 7, 45 ) == HTCLIENT );
   Check( "otwarta: przycisk dalej",                 ListBoxHitTest( listBox, 2, 60 ) == HTDROPBUTTON );
   Check( "Open drugi raz: nic",                     ListBoxOpen( listBox ) && ListBoxGetIsOpen( listBox ) );

   ListBoxSetFocus( listBox );
   ListBoxKillFocus( listBox );
   Check( "KillFocus zamyka listę",                  !ListBoxGetIsOpen( listBox ) );
   Check( "Close zamkniętej: nic",                   ListBoxClose( listBox ) && !ListBoxGetIsOpen( listBox ) );
   Check( "Open i Close",                            ListBoxOpen( listBox ) && ListBoxClose( listBox ) && !ListBoxGetIsOpen( listBox ) );
   ListBoxFree( listBox );
}

int main( void )
{
   char text[ 64 ];

   SetColor( "W/N,N/W,N/N,N/N,N/W" );
   Scroll( NIL, NIL, NIL, NIL, 0, 0 );
   TestNew();
   TestItems();
   TestFind();
   TestScroll();
   TestRows();
   TestDropDown();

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
