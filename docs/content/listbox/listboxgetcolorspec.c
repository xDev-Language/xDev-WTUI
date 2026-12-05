/*
 * $DOC$
 * $NAME$
 * ListBoxGetColorSpec
 *
 * $ONELINER$
 * Return the color specification of the list box
 *
 * $SYNTAX$
 * const char  *ListBoxGetColorSpec( const ListBox *listBox );
 *
 * $ARGUMENTS$
 * `listBox` - the list box.
 *
 * $RETURNS$
 * The stored color specification, or NULL if the object is NULL.
 *
 * $DESCRIPTION$
 * The pointer belongs to the list and stays valid until the color specification is replaced or the list is freed.
 *
 * $SEEALSO$
 * ListBoxSetColorSpec, ListBoxGetDropDown
 *
 * $DOCEND$
 */
