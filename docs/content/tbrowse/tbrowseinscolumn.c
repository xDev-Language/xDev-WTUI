/*
 * $DOC$
 * $NAME$
 * TBrowseInsColumn
 *
 * $ONELINER$
 * Insert a column at a one-based position from 1 through the current count plus one
 *
 * $SYNTAX$
 * TBColumn *TBrowseInsColumn( TBrowse *browse, int position, TBColumn *column );
 *
 * $ARGUMENTS$
 * `browse`   - the browse.
 * `position` - the one-based insertion position, from 1 through the current column count plus one.
 * `column`   - the column to insert. The browse takes ownership on success.
 *
 * $RETURNS$
 * The inserted column, as in xBase. NULL for a NULL browse, a NULL column, or an invalid position. After a failure, the caller still owns the column.
 *
 * $DESCRIPTION$
 * The browse takes ownership on success.
 *
 * $SEEALSO$
 * TBrowseAddColumn, TBrowseSetColumn
 *
 * $DOCEND$
 */
