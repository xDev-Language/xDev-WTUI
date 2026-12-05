/*
 * Copyright (c) 2024-2026 xDev-Language
 *
 * Library...: xDev-WTUI
 * File......: MemoEdit.c
 *
 */

// MemoEdit() in a frame: a text with Polish letters, tabs, a long paragraph that wraps and a line
// longer than the window. Ctrl+W ends with the edited text, Esc gives up. The result is shown
// below with its soft carriage returns («S»), tabs (→) and line ends («CRLF», «LF»); Enter edits
// the result again, Esc leaves. With the argument -b the text is only browsed.

#include "xdev-wtui.h"
#include "xdev-wtui-box.h"
#include "xdev-wtui-inkey.h"
#include "xdev-wtui-memoedit.h"
#include "xdev-wtui-set.h"

#include <string.h>

static const char *sample =
   "Zażółć gęślą jaźń. To jest długi akapit, który powinien zawinąć się kilka razy, bo jest "
   "znacznie dłuższy niż szerokość okna edytora.\r\n"
   "\r\n"
   "Kolumny:\tjeden\tdwa\ttrzy\r\n"
   "Kod\t= 10\r\n"
   "Słowo_bez_odstępu_dłuższe_niż_cała_szerokość_okna_edytora_też_musi_się_zawinąć\r\n"
   "Ostatnia linia.";

// Show text from row on: soft carriage returns as «S», tabs as →, line ends as «CRLF» or «LF»
static void ShowResult( int row, const char *text )
{
   char line[ 512 ];
   int  length = 0;

   Scroll( row, 0, MaxRow(), MaxCol(), 0, 0 );
   SetPos( row, 0 );
   for( const char *p = text; ; ++p )
   {
      const char *mark = NULL;
      int         skip = 0;

      if( !*p || length > ( int )sizeof( line ) - 16 )
      {
         line[ length ] = '\0';
         QQOut( line );
         break;
      }

      if( ( unsigned char )p[ 0 ] == 0xC2 && ( unsigned char )p[ 1 ] == 0x8D && p[ 2 ] == '\n' )
      {
         mark = "«S»";
         skip = 2;
      }
      else if( p[ 0 ] == '\r' && p[ 1 ] == '\n' )
      {
         mark = "«CRLF»";
         skip = 1;
      }
      else if( p[ 0 ] == '\n' )
         mark = "«LF»";
      else if( p[ 0 ] == '\t' )
      {
         memcpy( line + length, "→", strlen( "→" ) );
         length += ( int )strlen( "→" );
         continue;
      }

      if( mark )
      {
         memcpy( line + length, mark, strlen( mark ) );
         line[ length + strlen( mark ) ] = '\0';
         QQOut( line );
         QOut( "" );
         length = 0;
         p += skip;
         continue;
      }

      line[ length++ ] = *p;
   }
}

int main( int argc, char *argv[] )
{
   const char *text = sample;
   int         editMode = IIF( argc > 1 && strcmp( argv[ 1 ], "-b" ) == 0, F, T );

   GtSetTitle( "xDev-WTUI MemoEdit" );
   Set( _SET_SCOREBOARD, T );
   SetColor( "W+/B,N/BG" );

   for( ;; )
   {
      SetColor( "W/N" );
      Scroll( NIL, NIL, NIL, NIL, 0, 0 );
      DispOutAt( 1, 4, IIF( editMode, "MemoEdit: Ctrl+W zapis, Esc rezygnacja, Ins wstawianie, Ctrl+B akapit",
                                      "MemoEdit (przeglądanie): Up, Down przewijają; Ctrl+W albo Esc koniec" ), "W/N" );
      DispBox( 3, 4, 14, 45, B_SINGLE, "W+/B" );
      SetColor( "W+/B,N/BG" );
      text = MemoEdit( text, 4, 5, 13, 44, editMode, NULL, NIL, NIL, NIL, NIL, NIL, NIL, NULL );

      SetColor( "W/N" );
      DispOutAt( 16, 0, LastKey() == K_ESC ? "Esc: wynik to tekst sprzed edycji" : "Ctrl+W: wynik edycji", "W+/N" );
      ShowResult( 17, text );
      DispOutAt( MaxRow(), 0, "Enter: edytuj wynik jeszcze raz, Esc: koniec", "W+/N" );
      if( Inkey( 0, NIL ) == K_ESC )
         break;
   }

   SetColor( "W/N" );
   Scroll( NIL, NIL, NIL, NIL, 0, 0 );
   SetPos( 0, 0 );

   return 0;
}
