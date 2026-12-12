/*
 * Copyright (c) 2024-2026 xDev-Language
 *
 * Library...: xDev-WTUI
 * File......: color-0xFF-2.c
 *
 */

/*
 * $DOC$
 * $IMAGE$
 * color-0xFF-2.png
 * $DOCEND$
 */

// The 256 color attributes by their names: one row for each background, the 16 foregrounds in
// their own colors, and at the end of the row the name of the background, or its number when it
// is a bright one (its name has a "*").

#include "xdev-wtui.h"
#include "xdev-inkey.h"
#include "xdev-set.h"

#include <string.h>

int main( void )
{
   int         nRow = 1;
   int         nCol = 0;
   const char *cAttr;

   SetMode( 19, 70 );
   SetBlink( F );

   Set( _SET_SCOREBOARD, F );
   Set( _SET_EVENTMASK, INKEY_KEYBOARD );

   SetColor( "W/N" );

   DevPos( 0, 1 );
   DevOut( "FOREGROUND COLORS", NULL );
   DevPos( 0, 65 );
   DevOut( "/BACK", NULL );

   for( int i = 0; i <= 255; ++i )
   {
      cAttr = NToColor( i, T );
      SetColor( cAttr );
      DevPos( nRow, nCol );
      DevOut( " ", NULL );
      QQOut( SubStr( cAttr, 1, At( "/", cAttr, NIL ) - 1 ) );
      QQOut( "  " );
      nCol += Len( SubStr( cAttr, 1, At( "/", cAttr, NIL ) - 1 ) ) + 2;
      if( strcmp( SubStr( cAttr, 1, 2 ), "W+" ) == 0 )
      {
         SetColor( "W/N" );
         QQOut( "  " );
         if( At( "*", SubStr( cAttr, At( "/", cAttr, NIL ), NIL ), NIL ) > 0 )
         {
            QQOut( "/" );
            QQOut( LTrim( Str( nRow - 1, NIL, NIL ) ) );
         }
         else
            QQOut( SubStr( cAttr, At( "/", cAttr, NIL ), NIL ) );

         nRow++;
         nCol = 0;
      }
   }

   QOut( " SetColor('c/n') uses the number for bright backgrounds." );
   Inkey( 0, NIL );

   return 0;
}
