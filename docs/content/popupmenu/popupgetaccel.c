/*
 * $DOC$
 * $NAME$
 * PopUpGetAccel
 *
 * $ONELINER$
 * Find the first item whose accelerator matches a key
 *
 * $SYNTAX$
 * int         PopUpGetAccel( const PopUpMenu *popUp, int key );
 *
 * $ARGUMENTS$
 * `popUp` - the pop-up menu.
 * `key`   - the character key code. Use `KEY_UNICODE()` to supply a Unicode code point as a key code.
 *
 * $RETURNS$
 * The one-based position of the first matching item, or 0 if there is no match or the object is NULL.
 *
 * $DESCRIPTION$
 * The accelerator is the character after the first `&` in the caption. Matching ignores case and includes disabled items. Use `PopUpSelect()` to attempt selection.
 *
 * $SEEALSO$
 * PopUpGetShortct, PopUpSelect, MenuItemGetCaption
 *
 * $DOCEND$
 */
