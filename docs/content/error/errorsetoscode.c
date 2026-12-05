/*
 * $DOC$
 * $NAME$
 * ErrorSetOsCode
 *
 * $ONELINER$
 * Set the error code of the operating system
 *
 * $SYNTAX$
 * xBool       ErrorSetOsCode( Error *error, int osCode );
 *
 * $ARGUMENTS$
 * `error`  - the Error object to change.
 * `osCode` - the code of the operating system, 0 for none, or `NIL` for 0.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $SEEALSO$
 * ErrorGetOsCode
 *
 * $DOCEND$
 */
