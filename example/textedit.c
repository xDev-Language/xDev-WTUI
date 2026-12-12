#include "xdev-wtui.h"
#include "xdev-box.h"
#include "xdev-inkey.h"
#include "xdev-set.h"

#include <stdio.h>
#include <string.h>

int main( void )
{
   static const char sample[] =
      "TextEdit() - the keys\n"
      "\n"
      "Shift + arrows, Home, End, PgUp, PgDn   mark text\n"
      "Ctrl + Left, Right                      go by a word\n"
      "Ctrl + Home, End                        go to the ends of the text\n"
      "Ctrl + A                                mark all\n"
      "Ctrl + C, X, V                          copy, cut, paste: the clipboard of the system\n"
      "Ctrl + Z, Y                             take a change back, make it again\n"
      "Ctrl + Del, Backspace                   remove a word\n"
      "Ins                                     insert or overwrite\n"
      "\n"
      "The mouse: a click puts the cursor, held it marks, twice it marks a word,\n"
      "the wheel scrolls.\n"
      "\n"
      "\tA line that begins with a tab.\n"
      "Zażółć gęślą jaźń - a line of letters outside ASCII.\n"
      "A line longer than the window, to see it scroll across: 1234567890 1234567890 1234567890 1234567890 1234567890\n"
      "\n"
      "Ctrl+S ends with the text, Esc gives it up.\n";
   const char *text;
   char        message[ 80 ];

   SetMode( 25, 80 );
   SetBlink( F );

   Set( _SET_SCOREBOARD, F );

   SetColor( "W+/B,N/W*" );
   for( int row = 0; row <= MaxRow(); ++row )
      DispOutAt( row, 0, Space( MaxCol() + 1 ), "W+/B" );

   DispOutAt( 0, 0, Space( MaxCol() + 1 ), "N/W*" );
   DispOutAt( 0, 2, "TextEdit()", "N/W*" );
   DispBox( 1, 0, MaxRow() - 1, MaxCol(), B_SINGLE, "W+/B" );
   DispOutAt( MaxRow(), 0, Space( MaxCol() + 1 ), "N/BG" );
   DispOutAt( MaxRow(), 1, "Ctrl+S saves   Esc gives up   Ctrl+C Ctrl+X Ctrl+V clipboard   Ctrl+Z back", "N/BG" );

   text = TextEdit( sample, 2, 1, MaxRow() - 2, MaxCol() - 1, T, NIL );

   if( LastKey() == K_ESC )
      snprintf( message, sizeof( message ), "Given up: the text is as it came. A key ends." );
   else
      snprintf( message, sizeof( message ), "Saved: %d bytes. A key ends.", ( int )strlen( text ) );

   DispOutAt( MaxRow(), 0, Space( MaxCol() + 1 ), "N/BG" );
   DispOutAt( MaxRow(), 1, message, "N/BG" );
   Inkey( 0, INKEY_KEYBOARD );

   return 0;
}
