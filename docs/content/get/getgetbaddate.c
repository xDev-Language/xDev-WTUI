/*
 * $DOC$
 * $NAME$
 * GetGetBadDate
 *
 * $ONELINER$
 * Return T when the editing buffer of a date Get holds a date that does not exist
 *
 * $SYNTAX$
 * xBool GetGetBadDate( const Get *get );
 *
 * $ARGUMENTS$
 * `get` - the Get object.
 *
 * $RETURNS$
 * T for a wrong date, such as 31.02.2026; F for a valid or empty date, for another type, without input focus, or if the object is NULL.
 *
 * $DESCRIPTION$
 * GetPostValidate() keeps the cursor in a Get with a wrong date and shows "Invalid Date" on the scoreboard.
 *
 * $SEEALSO$
 * GetGetBuffer, GetPostValidate
 *
 * $DOCEND$
 */
