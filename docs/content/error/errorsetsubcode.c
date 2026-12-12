/*
 * $DOC$
 * $NAME$
 * ErrorSetSubCode
 *
 * $ONELINER$
 * Set the error code of the subsystem
 *
 * $SYNTAX$
 * xBool       ErrorSetSubCode( Error *error, int subCode );
 *
 * $ARGUMENTS$
 * `error`   - the Error object to change.
 * `subCode` - the code of the subsystem, 0 for none, or `NIL` for 0.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $SEEALSO$
 * ErrorGetSubCode, ErrorSetSubSystem
 *
 * $DOCEND$
 */
