/*
 * $DOC$
 * $NAME$
 * TopBarGetItem
 *
 * $ONELINER$
 * Return the menu item at a given position
 *
 * $SYNTAX$
 * MenuItem   *TopBarGetItem( const TopBarMenu *topBar, int position );
 *
 * $ARGUMENTS$
 * `topBar`   - the top bar menu.
 * `position` - the one-based position of an existing item.
 *
 * $RETURNS$
 * The item at position, or NULL if the object is NULL or position is outside the item list.
 *
 * $DESCRIPTION$
 * The bar retains ownership of the item. Use the `MenuItem` setters to change its attributes while it belongs to the bar.
 *
 * $SEEALSO$
 * TopBarSetItem, TopBarDelItem, TopBarGetItemCount, MenuItemSetCaption
 *
 * $DOCEND$
 */
