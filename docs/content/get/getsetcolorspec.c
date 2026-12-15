/*
 * $DOC$
 * $NAME$
 * GetSetColorSpec
 *
 * $ONELINER$
 * Set the colors of the Get, or pass NULL for the colors of SetColor()
 *
 * $SYNTAX$
 * xBool GetSetColorSpec( Get *get, const char *colorSpec );
 *
 * $ARGUMENTS$
 * `get`       - the Get object.
 * `colorSpec` - the new color specification, or `NULL` to use the colors from `SetColor()`.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * The Get is drawn with the new colors by the next GetDisplay().
 *
 * $SEEALSO$
 * GetGetColorSpec, GetColorDisp
 *
 * $DOCEND$
 */
