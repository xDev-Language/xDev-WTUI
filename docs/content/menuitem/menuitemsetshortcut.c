/*
 * $DOC$
 * $NAME$
 * MenuItemSetShortcut
 *
 * $ONELINER$
 * Set the shortcut key code of the item
 *
 * $SYNTAX$
 * xBool         MenuItemSetShortcut( MenuItem *item, int shortcut );
 *
 * $ARGUMENTS$
 * `item`     - the menu item to change.
 * `shortcut` - the key code to store, or `0` to clear the shortcut.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * The setter stores the supplied value directly, including `NIL`. The constructors use `0` when passed `NIL`.
 *
 * $SEEALSO$
 * MenuItemGetShortcut, MenuItemNewB
 *
 * $DOCEND$
 */
