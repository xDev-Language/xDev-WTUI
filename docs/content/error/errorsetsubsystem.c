/*
 * $DOC$
 * $NAME$
 * ErrorSetSubSystem
 *
 * $ONELINER$
 * Set the name of the subsystem of the error
 *
 * $SYNTAX$
 * xBool       ErrorSetSubSystem( Error *error, const char *subSystem );
 *
 * $ARGUMENTS$
 * `error`     - the Error object to change.
 * `subSystem` - the text to copy, or `NULL` for an empty string.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $SEEALSO$
 * ErrorGetSubSystem, ErrorSetSubCode
 *
 * $DOCEND$
 */
