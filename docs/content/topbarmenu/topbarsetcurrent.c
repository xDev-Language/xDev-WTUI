/*
 * $DOC$
 * $NAME$
 * TopBarSetCurrent
 *
 * $ONELINER$
 * Set or clear the current position in the menu
 *
 * $SYNTAX$
 * xBool       TopBarSetCurrent( TopBarMenu *topBar, int current );
 *
 * $ARGUMENTS$
 * `topBar`  - the top bar menu.
 * `current` - the one-based position of a selectable item, or `0` to clear the selection.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL or a nonzero position is outside the item list or refers to a disabled item or a separator.
 *
 * $DESCRIPTION$
 * This setter performs the same operation as `TopBarSelect()`. Call `TopBarDisplay()` to draw the new selection.
 *
 * $SEEALSO$
 * TopBarGetCurrent, TopBarSelect, TopBarDisplay
 *
 * $DOCEND$
 */
