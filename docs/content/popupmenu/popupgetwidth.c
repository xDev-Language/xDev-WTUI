/*
 * $DOC$
 * $NAME$
 * PopUpGetWidth
 *
 * $ONELINER$
 * Return the width needed inside the menu frame
 *
 * $SYNTAX$
 * int         PopUpGetWidth( const PopUpMenu *popUp );
 *
 * $ARGUMENTS$
 * `popUp` - the pop-up menu.
 *
 * $RETURNS$
 * The maximum width required by an item, or 0 for an empty menu or a NULL object.
 *
 * $DESCRIPTION$
 * The width of each item is the character count of its caption with the accelerator marker removed, plus two columns. An item with a submenu uses one more column for its indicator. The full frame adds two columns.
 *
 * $SEEALSO$
 * PopUpGetLeft, PopUpGetRight, PopUpDisplay
 *
 * $DOCEND$
 */
