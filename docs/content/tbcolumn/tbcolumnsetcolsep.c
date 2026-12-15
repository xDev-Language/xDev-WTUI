/*
 * $DOC$
 * $NAME$
 * TBColumnSetColSep
 *
 * $ONELINER$
 * Set the column separator
 *
 * $SYNTAX$
 * xBool TBColumnSetColSep( TBColumn *column, const char *colSep );
 *
 * $ARGUMENTS$
 * `column` - the column.
 * `colSep` - the column separator, or `NULL` to inherit it from the browse.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * Pass NULL to inherit it from the browse.
 *
 * $SEEALSO$
 * TBColumnGetColSep
 *
 * $DOCEND$
 */
