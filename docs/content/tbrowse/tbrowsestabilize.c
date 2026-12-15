/*
 * $DOC$
 * $NAME$
 * TBrowseStabilize
 *
 * $ONELINER$
 * Carry out pending movement and draw at most one data row in this step
 *
 * $SYNTAX$
 * xBool TBrowseStabilize( TBrowse *browse );
 *
 * $ARGUMENTS$
 * `browse` - the browse.
 *
 * $RETURNS$
 * T when the display is stable. F while more work is pending or when browse is NULL.
 *
 * $DESCRIPTION$
 * Call between input checks to keep the application responsive while rows are drawn. Use TBrowseForceStable() to finish all pending work in one call.
 *
 * $SEEALSO$
 * TBrowseForceStable, TBrowseGetStable, TBrowseApplyKey
 *
 * $DOCEND$
 */
