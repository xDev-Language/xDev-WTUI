/*
 * $DOC$
 * $NAME$
 * TBrowseDelColumn
 *
 * $ONELINER$
 * Remove and return the column at a one-based position
 *
 * $SYNTAX$
 * TBColumn *TBrowseDelColumn( TBrowse *browse, int position );
 *
 * $ARGUMENTS$
 * `browse`   - the browse.
 * `position` - the one-based position of the column to remove.
 *
 * $DESCRIPTION$
 * The caller owns the returned column and can release it with TBColumnFree().
 *
 * $SEEALSO$
 * TBrowseGetColumn, TBrowseSetColumn, TBColumnFree
 *
 * $DOCEND$
 */
