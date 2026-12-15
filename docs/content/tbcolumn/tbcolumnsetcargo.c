/*
 * $DOC$
 * $NAME$
 * TBColumnSetCargo
 *
 * $ONELINER$
 * Store the application data pointer used by the callbacks
 *
 * $SYNTAX$
 * xBool TBColumnSetCargo( TBColumn *column, void *cargo );
 *
 * $ARGUMENTS$
 * `column` - the column.
 * `cargo`  - the application data pointer to store. The caller retains ownership.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * The caller retains ownership.
 *
 * $SEEALSO$
 * TBColumnGetCargo
 *
 * $DOCEND$
 */
