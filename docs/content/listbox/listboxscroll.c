/*
 * $DOC$
 * $NAME$
 * ListBoxScroll
 *
 * $ONELINER$
 * Move the list viewport by a row, a page or a thumb drag
 *
 * $SYNTAX$
 * xBool        ListBoxScroll( ListBox *listBox, int method );
 *
 * $ARGUMENTS$
 * `listBox` - the list box.
 * `method`  - a scroll bar hit code, as returned by `ScrollBarHitTest()` or by `ListBoxHitTest()` on the attached bar.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * `HTSCROLLUNITDEC` moves one item toward the beginning and `HTSCROLLUNITINC` moves one item toward the end. `HTSCROLLBLOCKDEC` and `HTSCROLLBLOCKINC` move by the number of visible item rows in the corresponding direction. These movements are bounded by the list.
 *
 * With a vertical scroll bar attached, `HTSCROLLTHUMBDRAG` follows mouse movement until the left button is released. Use it when the press hits the thumb. Unrecognized method values return `T` without scrolling.
 *
 * Scrolling changes the first visible item and redraws when it moves. The selected position is independent of the viewport.
 *
 * $SEEALSO$
 * ListBoxHitTest, ListBoxSetTopItem, ListBoxGetBuffer, ListBoxSetVScroll, ScrollBarHitTest
 *
 * $DOCEND$
 */
