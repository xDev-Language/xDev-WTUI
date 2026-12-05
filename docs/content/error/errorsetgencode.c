/*
 * $DOC$
 * $NAME$
 * ErrorSetGenCode
 *
 * $ONELINER$
 * Set the generic error code
 *
 * $SYNTAX$
 * xBool       ErrorSetGenCode( Error *error, int genCode );
 *
 * $ARGUMENTS$
 * `error`   - the Error object to change.
 * `genCode` - an `EG_...` constant of xdev-wtui-error.h, 0 for none, or `NIL` for 0.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $SEEALSO$
 * ErrorGetGenCode, ErrorSetSubCode
 *
 * $DOCEND$
 */
