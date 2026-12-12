/*
 * $DOC$
 * $NAME$
 * GetNewN
 *
 * $ONELINER$
 * Create a Get for a number variable
 *
 * $SYNTAX$
 * Get *GetNewN( int row, int col, double *value, const char *name, const GetInstance *instance );
 *
 * $ARGUMENTS$
 * `row`      - the terminal row of the field. `NIL` uses the cursor row.
 * `col`      - the terminal column of the field. `NIL` uses the cursor column.
 * `value`    - points to the double variable.
 * `name`     - the name of the variable, or `NULL` for "".
 * `instance`
 *
 * $RETURNS$
 * The new Get object, or NULL when value is NULL. Release it with GetFree().
 *
 * $DESCRIPTION$
 * Without a picture the width comes from the value, with the decimals of Set( _SET_DECIMALS ). The first digit typed clears the field; the point or the comma moves the cursor behind the decimal point.
 *
 * $SEEALSO$
 * GetNewC, GetToDecPos, RangeCheckN
 *
 * $DOCEND$
 */
