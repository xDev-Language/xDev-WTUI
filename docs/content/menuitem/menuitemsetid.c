/*
 * $DOC$
 * $NAME$
 * MenuItemSetId
 *
 * $ONELINER$
 * Set the number that identifies the item
 *
 * $SYNTAX$
 * xBool         MenuItemSetId( MenuItem *item, int id );
 *
 * $ARGUMENTS$
 * `item` - the menu item to change.
 * `id`   - the number to store.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * The modal menu returns the item's id when it runs the item. The setter stores the supplied value directly, including `NIL`. The constructors use `0` when passed `NIL`.
 *
 * $SEEALSO$
 * MenuItemGetId, MenuItemNewB, MenuItemNewO
 *
 * $DOCEND$
 */
