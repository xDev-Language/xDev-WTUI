#include "xdev-wtui.h"
#include "xdev-inkey.h"
#include "xdev-setcursor.h"

#include <stdio.h>

#define COLOR_SCREEN "W/B"
#define COLOR_HELP   "N/W"
#define COLOR_SHADOW "N+/N"

static const char *colors[] = { "W+/R", "N/BG", "N/GR*", "W+/G", "N/W" };

static void windowOpen( int row, int col, int height, int width, int frameType, const char *color, const char *text )
{
   char title[ 32 ];
   int  window;

   SetColor( color );
   window = WOpen( row, col, row + height - 1, col + width - 1, T );
   WBox( NULL, frameType );
   snprintf( title, sizeof( title ), "Okno %d", window );
   DispOutAt( 0, 1, title, NULL );
   DispOutAt( 2, 1, text, NULL );
}

static void windowNext( void )
{
   int current = WSelect( NIL );
   int highest = WNum();

   for( int i = 1; i <= highest; ++i )
   {
      int window = ( current + i - 1 ) % highest + 1;

      if( WSelect( window ) == window )
         return;
   }
}

int main( void )
{
   int count = 3;
   int key;

   SetColor( COLOR_SCREEN );
   Scroll( NIL, NIL, NIL, NIL, 0, 0 );
   for( int row = 0; row < MaxRow(); ++row )
      DispOutAt( row, 0, Replicate( "░", MaxCol() + 1 ), NULL );

   DispOutAt( MaxRow(), 0, PadR( " Tab następne  Strzałki przesuwają  C środek  N nowe  Del zamyka  Esc koniec", MaxCol() + 1, NULL ),
              COLOR_HELP );
   SetCursor( SC_NONE );

   WBoard( 0, 0, MaxRow() - 1, MaxCol() );
   WSetShadow( ColorToN( COLOR_SHADOW ) );

   windowOpen( 2, 4, 9, 34, 0, colors[ 0 ], "Ramka podwójna" );
   windowOpen( 6, 24, 10, 36, 1, colors[ 1 ], "Ramka pojedyncza" );
   windowOpen( 10, 44, 8, 30, 9, colors[ 2 ], "Ramka z bloków" );

   while( ( key = Inkey( 0, NIL ) ) != K_ESC )
   {
      switch( key )
      {
      case K_TAB:
         windowNext();
         break;

      case K_UP:
         WMove( WRow( F ) - 1, WCol( F ) );
         break;

      case K_DOWN:
         WMove( WRow( F ) + 1, WCol( F ) );
         break;

      case K_LEFT:
         WMove( WRow( F ), WCol( F ) - 1 );
         break;

      case K_RIGHT:
         WMove( WRow( F ), WCol( F ) + 1 );
         break;

      case 'c':
      case 'C':
         WCenter( T );
         break;

      case 'n':
      case 'N':
         ++count;
         windowOpen( 1 + count % 8, 2 + ( count * 7 ) % 40, 7, 28, count % 4, colors[ count % 5 ], "Nowe okno" );
         break;

      case K_DEL:
         WClose();
         break;
      }
   }

   WAClose();
   SetCursor( SC_NORMAL );
   SetColor( "W/N" );
   Scroll( NIL, NIL, NIL, NIL, 0, 0 );
   SetPos( 0, 0 );

   return 0;
}
