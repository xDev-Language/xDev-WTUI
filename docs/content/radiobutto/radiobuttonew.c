/*
 * $DOC$
 * $NAME$
 * RadioButtoNew
 *
 * $ONELINER$
 * Create an unselected radio button at a screen position
 *
 * $SYNTAX$
 * RadioButto     *RadioButtoNew( int row, int col, const char *caption, const RadioButtoInstance *instance );
 *
 * $ARGUMENTS$
 * `row`      - the top screen row. `NIL` is invalid.
 * `col`      - the left screen column. `NIL` is invalid.
 * `caption`  - the UTF-8 text to copy, or `NULL` for an empty caption. `&` marks the following character as the accelerator.
 * `instance`
 *
 * $RETURNS$
 * The new RadioButto object, or NULL when row or col is NIL. Release it with RadioButtoFree().
 *
 * $DESCRIPTION$
 * Include xdev-wtui-classes.h. The caption starts on the same row at `col + 4`, one space after the three-cell button. The button starts unselected and without input focus. The default style is `"(* )"`, and the default colors come from `SetColor()`.
 *
 * Add buttons to a `RadioGroup` with `RadioGroupAddItem()` and let `RadioGroupSelect()` manage the group's selection and redraw the affected buttons. The group takes ownership when a button is added successfully. For a standalone button, call `RadioButtoDisplay()` to draw it and `RadioButtoSelect()` to change its state.
 *
 * The terminal control draws characters in screen cells. The xBase bitmap property applies to graphical mode. The C methods for drawing, selecting and changing focus return a logical result so the caller can check the operation directly. The corresponding xBase methods return the object.
 *
 * $INSTANCE$
 * RadioButtoInstance
 * `colorSpec` - Seven display colors. `NULL` uses the defaults derived from `SetColor()`.
 * `style`     - Four UTF-8 characters for the left delimiter, selected mark, unselected mark and right delimiter. `NULL` or a different length uses `"(* )"`.
 * `fBlock`    - Callback when the radio button gains or loses focus. Defaults to `NULL`.
 * `sBlock`    - Callback when the selection state changes. Defaults to `NULL`.
 * `cargo`     - Application data pointer. Defaults to `NULL`. The caller owns the data.
 *
 * $SEEALSO$
 * RadioButtoDisplay, RadioButtoSelect, RadioButtoIsAccel, RadioButtoSetColorSpec, RadioButtoFree
 *
 * $DOCEND$
 */
