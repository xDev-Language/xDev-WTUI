/*
 * $DOC$
 * $NAME$
 * GetGetTypeOut
 *
 * $ONELINER$
 * Return T when the last move tried to leave the field
 *
 * $SYNTAX$
 * xBool GetGetTypeOut( const Get *get );
 *
 * $ARGUMENTS$
 * `get` - the Get object.
 *
 * $RETURNS$
 * T or F; F if the object is NULL.
 *
 * $DESCRIPTION$
 * typeOut is also T when the field has no editable position. GetApplyKey() moves to the next Get when typing reaches the end of the field, unless Set( _SET_CONFIRM ) is on.
 *
 * $SEEALSO$
 * GetLeft, GetRight, GetApplyKey
 *
 * $DOCEND$
 */
