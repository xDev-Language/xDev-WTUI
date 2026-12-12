/*
 * $DOC$
 * $NAME$
 * GetEnd
 *
 * $ONELINER$
 * Move the cursor to the end of the text in the field
 *
 * $SYNTAX$
 * xBool GetEnd( Get *get );
 *
 * $ARGUMENTS$
 * `get` - the Get object.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL or does not have input focus.
 *
 * $DESCRIPTION$
 * Move to the position after the last character that is not a space; when the cursor is there already, move to the last editable position. The Get is drawn again. Meaningful only while the Get has input focus.
 *
 * $SEEALSO$
 * GetHome, GetRight
 *
 * $DOCEND$
 */
