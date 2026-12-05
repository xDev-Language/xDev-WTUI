/*
 * $DOC$
 * $NAME$
 * ListBoxNew
 *
 * $ONELINER$
 * Create a list box or a drop-down list in a terminal rectangle
 *
 * $SYNTAX$
 * ListBox     *ListBoxNew( int top, int left, int bottom, int right, int dropDown, const ListBoxInstance *instance );
 *
 * $ARGUMENTS$
 * `top`      - the inclusive top screen row. `NIL` is invalid.
 * `left`     - the inclusive left screen column. `NIL` is invalid.
 * `bottom`   - the inclusive bottom screen row. `NIL` is invalid.
 * `right`    - the inclusive right screen column. `NIL` is invalid.
 * `dropDown` - use `T` for a drop-down list or `F` or `NIL` for an always-open list. Any other nonzero value enables drop-down mode.
 * `instance`
 *
 * $RETURNS$
 * The new ListBox object, or NULL when a coordinate is NIL. Release it with ListBoxFree().
 *
 * $DESCRIPTION$
 * Include xdev-wtui-classes.h. The list starts empty, without a selected item or input focus. The caption starts at `top, left`. Attach a vertical scroll bar with `ListBoxSetVScroll()`.
 *
 * An always-open list starts with its item area open. A drop-down list starts closed and uses the top row for the current choice and the `▼` button. The constructor saves the screen region below the top row. `ListBoxOpen()` captures it again when the drop-down opens so `ListBoxClose()` can restore it.
 *
 * Add choices with `ListBoxAddItem()`, set the initial selection with `ListBoxSelect()` and draw with `ListBoxDisplay()`. The C control draws on a terminal with characters and colors. The xBase bitmap property applies to graphical mode. The C methods for drawing and selection use logical results so the caller can check success directly.
 *
 * $INSTANCE$
 * ListBoxInstance
 * `caption`   - Caption text. `&` marks an accelerator. `NULL` gives an empty string.
 * `colorSpec` - Seven display colors, or eight for a drop-down list. `NULL` uses the defaults derived from `SetColor()`.
 * `coldBox`   - Frame without focus. Use `""` for no frame, or an eight- or nine-character frame as in `DispBox()`. `NULL` or a different length uses `B_SINGLE`.
 * `hotBox`    - Frame with focus. Use `""` for no frame, or an eight- or nine-character frame as in `DispBox()`. `NULL` or a different length uses `B_DOUBLE`.
 * `message`   - Text for the READ message row while the list box has focus. `NULL` gives an empty string.
 * `fBlock`    - Callback when the list box gains or loses focus. Defaults to `NULL`.
 * `sBlock`    - Callback when the selected item changes. Defaults to `NULL`.
 * `cargo`     - Application data pointer. Defaults to `NULL`. The caller owns the data.
 *
 * $SEEALSO$
 * ListBoxFree, ListBoxAddItem, ListBoxSelect, ListBoxDisplay, ListBoxGetDropDown, ListBoxSetCaption, ListBoxSetVScroll
 *
 * $DOCEND$
 */
