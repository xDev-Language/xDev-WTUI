/*
 * $DOC$
 * $NAME$
 * ErrorSetTries
 *
 * $ONELINER$
 * Set how many times the operation was tried
 *
 * $SYNTAX$
 * xBool       ErrorSetTries( Error *error, int tries );
 *
 * $ARGUMENTS$
 * `error` - the Error object to change.
 * `tries` - the number of attempts, 0 or more, or `NIL` for 0.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL or tries is negative; the value then stays unchanged.
 *
 * $SEEALSO$
 * ErrorGetTries, ErrorSetCanRetry
 *
 * $DOCEND$
 */
