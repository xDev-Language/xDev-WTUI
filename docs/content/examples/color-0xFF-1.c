/*
 * Copyright (c) 2024-2026 xDev-Language
 *
 * Library...: xDev-WTUI
 * File......: color-0xFF-1.c
 *
 */

/*
 * $DOC$
 * $IMAGE$
 * color-0xFF-1.png
 * $DOCEND$
 */

// A table of the 256 colors: each pair of a foreground (the rows) and a background (the columns),
// both from 0 to 15, is shown with its name and its number (0x00 to 0xFF). The arrows move the
// cursor over the table; Enter chooses the color under it, Esc none. The chosen color is shown
// at the end.

#include "xdev-wtui.h"
#include "xdev-inkey.h"

#include <stdio.h>
#include <string.h>

static const char *colorChoose( void );
static const char *colorGet( const ITEM *aColor, int yPos, int xPos );

int main( void )
{
   const char *color = colorChoose();

   SetColor( "W/N" );
   Scroll( NIL, NIL, NIL, NIL, 0, 0 );
   SetPos( 0, 0 );
   QOut( IIF( color, color, "Esc" ) );
   Inkey( 0, NIL );

   return 0;
}

// Show the table of the colors and let the user choose one; the color string of the chosen color,
// NULL for Esc. The result is valid until the next call
static const char *colorChoose( void )
{
   static char chosen[ 64 ];
   ITEM       *aColor = ItemArrayNew( 0 );
   ITEM       *row;
   ITEM       *cColor = ItemNew( NULL );
   const char *current;
   const char *result = NULL;
   char        text[ 16 ];
   int         nKey = 0;
   int         xPos;
   int         yPos;

   SetMode( 49, 128 );

   xPos = 0;
   yPos = 0;

   SetBlink( F );

   for( int i = 0; i <= 15; ++i )
   {
      row = ItemArrayNew( 0 );
      ArrayAdd( aColor, row );
      ItemRelease( row );

      for( int j = 0; j <= 15; ++j )
      {
         snprintf( text, sizeof( text ), "%d/%d", i, j );
         SetColor( text );
         current = SetColor( NULL );

         ArrayAdd( ATail( aColor ), ItemPutC( cColor, current ) );

         snprintf( text, sizeof( text ), "%.*s", ( int )strcspn( current, "," ), current );
         DispOutAt( yPos, xPos, PadC( text, 8, NULL ), NULL );
         snprintf( text, sizeof( text ), "0x%02X", ColorToN( current ) );
         DispOutAt( yPos + 1, xPos, PadC( text, 8, NULL ), NULL );
         DispOutAt( yPos + 2, xPos, Replicate( "─", 8 ), NULL );

         xPos += 8;
      }

      xPos = 0;
      yPos += 3;
   }

   xPos = 1;
   yPos = 1;

   while( nKey != K_RETURN && nKey != K_ESC )
   {
      colorGet( aColor, yPos, xPos );

      SetPos( ( yPos - 1 ) * 3, ( xPos - 1 ) * 8 );

      nKey = Inkey( 0, NIL );

      if( nKey == K_LEFT && xPos > 1 )
         --xPos;
      else if( nKey == K_RIGHT && xPos < 16 )
         ++xPos;
      else if( nKey == K_UP && yPos > 1 )
         --yPos;
      else if( nKey == K_DOWN && yPos < 16 )
         ++yPos;
   }

   if( nKey != K_ESC )
   {
      snprintf( chosen, sizeof( chosen ), "%s", colorGet( aColor, yPos, xPos ) );
      result = chosen;
   }

   ItemRelease( cColor );
   ItemRelease( aColor );

   return result;
}

// The color string of the sample in row yPos and column xPos, both from 1
static const char *colorGet( const ITEM *aColor, int yPos, int xPos )
{
   const char *cColor;

   cColor = ArrayGetCPtr( ArrayGetItemPtr( aColor, ( size_t )yPos ), ( size_t )xPos );

   return cColor;
}
