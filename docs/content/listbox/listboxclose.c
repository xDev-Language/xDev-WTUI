/*
 * $DOC$
 * $NAME$
 * ListBoxClose
 *
 * $ONELINER$
 * Close a drop-down list and restore its saved screen region
 *
 * $SYNTAX$
 * xBool        ListBoxClose( ListBox *listBox );
 *
 * $ARGUMENTS$
 * `listBox` - the list box.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * The function restores the saved region below the current-choice row, releases the saved copy and marks the item area closed. An already-closed drop-down or an always-open list returns `T` immediately.
 *
 * $SEEALSO$
 * ListBoxOpen, ListBoxGetIsOpen, ListBoxKillFocus, RestScreen
 *
 * $DOCEND$
 */
