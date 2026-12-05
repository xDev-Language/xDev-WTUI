/*
 * Copyright (c) 2024-2026 xDev-Language
 *
 * Library...: xDev-WTUI
 * File......: QOut.c
 *
 */


#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   char text[ 64 ];

   GtSetTitle( "xDev-WTUI QOut" );

   QQOut( "QQOut: bez nowej linii," );
   QQOut( " dalej w tej samej linii" );
   QOut( "QOut: nowa linia" );

   snprintf( text, sizeof( text ), "Row() = %d, Col() = %d", Row(), Col() );
   QOut( text );

   for( int i = 1; i <= MaxRow() + 5; ++i )
   {
      snprintf( text, sizeof( text ), "Linia %d (ekran przewija się na dole)", i );
      QOut( text );
   }

   QOut( "Zażółć gęślą jaźń — naciśnij klawisz" );
   Inkey( 0, NIL );

   return 0;
}
