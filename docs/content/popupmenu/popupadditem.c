/*
 * $DOC$
 * $NAME$
 * PopUpAddItem
 *
 * $ONELINER$
 * Append an item to the menu
 *
 * $SYNTAX$
 * xBool       PopUpAddItem( PopUpMenu *popUp, MenuItem *item );
 *
 * $ARGUMENTS$
 * `popUp` - the pop-up menu.
 * `item`  - the menu item to append. `NULL` is invalid.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL or item is NULL.
 *
 * $DESCRIPTION$
 * On success the menu takes ownership of the item, including any submenu it owns. The caller retains ownership on failure.
 *
 * $SEEALSO$
 * PopUpInsItem, PopUpSetItem, PopUpFree, MenuItemNewB, MenuItemNewO
 *
 * $DOCEND$
 */
