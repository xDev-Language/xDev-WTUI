/*
 * $DOC$
 * $NAME$
 * TBColumnSetPostBlock
 *
 * $ONELINER$
 * Store a validation callback or pass NULL to clear it
 *
 * $SYNTAX$
 * xBool TBColumnSetPostBlock( TBColumn *column, GetBlock block );
 *
 * $ARGUMENTS$
 * `column` - the column.
 * `block`  - the validation callback, or `NULL` to clear it.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * Application code can retrieve and call it.
 *
 * $SEEALSO$
 * TBColumnGetPostBlock
 *
 * $DOCEND$
 */
