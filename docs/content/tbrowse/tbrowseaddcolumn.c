/*
 * $DOC$
 * $NAME$
 * TBrowseAddColumn
 *
 * $ONELINER$
 * Append a column
 *
 * $SYNTAX$
 * xBool TBrowseAddColumn( TBrowse *browse, TBColumn *column );
 *
 * $ARGUMENTS$
 * `browse` - the browse.
 * `column` - the column to append. The browse takes ownership on success.
 *
 * $RETURNS$
 * T on success, or F if the browse or column is NULL.
 *
 * $DESCRIPTION$
 * The browse takes ownership on success.
 *
 * $SEEALSO$
 * TBrowseInsColumn, TBrowseDelColumn, TBColumnFree
 *
 * $DOCEND$
 */
