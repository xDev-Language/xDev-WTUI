/*
 * $DOC$
 * $NAME$
 * ListBoxKillFocus
 *
 * $ONELINER$
 * Remove input focus from the list box
 *
 * $SYNTAX$
 * xBool        ListBoxKillFocus( ListBox *listBox );
 *
 * $ARGUMENTS$
 * `listBox` - the list box.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * When the list has focus, this clears the focus flag and calls the focus callback if set. It then closes any open drop-down, redraws the list in its unfocused colors and restores the cursor shape saved by `ListBoxSetFocus()`. An unfocused list returns `T` immediately.
 *
 * $SEEALSO$
 * ListBoxSetFocus, ListBoxGetHasFocus, ListBoxSetFBlock, ListBoxClose, SetCursor
 *
 * $DOCEND$
 */
