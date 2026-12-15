/*
 * $DOC$
 * $NAME$
 * SetColor
 *
 * $ONELINER$
 * Return the current colors and optionally set new colors
 *
 * $SYNTAX$
 * const char *SetColor( const char *color );
 *
 * $ARGUMENTS$
 * `color` - Color specification such as W+/B or comma-separated palette entries. NULL queries the current colors.
 *
 * $RETURNS$
 * A pointer to the previous color string in a shared buffer.
 *
 * $DESCRIPTION$
 * Set the palette for subsequent text output. Each comma-separated entry is a foreground/background pair, such as `W+/B`. A nonempty specification can update individual entries. Use `ColorSelect()` to select an alternate slot after setting the palette.
 *
 * A `NULL` argument reads the existing palette. An empty string loads the standard color pairs. The return value is the previous palette in a shared buffer. It stays valid until the colors are changed again, so you can pass it straight back to `SetColor()` to restore the palette, even when other code has read the colors in between. Copy it if you need it after a later change.
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

int main( void )
{
   SetColor( "W+/B" );
   DispOut( "Uses the current color", NULL );

   Inkey( 0, NIL );

   return 0;
}
