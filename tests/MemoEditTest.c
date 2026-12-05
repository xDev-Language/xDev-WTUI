/*
 * Copyright (c) 2024-2026 xDev-Language
 *
 * Library...: xDev-WTUI
 * File......: MemoEditTest.c
 *
 */

// The checks of MemoEdit(): the text in and out (line ends, soft carriage returns in both forms,
// word wrap at load, tabs, bytes that are not UTF-8, characters above U+FFFF), ME_DISPLAY, the
// drawing, the keys that move the cursor (also over tabs and after the end of a line), the keys
// that edit, word wrap while typing and Ctrl+B, the question of Esc, browse mode, the mouse, and
// the user function: its modes, line, column, cargo and answers. The keys come from
// GtSetKeyRead(), the mouse position from MSetPos(); when the keys run out Ctrl+W comes. The
// screen rows are read with SaveScreen(), 12 bytes a cell: the character in two bytes, then the
// color. The results are kept and shown at the end.

#include "xdev-wtui.h"
#include "xdev-wtui-inkey.h"
#include "xdev-wtui-memoedit.h"
#include "xdev-wtui-set.h"
#include "xdev-wtui-setcursor.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PAGE_LINES  20
#define MAX_RESULTS 160
#define CELL_SIZE   12

/* The Inkey() value of a Unicode character up to U+FFFF, as the terminal gives it */
#define KEY_UNICODE( c ) ( 0x43000000 | ( c ) )

/* An extended key of the keyboard (KX_...) and a letter with Ctrl, as the terminal gives them */
#define KEY_EXT( kx, flags ) ( 0x41000000 | ( ( flags ) << 16 ) | ( kx ) )
#define KEY_CTRL( c )        ( 0x42020000 | ( c ) )

#define KX_RIGHT    16
#define KX_HOME     17
#define KX_END      18
#define KF_CTRL     0x02
#define KF_KEYPAD   0x08

/* The color: SetColor( "W/N,N/W" ) */
#define STANDARD    0x07

/* The soft carriage return of the result */
#define SOFT        "\xC2\x8D\n"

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

// T: text is expected
static int Same( const char *text, const char *expected )
{
   return text && strcmp( text, expected ) == 0;
}

// first, the end of a line of the system and second, in a buffer of the caller
static const char *WithEol( char *buffer, size_t size, const char *first, const char *second )
{
   snprintf( buffer, size, "%s%s%s", first, Eol( NULL ), second );

   return buffer;
}

/* ---------------------------------------------------------------------------------------------
   A screen cell: its character and color
   --------------------------------------------------------------------------------------------- */

// The character of the screen cell
static int CellChar( int row, int col )
{
   char *screen = SaveScreen( row, col, row, col );
   int   character = ( ( unsigned char * )screen )[ 0 ] | ( ( ( unsigned char * )screen )[ 1 ] << 8 );

   free( screen );

   return character;
}

// The color of the screen cell
static int CellColor( int row, int col )
{
   char *screen = SaveScreen( row, col, row, col );
   int   color = ( ( unsigned char * )screen )[ 2 ];

   free( screen );

   return color;
}

// T: the screen row shows text (ASCII) in the standard color in the window, columns 10 to 19,
// filled with spaces to the width
static int Line( int row, const char *text )
{
   int len = ( int )strlen( text );

   for( int col = 0; col < 10; ++col )
   {
      int character = IIF( col < len, ( unsigned char )text[ col ], ' ' );

      if( CellChar( row, 10 + col ) != character || CellColor( row, 10 + col ) != STANDARD )
         return 0;
   }

   return 1;
}

/* ---------------------------------------------------------------------------------------------
   The keys and the mouse events: GtSetKeyRead() gives them one by one, then Ctrl+W
   --------------------------------------------------------------------------------------------- */

typedef struct
{
   int key;
   int row;   /* NIL: a key; otherwise the mouse position of a mouse event */
   int col;
} Event;

#define KEY( k )            { ( k ), NIL, NIL }
#define MOUSE( k, r, c )    { ( k ), ( r ), ( c ) }
#define END                 { 0, NIL, NIL }

static const Event *script;
static int          scriptPos;

static int ScriptKey( int value )
{
   const Event *event;

   ( void )value;
   if( !script[ scriptPos ].key )
      return K_CTRL_W;

   event = &script[ scriptPos++ ];
   if( event->row != NIL )
      MSetPos( event->row, event->col );

   return event->key;
}

