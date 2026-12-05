/*
 * $DOC$
 * $NAME$
 * MenuItemSetBlock
 *
 * $ONELINER$
 * Set the block called when the item is selected
 *
 * $SYNTAX$
 * xBool         MenuItemSetBlock( MenuItem *item, MenuItemBlock block );
 *
 * $ARGUMENTS$
 * `item`  - the menu item to change.
 * `block` - a C function that receives the item when selected. `NULL` is invalid.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL, block is NULL or the item is a separator.
 *
 * $DESCRIPTION$
 * Setting a block releases any submenu owned by the item. The callback can read application data with `MenuItemGetCargo()`.
 *
 * $SEEALSO$
 * MenuItemGetBlock, MenuItemSetPopUp, MenuItemSetCargo
 *
 * $DOCEND$
 */
