/*
 * $DOC$
 * $NAME$
 * PopUpDelItem
 *
 * $ONELINER$
 * Remove and release an item from the menu
 *
 * $SYNTAX$
 * xBool       PopUpDelItem( PopUpMenu *popUp, int position );
 *
 * $ARGUMENTS$
 * `popUp`    - the pop-up menu.
 * `position` - the one-based position of the item to remove.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL or position is outside the item list.
 *
 * $DESCRIPTION$
 * The menu frees the removed item and any submenu it owns. The items after it shift up by one position.
 *
 * If the removed item was current, the next selectable item becomes current. If the search reaches the end, the previous selectable item becomes current, or the current position becomes `0` if there is none. Deleting an earlier item preserves the current item and adjusts its position.
 *
 * $SEEALSO$
 * PopUpGetItem, PopUpSetItem, PopUpGetCurrent
 *
 * $DOCEND$
 */
