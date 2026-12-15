/*
 * $DOC$
 * $NAME$
 * GetUndo
 *
 * $ONELINER$
 * Put the original value back into the variable
 *
 * $SYNTAX$
 * xBool GetUndo( Get *get );
 *
 * $ARGUMENTS$
 * `get` - the Get object.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL or does not have input focus.
 *
 * $DESCRIPTION$
 * The editing buffer is made again and changed becomes F. GetApplyKey() calls it for Ctrl+U and Esc.
 *
 * $SEEALSO$
 * GetGetOriginalC, GetReset
 *
 * $DOCEND$
 */
