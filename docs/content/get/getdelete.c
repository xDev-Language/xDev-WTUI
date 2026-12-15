/*
 * $DOC$
 * $NAME$
 * GetDelete
 *
 * $ONELINER$
 * Delete the character under the cursor
 *
 * $SYNTAX$
 * xBool GetDelete( Get *get );
 *
 * $ARGUMENTS$
 * `get` - the Get object.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL or does not have input focus.
 *
 * $DESCRIPTION$
 * The rest of the field moves left and a space fills its end. The Get is drawn again. Meaningful only while the Get has input focus.
 *
 * $SEEALSO$
 * GetBackspace, GetDelRight, GetDelEnd
 *
 * $DOCEND$
 */
