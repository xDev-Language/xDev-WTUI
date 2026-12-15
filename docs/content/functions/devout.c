/*
 * $DOC$
 * $NAME$
 * DevOut
 *
 * $ONELINER$
 * Write text at the cursor position
 *
 * $SYNTAX$
 * void DevOut( const char *text, const char *color );
 *
 * $ARGUMENTS$
 * `text`  - NUL-terminated text. NULL is treated as empty text.
 * `color` - Color string for this call, or NULL to use the current color.
 *
 * $RETURNS$
 * No return value.
 *
 * $DESCRIPTION$
 * Write text to the terminal at the position set by `DevPos()` or `SetPos()`. The C function takes preformatted text and uses the same fixed-position drawing as `DispOut()`. A color supplied for the call applies to that write.
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

int main( void )
{
   DevPos( 2, 5 );
   DevOut( "Invoice total", "W+/B" );

   Inkey( 0, NIL );

   return 0;
}
