/*
 * $DOC$
 * $NAME$
 * TopBarSetRight
 *
 * $ONELINER$
 * Set the last screen column of the menu
 *
 * $SYNTAX$
 * xBool       TopBarSetRight( TopBarMenu *topBar, int right );
 *
 * $ARGUMENTS$
 * `topBar` - the top bar menu.
 * `right`  - the last screen column to store.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * The setter stores the coordinate directly. Supply a valid screen coordinate and call `TopBarDisplay()` to draw the bar at its new location.
 *
 * $SEEALSO$
 * TopBarGetRight, TopBarDisplay
 *
 * $DOCEND$
 */
