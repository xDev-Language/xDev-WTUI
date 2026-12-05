/*
 * $DOC$
 * $NAME$
 * ListBoxSetLeft
 *
 * $ONELINER$
 * Set the left screen column of the list box
 *
 * $SYNTAX$
 * xBool        ListBoxSetLeft( ListBox *listBox, int left );
 *
 * $ARGUMENTS$
 * `listBox` - the list box.
 * `left`    - the left screen column of the list box.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * This coordinate sets one edge of the list rectangle. The caption and attached scroll bar use their own coordinates. Call `ListBoxDisplay()` to draw the updated list.
 *
 * $SEEALSO$
 * ListBoxGetLeft, ListBoxSetRight
 *
 * $DOCEND$
 */
