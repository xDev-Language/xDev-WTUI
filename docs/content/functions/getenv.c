/*
 * $DOC$
 * $NAME$
 * GetEnv
 *
 * $ONELINER$
 * Read the value of an environment variable
 *
 * $SYNTAX$
 * const char *GetEnv( const char *name );
 *
 * $ARGUMENTS$
 * `name` - Name of the environment variable, UTF-8. `NULL` or an empty string gives an empty string.
 *
 * $RETURNS$
 * The value of the variable as UTF-8 text, or an empty string when the variable is not set. The result remains valid until the next `GetEnv()` call.
 *
 * $DESCRIPTION$
 * Use it to read configuration from the environment: paths of data files, the home directory, the name of the user. On Windows the value is read as UTF-16 and converted, so national letters come back as proper UTF-8.
 *
 * Windows ignores the case of letters in `name`. Other systems do not, so `PATH` and `Path` are two variables there.
 *
 * A variable set to an empty value cannot be told from a variable that does not exist.
 *
 * $SEEALSO$
 * CurDir, NetName, Os
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   const char *home = GetEnv( "HOME" );

   if( !*home )
      home = GetEnv( "USERPROFILE" );

   printf( "Home directory: %s\n", home );
   return 0;
}
