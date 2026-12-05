/*
 * $DOC$
 * $NAME$
 * PopUpGetRight
 *
 * $ONELINER$
 * Return the stored right screen column of the menu
 *
 * $SYNTAX$
 * int         PopUpGetRight( const PopUpMenu *popUp );
 *
 * $ARGUMENTS$
 * `popUp` - the pop-up menu.
 *
 * $RETURNS$
 * The stored right coordinate, NIL when it is set for automatic placement, or 0 if the object is NULL.
 *
 * $DESCRIPTION$
 * Placement uses a supplied right edge as an anchor when the left is `NIL`. The final right edge follows the placed left edge and the width of the framed menu.
 *
 * $SEEALSO$
 * PopUpSetRight, PopUpNew, PopUpOpen
 *
 * $DOCEND$
 */
