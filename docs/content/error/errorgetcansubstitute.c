/*
 * $DOC$
 * $NAME$
 * ErrorGetCanSubstitute
 *
 * $ONELINER$
 * Return whether a new result can replace the result of the operation
 *
 * $SYNTAX$
 * xBool       ErrorGetCanSubstitute( const Error *error );
 *
 * $ARGUMENTS$
 * `error` - the error object.
 *
 * $RETURNS$
 * T when a substitution is possible; F otherwise or if the object is NULL.
 *
 * $DESCRIPTION$
 * In xBase, argument errors and other simple errors let the error block return a new result for the failed operation.
 *
 * $SEEALSO$
 * ErrorSetCanSubstitute, ErrorGetCanDefault, ErrorGetCanRetry
 *
 * $DOCEND$
 */
