/*
 * $DOC$
 * $NAME$
 * PopUpGetBottom
 *
 * $ONELINER$
 * Return the stored bottom screen row of the menu
 *
 * $SYNTAX$
 * int         PopUpGetBottom( const PopUpMenu *popUp );
 *
 * $ARGUMENTS$
 * `popUp` - the pop-up menu.
 *
 * $RETURNS$
 * The stored bottom coordinate, NIL when it is set for automatic placement, or 0 if the object is NULL.
 *
 * $DESCRIPTION$
 * Placement uses a supplied bottom edge as an anchor when the top is `NIL`. The final bottom follows the placed top and the height of the framed menu.
 *
 * $SEEALSO$
 * PopUpSetBottom, PopUpNew, PopUpOpen
 *
 * $DOCEND$
 */
