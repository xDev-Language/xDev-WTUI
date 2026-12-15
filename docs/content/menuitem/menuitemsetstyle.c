/*
 * $DOC$
 * $NAME$
 * MenuItemSetStyle
 *
 * $ONELINER$
 * Set the check mark and submenu indicator of the item
 *
 * $SYNTAX$
 * xBool         MenuItemSetStyle( MenuItem *item, const char *style );
 *
 * $ARGUMENTS$
 * `item`  - the menu item to change.
 * `style` - two UTF-8 characters to copy, or `NULL` for the default `"√►"`.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL or a supplied style contains fewer or more than two characters.
 *
 * $DESCRIPTION$
 * A pop-up menu draws the first character next to a checked item and the second next to an item that opens a submenu.
 *
 * $SEEALSO$
 * MenuItemGetStyle, MenuItemSetChecked, MenuItemSetPopUp
 *
 * $DOCEND$
 */
