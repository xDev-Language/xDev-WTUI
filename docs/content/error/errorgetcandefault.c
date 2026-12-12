/*
 * $DOC$
 * $NAME$
 * ErrorGetCanDefault
 *
 * $ONELINER$
 * Return whether the subsystem can recover by default
 *
 * $SYNTAX$
 * xBool       ErrorGetCanDefault( const Error *error );
 *
 * $ARGUMENTS$
 * `error` - the error object.
 *
 * $RETURNS$
 * T when default recovery is available; F otherwise or if the object is NULL.
 *
 * $DESCRIPTION$
 * In xBase, the error block asks for the default recovery by returning F.
 *
 * $SEEALSO$
 * ErrorSetCanDefault, ErrorGetCanRetry, ErrorGetCanSubstitute
 *
 * $DOCEND$
 */
