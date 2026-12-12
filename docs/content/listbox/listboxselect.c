/*
 * $DOC$
 * $NAME$
 * ListBoxSelect
 *
 * $ONELINER$
 * Select an item by its position in the list box
 *
 * $SYNTAX$
 * xBool        ListBoxSelect( ListBox *listBox, int position );
 *
 * $ARGUMENTS$
 * `listBox`  - the list box.
 * `position` - the one-based position of an existing item, or 0 for no selection.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL or position is outside the item list.
 *
 * $DESCRIPTION$
 * When the selection changes, the list adjusts its first visible item as needed, synchronizes the scroll bar, redraws and then calls the selection callback if set. Selecting the current item succeeds without another transition.
 *
 * Selection works before the list receives focus, so the caller can initialize a choice before accepting input. A position of `0` leaves no item selected: the list redraws and the selection callback runs when an item was selected before. A Get whose variable chooses no item uses it. Use `ListBoxOpen()` to expand a closed drop-down.
 *
 * $SEEALSO$
 * ListBoxGetBuffer, ListBoxGetTopItem, ListBoxSetSBlock, ListBoxNextItem, ListBoxPrevItem
 *
 * $DOCEND$
 */
