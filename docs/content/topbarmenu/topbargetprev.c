/*
 * $DOC$
 * $NAME$
 * TopBarGetPrev
 *
 * $ONELINER$
 * Find the previous selectable item before the current item
 *
 * $SYNTAX$
 * int         TopBarGetPrev( const TopBarMenu *topBar );
 *
 * $ARGUMENTS$
 * `topBar` - the top bar menu.
 *
 * $RETURNS$
 * The one-based position of the previous selectable item before the current item, or 0 if there is none or the object is NULL.
 *
 * $DESCRIPTION$
 * The search skips disabled items and separators. Call `TopBarSelect()` to make the returned position current. With a current position of `0`, the result is `0`. The search ends at the first item.
 *
 * $SEEALSO$
 * TopBarGetLast, TopBarGetNext, TopBarGetCurrent, TopBarSelect
 *
 * $DOCEND$
 */
