/*
 * $DOC$
 * $NAME$
 * GetNewC
 *
 * $ONELINER$
 * Create a Get for a text variable
 *
 * $SYNTAX$
 * Get *GetNewC( int row, int col, char *value, int size, const char *name, const GetInstance *instance );
 *
 * $ARGUMENTS$
 * `row`      - the terminal row of the field. `NIL` uses the cursor row.
 * `col`      - the terminal column of the field. `NIL` uses the cursor column.
 * `value`    - the text variable, a char array.
 * `size`     - the size of the array with the terminating 0; `NIL` uses the length of the text plus 1.
 * `name`     - the name of the variable, or `NULL` for "".
 * `instance`
 *
 * $RETURNS$
 * The new Get object, or NULL when value is NULL. Release it with GetFree().
 *
 * $DESCRIPTION$
 * Include xdev-wtui-classes.h. The Get edits the variable in place: the field has size - 1 characters, and GetAssign() never writes more than size - 1 bytes. The constructor copies the text fields from `GetInstance`. Call `GetDisplay()` to draw the field.
 *
 * A macro of the program can give the name of the variable like `@ ... GET` in xBase:
 *
 * `#define GET_C( row, col, var, instance ) GetNewC( row, col, var, sizeof( var ), #var, instance )`
 *
 * $INSTANCE$
 * GetInstance
 * `picture`   - Picture string for formatting and editing. `NULL` uses the default picture for the value type.
 * `colorSpec` - Colors for the field and its caption. `NULL` uses the defaults derived from `SetColor()`.
 * `preBlock`  - WHEN callback run before entering the field. A result of `F` skips the field. Defaults to `NULL`.
 * `postBlock` - VALID callback run after assigning the edited value. A result of `F` keeps focus in the field. Defaults to `NULL`.
 * `reader`    - Reader callback used by `ReadModal()`. `NULL` uses `GetReader()`.
 * `caption`   - Caption displayed to the left of the field. `&` marks an accelerator. `NULL` gives an empty string.
 * `message`   - Text for the READ message row while the field has focus. `NULL` gives an empty string.
 * `cargo`     - Application data pointer. Defaults to `NULL`. The caller owns the data.
 *
 * $SEEALSO$
 * GetNewD, GetNewL, GetNewN, GetDisplay, ReadModal, GetFree
 *
 * $DOCEND$
 */
