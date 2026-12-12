/*
 * $DOC$
 * $NAME$
 * GetNewD
 *
 * $ONELINER$
 * Create a Get for a date variable
 *
 * $SYNTAX$
 * Get *GetNewD( int row, int col, int *value, const char *name, const GetInstance *instance );
 *
 * $ARGUMENTS$
 * `row`      - the terminal row of the field. `NIL` uses the cursor row.
 * `col`      - the terminal column of the field. `NIL` uses the cursor column.
 * `value`    - points to the date variable.
 * `name`     - the name of the variable, or `NULL` for "".
 * `instance`
 *
 * $RETURNS$
 * The new Get object, or NULL when value is NULL. Release it with GetFree().
 *
 * $DESCRIPTION$
 * The field follows Set( _SET_DATEFORMAT ); `@E` swaps the day and the month.
 *
 * $SEEALSO$
 * GetNewC, GetGetBadDate, RangeCheckD
 *
 * $DOCEND$
 */
