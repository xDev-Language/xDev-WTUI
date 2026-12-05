/*
 * $DOC$
 * $NAME$
 * GetNewL
 *
 * $ONELINER$
 * Create a Get for a logical variable
 *
 * $SYNTAX$
 * Get *GetNewL( int row, int col, xBool *value, const char *name, const GetInstance *instance );
 *
 * $ARGUMENTS$
 * `row`      - the terminal row of the field. `NIL` uses the cursor row.
 * `col`      - the terminal column of the field. `NIL` uses the cursor column.
 * `value`    - points to the logical variable.
 * `name`     - the name of the variable, or `NULL` for "".
 * `instance`
 *
 * $RETURNS$
 * The new Get object, or NULL when value is NULL. Release it with GetFree().
 *
 * $DESCRIPTION$
 * The field shows T or F, or Y or N with the picture "Y". The keys T, F, Y and N in either case change it.
 *
 * $SEEALSO$
 * GetNewC
 *
 * $DOCEND$
 */
