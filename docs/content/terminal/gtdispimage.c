/*
 * $DOC$
 * $NAME$
 * GtDispImage
 *
 * $ONELINER$
 * Display an image in the terminal window
 *
 * $SYNTAX$
 * xBool GtDispImage( const char *file, int left, int top, int right, int bottom );
 *
 * $ARGUMENTS$
 * `file`   - is the path to the image. Pass an empty string to restore text display.
 * `left`   - the horizontal pixel coordinate of the starting corner. Pass `NIL` for both `left` and `top` to use the whole screen.
 * `top`    - the vertical pixel coordinate of the starting corner.
 * `right`  - the horizontal pixel coordinate of the opposite corner. Pass `NIL` for both `right` and `bottom` to use the image dimensions when a starting position is provided.
 * `bottom` - the vertical pixel coordinate of the opposite corner.
 *
 * $RETURNS$
 * T if the driver reports that the operation succeeded, otherwise F.
 *
 * $DESCRIPTION$
 * Image formats and rendering support depend on the active driver. Pass the image path as the program’s first argument.
 *
 * $SEEALSO$
 * GtGetScreenWidth, GtGetScreenHeight
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( int argc, char **argv )
{
   if( argc != 2 )
   {
      fprintf( stderr, "Usage: %s image-file\n", argv[ 0 ] );
      return 1;
   }

   if( !GtDispImage( argv[ 1 ], NIL, NIL, NIL, NIL ) )
   {
      fputs( "Unable to display the image.\n", stderr );
      return 1;
   }
   Inkey( 0, NIL );
   GtDispImage( "", NIL, NIL, NIL, NIL );

   return 0;
}
