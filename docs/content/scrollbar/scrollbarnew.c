/*
 * $DOC$
 * $NAME$
 * ScrollBarNew
 *
 * $ONELINER$
 * Create a vertical or horizontal scroll bar
 *
 * $SYNTAX$
 * ScrollBar     *ScrollBarNew( int start, int end, int offset, ScrollBarBlock sBlock, int orient, const ScrollBarInstance *instance );
 *
 * $ARGUMENTS$
 * `start`    - the inclusive position of the previous arrow. Use a row for a vertical bar or a column for a horizontal bar. `NIL` is invalid.
 * `end`      - the inclusive position of the next arrow. Use a row for a vertical bar or a column for a horizontal bar. `NIL` is invalid.
 * `offset`   - the fixed column for a vertical bar or the fixed row for a horizontal bar. `NIL` is invalid.
 * `sBlock`   - a C function called by `ScrollBarUpdate()` before calculating the thumb position, or `NULL` for no callback.
 * `orient`   - `SCROLL_VERTICAL` or `SCROLL_HORIZONTAL`. `NIL` uses `SCROLL_VERTICAL`.
 * `instance`
 *
 * $RETURNS$
 * The new ScrollBar object, or NULL when a coordinate is NIL or the orientation is invalid. Release it with ScrollBarFree().
 *
 * $DESCRIPTION$
 * Include xdev-wtui-classes.h. The stored thumb position starts at `1`. The track between the arrows is `end - start - 1` cells long.
 *
 * Supply the item count and current item in the instance structure or set them with `ScrollBarSetTotal()` and `ScrollBarSetCurrent()`. Draw the bar with `ScrollBarDisplay()`. Use `ScrollBarHitTest()` to identify clicks and `ScrollBarUpdate()` to update the thumb position.
 *
 * The terminal control draws characters in screen cells. The xBase bitmap property applies to graphical mode. The C display and update methods return logical results so the caller can check each operation. The corresponding xBase methods return the object.
 *
 * $INSTANCE$
 * ScrollBarInstance
 * `colorSpec` - Two display colors. `NULL` takes the fifth and second entries of `SetColor()`.
 * `style`     - Four UTF-8 characters for the previous arrow, track, thumb and next arrow. `NULL` or a different length uses `"↑░▓↓"` for a vertical bar or `"←░▓→"` for a horizontal bar.
 * `current`   - Initial item position, starting at `1`. Values below `1` use `1`.
 * `total`     - Initial number of items. Values below `1` use `100`.
 * `cargo`     - Application data pointer. Defaults to `NULL`. The caller owns the data.
 *
 * $SEEALSO$
 * ScrollBarSetCurrent, ScrollBarSetTotal, ScrollBarDisplay, ScrollBarHitTest, ScrollBarUpdate, ScrollBarFree
 *
 * $DOCEND$
 */
