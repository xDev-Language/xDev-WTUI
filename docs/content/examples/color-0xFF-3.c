/*
 * $DOC$
 * $DESCRIPTION$
 * The 16 colors of the palette. A menu has a row for each color with its number and its red, green and blue parts. Next to it are the 16 foreground colors on that color as the background.
 *
 * Choosing a row restores the palette saved at the start and draws the screen again. Esc ends the program.
 *
 * $IMAGE$
 * color-0xFF-3.png
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"
#include "xdev-inkey.h"

#include <stdio.h>
#include <stdlib.h>

int main( void )
{
   char  cCorAnt[ 64 ];
   char  cCor[ 8 ];
   char  cItem[ 32 ];
   int   nOpc = NIL;
   int   aPalette[ 16 ];
   char *wTela;
   int   nColor;

   SetMode( 35, 120 );
   SetBlink( F );

   for( int i = 0; i < 16; ++i )
      aPalette[ i ] = GtGetPalette( i );

   snprintf( cCorAnt, sizeof( cCorAnt ), "%s", SetColor( NULL ) );
   wTela = SaveScreen( 0, 0, MaxRow(), MaxCol() );
   for( ;; )
   {
      RestScreen( 0, 0, MaxRow(), MaxCol(), wTela );
      DevPos( 1, 0 );
      for( int nCont = 0; nCont <= 15; ++nCont )
      {
         DevPos( Row() + 2, 0 );
         nColor = aPalette[ nCont ];

         int nRgb[ 4 ] = { 0, 0, 0, nColor };

         nRgb[ 0 ] = nColor % 256;
         nRgb[ 1 ] = nColor / 256 % 256;
         nRgb[ 2 ] = nColor / 256 / 256;

         snprintf( cItem, sizeof( cItem ), "%2d : %3d.%3d.%3d", nCont, nRgb[ 0 ], nRgb[ 1 ], nRgb[ 2 ] );
         AtPrompt( Row(), 0, PadR( cItem, 20, NULL ), NULL );

         for( int nCont2 = 0; nCont2 <= 15; ++nCont2 )
         {
            snprintf( cCor, sizeof( cCor ), "%d/%d", nCont2, nCont );
            DevPos( Row(), 21 + nCont2 * 6 );
            DevOut( PadR( cCor, 6, NULL ), cCor );
         }
      }

      nOpc = MenuTo( nOpc );
      if( nOpc == 0 || LastKey() == K_ESC )
         break;

      for( int i = 0; i < 16; ++i )
         GtSetPalette( i, aPalette[ i ] );
   }

   free( wTela );
   SetColor( cCorAnt );

   return 0;
}
