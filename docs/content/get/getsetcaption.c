/*
 * $DOC$
 * $NAME$
 * GetSetCaption
 *
 * $ONELINER$
 * Set the caption, or pass NULL to remove it
 *
 * $SYNTAX$
 * xBool GetSetCaption( Get *get, const char *caption );
 *
 * $ARGUMENTS$
 * `get`     - the Get object.
 * `caption` - the caption text to copy, or `NULL` to remove it.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * The caption is copied. capRow and capCol do not change.
 *
 * $SEEALSO$
 * GetGetCaption, GetSetCapCol
 *
 * $DOCEND$
 */
