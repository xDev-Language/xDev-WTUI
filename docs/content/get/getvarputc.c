/*
 * $DOC$
 * $NAME$
 * GetVarPutC
 *
 * $ONELINER$
 * Set the text variable of the Get
 *
 * $SYNTAX$
 * xBool GetVarPutC( Get *get, const char *value );
 *
 * $ARGUMENTS$
 * `get`   - the Get object.
 * `value` - the new text value for the variable.
 *
 * $RETURNS$
 * T on success, or F if the object or value is NULL or the Get has another type.
 *
 * $DESCRIPTION$
 * The text is cut to the size of the buffer of the variable on a whole UTF-8 character. The editing buffer does not change: call GetUpdateBuffer().
 *
 * $SEEALSO$
 * GetVarGetC, GetUpdateBuffer
 *
 * $DOCEND$
 */
