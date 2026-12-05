/*
 * $DOC$
 * $NAME$
 * GetLeft
 *
 * $ONELINER$
 * Move the cursor one editable position to the left
 *
 * $SYNTAX$
 * xBool GetLeft( Get *get );
 *
 * $ARGUMENTS$
 * `get` - the Get object.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL or does not have input focus.
 *
 * $DESCRIPTION$
 * At the first editable position typeOut becomes T and the cursor stays. The Get is drawn again. Meaningful only while the Get has input focus.
 *
 * $SEEALSO$
 * GetRight, GetWordLeft, GetGetTypeOut
 *
 * $DOCEND$
 */
