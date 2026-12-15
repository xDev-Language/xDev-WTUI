/*
 * $DOC$
 * $NAME$
 * PopUpGetItem
 *
 * $ONELINER$
 * Return the menu item at a given position
 *
 * $SYNTAX$
 * MenuItem   *PopUpGetItem( const PopUpMenu *popUp, int position );
 *
 * $ARGUMENTS$
 * `popUp`    - the pop-up menu.
 * `position` - the one-based position of an existing item.
 *
 * $RETURNS$
 * The item at position, or NULL if the object is NULL or position is outside the item list.
 *
 * $DESCRIPTION$
 * The menu retains ownership of the item. Use the `MenuItem` setters to change its attributes while it belongs to the menu.
 *
 * $SEEALSO$
 * PopUpSetItem, PopUpDelItem, PopUpGetItemCount, MenuItemSetCaption
 *
 * $DOCEND$
 */
