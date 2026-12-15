/*
 * $DOC$
 * $NAME$
 * ListBoxSetBottom
 *
 * $ONELINER$
 * Set the bottom screen row of the list box
 *
 * $SYNTAX$
 * xBool        ListBoxSetBottom( ListBox *listBox, int bottom );
 *
 * $ARGUMENTS$
 * `listBox` - the list box.
 * `bottom`  - the bottom screen row of the list box.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * This coordinate sets one edge of the list rectangle. The caption and attached scroll bar use their own coordinates. Call `ListBoxDisplay()` to draw the updated list.
 *
 * $SEEALSO$
 * ListBoxGetBottom, ListBoxSetTop
 *
 * $DOCEND$
 */
