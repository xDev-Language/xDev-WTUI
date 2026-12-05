/*
 * $DOC$
 * $NAME$
 * TopBarGetLast
 *
 * $ONELINER$
 * Find the last selectable item
 *
 * $SYNTAX$
 * int         TopBarGetLast( const TopBarMenu *topBar );
 *
 * $ARGUMENTS$
 * `topBar` - the top bar menu.
 *
 * $RETURNS$
 * The one-based position of the last selectable item, or 0 if there is none or the object is NULL.
 *
 * $DESCRIPTION$
 * The search skips disabled items and separators. Call `TopBarSelect()` to make the returned position current.
 *
 * $SEEALSO$
 * TopBarGetFirst, TopBarGetPrev, TopBarSelect
 *
 * $DOCEND$
 */
