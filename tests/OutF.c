/*
 * Copyright (c) 2024-2026 xDev-Language
 *
 * Library...: xDev-WTUI
 * File......: OutF.c
 *
 */

#include "xdev-wtui.h"

#include <string.h>

// An own function with a variable argument list: its values go on to QOutV()
static void Line( const char *format, ... )
{
   va_list args;

   va_start( args, format );
   QOutV( format, args );
   va_end( args );
}

// The same for DispOutV(), with a color
static void Status( const char *color, const char *format, ... )
{
   va_list args;

   va_start( args, format );
   DispOutV( color, format, args );
   va_end( args );
}

int main( void )
{
   char longText[ 1001 ];

   GtSetTitle( "xDev-WTUI QOutF" );

   QQOutF( "QQOutF: %d + %d = %d", 2, 3, 2 + 3 );
   QQOutF( ", dalej w tej samej linii: %s", "tak" );
   QOutF( "QOutF: [%-6s] [%8.3f] [%05d] [%c] [%x] [%%]", "lewo", 3.14159, 42, 'Z', 255 );
   QOutF( "QOutF: polskie znaki %s", "zażółć gęślą jaźń" );
   Line( "QOutV przez własną funkcję: %s, %d", "va_list", 7 );

   SetPos( Row() + 1, 0 );
   DispOutF( "GR+/B", "DispOutF: kolor GR+/B, %d%%", 100 );
   DispOutF( NULL, " DispOutF: kolor bieżący %s", "(NULL)" );
   SetPos( Row() + 1, 0 );
   Status( "W+/R", "DispOutV przez własną funkcję: %d.%d", 1, 2 );

   // A text longer than the buffer on the stack goes through malloc(): the line must end with |KONIEC
   memset( longText, 'x', sizeof( longText ) - 1 );
   longText[ sizeof( longText ) - 1 ] = '\0';
   QOutF( "Długi tekst, %d znaków: %s|KONIEC", ( int )strlen( longText ), longText );

   // On stdout and stderr: seen only when the output is redirected, e.g. OutF.exe > out.txt 2> err.txt
   OutStdF( "OutStdF: na stdout %d\n", 1 );
   OutErrF( "OutErrF: na stderr %d\n", 2 );

   // The same into the window
   GtSetStdOutConsole( T );
   GtSetStdErrConsole( T );
   OutStdF( "\r\nOutStdF: w oknie %s", "(GtSetStdOutConsole)" );
   OutErrF( "\r\nOutErrF: w oknie %s", "(GtSetStdErrConsole)" );
   GtSetStdOutConsole( F );
   GtSetStdErrConsole( F );

   QOut( "Naciśnij klawisz: koniec" );
   Inkey( 0, NIL );

   return 0;
}
