/*
 * $DOC$
 * $NAME$
 * PopUpHitTest
 *
 * $ONELINER$
 * Identify the part of an open pop-up menu at a screen position
 *
 * $SYNTAX$
 * int         PopUpHitTest( const PopUpMenu *popUp, int row, int col );
 *
 * $ARGUMENTS$
 * `popUp` - the pop-up menu.
 * `row`   - the screen row to test.
 * `col`   - the screen column to test.
 *
 * $RETURNS$
 * The one-based item position, HTSEPARATOR on a separator, a frame constant on an edge or corner, or HTNOWHERE outside the menu, on a closed menu or if the object is NULL.
 *
 * $DESCRIPTION$
 * The frame results are `HTTOPLEFT`, `HTTOP`, `HTTOPRIGHT`, `HTRIGHT`, `HTBOTTOMRIGHT`, `HTBOTTOM`, `HTBOTTOMLEFT` and `HTLEFT`. A disabled item still produces its position. Use `PopUpSelect()` to check whether that position can be selected.
 *
 * $SEEALSO$
 * PopUpSelect, PopUpIsOpen, PopUpGetItem
 *
 * $DOCEND$
 */
