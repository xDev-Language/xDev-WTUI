/*
 * $DOC$
 * $NAME$
 * GtGetPalette
 *
 * $ONELINER$
 * Read a text palette entry
 *
 * $SYNTAX$
 * int GtGetPalette( int index );
 *
 * $ARGUMENTS$
 * `index` - selects one of the 16 text palette entries, numbered 0 through 15.
 *
 * $RETURNS$
 * The palette entry in 0x00BBGGRR format, or 0 when no value is supplied.
 *
 * $DESCRIPTION$
 * Use GtSetPalette() to write the same format. The least significant byte is red, followed by green and blue.
 *
 * $SEEALSO$
 * GtSetPalette
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   printf( "Palette entry 7: %06X\n", ( unsigned int )GtGetPalette( 7 ) );

   return 0;
}
