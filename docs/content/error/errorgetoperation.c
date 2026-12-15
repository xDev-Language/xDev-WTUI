/*
 * $DOC$
 * $NAME$
 * ErrorGetOperation
 *
 * $ONELINER$
 * Return the operation that failed
 *
 * $SYNTAX$
 * const char *ErrorGetOperation( const Error *error );
 *
 * $ARGUMENTS$
 * `error` - the error object.
 *
 * $RETURNS$
 * The name of the operator, function or variable, "" when the subsystem gives none, or NULL if the object is NULL.
 *
 * $SEEALSO$
 * ErrorSetOperation, ErrorGetArgs, ErrorGetDescription
 *
 * $DOCEND$
 */
