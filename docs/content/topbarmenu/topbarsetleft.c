/*
 * $DOC$
 * $NAME$
 * TopBarSetLeft
 *
 * $ONELINER$
 * Set the first screen column of the menu
 *
 * $SYNTAX$
 * xBool       TopBarSetLeft( TopBarMenu *topBar, int left );
 *
 * $ARGUMENTS$
 * `topBar` - the top bar menu.
 * `left`   - the first screen column to store.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * The setter stores the coordinate directly. Supply a valid screen coordinate and call `TopBarDisplay()` to draw the bar at its new location.
 *
 * $SEEALSO$
 * TopBarGetLeft, TopBarDisplay
 *
 * $DOCEND$
 */