/* ---------------------------------------------------------------------------------------------
   The user functions: they keep what they saw
   --------------------------------------------------------------------------------------------- */

#define MAX_CALLS 32

typedef struct
{
   int mode;
   int line;
   int col;
   int key;   /* LastKey() */
} Call;

static Call  calls[ MAX_CALLS ];
static int   callCount;
static void *cargoSeen;
static int   cargoValue;
static int   initAnswer;   /* the answer to the first ME_INIT */

// Keep one call
static void Keep( int mode, int line, int col, void *cargo )
{
   if( callCount < MAX_CALLS )
   {
      calls[ callCount ].mode = mode;
      calls[ callCount ].line = line;
      calls[ callCount ].col = col;
      calls[ callCount ].key = LastKey();
      ++callCount;
   }

   cargoSeen = cargo;
}

// Keep the call; the first ME_INIT gets initAnswer, everything else ME_DEFAULT
static int Record( int mode, int line, int col, void *cargo )
{
   Keep( mode, line, col, cargo );
   if( mode == ME_INIT && callCount == 1 )
      return initAnswer;

   return ME_DEFAULT;
}

// Keep the call; F2 ME_WORDRIGHT, F3 ME_BOTTOMRIGHT, F4 Ctrl+W, F5 Ctrl+Y, Ctrl+Y ME_IGNORE
static int Answer( int mode, int line, int col, void *cargo )
{
   Keep( mode, line, col, cargo );
   if( mode != ME_UNKEY && mode != ME_UNKEYX )
      return ME_DEFAULT;

   switch( LastKey() )
   {
   case K_F2:
      return ME_WORDRIGHT;

   case K_F3:
      return ME_BOTTOMRIGHT;

   case K_F4:
      return K_CTRL_W;

   case K_F5:
      return K_CTRL_Y;

   case K_CTRL_Y:
      return ME_IGNORE;
   }

   return ME_DEFAULT;
}

// T: call n has the mode, the line and the column
static int Called( int n, int mode, int line, int col )
{
   return n < callCount && calls[ n ].mode == mode && calls[ n ].line == line && calls[ n ].col == col;
}

/* ---------------------------------------------------------------------------------------------
   MemoEdit in the window rows 2-5, columns 10-19: lineLength 9 by default
   --------------------------------------------------------------------------------------------- */

// MemoEdit() of text with the events on a clear screen
static const char *RunAt( const char *text, const Event *events, int editMode, MemoEditBlock block, int lineLength )
{
   const char *result;

   Scroll( NIL, NIL, NIL, NIL, 0, 0 );
   SetCursor( SC_NORMAL );
   script = events;
   scriptPos = 0;
   callCount = 0;
   cargoSeen = NULL;
   GtSetKeyRead( ScriptKey );
   result = MemoEdit( text, 2, 10, 5, 19, editMode, block, lineLength, NIL, NIL, NIL, NIL, NIL, &cargoValue );
   GtSetKeyRead( NULL );

   return result;
}

// MemoEdit() of text with the events in edit mode, no user function, lineLength by default
static const char *Run( const char *text, const Event *events )
{
   return RunAt( text, events, T, NULL, NIL );
}

static const Event none[] = { END };

/* ---------------------------------------------------------------------------------------------
   The blocks of SetKey(): they count their calls in the cargo and keep ReadVar()
   --------------------------------------------------------------------------------------------- */

static char keyVar[ 16 ] = "?";

// Takes the key
static xBool KeyTake( const char *readVar, void *cargo )
{
   ++*( int * )cargo;
   snprintf( keyVar, sizeof( keyVar ), "%s", readVar );

   return T;
}

// Lets the wait state use the key
static xBool KeyPass( const char *readVar, void *cargo )
{
   ( void )readVar;
   ++*( int * )cargo;

   return F;
}

/* ---------------------------------------------------------------------------------------------
   The checks
   --------------------------------------------------------------------------------------------- */

