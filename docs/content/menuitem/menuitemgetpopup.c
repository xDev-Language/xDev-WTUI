/*
 * $DOC$
 * $NAME$
 * MenuItemGetPopUp
 *
 * $ONELINER$
 * Return the submenu opened when the item is selected
 *
 * $SYNTAX$
 * PopUpMenu    *MenuItemGetPopUp( const MenuItem *item );
 *
 * $ARGUMENTS$
 * `item` - the menu item.
 *
 * $RETURNS$
 * The item's submenu, or NULL if the item has no submenu or the object is NULL.
 *
 * $DESCRIPTION$
 * The item retains ownership of the returned submenu. Use `MenuItemGetBlock()` to read the other C representation of the xBase `data` value.
 *
 * $SEEALSO$
 * MenuItemSetPopUp, MenuItemGetBlock, MenuItemIsPopUp
 *
 * $DOCEND$
 */
