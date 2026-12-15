/*
 * $DOC$
 * $NAME$
 * ListBoxSetRight
 *
 * $ONELINER$
 * Set the right screen column of the list box
 *
 * $SYNTAX$
 * xBool        ListBoxSetRight( ListBox *listBox, int right );
 *
 * $ARGUMENTS$
 * `listBox` - the list box.
 * `right`   - the right screen column of the list box.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * This coordinate sets one edge of the list rectangle. The caption and attached scroll bar use their own coordinates. Call `ListBoxDisplay()` to draw the updated list.
 *
 * $SEEALSO$
 * ListBoxGetRight, ListBoxSetLeft
 *
 * $DOCEND$
 */