static void TestText( void )
{
   static const Event esc[] = { KEY( 'X' ), KEY( K_ESC ), END };
   static const Event typed[] = { KEY( 'a' ), KEY( K_ENTER ), KEY( 'b' ), END };
   char               buffer[ 64 ];

   Check( "CR LF bez zmian",                          Same( Run( "abc\r\ndef", none ), "abc\r\ndef" ) );
   Check( "LF zostaje LF",                            Same( Run( "a\nb", none ), "a\nb" ) );
   Check( "CR zostaje CR",                            Same( Run( "a\rb", none ), "a\rb" ) );
   Check( "Esc: tekst sprzed edycji",                 Same( Run( "abc", esc ), "abc" ) );
   Check( "nowy tekst: koniec linii systemu",         Same( Run( "", typed ), WithEol( buffer, sizeof( buffer ), "a", "b" ) ) );
   Check( "NULL jak \"\"",                            Same( Run( NULL, none ), "" ) );
   Check( "zawijanie: odstęp zostaje na końcu",       Same( Run( "aaaa bbbb cccc", none ), "aaaa bbbb " SOFT "cccc" ) );
   Check( "zawijanie: długie słowo",                  Same( Run( "abcdefghijkl", none ), "abcdefghi" SOFT "jkl" ) );
   Check( "miękki koniec C2 8D usunięty",             Same( Run( "ab" SOFT "cd", none ), "abcd" ) );
   Check( "miękki koniec 8D usunięty",                Same( Run( "ab\x8D\ncd", none ), "abcd" ) );
   Check( "bez zawijania: C2 8D zostaje",             Same( RunAt( "ab" SOFT "cd", none, T, NULL, 0 ), "ab" SOFT "cd" ) );
   Check( "bez zawijania: 8D na C2 8D",               Same( RunAt( "ab\x8D\ncd", none, T, NULL, 0 ), "ab" SOFT "cd" ) );
   Check( "bez zawijania: długa linia cała",          Same( RunAt( "abcdefghijkl", none, T, NULL, 0 ), "abcdefghijkl" ) );
   Check( "tabulacja zostaje",                        Same( Run( "a\tb", none ), "a\tb" ) );
   Check( "błędny bajt zostaje",                      Same( Run( "a\xFF" "b", none ), "a\xFF" "b" ) );
   Check( "znak powyżej U+FFFF zostaje",              Same( Run( "\xF0\x9F\x98\x80", none ), "\xF0\x9F\x98\x80" ) );
}

static void TestDisplay( void )
{
   const char *result;

   Run( "abc\r\na\tb\r\na\xFF" "b", none );
   Check( "rysuje linię w kolorze standardowym",      Line( 2, "abc" ) );
   Check( "tabulacja do punktu tabulacji",            Line( 3, "a   b" ) );
   Check( "błędny bajt jako U+FFFD",                  CellChar( 4, 11 ) == 0xFFFD && CellChar( 4, 12 ) == 'b' );
   Check( "pod tekstem puste wiersze",                Line( 5, "" ) );

   result = RunAt( "abc", none, T, ME_DISPLAY, NIL );
   Check( "ME_DISPLAY: tekst, bez klawiszy",          Same( result, "abc" ) && scriptPos == 0 && Line( 2, "abc" ) );

   Scroll( NIL, NIL, NIL, NIL, 0, 0 );
   script = none;
   scriptPos = 0;
   GtSetKeyRead( ScriptKey );
   result = MemoEdit( "xyz", 5, 10, 2, 19, T, NULL, NIL, NIL, NIL, NIL, NIL, NIL, NULL );
   GtSetKeyRead( NULL );
   Check( "złe okno: kopia tekstu",                   Same( result, "xyz" ) && scriptPos == 0 );
}

