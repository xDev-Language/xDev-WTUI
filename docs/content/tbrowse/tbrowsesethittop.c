/*
 * $DOC$
 * $NAME$
 * TBrowseSetHitTop
 *
 * $ONELINER$
 * Set whether navigation reached the start of the data
 *
 * $SYNTAX$
 * xBool TBrowseSetHitTop( TBrowse *browse, xBool hitTop );
 *
 * $ARGUMENTS$
 * `browse` - the browse.
 * `hitTop` - `T` or `F`.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * Assignable as in xBase. Every cursor move resets it, and the stabilization sets it again when the skip block cannot move backward as far as requested.
 *
 * $SEEALSO$
 * TBrowseGetHitTop, TBrowseSetHitBottom
 *
 * $DOCEND$
 */
