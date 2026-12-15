/*
 * $DOC$
 * $NAME$
 * PopUpGetCurrent
 *
 * $ONELINER$
 * Return the current position in the menu
 *
 * $SYNTAX$
 * int         PopUpGetCurrent( const PopUpMenu *popUp );
 *
 * $ARGUMENTS$
 * `popUp` - the pop-up menu.
 *
 * $RETURNS$
 * The stored one-based position, or 0 if no item is current or the object is NULL.
 *
 * $DESCRIPTION$
 * A new menu starts with the current position at `0`. Closing an open menu resets it to `0`. The caller can set the position with `PopUpSelect()` while the menu is closed.
 *
 * $SEEALSO$
 * PopUpSelect, PopUpGetItem, PopUpClose
 *
 * $DOCEND$
 */