static void TestMove( void )
{
   static const char  text[] = "abc def\r\nghi";
   static const char  lines[] = "1\r\n2\r\n3\r\n4\r\n5\r\n6\r\n7\r\n8\r\n9\r\n10";
   static const Event end[] = { KEY( K_END ), KEY( 'X' ), END };
   static const Event right[] = { KEY( K_RIGHT ), KEY( K_RIGHT ), KEY( 'X' ), END };
   static const Event down[] = { KEY( K_DOWN ), KEY( 'X' ), END };
   static const Event home[] = { KEY( K_RIGHT ), KEY( K_HOME ), KEY( 'X' ), END };
   static const Event wordRight[] = { KEY( KEY_EXT( KX_RIGHT, KF_CTRL ) ), KEY( 'X' ), END };
   static const Event ctrlF[] = { KEY( KEY_CTRL( 'f' ) ), KEY( 'X' ), END };
   static const Event ctrlA[] = { KEY( K_END ), KEY( KEY_CTRL( 'a' ) ), KEY( 'X' ), END };
   static const Event ctrlLeft[] = { KEY( K_END ), KEY( K_CTRL_LEFT ), KEY( 'X' ), END };
   static const Event ctrlEnd[] = { KEY( KEY_EXT( KX_END, KF_CTRL ) ), KEY( 'X' ), END };
   static const Event keypad[] = { KEY( KEY_EXT( '1', KF_CTRL | KF_KEYPAD ) ), KEY( 'X' ), END };
   static const Event ctrlW[] = { KEY( K_CTRL_W ), KEY( 'X' ), END };
   static const Event past[] = { KEY( K_RIGHT ), KEY( K_RIGHT ), KEY( K_RIGHT ), KEY( K_RIGHT ), KEY( 'X' ), END };
   static const Event tabEnd[] = { KEY( K_END ), KEY( K_LEFT ), KEY( 'X' ), END };
   static const Event tabEnd2[] = { KEY( K_END ), KEY( K_LEFT ), KEY( K_LEFT ), KEY( 'X' ), END };
   static const Event tabRight[] = { KEY( K_RIGHT ), KEY( K_RIGHT ), KEY( 'X' ), END };
   static const Event tabUp[] = { KEY( K_DOWN ), KEY( K_RIGHT ), KEY( K_RIGHT ), KEY( K_UP ), KEY( 'X' ), END };
   static const Event pgDn[] = { KEY( K_PGDN ), KEY( 'X' ), END };
   static const Event pgDn2[] = { KEY( K_PGDN ), KEY( K_PGDN ), KEY( 'X' ), END };
   static const Event pgDn3[] = { KEY( K_PGDN ), KEY( K_PGDN ), KEY( K_PGDN ), KEY( 'X' ), END };
   static const Event pgUp[] = { KEY( K_PGDN ), KEY( K_PGUP ), KEY( 'X' ), END };
   static const Event ctrlPgDn[] = { KEY( K_CTRL_PGDN ), KEY( 'X' ), END };
   static const Event ctrlPgUp[] = { KEY( K_CTRL_PGDN ), KEY( K_CTRL_PGUP ), KEY( 'X' ), END };
   static const Event ctrlHome[] = { KEY( K_DOWN ), KEY( K_DOWN ), KEY( K_DOWN ), KEY( K_DOWN ), KEY( K_DOWN ), KEY( K_CTRL_HOME ), KEY( 'X' ), END };
   static const Event pgDnOnly[] = { KEY( K_PGDN ), END };

   Check( "End",                                      Same( Run( text, end ), "abc defX\r\nghi" ) );
   Check( "Right",                                    Same( Run( text, right ), "abXc def\r\nghi" ) );
   Check( "Down",                                     Same( Run( text, down ), "abc def\r\nXghi" ) );
   Check( "Home",                                     Same( Run( text, home ), "Xabc def\r\nghi" ) );
   Check( "Ctrl+Right: słowo w prawo",                Same( Run( text, wordRight ), "abc Xdef\r\nghi" ) );
   Check( "Ctrl+F: słowo w prawo",                    Same( Run( text, ctrlF ), "abc Xdef\r\nghi" ) );
   Check( "Ctrl+A: słowo w lewo",                     Same( Run( text, ctrlA ), "abc Xdef\r\nghi" ) );
   Check( "Ctrl+Left: słowo w lewo",                  Same( Run( text, ctrlLeft ), "abc Xdef\r\nghi" ) );
   Check( "Ctrl+End: koniec okna, bez zapisu",        Same( Run( text, ctrlEnd ), "abc def\r\nghiX" ) );
   Check( "Ctrl+1 klawiatury numerycznej: Ctrl+End",  Same( Run( text, keypad ), "abc def\r\nghiX" ) );
   Check( "Ctrl+W kończy",                            Same( Run( text, ctrlW ), text ) && scriptPos == 1 );
   Check( "kursor za końcem linii: spacje",           Same( Run( "ab", past ), "ab  X" ) );
   Check( "Left przed znakiem za tabulacją",          Same( Run( "a\tb", tabEnd ), "a\tXb" ) );
   Check( "Left przeskakuje tabulację",               Same( Run( "a\tb", tabEnd2 ), "aX\tb" ) );
   Check( "Right przeskakuje tabulację",              Same( Run( "a\tb", tabRight ), "a\tXb" ) );
   Check( "Up w tabulacji: na jej początek",          Same( Run( "a\tb\r\nabcdef", tabUp ), "aX\tb\r\nabcdef" ) );
   Check( "PgDn: następne okno",                      Same( Run( lines, pgDn ), "1\r\n2\r\n3\r\n4\r\nX5\r\n6\r\n7\r\n8\r\n9\r\n10" ) );
   Check( "PgDn dwa razy",                            Same( Run( lines, pgDn2 ), "1\r\n2\r\n3\r\n4\r\n5\r\n6\r\n7\r\n8\r\nX9\r\n10" ) );
   Check( "PgDn na końcu: ostatnia linia",            Same( Run( lines, pgDn3 ), "1\r\n2\r\n3\r\n4\r\n5\r\n6\r\n7\r\n8\r\n9\r\nX10" ) );
   Check( "PgUp: poprzednie okno",                    Same( Run( lines, pgUp ), "X1\r\n2\r\n3\r\n4\r\n5\r\n6\r\n7\r\n8\r\n9\r\n10" ) );
   Check( "Ctrl+PgDn: koniec tekstu",                 Same( Run( lines, ctrlPgDn ), "1\r\n2\r\n3\r\n4\r\n5\r\n6\r\n7\r\n8\r\n9\r\n10X" ) );
   Check( "Ctrl+PgUp: początek tekstu",               Same( Run( lines, ctrlPgUp ), "X1\r\n2\r\n3\r\n4\r\n5\r\n6\r\n7\r\n8\r\n9\r\n10" ) );
   Check( "Ctrl+Home: początek okna",                 Same( Run( lines, ctrlHome ), "1\r\n2\r\nX3\r\n4\r\n5\r\n6\r\n7\r\n8\r\n9\r\n10" ) );

   Run( lines, pgDnOnly );
   Check( "PgDn: okno od linii 5",                    Line( 2, "5" ) && Line( 5, "8" ) );
}

