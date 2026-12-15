/*
 * $DOC$
 * $NAME$
 * PopUpGetLeft
 *
 * $ONELINER$
 * Return the stored left screen column of the menu
 *
 * $SYNTAX$
 * int         PopUpGetLeft( const PopUpMenu *popUp );
 *
 * $ARGUMENTS$
 * `popUp` - the pop-up menu.
 *
 * $RETURNS$
 * The stored left coordinate, NIL when it is set for automatic placement, or 0 if the object is NULL.
 *
 * $DESCRIPTION$
 * Placement derives a `NIL` left edge from the right edge when supplied. If both columns are `NIL`, the menu is centered horizontally.
 *
 * $SEEALSO$
 * PopUpSetLeft, PopUpNew, PopUpOpen
 *
 * $DOCEND$
 */
