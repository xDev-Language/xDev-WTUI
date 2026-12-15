/*
 * $DOC$
 * $NAME$
 * MenuItemGetStyle
 *
 * $ONELINER$
 * Return the check mark and submenu indicator of the item
 *
 * $SYNTAX$
 * const char   *MenuItemGetStyle( const MenuItem *item );
 *
 * $ARGUMENTS$
 * `item` - the menu item.
 *
 * $RETURNS$
 * The stored two-character UTF-8 string, or NULL if the object is NULL.
 *
 * $DESCRIPTION$
 * The check mark comes first and the submenu indicator comes second. The pointer belongs to the item and stays valid until the style is replaced or the item is freed.
 *
 * $SEEALSO$
 * MenuItemSetStyle, MenuItemGetChecked
 *
 * $DOCEND$
 */
