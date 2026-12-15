/*
 * $DOC$
 * $NAME$
 * GtSetGlyph
 *
 * $ONELINER$
 * Draw a custom bitmap in place of a terminal glyph
 *
 * $SYNTAX$
 * xBool       GtSetGlyph( int code, int width, int height, const char *picture );
 *
 * $ARGUMENTS$
 * `code`    - Character code in the range 1 through 0xFFFF. Use a private-use character such as U+E100 for an application-specific glyph.
 * `width`   - Bitmap width in pixels, from 1 through 64.
 * `height`  - Bitmap height in pixels, from 1 through 64.
 * `picture` - NUL-terminated bitmap with at least `width * height` bytes in row order. A space or dot selects the background color. Any other byte selects the foreground color. Pass `NULL` to restore the font glyph.
 *
 * $RETURNS$
 * `T` when the active driver supports drawing custom glyphs and the request is valid. `F` for invalid input or a driver without custom glyph support.
 *
 * $DESCRIPTION$
 * Concatenate the bitmap rows without newline separators. The function copies the first `width * height` bytes and scales the bitmap to fill one terminal cell. The cell's current foreground and background colors determine the rendered colors.
 *
 * A registration is shared by all screens. A new picture for the same code replaces the previous one. To remove the registration, call `GtSetGlyph(code, 0, 0, NULL)`. Restoring a glyph ignores the width and height.
 *
 * The GTWVT, GTGLFW, GTSDL3, and GTXWC drivers draw custom glyphs. A valid bitmap is still registered when the active driver returns `F` for lack of rendering support. Use an ordinary character as a fallback on such drivers.
 *
 * $SEEALSO$
 * DispOutAt, GtDispImage, GtSetFontDrawBox
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

int main( void )
{
   const int   code    = 0xE100;
   const char *picture = "..#.."
                         "..#.."
                         "#####"
                         "..#.."
                         "..#..";

   xBool supported = GtSetGlyph( code, 5, 5, picture );

   DispOutAt( 2, 2, supported ? Chr( code ) : "+", NULL );
   Inkey( 0, NIL );
   GtSetGlyph( code, 0, 0, NULL );
   return 0;
}
