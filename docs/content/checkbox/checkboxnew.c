/*
 * $DOC$
 * $NAME$
 * CheckBoxNew
 *
 * $ONELINER$
 * Create a check box at a screen position
 *
 * $SYNTAX$
 * CheckBox     *CheckBoxNew( int row, int col, const char *caption, const CheckBoxInstance *instance );
 *
 * $ARGUMENTS$
 * `row`      - the top screen row. `NIL` is invalid.
 * `col`      - the left screen column. `NIL` is invalid.
 * `caption`  - the UTF-8 text to copy, or `NULL` for an empty caption. `&` marks the following character as the accelerator.
 * `instance`
 *
 * $RETURNS$
 * The new CheckBox object, or NULL when row or col is NIL. Release it with CheckBoxFree().
 *
 * $DESCRIPTION$
 * Include xdev-wtui-classes.h. The caption starts on the same row at `col + 4`, one space after the three-cell box. The check box starts without input focus. Set `buffer` in the instance structure to start checked.
 *
 * Call `CheckBoxDisplay()` to draw the control. The application handles input and calls `CheckBoxSelect()` to set or toggle the state. For mouse input, use `CheckBoxHitTest()` to identify clicks on the box or caption.
 *
 * The C API draws the check box with terminal characters and colors. The xBase bitmap property applies to graphical mode. The C methods for drawing, selecting and changing focus return a logical result so the caller can check the operation directly. The corresponding xBase methods return the object.
 *
 * $INSTANCE$
 * CheckBoxInstance
 * `buffer`    - Initial checked state. Defaults to `F`.
 * `colorSpec` - Four display colors. `NULL` uses the defaults derived from `SetColor()`.
 * `message`   - Text for the READ message row while the check box has focus. `NULL` gives an empty string.
 * `style`     - Four UTF-8 characters for the left delimiter, checked mark, unchecked mark and right delimiter. `NULL` or a different length uses `"[√ ]"`.
 * `fBlock`    - Callback when the check box gains or loses focus. Defaults to `NULL`.
 * `sBlock`    - Callback when the checked state changes. Defaults to `NULL`.
 * `cargo`     - Application data pointer. Defaults to `NULL`. The caller owns the data.
 *
 * $SEEALSO$
 * CheckBoxDisplay, CheckBoxSelect, CheckBoxHitTest, CheckBoxSetColorSpec, CheckBoxFree
 *
 * $DOCEND$
 */
