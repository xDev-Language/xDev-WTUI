/*
 * $DOC$
 * $NAME$
 * MenuItemSetCargo
 *
 * $ONELINER$
 * Store an application data pointer on the item
 *
 * $SYNTAX$
 * xBool         MenuItemSetCargo( MenuItem *item, void *cargo );
 *
 * $ARGUMENTS$
 * `item`  - the menu item to change.
 * `cargo` - the application data pointer, or `NULL` to clear it.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * The application manages the lifetime of the data. A menu item callback receives the item and can retrieve the pointer with `MenuItemGetCargo()`.
 *
 * $SEEALSO$
 * MenuItemGetCargo, MenuItemSetBlock
 *
 * $DOCEND$
 */
