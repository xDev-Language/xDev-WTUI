/*
 * $DOC$
 * $NAME$
 * ErrorGetTries
 *
 * $ONELINER$
 * Return how many times the operation was tried
 *
 * $SYNTAX$
 * int         ErrorGetTries( const Error *error );
 *
 * $ARGUMENTS$
 * `error` - the error object.
 *
 * $RETURNS$
 * The number of attempts, 0 when they are not counted, or 0 if the object is NULL.
 *
 * $DESCRIPTION$
 * When canRetry is T, tries can limit the number of retries.
 *
 * $SEEALSO$
 * ErrorSetTries, ErrorGetCanRetry
 *
 * $DOCEND$
 */
