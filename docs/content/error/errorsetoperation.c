/*
 * $DOC$
 * $NAME$
 * ErrorSetOperation
 *
 * $ONELINER$
 * Set the operation that failed
 *
 * $SYNTAX$
 * xBool       ErrorSetOperation( Error *error, const char *operation );
 *
 * $ARGUMENTS$
 * `error`     - the Error object to change.
 * `operation` - the text to copy, or `NULL` for an empty string.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $SEEALSO$
 * ErrorGetOperation
 *
 * $DOCEND$
 */
