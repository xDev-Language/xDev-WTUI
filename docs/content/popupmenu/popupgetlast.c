/*
 * $DOC$
 * $NAME$
 * PopUpGetLast
 *
 * $ONELINER$
 * Find the last selectable item
 *
 * $SYNTAX$
 * int         PopUpGetLast( const PopUpMenu *popUp );
 *
 * $ARGUMENTS$
 * `popUp` - the pop-up menu.
 *
 * $RETURNS$
 * The one-based position of the last selectable item, or 0 if there is none or the object is NULL.
 *
 * $DESCRIPTION$
 * The search skips disabled items and separators. Call `PopUpSelect()` to make the returned position current.
 *
 * $SEEALSO$
 * PopUpGetFirst, PopUpGetPrev, PopUpSelect
 *
 * $DOCEND$
 */