static void TestEdit( void )
{
   static const Event typeX[] = { KEY( 'X' ), END };
   static const Event polish[] = { KEY( KEY_UNICODE( 0x0105 ) ), END };
   static const Event split[] = { KEY( K_RIGHT ), KEY( K_RIGHT ), KEY( K_RIGHT ), KEY( K_ENTER ), END };
   static const Event enterX[] = { KEY( K_ENTER ), KEY( 'X' ), END };
   static const Event del[] = { KEY( K_DEL ), END };
   static const Event endDel[] = { KEY( K_END ), KEY( K_DEL ), END };
   static const Event pastDel[] = { KEY( K_RIGHT ), KEY( K_RIGHT ), KEY( K_RIGHT ), KEY( K_DEL ), END };
   static const Event bs[] = { KEY( K_RIGHT ), KEY( K_RIGHT ), KEY( K_BS ), END };
   static const Event bsStart[] = { KEY( K_BS ), END };
   static const Event bsTab[] = { KEY( K_END ), KEY( K_BS ), KEY( K_BS ), END };
   static const Event ctrlY[] = { KEY( K_CTRL_Y ), END };
   static const Event ctrlYLast[] = { KEY( K_DOWN ), KEY( K_CTRL_Y ), END };
   static const Event ctrlT[] = { KEY( K_RIGHT ), KEY( K_RIGHT ), KEY( K_CTRL_T ), END };
   static const Event tab[] = { KEY( K_TAB ), END };
   static const Event tabOver[] = { KEY( K_TAB ), KEY( 'X' ), END };
   static const Event ins[] = { KEY( K_INS ), KEY( 'X' ), END };
   static const Event no[] = { KEY( 'X' ), KEY( K_ESC ), KEY( 'n' ), END };
   static const Event yes[] = { KEY( 'X' ), KEY( K_ESC ), KEY( 'Y' ), END };
   static const Event escAtOnce[] = { KEY( K_ESC ), KEY( 'X' ), END };
   char               buffer[ 64 ];
   const char        *result;
   int                lastKey;

   Check( "wstawianie",                               Same( Run( "abc", typeX ), "Xabc" ) );
   Check( "polska litera",                            Same( Run( "abc", polish ), "\xC4\x85" "abc" ) );
   Check( "Enter dzieli linię",                       Same( Run( "abcdef", split ), WithEol( buffer, sizeof( buffer ), "abc", "def" ) ) );
   Check( "Del",                                      Same( Run( "abc", del ), "bc" ) );
   Check( "Del na końcu dokleja linię",               Same( Run( "ab\r\ncd", endDel ), "abcd" ) );
   Check( "Del za końcem: dopełnia spacjami",         Same( Run( "ab\r\ncd", pastDel ), "ab cd" ) );
   Check( "Backspace",                                Same( Run( "abc", bs ), "ac" ) );
   Check( "Backspace na początku: nic",               Same( Run( "abc", bsStart ), "abc" ) );
   Check( "Backspace: znak i tabulacja",              Same( Run( "a\tb", bsTab ), "a" ) );
   Check( "Ctrl+Y usuwa linię",                       Same( Run( "ab\r\ncd", ctrlY ), "cd" ) );
   Check( "Ctrl+Y na ostatniej: czyści",              Same( Run( "ab\r\ncd", ctrlYLast ), "ab\r\n" ) );
   Check( "Ctrl+T: odstępy i słowo",                  Same( Run( "ab  cd ef", ctrlT ), "ab ef" ) );
   Check( "Tab przy wstawianiu: Chr( 9 )",            Same( Run( "ab", tab ), "\tab" ) );

   Set( _SET_INSERT, F );
   Check( "nadpisywanie",                             Same( Run( "abc", typeX ), "Xbc" ) );
   Check( "Enter przy nadpisywaniu: nowa linia",      Same( Run( "abc", enterX ), WithEol( buffer, sizeof( buffer ), "abc", "X" ) ) );
   Check( "Tab przy nadpisywaniu: tylko kursor",      Same( Run( "abcdefgh", tabOver ), "abcdXfgh" ) );
   Set( _SET_INSERT, T );

   Check( "Ins przełącza na nadpisywanie",            Same( Run( "abc", ins ), "Xbc" ) && !Set( _SET_INSERT, NIL ) );
   Set( _SET_INSERT, T );

   Set( _SET_SCOREBOARD, T );
   Run( "abc", none );
   Check( "\"<insert>\" w wierszu 0",                 CellChar( 0, MaxCol() - 19 ) == '<' && CellChar( 0, MaxCol() - 12 ) == '>' );
   Check( "Esc, N: edycja trwa",                      Same( Run( "abc", no ), "Xabc" ) && CellChar( 0, MaxCol() - 19 ) == '<' );
   result = Run( "abc", yes );
   lastKey = LastKey();
   Check( "Esc, Y: tekst sprzed edycji, LastKey Esc", Same( result, "abc" ) && lastKey == K_ESC );
   Check( "Esc bez zmian: bez pytania",               Same( Run( "abc", escAtOnce ), "abc" ) && scriptPos == 1 );
   Set( _SET_SCOREBOARD, F );
}

