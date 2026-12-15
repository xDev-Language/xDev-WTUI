/*
 * $DOC$
 * $NAME$
 * ErrorSetCargo
 *
 * $ONELINER$
 * Store an application data pointer on the Error
 *
 * $SYNTAX$
 * xBool       ErrorSetCargo( Error *error, void *cargo );
 *
 * $ARGUMENTS$
 * `error` - the Error object to change.
 * `cargo` - the application data pointer, or `NULL` to clear it.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * The error system does not use the cargo. The application manages the lifetime of the data.
 *
 * $SEEALSO$
 * ErrorGetCargo
 *
 * $DOCEND$
 */
