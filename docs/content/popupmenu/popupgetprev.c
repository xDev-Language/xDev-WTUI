/*
 * $DOC$
 * $NAME$
 * PopUpGetPrev
 *
 * $ONELINER$
 * Find the previous selectable item before the current item
 *
 * $SYNTAX$
 * int         PopUpGetPrev( const PopUpMenu *popUp );
 *
 * $ARGUMENTS$
 * `popUp` - the pop-up menu.
 *
 * $RETURNS$
 * The one-based position of the previous selectable item before the current item, or 0 if there is none or the object is NULL.
 *
 * $DESCRIPTION$
 * The search skips disabled items and separators. Call `PopUpSelect()` to make the returned position current. With a current position of `0`, the result is `0`. The search ends at the first item.
 *
 * $SEEALSO$
 * PopUpGetLast, PopUpGetNext, PopUpGetCurrent, PopUpSelect
 *
 * $DOCEND$
 */
