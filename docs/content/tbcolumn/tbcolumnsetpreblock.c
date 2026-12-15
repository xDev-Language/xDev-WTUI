/*
 * $DOC$
 * $NAME$
 * TBColumnSetPreBlock
 *
 * $ONELINER$
 * Store an editing callback or pass NULL to clear it
 *
 * $SYNTAX$
 * xBool TBColumnSetPreBlock( TBColumn *column, GetBlock block );
 *
 * $ARGUMENTS$
 * `column` - the column.
 * `block`  - the editing callback, or `NULL` to clear it.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * Application code can retrieve and call it.
 *
 * $SEEALSO$
 * TBColumnGetPreBlock
 *
 * $DOCEND$
 */
