/*
 * $DOC$
 * $NAME$
 * MenuItemGetCaption
 *
 * $ONELINER$
 * Return the caption of the item
 *
 * $SYNTAX$
 * const char   *MenuItemGetCaption( const MenuItem *item );
 *
 * $ARGUMENTS$
 * `item` - the menu item.
 *
 * $RETURNS$
 * The stored caption, or NULL if the object is NULL.
 *
 * $DESCRIPTION$
 * The caption includes the original `&` accelerator marker. The returned pointer belongs to the item and stays valid until the caption is replaced or the item is freed.
 *
 * $SEEALSO$
 * MenuItemSetCaption
 *
 * $DOCEND$
 */
