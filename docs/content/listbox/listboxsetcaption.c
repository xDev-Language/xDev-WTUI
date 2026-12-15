/*
 * $DOC$
 * $NAME$
 * ListBoxSetCaption
 *
 * $ONELINER$
 * Set the caption of the list box
 *
 * $SYNTAX$
 * xBool        ListBoxSetCaption( ListBox *listBox, const char *caption );
 *
 * $ARGUMENTS$
 * `listBox` - the list box.
 * `caption` - the UTF-8 text to copy, or `NULL` for an empty string. `&` marks the following character as the accelerator.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * The list copies the text and keeps its caption coordinates. Call `ListBoxDisplay()` to draw the new text.
 *
 * $SEEALSO$
 * ListBoxGetCaption, ListBoxSetCapCol, ListBoxSetCapRow
 *
 * $DOCEND$
 */
