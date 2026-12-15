/*
 * $DOC$
 * $NAME$
 * TBColumnSetBlockL
 *
 * $ONELINER$
 * Set the callback and make the column logical type
 *
 * $SYNTAX$
 * xBool TBColumnSetBlockL( TBColumn *column, TBColumnBlockL block );
 *
 * $ARGUMENTS$
 * `column` - the column.
 * `block`  - the callback that returns the logical value for the current row.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $SEEALSO$
 * TBColumnGetBlockL
 *
 * $DOCEND$
 */
