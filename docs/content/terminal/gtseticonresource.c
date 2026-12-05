/*
 * $DOC$
 * $NAME$
 * GtSetIconResource
 *
 * $ONELINER$
 * Set the window icon from an application resource
 *
 * $SYNTAX$
 * void GtSetIconResource( const char *name );
 *
 * $ARGUMENTS$
 * `name` - is the name of the icon resource compiled into the application.
 *
 * $RETURNS$
 * No return value.
 *
 * $DESCRIPTION$
 * The executable must contain the resource and the driver must support loading icons from it. Supply the actual resource name as the first argument.
 *
 * $SEEALSO$
 * GtSetIcon
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( int argc, char **argv )
{
   if( argc != 2 )
   {
      fprintf( stderr, "Usage: %s resource-name\n", argv[ 0 ] );
      return 1;
   }

   GtSetIconResource( argv[ 1 ] );
   QOut( "Press a key to close the terminal." );
   Inkey( 0, NIL );

   return 0;
}
