/*
 * $DOC$
 * $NAME$
 * TopBarGetFirst
 *
 * $ONELINER$
 * Find the first selectable item
 *
 * $SYNTAX$
 * int         TopBarGetFirst( const TopBarMenu *topBar );
 *
 * $ARGUMENTS$
 * `topBar` - the top bar menu.
 *
 * $RETURNS$
 * The one-based position of the first selectable item, or 0 if there is none or the object is NULL.
 *
 * $DESCRIPTION$
 * The search skips disabled items and separators. Call `TopBarSelect()` to make the returned position current.
 *
 * $SEEALSO$
 * TopBarGetLast, TopBarGetNext, TopBarSelect
 *
 * $DOCEND$
 */
