/*
 * $DOC$
 * $NAME$
 * ListBoxSetCapRow
 *
 * $ONELINER$
 * Set the screen row of the caption
 *
 * $SYNTAX$
 * xBool        ListBoxSetCapRow( ListBox *listBox, int capRow );
 *
 * $ARGUMENTS$
 * `listBox` - the list box.
 * `capRow`  - the screen row of the caption.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * The caption uses its own screen coordinates. Call `ListBoxDisplay()` to draw it at the updated position.
 *
 * $SEEALSO$
 * ListBoxGetCapRow, ListBoxSetCapCol
 *
 * $DOCEND$
 */
