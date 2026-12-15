/*
 * $DOC$
 * $NAME$
 * TopBarSetRow
 *
 * $ONELINER$
 * Set the screen row of the menu
 *
 * $SYNTAX$
 * xBool       TopBarSetRow( TopBarMenu *topBar, int row );
 *
 * $ARGUMENTS$
 * `topBar` - the top bar menu.
 * `row`    - the screen row to store.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * The setter stores the coordinate directly. Supply a valid screen coordinate and call `TopBarDisplay()` to draw the bar at its new location.
 *
 * $SEEALSO$
 * TopBarGetRow, TopBarDisplay
 *
 * $DOCEND$
 */
