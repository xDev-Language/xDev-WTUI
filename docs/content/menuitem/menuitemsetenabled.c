/*
 * $DOC$
 * $NAME$
 * MenuItemSetEnabled
 *
 * $ONELINER$
 * Set whether a regular item can be selected
 *
 * $SYNTAX$
 * xBool         MenuItemSetEnabled( MenuItem *item, xBool enabled );
 *
 * $ARGUMENTS$
 * `item`    - the menu item to change.
 * `enabled` - `T` to allow selection or `F` to disable it.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * The setter stores the flag for any item. Menu navigation skips items with the caption `MENU_SEPARATOR`.
 *
 * $SEEALSO$
 * MenuItemGetEnabled, MenuItemSetCaption
 *
 * $DOCEND$
 */
