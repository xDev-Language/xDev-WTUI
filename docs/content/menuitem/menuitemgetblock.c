/*
 * $DOC$
 * $NAME$
 * MenuItemGetBlock
 *
 * $ONELINER$
 * Return the block called when the item is selected
 *
 * $SYNTAX$
 * MenuItemBlock MenuItemGetBlock( const MenuItem *item );
 *
 * $ARGUMENTS$
 * `item` - the menu item.
 *
 * $RETURNS$
 * The item's block, or NULL if the item has no block or the object is NULL.
 *
 * $DESCRIPTION$
 * The block takes the selected `MenuItem *`. Use `MenuItemGetPopUp()` to read the other C representation of the xBase `data` value.
 *
 * $SEEALSO$
 * MenuItemSetBlock, MenuItemGetPopUp
 *
 * $DOCEND$
 */
