/*
 * $DOC$
 * $NAME$
 * GetSetFocus
 *
 * $ONELINER$
 * Give input focus to a Get
 *
 * $SYNTAX$
 * xBool GetSetFocus( Get *get );
 *
 * $ARGUMENTS$
 * `get` - the Get object.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * Keep the original value, make the editing buffer from the variable and the picture, put the cursor on the first editable position and draw the Get in the enhanced color. Nothing happens when the Get has input focus already.
 *
 * $SEEALSO$
 * GetKillFocus, GetGetBuffer, GetGetOriginalC
 *
 * $DOCEND$
 */
