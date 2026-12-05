/*
 * $DOC$
 * $NAME$
 * ListBoxSetTopItem
 *
 * $ONELINER$
 * Set which item appears first in the list viewport
 *
 * $SYNTAX$
 * xBool        ListBoxSetTopItem( ListBox *listBox, int topItem );
 *
 * $ARGUMENTS$
 * `listBox` - the list box.
 * `topItem` - the one-based position of an existing item.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL or topItem is outside the item list.
 *
 * $DESCRIPTION$
 * The setter changes the first displayed position and synchronizes the attached scroll bar. The selected position is independent of the viewport. Call `ListBoxDisplay()` to draw from the new top item. Positions near the end can leave empty rows below the last item.
 *
 * $SEEALSO$
 * ListBoxGetTopItem, ListBoxGetBuffer, ListBoxGetItemCount, ListBoxSetVScroll, ListBoxDisplay, ListBoxScroll
 *
 * $DOCEND$
 */
