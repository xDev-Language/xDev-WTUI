/*
 * $DOC$
 * $NAME$
 * PopUpGetTop
 *
 * $ONELINER$
 * Return the stored top screen row of the menu
 *
 * $SYNTAX$
 * int         PopUpGetTop( const PopUpMenu *popUp );
 *
 * $ARGUMENTS$
 * `popUp` - the pop-up menu.
 *
 * $RETURNS$
 * The stored top coordinate, NIL when it is set for automatic placement, or 0 if the object is NULL.
 *
 * $DESCRIPTION$
 * Placement derives a `NIL` top edge from the bottom edge when supplied. If both rows are `NIL`, the menu is centered vertically.
 *
 * $SEEALSO$
 * PopUpSetTop, PopUpNew, PopUpOpen
 *
 * $DOCEND$
 */
