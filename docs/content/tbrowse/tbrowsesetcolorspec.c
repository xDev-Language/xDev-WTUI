/*
 * $DOC$
 * $NAME$
 * TBrowseSetColorSpec
 *
 * $ONELINER$
 * Set the comma-separated browse color table
 *
 * $SYNTAX$
 * xBool TBrowseSetColorSpec( TBrowse *browse, const char *colorSpec );
 *
 * $ARGUMENTS$
 * `browse`    - the browse.
 * `colorSpec` - the comma-separated color table, or `NULL` to copy the current `SetColor()` setting.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * Pass NULL to copy the current SetColor() setting.
 *
 * $SEEALSO$
 * TBrowseGetColorSpec
 *
 * $DOCEND$
 */
