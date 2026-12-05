/*
 * $DOC$
 * $NAME$
 * GetHitTest
 *
 * $ONELINER$
 * Return the HT* constant for the given terminal position
 *
 * $SYNTAX$
 * int GetHitTest( Get *get, int row, int col );
 *
 * $ARGUMENTS$
 * `get` - the Get object.
 * `row` - the terminal row to test.
 * `col` - the terminal column to test.
 *
 * $RETURNS$
 * HTCLIENT on the field, HTCAPTION on the caption, otherwise HTNOWHERE.
 *
 * $DESCRIPTION$
 * The width of the field is known after the first GetDisplay().
 *
 * $SEEALSO$
 * GetDisplay, GetApplyKey
 *
 * $DOCEND$
 */
