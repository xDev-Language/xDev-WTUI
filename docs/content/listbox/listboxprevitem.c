/*
 * $DOC$
 * $NAME$
 * ListBoxPrevItem
 *
 * $ONELINER$
 * Select the previous item in a focused list box
 *
 * $SYNTAX$
 * xBool        ListBoxPrevItem( ListBox *listBox );
 *
 * $ARGUMENTS$
 * `listBox` - the list box.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * The previous item precedes the current selection. With no selection, the function selects the first item. An empty or unfocused list or a list at the first item returns `T` without a selection change. When the selection changes, the function brings it into view, redraws the list and calls the selection callback if set.
 *
 * $SEEALSO$
 * ListBoxNextItem, ListBoxSelect, ListBoxGetBuffer, ListBoxSetFocus, ListBoxSetSBlock
 *
 * $DOCEND$
 */
