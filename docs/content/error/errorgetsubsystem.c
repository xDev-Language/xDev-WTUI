/*
 * $DOC$
 * $NAME$
 * ErrorGetSubSystem
 *
 * $ONELINER$
 * Return the name of the subsystem of the error
 *
 * $SYNTAX$
 * const char *ErrorGetSubSystem( const Error *error );
 *
 * $ARGUMENTS$
 * `error` - the error object.
 *
 * $RETURNS$
 * The name of the subsystem, "" when there is none, or NULL if the object is NULL.
 *
 * $DESCRIPTION$
 * In xBase, the basic operators and functions use the name "BASE".
 *
 * $SEEALSO$
 * ErrorSetSubSystem, ErrorGetSubCode
 *
 * $DOCEND$
 */
