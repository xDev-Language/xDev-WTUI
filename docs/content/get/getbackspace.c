/*
 * $DOC$
 * $NAME$
 * GetBackspace
 *
 * $ONELINER$
 * Delete the character to the left of the cursor
 *
 * $SYNTAX$
 * xBool GetBackspace( Get *get );
 *
 * $ARGUMENTS$
 * `get` - the Get object.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL or does not have input focus.
 *
 * $DESCRIPTION$
 * Move the cursor one editable position to the left and delete the character there; the rest of the field moves left. The Get is drawn again. Meaningful only while the Get has input focus.
 *
 * $SEEALSO$
 * GetDelete, GetDelLeft, GetDelWordLeft
 *
 * $DOCEND$
 */
