/*
 * $DOC$
 * $NAME$
 * ErrorGetDescription
 *
 * $ONELINER$
 * Return the description of the error
 *
 * $SYNTAX$
 * const char *ErrorGetDescription( const Error *error );
 *
 * $ARGUMENTS$
 * `error` - the error object.
 *
 * $RETURNS$
 * The description, "" when the subsystem gives none, or NULL if the object is NULL.
 *
 * $SEEALSO$
 * ErrorSetDescription, ErrorGetOperation, ErrorGetGenCode
 *
 * $DOCEND$
 */
