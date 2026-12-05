/*
 * $DOC$
 * $NAME$
 * PopUpGetFirst
 *
 * $ONELINER$
 * Find the first selectable item
 *
 * $SYNTAX$
 * int         PopUpGetFirst( const PopUpMenu *popUp );
 *
 * $ARGUMENTS$
 * `popUp` - the pop-up menu.
 *
 * $RETURNS$
 * The one-based position of the first selectable item, or 0 if there is none or the object is NULL.
 *
 * $DESCRIPTION$
 * The search skips disabled items and separators. Call `PopUpSelect()` to make the returned position current.
 *
 * $SEEALSO$
 * PopUpGetLast, PopUpGetNext, PopUpSelect
 *
 * $DOCEND$
 */
