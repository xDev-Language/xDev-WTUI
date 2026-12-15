/*
 * $DOC$
 * $NAME$
 * TBrowseSetHitBottom
 *
 * $ONELINER$
 * Set whether navigation reached the end of the data
 *
 * $SYNTAX$
 * xBool TBrowseSetHitBottom( TBrowse *browse, xBool hitBottom );
 *
 * $ARGUMENTS$
 * `browse`    - the browse.
 * `hitBottom` - `T` or `F`.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * Assignable as in xBase. Every cursor move resets it, and the stabilization sets it again when the skip block cannot move forward as far as requested.
 *
 * $SEEALSO$
 * TBrowseGetHitBottom, TBrowseSetHitTop
 *
 * $DOCEND$
 */
