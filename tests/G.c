/*
 * Copyright (c) 2024-2026 xDev-Language
 *
 * Library...: xDev-WTUI
 * File......: G.c
 *
 */

#include "xdev-wtui.h"

enum
{
   CHECK_MAX = 32
};

static const char *names[ CHECK_MAX ];
static int         got[ CHECK_MAX ];
static int         expected[ CHECK_MAX ];
static int         count = 0;

// Remember a result; the results are shown after the drawing, so the text does not cover the pixels
static void Check( const char *name, int value, int wanted )
{
   if( count < CHECK_MAX )
   {
      names[ count ] = name;
      got[ count ] = value;
      expected[ count ] = wanted;
      ++count;
   }
}

int main( void )
{
   int red   = GMakeColor( 255, 0, 0 );
   int green = GMakeColor( 0, 255, 0 );
   int blue  = GMakeColor( 0, 0, 255 );
   int white = GMakeColor( 255, 255, 255 );
   int black = GMakeColor( 0, 0, 0 );
   int failures = 0;
   int top, left, bottom, right;

   GtSetTitle( "xDev-WTUI G" );

   Check( "GMakeColor 255,0,0", red, 0xFF0000 );
   Check( "GMakeColor 300,-5,128 (0-255)", GMakeColor( 300, -5, 128 ), 0xFF0080 );

   GRect( 0, 0, 300, 400, black, T );
   GRect( 10, 10, 50, 90, red, T );
   Check( "GRect wypełniony: środek", GGetPixel( 30, 50 ), red );
   GRect( 60, 10, 100, 90, green, F );
   Check( "GRect obrys: krawędź", GGetPixel( 60, 50 ), green );
   Check( "GRect obrys: środek pusty", GGetPixel( 80, 50 ), black );

   GLine( 120, 10, 120, 90, blue );
   Check( "GLine", GGetPixel( 120, 50 ), blue );

   GPutPixel( 130, 20, white );
   Check( "GPutPixel i GGetPixel", GGetPixel( 130, 20 ), white );

   GEllipse( 200, 60, 30, 30, green, T );
   Check( "GEllipse wypełniona: środek", GGetPixel( 200, 60 ), green );
   GEllipse( 200, 200, 20, 50, red, F );
   Check( "GEllipse obrys: prawy koniec", GGetPixel( 200, 250 ), red );
   Check( "GEllipse obrys: środek pusty", GGetPixel( 200, 200 ), black );

   GRect( 140, 150, 170, 190, white, F );
   GFloodFill( 155, 170, blue );
   Check( "GFloodFill: wewnątrz", GGetPixel( 155, 170 ), blue );
   Check( "GFloodFill: na zewnątrz", GGetPixel( 135, 170 ), black );

   GSetClip( 260, 10, 270, 20 );
   GGetClip( &top, &left, &bottom, &right );
   Check( "GGetClip: góra", top, 260 );
   Check( "GGetClip: lewo", left, 10 );
   Check( "GGetClip: dół", bottom, 270 );
   Check( "GGetClip: prawo", right, 20 );
   GRect( 250, 0, 290, 40, red, T );
   GSetClip( 0, 0, 0, 0 );
   Check( "GSetClip: wewnątrz", GGetPixel( 265, 15 ), red );
   Check( "GSetClip: na zewnątrz", GGetPixel( 280, 30 ), black );
   GGetClip( &top, &left, &bottom, &right );
   Check( "GGetClip bez ograniczenia: zera", top | left | bottom | right, 0 );

   GDispBegin();
   for( int x = 300; x < 400; ++x )
      GPutPixel( 280, x, green );
   GDispEnd();
   Check( "GDispBegin i GDispEnd", GGetPixel( 280, 350 ), green );

   SetPos( MaxRow(), 0 );
   DispOut( "Naciśnij klawisz: wyniki", NULL );
   Inkey( 0, NIL );

   Scroll( 0, 0, MaxRow(), MaxCol(), 0, 0 );
   SetPos( 0, 0 );
   for( int i = 0; i < count; ++i )
   {
      QOutF( "%s %06X %s", IIF( got[ i ] == expected[ i ], "OK  ", "BŁĄD" ), got[ i ], names[ i ] );
      if( got[ i ] != expected[ i ] )
      {
         QQOutF( ", oczekiwano %06X", expected[ i ] );
         ++failures;
      }
   }

   // XOR: gtglfw and gtxwc; gtwvt and gtsdl3 draw solid only
   QOutF( "GDrawMode( GFX_MODE_XOR ) zwraca %d (1 solid, 2 xor)", GDrawMode( GFX_MODE_XOR ) );
   GDrawMode( GFX_MODE_SOLID );

   QOutF( "%s: %d błędów", IIF( failures, "BŁĄD", "OK" ), failures );
   QOut( "Naciśnij klawisz: koniec" );
   Inkey( 0, NIL );

   return failures;
}