static void TestWrap( void )
{
   static const Event margin[] = { KEY( K_END ), KEY( 'c' ), KEY( 'd' ), END };
   static const Event space[] = { KEY( K_END ), KEY( ' ' ), KEY( 'c' ), END };
   static const Event join[] = { KEY( K_END ), KEY( K_DEL ), END };
   static const Event cut[] = { KEY( K_CTRL_T ), KEY( K_CTRL_T ), END };
   static const Event reform[] = { KEY( K_CTRL_T ), KEY( K_CTRL_T ), KEY( K_CTRL_B ), END };
   static const Event right[] = { KEY( K_CTRL_T ), KEY( K_CTRL_T ), KEY( KEY_EXT( KX_RIGHT, KF_CTRL ) ), END };

   Check( "wpisywanie na brzegu: słowo w dół",        Same( Run( "aaaa bbbb", margin ), "aaaa " SOFT "bbbbcd" ) );
   Check( "spacja na brzegu: nowa linia",             Same( Run( "aaaa bbbb", space ), "aaaa bbbb " SOFT "c" ) );
   Check( "Del dokleja i zawija",                     Same( Run( "aaaa\r\nbbbb cccc", join ), "aaaabbbb " SOFT "cccc" ) );
   Check( "usuwanie nie zawija",                      Same( Run( "aaaa bbbb cccc", cut ), " " SOFT "cccc" ) );
   Check( "Ctrl+B zawija akapit",                     Same( Run( "aaaa bbbb cccc", reform ), " cccc" ) );
   Check( "Ctrl+Right to nie Ctrl+B",                 Same( Run( "aaaa bbbb cccc", right ), " " SOFT "cccc" ) );
}

