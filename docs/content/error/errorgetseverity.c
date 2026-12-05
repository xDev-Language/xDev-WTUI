/*
 * $DOC$
 * $NAME$
 * ErrorGetSeverity
 *
 * $ONELINER$
 * Return the severity of the error
 *
 * $SYNTAX$
 * int         ErrorGetSeverity( const Error *error );
 *
 * $ARGUMENTS$
 * `error` - the error object.
 *
 * $RETURNS$
 * An `ES_...` constant of xdev-wtui-error.h, or 0 if the object is NULL.
 *
 * $DESCRIPTION$
 * `ES_WHOCARES` is not a failure, `ES_WARNING` lets further operations go on, `ES_ERROR` needs a correction first, and `ES_CATASTROPHIC` requires the program to end.
 *
 * $SEEALSO$
 * ErrorSetSeverity, ErrorNew
 *
 * $DOCEND$
 */
