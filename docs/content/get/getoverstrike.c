/*
 * $DOC$
 * $NAME$
 * GetOverStrike
 *
 * $ONELINER$
 * Type a character over the character at the cursor
 *
 * $SYNTAX$
 * xBool GetOverStrike( Get *get, const char *text );
 *
 * $ARGUMENTS$
 * `get`  - the Get object.
 * `text` - a UTF-8 text; its first character is typed.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL or does not have input focus. A refused character still returns T; see GetGetRejected().
 *
 * $DESCRIPTION$
 * The character must match the type of the Get and the picture at the cursor. The cursor moves to the next editable position. The Get is drawn again. Meaningful only while the Get has input focus.
 *
 * $SEEALSO$
 * GetInsert, GetGetRejected, ReadInsert
 *
 * $DOCEND$
 */
