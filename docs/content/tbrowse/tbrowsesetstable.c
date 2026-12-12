/*
 * $DOC$
 * $NAME$
 * TBrowseSetStable
 *
 * $ONELINER$
 * Set whether the browse has finished updating its display
 *
 * $SYNTAX$
 * xBool TBrowseSetStable( TBrowse *browse, xBool stable );
 *
 * $ARGUMENTS$
 * `browse` - the browse.
 * `stable` - `T` or `F`.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * Assignable as in xBase. `F` makes the next stabilization draw the current cell again. The cursor moves set it to `F` and a finished stabilization sets it to `T`.
 *
 * $SEEALSO$
 * TBrowseGetStable, TBrowseStabilize
 *
 * $DOCEND$
 */
