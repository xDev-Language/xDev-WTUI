/*
 * $DOC$
 * $NAME$
 * GetColorDisp
 *
 * $ONELINER$
 * Change the colors of a Get and draw it
 *
 * $SYNTAX$
 * xBool GetColorDisp( Get *get, const char *colorSpec );
 *
 * $ARGUMENTS$
 * `get`       - the Get object.
 * `colorSpec` - the new colors, or `NULL` to keep the current ones.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * The same as GetSetColorSpec() followed by GetDisplay().
 *
 * $SEEALSO$
 * GetSetColorSpec, GetDisplay
 *
 * $DOCEND$
 */
