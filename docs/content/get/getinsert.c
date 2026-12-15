/*
 * $DOC$
 * $NAME$
 * GetInsert
 *
 * $ONELINER$
 * Insert a character at the cursor
 *
 * $SYNTAX$
 * xBool GetInsert( Get *get, const char *text );
 *
 * $ARGUMENTS$
 * `get`  - the Get object.
 * `text` - a UTF-8 text; its first character is inserted.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL or does not have input focus. A refused character still returns T; see GetGetRejected().
 *
 * $DESCRIPTION$
 * The rest of the field moves right. The character must match the type of the Get and the picture at the cursor; `@!` and `!` make it upper case for every language, Polish letters among them. The cursor moves to the next editable position. The Get is drawn again. Meaningful only while the Get has input focus.
 *
 * $SEEALSO$
 * GetOverStrike, GetGetRejected, ReadInsert
 *
 * $DOCEND$
 */
