/*
 * $DOC$
 * $NAME$
 * MenuItemGetMessage
 *
 * $ONELINER$
 * Return the message shown when the item is current
 *
 * $SYNTAX$
 * const char   *MenuItemGetMessage( const MenuItem *item );
 *
 * $ARGUMENTS$
 * `item` - the menu item.
 *
 * $RETURNS$
 * The stored message, or NULL if the object is NULL.
 *
 * $DESCRIPTION$
 * The pointer belongs to the item and stays valid until the message is replaced or the item is freed. An item without a message stores an empty string.
 *
 * $SEEALSO$
 * MenuItemSetMessage
 *
 * $DOCEND$
 */
