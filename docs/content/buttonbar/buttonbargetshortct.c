/*
 * $DOC$
 * $NAME$
 * ButtonBarGetShortct
 *
 * $ONELINER$
 * Find the first selectable button with a given shortcut
 *
 * $SYNTAX$
 * int         ButtonBarGetShortct( const ButtonBar *buttonBar, int key );
 *
 * $ARGUMENTS$
 * `buttonBar` - the button bar.
 * `key`       - the shortcut key code to find. `0` returns `0` immediately.
 *
 * $RETURNS$
 * The one-based position of the first matching selectable button, or 0 if there is no match or the object is NULL.
 *
 * $DESCRIPTION$
 * The search checks item shortcut codes in bar order and skips disabled items and separators.
 *
 * $SEEALSO$
 * ButtonBarApplyKey, ButtonBarGetItem, MenuItemGetShortcut, MenuItemSetShortcut
 *
 * $DOCEND$
 */