static void TestBrowse( void )
{
   static const char  lines[] = "1\r\n2\r\n3\r\n4\r\n5\r\n6";
   static const Event typeX[] = { KEY( 'X' ), END };
   static const Event down[] = { KEY( K_DOWN ), END };
   static const Event downs[] = { KEY( K_DOWN ), KEY( K_DOWN ), KEY( K_DOWN ), END };
   static const Event esc[] = { KEY( K_ESC ), KEY( 'X' ), END };

   Check( "przeglądanie: znaki nic nie robią",        Same( RunAt( "abc", typeX, F, NULL, NIL ), "abc" ) );

   RunAt( lines, down, F, NULL, NIL );
   Check( "przeglądanie: Down przewija",              Line( 2, "2" ) && Line( 5, "5" ) && Row() == 2 );

   RunAt( lines, downs, F, NULL, NIL );
   Check( "przeglądanie: Down do ostatniej linii",    Line( 2, "3" ) && Line( 5, "6" ) );
   Check( "przeglądanie: Esc od razu",                Same( RunAt( "abc", esc, F, NULL, NIL ), "abc" ) && scriptPos == 1 );
}

static void TestMouse( void )
{
   static const Event click[] = { MOUSE( K_LBUTTONDOWN, 3, 12 ), KEY( 'X' ), END };
   static const Event below[] = { MOUSE( K_LBUTTONDOWN, 5, 11 ), KEY( 'X' ), END };
   static const Event outside[] = { MOUSE( K_LBUTTONDOWN, 3, 25 ), KEY( 'X' ), END };
   static const Event inTab[] = { MOUSE( K_LBUTTONDOWN, 2, 12 ), KEY( 'X' ), END };
   static const Event doubleClick[] = { MOUSE( K_LDBLCLK, 3, 13 ), KEY( 'X' ), END };
   static const Event wheel[] = { KEY( K_MWBACKWARD ), KEY( 'X' ), END };
   static const Event outsideUser[] = { MOUSE( K_LBUTTONDOWN, 3, 25 ), END };

   Check( "klik stawia kursor",                       Same( Run( "abc\r\ndefg", click ), "abc\r\ndeXfg" ) );
   Check( "klik pod tekstem: ostatnia linia",         Same( Run( "abc\r\ndefg", below ), "abc\r\ndXefg" ) );
   Check( "klik poza oknem: nic",                     Same( Run( "abc\r\ndefg", outside ), "Xabc\r\ndefg" ) );
   Check( "klik w tabulacji: jej początek",           Same( Run( "a\tb", inTab ), "aX\tb" ) );
   Check( "dwuklik jak klik",                         Same( Run( "abc\r\ndefg", doubleClick ), "abc\r\ndefXg" ) );
   Check( "kółko jak Down",                           Same( Run( "abc\r\ndefg", wheel ), "abc\r\nXdefg" ) );

   RunAt( "abc", outsideUser, T, Record, NIL );
   Check( "klik poza oknem: ME_UNKEY",                Called( 2, ME_UNKEY, 1, 0 ) && calls[ 2 ].key == K_LBUTTONDOWN );
}

