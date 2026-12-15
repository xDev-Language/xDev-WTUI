/*
 * $DOC$
 * $NAME$
 * MenuItemFree
 *
 * $ONELINER$
 * Release a MenuItem object, its texts and its submenu
 *
 * $SYNTAX$
 * void          MenuItemFree( MenuItem *item );
 *
 * $ARGUMENTS$
 * `item` - the menu item to release, or `NULL` to do nothing.
 *
 * $DESCRIPTION$
 * Release an item directly while you own it. Once a menu takes ownership of the item, release it through that menu. The application remains responsible for the data pointed to by the item's cargo.
 *
 * $SEEALSO$
 * MenuItemNewB, MenuItemNewO, MenuItemGetCargo
 *
 * $DOCEND$
 */
