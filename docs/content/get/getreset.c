/*
 * $DOC$
 * $NAME$
 * GetReset
 *
 * $ONELINER$
 * Make the editing buffer again from the variable
 *
 * $SYNTAX$
 * xBool GetReset( Get *get );
 *
 * $ARGUMENTS$
 * `get` - the Get object.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL or does not have input focus.
 *
 * $DESCRIPTION$
 * The cursor goes to the first editable position. The Get is drawn again. Meaningful only while the Get has input focus.
 *
 * $SEEALSO$
 * GetUpdateBuffer, GetUndo
 *
 * $DOCEND$
 */