static void TestUser( void )
{
   static const Event keys[] = { KEY( 'a' ), KEY( K_F2 ), END };
   static const Event f2First[] = { KEY( K_F2 ), END };
   static const Event endTab[] = { KEY( K_END ), END };
   static const Event f4[] = { KEY( K_F4 ), KEY( 'X' ), END };
   static const Event ctrlY[] = { KEY( K_CTRL_Y ), END };
   static const Event f5[] = { KEY( K_F5 ), END };
   static const Event f2[] = { KEY( K_F2 ), KEY( 'X' ), END };
   static const Event f3[] = { KEY( K_F3 ), KEY( 'X' ), END };
   static const Event esc[] = { KEY( 'X' ), KEY( K_ESC ), END };
   static const Event typeX[] = { KEY( 'X' ), END };
   const char        *result;

   initAnswer = ME_DEFAULT;
   result = RunAt( "", keys, T, Record, NIL );
   Check( "ME_INIT na starcie",                       Called( 0, ME_INIT, 1, 0 ) );
   Check( "ME_IDLE przed klawiszem",                  Called( 1, ME_IDLE, 1, 0 ) && Called( 2, ME_IDLE, 1, 1 ) );
   Check( "ME_UNKEYX po zmianie, LastKey",            Called( 3, ME_UNKEYX, 1, 1 ) && calls[ 3 ].key == K_F2 );
   Check( "Ctrl+W do funkcji, ME_DEFAULT zapisuje",   Called( 5, ME_UNKEYX, 1, 1 ) && calls[ 5 ].key == K_CTRL_W && Same( result, "a" ) );
   Check( "cargo",                                    cargoSeen == &cargoValue );

   RunAt( "", f2First, T, Record, NIL );
   Check( "ME_UNKEY bez zmian",                       Called( 2, ME_UNKEY, 1, 0 ) );

   RunAt( "\tab", endTab, T, Record, NIL );
   Check( "kolumna w kolumnach ekranu",               Called( 2, ME_IDLE, 1, 6 ) );

   Check( "zwrócone K_CTRL_W kończy z zapisem",       Same( RunAt( "abc", f4, T, Answer, NIL ), "abc" ) && scriptPos == 1 );
   Check( "ME_IGNORE: Ctrl+Y nic nie robi",           Same( RunAt( "ab\r\ncd", ctrlY, T, Answer, NIL ), "ab\r\ncd" ) );
   Check( "zwrócone K_CTRL_Y usuwa linię",            Same( RunAt( "ab\r\ncd", f5, T, Answer, NIL ), "cd" ) );
   Check( "ME_WORDRIGHT",                             Same( RunAt( "abc def", f2, T, Answer, NIL ), "abc Xdef" ) );
   Check( "ME_BOTTOMRIGHT",                           Same( RunAt( "ab\r\ncd", f3, T, Answer, NIL ), "ab\r\ncdX" ) );

   Set( _SET_SCOREBOARD, T );
   Check( "Esc z ME_DEFAULT: bez pytania",            Same( RunAt( "abc", esc, T, Answer, NIL ), "abc" ) && scriptPos == 2 );
   Set( _SET_SCOREBOARD, F );

   initAnswer = ME_TOGGLEWRAP;
   Check( "ME_INIT, ME_TOGGLEWRAP: bez zawijania",    Same( RunAt( "abcdefghijkl", none, T, Record, NIL ), "abcdefghijkl" ) && Called( 1, ME_INIT, 1, 0 ) );

   Set( _SET_INSERT, F );
   initAnswer = K_INS;
   Check( "ME_INIT, K_INS: wstawianie",               Same( RunAt( "abc", typeX, T, Record, NIL ), "Xabc" ) );
   Set( _SET_INSERT, T );
   initAnswer = ME_DEFAULT;
}

// SetKey(): a block that takes the key keeps it from MemoEdit(), one that gives F lets it through
static void TestSetKey( void )
{
   static const Event typed[] = { KEY( 'a' ), KEY( 'b' ), KEY( 'c' ), END };
   int                calls = 0;

   SetKey( 'b', KeyTake, &calls );
   Check( "SetKey bierze b: \"ac\"",                  Same( Run( "", typed ), "ac" ) && calls == 1 && strcmp( keyVar, "" ) == 0 );
   SetKey( 'b', KeyPass, &calls );
   Check( "SetKey z F: b wpisane, \"abc\"",           Same( Run( "", typed ), "abc" ) && calls == 2 );
   SetKey( 'b', NULL, NULL );
}

int main( void )
{
   char text[ 64 ];

   SetColor( "W/N,N/W" );
   Set( _SET_SCOREBOARD, F );
   Set( _SET_INSERT, T );
   TestText();
   TestDisplay();
   TestMove();
   TestEdit();
   TestWrap();
   TestBrowse();
   TestMouse();
   TestUser();
   TestSetKey();

   Scroll( NIL, NIL, NIL, NIL, 0, 0 );
   SetPos( 0, 0 );
   for( int i = 0; i < resultCount; ++i )
   {
      if( i > 0 && i % PAGE_LINES == 0 )
      {
         SetPos( MaxRow() - 1, 0 );
         DispOut( "Naciśnij klawisz: następna strona", "N/W" );
         Inkey( 0, NIL );
         Scroll( NIL, NIL, NIL, NIL, 0, 0 );
         SetPos( 0, 0 );
      }

      QOut( results[ i ] );
   }

   snprintf( text, sizeof( text ), "%s: %d błędów", IIF( failures, "BŁĄD", "OK" ), failures );
   QOut( text );

   SetPos( MaxRow() - 1, 0 );
   DispOut( "Naciśnij klawisz: koniec", "N/W" );
   Inkey( 0, NIL );

   return IIF( failures, 1, 0 );
}
