/*
 * $DOC$
 * $NAME$
 * GetRight
 *
 * $ONELINER$
 * Move the cursor one editable position to the right
 *
 * $SYNTAX$
 * xBool GetRight( Get *get );
 *
 * $ARGUMENTS$
 * `get` - the Get object.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL or does not have input focus.
 *
 * $DESCRIPTION$
 * At the last editable position typeOut becomes T and the cursor stays. The Get is drawn again. Meaningful only while the Get has input focus.
 *
 * $SEEALSO$
 * GetLeft, GetWordRight, GetGetTypeOut
 *
 * $DOCEND$
 */
