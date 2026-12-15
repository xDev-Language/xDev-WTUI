/*
 * $DOC$
 * $NAME$
 * PopUpGetShortct
 *
 * $ONELINER$
 * Find the first item with a given shortcut key code
 *
 * $SYNTAX$
 * int         PopUpGetShortct( const PopUpMenu *popUp, int key );
 *
 * $ARGUMENTS$
 * `popUp` - the pop-up menu.
 * `key`   - the shortcut key code to find. `0` returns `0` immediately.
 *
 * $RETURNS$
 * The one-based position of the first matching item, or 0 if there is no match, key is 0 or the object is NULL.
 *
 * $DESCRIPTION$
 * The search includes disabled items and items that open submenus. Use `PopUpSelect()` to attempt selection.
 *
 * $SEEALSO$
 * PopUpGetAccel, PopUpSelect, MenuItemGetShortcut, MenuItemSetShortcut
 *
 * $DOCEND$
 */
