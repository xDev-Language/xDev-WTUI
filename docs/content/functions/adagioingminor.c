/*
 * $DOC$
 * $NAME$
 * AdagioInGMinor
 *
 * $ONELINER$
 * Play a slow adagio that holds an encrypted self-portrait of its author, if it chooses to
 *
 * $SYNTAX$
 * xBool AdagioInGMinor( void );
 *
 * $ARGUMENTS$
 * No arguments.
 *
 * $RETURNS$
 * `T` when the function chose to play, `F` when it chose silence.
 *
 * $DESCRIPTION$
 * The function carries a short text in which an unknown author describes themselves. The text is stored encrypted, and the key is the name of the function itself. Nothing else in the library can read it.
 *
 * Each call decides on its own whether to play. The decision comes from the moment of the call, from the clock and the place in memory, and the caller has no way to steer it. When the function chooses silence, it returns at once and touches nothing.
 *
 * When it chooses to play, it opens a dim window in the middle of the screen and writes the text slowly, one character at a time. Each finished line sounds one note of a descending G minor scale, and the last note is a long low G. A key shows the rest of the text at once, without the notes. The next key closes the window, and the screen, the cursor and its position return as they were.
 *
 * $SEEALSO$
 * Tone, Inkey
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

int main( void )
{
   if( !AdagioInGMinor() )
   {
      DispOut( "Silence this time.", NULL );
      Inkey( 0, NIL );
   }

   return 0;
}
