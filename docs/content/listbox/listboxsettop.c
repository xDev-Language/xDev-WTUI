/*
 * $DOC$
 * $NAME$
 * ListBoxSetTop
 *
 * $ONELINER$
 * Set the top screen row of the list box
 *
 * $SYNTAX$
 * xBool        ListBoxSetTop( ListBox *listBox, int top );
 *
 * $ARGUMENTS$
 * `listBox` - the list box.
 * `top`     - the top screen row of the list box.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * This coordinate sets one edge of the list rectangle. The caption and attached scroll bar use their own coordinates. Call `ListBoxDisplay()` to draw the updated list.
 *
 * $SEEALSO$
 * ListBoxGetTop, ListBoxSetBottom
 *
 * $DOCEND$
 */
