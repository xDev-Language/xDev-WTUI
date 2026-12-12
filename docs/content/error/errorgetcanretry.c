/*
 * $DOC$
 * $NAME$
 * ErrorGetCanRetry
 *
 * $ONELINER$
 * Return whether the operation can be tried again
 *
 * $SYNTAX$
 * xBool       ErrorGetCanRetry( const Error *error );
 *
 * $ARGUMENTS$
 * `error` - the error object.
 *
 * $RETURNS$
 * T when a retry is possible; F otherwise or if the object is NULL.
 *
 * $DESCRIPTION$
 * In xBase, the error block asks for a retry by returning T; tries tells how many times the operation was attempted.
 *
 * $SEEALSO$
 * ErrorSetCanRetry, ErrorGetTries, ErrorGetCanDefault
 *
 * $DOCEND$
 */
