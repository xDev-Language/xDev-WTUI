/*
 * $DOC$
 * $NAME$
 * OsTime
 *
 * $ONELINER$
 * Return the system time
 *
 * $SYNTAX$
 * const char *OsTime( void );
 *
 * $ARGUMENTS$
 * No arguments.
 *
 * $RETURNS$
 * The local time as HH:MM:SS in a shared buffer.
 *
 * $DESCRIPTION$
 * Read the local system time as an `hh:mm:ss` string in 24-hour format. Use it for a display label or timestamp and use `Seconds()` when you need a numeric time of day. Copy the text before another `OsTime()` call if you need to keep it.
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   puts( OsTime() );

   return 0;
}
