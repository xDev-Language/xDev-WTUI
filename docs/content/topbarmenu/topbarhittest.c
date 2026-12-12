/*
 * $DOC$
 * $NAME$
 * TopBarHitTest
 *
 * $ONELINER$
 * Find the menu bar item at a screen position
 *
 * $SYNTAX$
 * int         TopBarHitTest( const TopBarMenu *topBar, int row, int col );
 *
 * $ARGUMENTS$
 * `topBar` - the top bar menu.
 * `row`    - the screen row to test.
 * `col`    - the screen column to test.
 *
 * $RETURNS$
 * The one-based position of the first matching item, or HTNOWHERE if the coordinates miss every item or the object is NULL.
 *
 * $DESCRIPTION$
 * The hit region includes the spaces around the caption. Disabled items can still be hit. If items overlap near the right edge, the result is the earliest matching item in menu order. The bar uses a single row, so results are limited to item positions and `HTNOWHERE`.
 *
 * $SEEALSO$
 * TopBarDisplay, TopBarGetItem, TopBarSelect, PopUpHitTest
 *
 * $DOCEND$
 */
