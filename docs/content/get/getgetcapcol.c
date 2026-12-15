/*
 * $DOC$
 * $NAME$
 * GetGetCapCol
 *
 * $ONELINER$
 * Return the terminal column of the caption
 *
 * $SYNTAX$
 * int GetGetCapCol( const Get *get );
 *
 * $ARGUMENTS$
 * `get` - the Get object.
 *
 * $RETURNS$
 * The column, or 0 if the object is NULL.
 *
 * $DESCRIPTION$
 * GetNewC() and its siblings place the caption on the left of the field: col minus the length of the caption (without `&`) minus 1.
 *
 * $SEEALSO$
 * GetSetCapCol, GetGetCaption
 *
 * $DOCEND$
 */
