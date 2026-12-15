/*
 * $DOC$
 * $NAME$
 * GetUpdateBuffer
 *
 * $ONELINER$
 * Make the editing buffer again after the variable was changed
 *
 * $SYNTAX$
 * xBool GetUpdateBuffer( Get *get );
 *
 * $ARGUMENTS$
 * `get` - the Get object.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL or does not have input focus.
 *
 * $DESCRIPTION$
 * The cursor stays. The Get is drawn again. Meaningful only while the Get has input focus.
 *
 * $SEEALSO$
 * GetReset, GetVarPutC
 *
 * $DOCEND$
 */
