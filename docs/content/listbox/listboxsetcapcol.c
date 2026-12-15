/*
 * $DOC$
 * $NAME$
 * ListBoxSetCapCol
 *
 * $ONELINER$
 * Set the screen column of the caption
 *
 * $SYNTAX$
 * xBool        ListBoxSetCapCol( ListBox *listBox, int capCol );
 *
 * $ARGUMENTS$
 * `listBox` - the list box.
 * `capCol`  - the screen column of the caption.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * The caption uses its own screen coordinates. Call `ListBoxDisplay()` to draw it at the updated position.
 *
 * $SEEALSO$
 * ListBoxGetCapCol, ListBoxSetCapRow
 *
 * $DOCEND$
 */
