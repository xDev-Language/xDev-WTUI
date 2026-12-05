/*
 * $DOC$
 * $NAME$
 * GetSetBuffer
 *
 * $ONELINER$
 * Replace the editing buffer
 *
 * $SYNTAX$
 * xBool GetSetBuffer( Get *get, const char *buffer );
 *
 * $ARGUMENTS$
 * `get`    - the Get object.
 * `buffer` - the new buffer text. The text is cut or padded to the field length.
 *
 * $RETURNS$
 * T on success; F if the object or buffer is NULL, or the Get does not have input focus.
 *
 * $DESCRIPTION$
 * The text is cut or filled with spaces to the length of the field. The variable does not change until GetAssign(), and the Get is drawn by GetDisplay().
 *
 * $SEEALSO$
 * GetGetBuffer, GetAssign
 *
 * $DOCEND$
 */
