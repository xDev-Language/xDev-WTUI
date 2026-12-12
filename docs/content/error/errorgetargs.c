/*
 * $DOC$
 * $NAME$
 * ErrorGetArgs
 *
 * $ONELINER$
 * Return the arguments of the operation that failed
 *
 * $SYNTAX$
 * const ITEM *ErrorGetArgs( const Error *error );
 *
 * $ARGUMENTS$
 * `error` - the error object.
 *
 * $RETURNS$
 * The array of arguments, or NULL when args is NIL or the object is NULL. The array belongs to the Error: do not release it.
 *
 * $DESCRIPTION$
 * In xBase, args holds the arguments of an operator or function when an argument error occurs; for other errors it is NIL.
 *
 * $SEEALSO$
 * ErrorSetArgs, ErrorGetOperation
 *
 * $DOCEND$
 */
