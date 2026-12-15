/*
 * $DOC$
 * $NAME$
 * GetGetRejected
 *
 * $ONELINER$
 * Return T when the last typed character was refused
 *
 * $SYNTAX$
 * xBool GetGetRejected( const Get *get );
 *
 * $ARGUMENTS$
 * `get` - the Get object.
 *
 * $RETURNS$
 * T or F; F if the object is NULL.
 *
 * $DESCRIPTION$
 * GetInsert() and GetOverStrike() refuse a character that does not match the type, the picture or `@A`, or a text that would not fit in the buffer of the variable.
 *
 * $SEEALSO$
 * GetInsert, GetOverStrike
 *
 * $DOCEND$
 */
