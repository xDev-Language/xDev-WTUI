/*
 * $DOC$
 * $NAME$
 * GtPlaySound
 *
 * $ONELINER$
 * Start playing a sound file
 *
 * $SYNTAX$
 * xBool GtPlaySound( const char *file );
 *
 * $ARGUMENTS$
 * `file` - is the path to a sound file supported by the active driver.
 *
 * $RETURNS$
 * T if the driver reports that playback started, otherwise F.
 *
 * $DESCRIPTION$
 * Playback runs in the background. Pass the sound file as the first program argument and keep the program running while it plays.
 *
 * $SEEALSO$
 * Tone
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( int argc, char **argv )
{
   if( argc != 2 )
   {
      fprintf( stderr, "Usage: %s sound-file\n", argv[ 0 ] );
      return 1;
   }

   if( !GtPlaySound( argv[ 1 ] ) )
   {
      fputs( "Unable to play the sound.\n", stderr );
      return 1;
   }
   Inkey( 0, NIL );

   return 0;
}
