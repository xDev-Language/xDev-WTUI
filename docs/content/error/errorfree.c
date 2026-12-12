/*
 * $DOC$
 * $NAME$
 * ErrorFree
 *
 * $ONELINER$
 * Release an Error object, its texts and its args
 *
 * $SYNTAX$
 * void        ErrorFree( Error *error );
 *
 * $ARGUMENTS$
 * `error` - the Error object to release, or `NULL` to do nothing.
 *
 * $DESCRIPTION$
 * The array of args is released only when nothing else refers to it. The application remains responsible for the data pointed to by the cargo.
 *
 * $SEEALSO$
 * ErrorNew, ErrorSetArgs, ErrorGetCargo
 *
 * $DOCEND$
 */
