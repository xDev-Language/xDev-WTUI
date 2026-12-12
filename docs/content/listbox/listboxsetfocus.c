/*
 * $DOC$
 * $NAME$
 * ListBoxSetFocus
 *
 * $ONELINER$
 * Give input focus to the list box
 *
 * $SYNTAX$
 * xBool        ListBoxSetFocus( ListBox *listBox );
 *
 * $ARGUMENTS$
 * `listBox` - the list box.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * On gaining focus, the list saves the cursor shape, hides the cursor, sets the focus flag and redraws with the focus colors. It then calls the focus callback if set. A list that already has focus returns `T` immediately. Call `ListBoxOpen()` to expand a closed drop-down.
 *
 * $SEEALSO$
 * ListBoxKillFocus, ListBoxGetHasFocus, ListBoxSetFBlock, ListBoxOpen, SetCursor
 *
 * $DOCEND$
 */
