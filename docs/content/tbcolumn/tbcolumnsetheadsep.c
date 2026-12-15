/*
 * $DOC$
 * $NAME$
 * TBColumnSetHeadSep
 *
 * $ONELINER$
 * Set the heading separator
 *
 * $SYNTAX$
 * xBool TBColumnSetHeadSep( TBColumn *column, const char *headSep );
 *
 * $ARGUMENTS$
 * `column`  - the column.
 * `headSep` - the heading separator, or `NULL` to inherit it from the browse.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * Pass NULL to inherit it from the browse.
 *
 * $SEEALSO$
 * TBColumnGetHeadSep
 *
 * $DOCEND$
 */
