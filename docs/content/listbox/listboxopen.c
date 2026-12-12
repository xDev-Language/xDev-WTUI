/*
 * $DOC$
 * $NAME$
 * ListBoxOpen
 *
 * $ONELINER$
 * Open a drop-down list and draw its items
 *
 * $SYNTAX$
 * xBool        ListBoxOpen( ListBox *listBox );
 *
 * $ARGUMENTS$
 * `listBox` - the list box.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * Opening saves the screen rectangle below the current-choice row, then marks the item area open and draws the list. An already-open list returns `T` immediately. Use `ListBoxDisplay()` when you want to redraw it.
 *
 * $SEEALSO$
 * ListBoxClose, ListBoxGetIsOpen, ListBoxDisplay, SaveScreen
 *
 * $DOCEND$
 */
