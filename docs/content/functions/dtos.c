/*
 * $DOC$
 * $NAME$
 * DToS
 *
 * $ONELINER$
 * Convert a date value to a string formatted as yyyymmdd
 *
 * $SYNTAX$
 * const char *DToS( int date );
 *
 * $ARGUMENTS$
 * `date` - Date encoded as the integer YYYYMMDD, for example 20261201.
 *
 * $RETURNS$
 * An eight-character string containing YYYYMMDD, or eight spaces for a nonpositive date.
 *
 * $DESCRIPTION$
 * Produce a fixed-width, locale-independent `YYYYMMDD` string for a valid date. This is useful for a text key because chronological dates sort in the same order as their digit strings. An empty date gives eight spaces. The next `DToS()` call overwrites the shared buffer.
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   puts( DToS( 19901010 ) );

   return 0;
}
