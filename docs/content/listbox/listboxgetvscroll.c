/*
 * $DOC$
 * $NAME$
 * ListBoxGetVScroll
 *
 * $ONELINER$
 * Return the vertical scroll bar attached to the list box
 *
 * $SYNTAX$
 * ScrollBar   *ListBoxGetVScroll( const ListBox *listBox );
 *
 * $ARGUMENTS$
 * `listBox` - the list box.
 *
 * $RETURNS$
 * The attached ScrollBar, or NULL if no bar is attached or the object is NULL.
 *
 * $DESCRIPTION$
 * The list retains ownership of the returned bar. Use `ListBoxSetVScroll()` to replace or remove it.
 *
 * $SEEALSO$
 * ListBoxSetVScroll, ListBoxGetTopItem, ScrollBarGetOrient
 *
 * $DOCEND$
 */
