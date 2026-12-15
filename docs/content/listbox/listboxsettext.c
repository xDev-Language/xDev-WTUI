/*
 * $DOC$
 * $NAME$
 * ListBoxSetText
 *
 * $ONELINER$
 * Replace the display text of a list item
 *
 * $SYNTAX$
 * xBool        ListBoxSetText( ListBox *listBox, int position, const char *text );
 *
 * $ARGUMENTS$
 * `listBox`  - the list box.
 * `position` - the one-based position of an existing item.
 * `text`     - the UTF-8 item text to copy. `NULL` is invalid. An empty string is allowed.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL, text is NULL or position is outside the item list.
 *
 * $DESCRIPTION$
 * The list copies the supplied text before releasing its previous copy. Call `ListBoxDisplay()` to draw the replacement text.
 *
 * $SEEALSO$
 * ListBoxGetText, ListBoxSetItem, ListBoxSetData, ListBoxDisplay
 *
 * $DOCEND$
 */
