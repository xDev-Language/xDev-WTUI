/*
 * $DOC$
 * $NAME$
 * TBColumnSetWidth
 *
 * $ONELINER$
 * Set the width in characters
 *
 * $SYNTAX$
 * xBool TBColumnSetWidth( TBColumn *column, int width );
 *
 * $ARGUMENTS$
 * `column` - the column.
 * `width`  - the column width in characters, or `NIL` to calculate it from the contents.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * Pass NIL to use the width calculated from the contents.
 *
 * $SEEALSO$
 * TBColumnGetWidth, TBrowseConfigure, TBrowseColWidth
 *
 * $DOCEND$
 */
