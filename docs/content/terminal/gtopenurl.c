/*
 * $DOC$
 * $NAME$
 * GtOpenUrl
 *
 * $ONELINER$
 * Open a URL through the operating system
 *
 * $SYNTAX$
 * xBool GtOpenUrl( const char *url );
 *
 * $ARGUMENTS$
 * `url` - is the address to open, including its scheme.
 *
 * $RETURNS$
 * T if the driver reports that the request was accepted, otherwise F.
 *
 * $DESCRIPTION$
 * Pass the desired URL as the first program argument. The system’s configured handler decides how to open it.
 *
 * $SEEALSO$
 * GtGetVersion
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( int argc, char **argv )
{
   if( argc != 2 )
   {
      fprintf( stderr, "Usage: %s url\n", argv[ 0 ] );
      return 1;
   }

   if( !GtOpenUrl( argv[ 1 ] ) )
   {
      fputs( "Unable to open the URL.\n", stderr );
      return 1;
   }

   return 0;
}
