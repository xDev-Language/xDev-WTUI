/*
 * $DOC$
 * $NAME$
 * ErrorSetSeverity
 *
 * $ONELINER$
 * Set the severity of the error
 *
 * $SYNTAX$
 * xBool       ErrorSetSeverity( Error *error, int severity );
 *
 * $ARGUMENTS$
 * `error`    - the Error object to change.
 * `severity` - an `ES_...` constant of xdev-wtui-error.h, from `ES_WHOCARES` to `ES_CATASTROPHIC`.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL or severity is outside ES_WHOCARES to ES_CATASTROPHIC; the severity then stays unchanged.
 *
 * $SEEALSO$
 * ErrorGetSeverity
 *
 * $DOCEND$
 */
