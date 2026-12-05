/*
 * $DOC$
 * $NAME$
 * PushButtonNew
 *
 * $ONELINER$
 * Create a push button at a screen position
 *
 * $SYNTAX$
 * PushButton     *PushButtonNew( int row, int col, const char *caption, const PushButtonInstance *instance );
 *
 * $ARGUMENTS$
 * `row`      - the top screen row. `NIL` is invalid.
 * `col`      - the left screen column. `NIL` is invalid.
 * `caption`  - the UTF-8 text to copy, or `NULL` for an empty caption. `&` marks the following character as the accelerator.
 * `instance`
 *
 * $RETURNS$
 * The new PushButton object, or NULL when row or col is NIL. Release it with PushButtonFree().
 *
 * $DESCRIPTION$
 * Include xdev-wtui-classes.h. A new button starts released and without input focus. The default style puts angle brackets around the caption, and the default colors come from `SetColor()`.
 *
 * Supply `sBlock` in the instance structure or use `PushButtonSetSBlock()` to assign an action. The application handles input and can use `PushButtonHitTest()` to locate a mouse click. Give the button focus with `PushButtonSetFocus()` before calling `PushButtonSelect()` to activate it.
 *
 * The terminal control sizes itself in rows and columns from its UTF-8 caption and style. The bitmap and pixel-based properties in xBase apply to graphical controls. The C methods for drawing, selecting and changing focus return a logical result so the caller can check the operation directly. The corresponding xBase methods return the object.
 *
 * $INSTANCE$
 * PushButtonInstance
 * `colorSpec` - Four display colors. `NULL` uses the defaults derived from `SetColor()`.
 * `message`   - Text for the READ message row while the push button has focus. `NULL` gives an empty string.
 * `style`     - Use `""` for the caption alone, two UTF-8 characters for delimiters, or eight characters for a frame. `NULL` or a different length uses `"<>"`.
 * `fBlock`    - Callback when the push button gains or loses focus. Defaults to `NULL`.
 * `sBlock`    - Callback when the button is activated. Defaults to `NULL`.
 * `cargo`     - Application data pointer. Defaults to `NULL`. The caller owns the data.
 *
 * $SEEALSO$
 * PushButtonDisplay, PushButtonSetFocus, PushButtonSelect, PushButtonSetSBlock, PushButtonFree
 *
 * $DOCEND$
 */
