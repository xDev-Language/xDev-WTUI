/*
 * $DOC$
 * $NAME$
 * TopBarSelect
 *
 * $ONELINER$
 * Select an item on the menu bar or clear the selection
 *
 * $SYNTAX$
 * xBool       TopBarSelect( TopBarMenu *topBar, int position );
 *
 * $ARGUMENTS$
 * `topBar`   - the top bar menu.
 * `position` - the one-based position of a selectable item, or `0` to clear the selection.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL or a nonzero position is outside the item list or refers to a disabled item or a separator.
 *
 * $DESCRIPTION$
 * The call updates the position returned by `TopBarGetCurrent()`. Call `TopBarDisplay()` to draw the selection.
 *
 * $SEEALSO$
 * TopBarGetCurrent, TopBarSetCurrent, TopBarGetFirst, TopBarGetNext, TopBarHitTest, TopBarDisplay
 *
 * $DOCEND$
 */
