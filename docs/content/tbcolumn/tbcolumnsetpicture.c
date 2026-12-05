/*
 * $DOC$
 * $NAME$
 * TBColumnSetPicture
 *
 * $ONELINER$
 * Set the picture that formats the values of the column, or pass NULL to remove it
 *
 * $SYNTAX$
 * xBool TBColumnSetPicture( TBColumn *column, const char *picture );
 *
 * $ARGUMENTS$
 * `column`  - the column.
 * `picture` - the picture used to format column values, or `NULL` to remove it.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * TBrowse formats every value of the column with TransformC(), TransformD(), TransformL() or TransformN(), by the type of the column, and the picture. For example, "999,999.99" for an amount or "@!" for a text in upper case. Without a picture the values use the default formats of Transform. The picture is copied.
 *
 * For a column that is already in a TBrowse, call TBrowseConfigure() to draw the column again.
 *
 * $SEEALSO$
 * TBColumnGetPicture, TransformN, TBrowseConfigure
 *
 * $DOCEND$
 */
