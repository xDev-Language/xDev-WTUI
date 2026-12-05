/*
 * $DOC$
 * $NAME$
 * TopBarAddItem
 *
 * $ONELINER$
 * Append an item to the menu bar
 *
 * $SYNTAX$
 * xBool       TopBarAddItem( TopBarMenu *topBar, MenuItem *item );
 *
 * $ARGUMENTS$
 * `topBar` - the top bar menu.
 * `item`   - the menu item to append. `NULL` is invalid.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL or item is NULL.
 *
 * $DESCRIPTION$
 * On success the bar takes ownership of the item, including any submenu it owns. The caller retains ownership on failure.
 *
 * $SEEALSO$
 * TopBarInsItem, TopBarSetItem, TopBarFree, MenuItemNewB, MenuItemNewO
 *
 * $DOCEND$
 */
