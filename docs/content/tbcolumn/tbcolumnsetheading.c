/*
 * $DOC$
 * $NAME$
 * TBColumnSetHeading
 *
 * $ONELINER$
 * Copy a heading into the column
 *
 * $SYNTAX$
 * xBool TBColumnSetHeading( TBColumn *column, const char *heading );
 *
 * $ARGUMENTS$
 * `column`  - the column.
 * `heading` - the heading text to copy, or `NULL` for an empty heading.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * Pass NULL for an empty heading. Use \n to split the heading across lines. Call TBrowseConfigure() if the column is already attached to a browse.
 *
 * $SEEALSO$
 * TBColumnGetHeading
 *
 * $DOCEND$
 */
