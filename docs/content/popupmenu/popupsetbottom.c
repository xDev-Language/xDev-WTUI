/*
 * $DOC$
 * $NAME$
 * PopUpSetBottom
 *
 * $ONELINER$
 * Set the bottom screen row of the menu
 *
 * $SYNTAX$
 * xBool       PopUpSetBottom( PopUpMenu *popUp, int bottom );
 *
 * $ARGUMENTS$
 * `popUp`  - the pop-up menu.
 * `bottom` - the bottom screen row, or `NIL` to derive the bottom edge from the top and the height, or center vertically when the top is also `NIL`.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * The setter stores the coordinate for the next layout. Placement uses a supplied bottom edge as an anchor when the top is `NIL`. The final bottom follows the placed top and the height of the framed menu.
 *
 * $SEEALSO$
 * PopUpGetBottom, PopUpNew, PopUpOpen
 *
 * $DOCEND$
 */
