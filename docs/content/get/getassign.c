/*
 * $DOC$
 * $NAME$
 * GetAssign
 *
 * $ONELINER$
 * Store the editing buffer in the variable of the Get
 *
 * $SYNTAX$
 * xBool GetAssign( Get *get );
 *
 * $ARGUMENTS$
 * `get` - the Get object.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL or does not have input focus.
 *
 * $DESCRIPTION$
 * Convert the editing buffer to the type of the Get and write it to the variable. For a text, the characters that the picture does not show keep their original value, and the text is cut to the size of its buffer on a whole UTF-8 character. GetPostValidate() calls GetAssign() when the buffer has changed.
 *
 * $SEEALSO$
 * GetUnTransformC, GetVarPutC, GetUpdateBuffer, GetGetChanged
 *
 * $DOCEND$
 */
