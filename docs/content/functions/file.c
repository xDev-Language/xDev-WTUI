/*
 * $DOC$
 * $NAME$
 * File
 *
 * $ONELINER$
 * Check whether a file matches a name or pattern
 *
 * $SYNTAX$
 * xBool File( const char *fileSpec );
 *
 * $ARGUMENTS$
 * `fileSpec` - File name or path. The final component can contain `*` and `?` wildcards.
 *
 * $RETURNS$
 * `T` if a matching file exists, or `F` otherwise.
 *
 * $DESCRIPTION$
 * A path is searched directly. A bare name is checked in `_SET_DEFAULT` or the current directory when that setting is empty, then in the directories listed in `_SET_PATH`. Commas and semicolons separate path entries. Hidden files count as matches. Directories are excluded.
 *
 * $SEEALSO$
 * SetC, FOpen, MemoRead
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   puts( File( "README.*" ) ? "README found" : "README missing" );
   return 0;
}
