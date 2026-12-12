/*
 * $DOC$
 * $NAME$
 * ListBoxGetTypeOut
 *
 * $ONELINER$
 * Return T when the list box is empty
 *
 * $SYNTAX$
 * xBool        ListBoxGetTypeOut( const ListBox *listBox );
 *
 * $ARGUMENTS$
 * `listBox` - the list box.
 *
 * $RETURNS$
 * T if the list box contains no items, or F if it contains items or the object is NULL.
 *
 * $DESCRIPTION$
 * The C API derives the flag from the item count. A nonempty list with a selection position of `0` returns `F`.
 *
 * $SEEALSO$
 * ListBoxGetItemCount, ListBoxGetBuffer
 *
 * $DOCEND$
 */
