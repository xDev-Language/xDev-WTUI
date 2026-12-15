/*
 * $DOC$
 * $NAME$
 * PopUpSetLeft
 *
 * $ONELINER$
 * Set the left screen column of the menu
 *
 * $SYNTAX$
 * xBool       PopUpSetLeft( PopUpMenu *popUp, int left );
 *
 * $ARGUMENTS$
 * `popUp` - the pop-up menu.
 * `left`  - the left screen column, or `NIL` to derive the left edge from the right edge, or center horizontally when the right edge is also `NIL`.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * The setter stores the coordinate for the next layout. Placement derives a `NIL` left edge from the right edge when supplied. If both columns are `NIL`, the menu is centered horizontally.
 *
 * $SEEALSO$
 * PopUpGetLeft, PopUpNew, PopUpOpen
 *
 * $DOCEND$
 */
