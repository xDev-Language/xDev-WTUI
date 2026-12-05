/*
 * $DOC$
 * $NAME$
 * ListBoxGetCaption
 *
 * $ONELINER$
 * Return the caption of the list box
 *
 * $SYNTAX$
 * const char  *ListBoxGetCaption( const ListBox *listBox );
 *
 * $ARGUMENTS$
 * `listBox` - the list box.
 *
 * $RETURNS$
 * The stored caption, or NULL if the object is NULL.
 *
 * $DESCRIPTION$
 * The text retains the `&` accelerator marker and may be empty. The pointer belongs to the list and stays valid until the caption is replaced or the list is freed.
 *
 * $SEEALSO$
 * ListBoxSetCaption, ListBoxGetCapRow, ListBoxGetCapCol
 *
 * $DOCEND$
 */
