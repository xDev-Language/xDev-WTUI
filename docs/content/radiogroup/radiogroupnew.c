/*
 * $DOC$
 * $NAME$
 * RadioGroupNew
 *
 * $ONELINER$
 * Create an empty radio group in a terminal rectangle
 *
 * $SYNTAX$
 * RadioGroup     *RadioGroupNew( int top, int left, int bottom, int right, const RadioGroupInstance *instance );
 *
 * $ARGUMENTS$
 * `top`      - the inclusive top screen row. `NIL` is invalid.
 * `left`     - the inclusive left screen column. `NIL` is invalid.
 * `bottom`   - the inclusive bottom screen row. `NIL` is invalid.
 * `right`    - the inclusive right screen column. `NIL` is invalid.
 * `instance`
 *
 * $RETURNS$
 * The new RadioGroup object, or NULL when a coordinate is NIL. Release it with RadioGroupFree().
 *
 * $DESCRIPTION$
 * Include xdev-wtui-classes.h. The group starts empty, without a selection or input focus. The caption starts at `top, left + 2`.
 *
 * Create options with `RadioButtoNew()` and add them with `RadioGroupAddItem()`. The group takes ownership of each added button. Set an initial choice with `RadioGroupSelect()` and draw the complete group with `RadioGroupDisplay()`.
 *
 * Use `RadioGroupSetFocus()` before navigating through the options with `RadioGroupNextItem()` or `RadioGroupPrevItem()`. The C methods report success or failure with logical results so the caller can check each operation. The corresponding xBase methods return the object.
 *
 * $INSTANCE$
 * RadioGroupInstance
 * `caption`   - Caption text. `&` marks an accelerator. `NULL` gives an empty string.
 * `colorSpec` - Three display colors. `NULL` uses the defaults derived from `SetColor()`.
 * `coldBox`   - Frame without focus. Use `""` for no frame, or an eight- or nine-character frame as in `DispBox()`. `NULL` or a different length uses `B_SINGLE`.
 * `hotBox`    - Frame with focus. Use `""` for no frame, or an eight- or nine-character frame as in `DispBox()`. `NULL` or a different length uses `B_DOUBLE`.
 * `message`   - Text for the READ message row while the radio group has focus. `NULL` gives an empty string.
 * `fBlock`    - Callback when the radio group gains or loses focus. Defaults to `NULL`.
 * `cargo`     - Application data pointer. Defaults to `NULL`. The caller owns the data.
 *
 * $SEEALSO$
 * RadioGroupAddItem, RadioGroupSelect, RadioGroupDisplay, RadioGroupFree, RadioButtoNew
 *
 * $DOCEND$
 */
