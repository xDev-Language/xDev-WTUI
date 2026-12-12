/*
 * $DOC$
 * $NAME$
 * TBrowseSetColumn
 *
 * $ONELINER$
 * Replace the column at a one-based position and return the old column to the caller
 *
 * $SYNTAX$
 * TBColumn *TBrowseSetColumn( TBrowse *browse, int position, TBColumn *column );
 *
 * $ARGUMENTS$
 * `browse`   - the browse.
 * `position` - the one-based position of the column to replace.
 * `column`   - the replacement column.
 *
 * $DESCRIPTION$
 * A NULL result leaves ownership of the supplied column with the caller.
 *
 * $SEEALSO$
 * TBrowseGetColumn, TBrowseDelColumn, TBColumnFree
 *
 * $DOCEND$
 */
