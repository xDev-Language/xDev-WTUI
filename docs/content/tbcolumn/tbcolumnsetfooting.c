/*
 * $DOC$
 * $NAME$
 * TBColumnSetFooting
 *
 * $ONELINER$
 * Copy a footing into the column
 *
 * $SYNTAX$
 * xBool TBColumnSetFooting( TBColumn *column, const char *footing );
 *
 * $ARGUMENTS$
 * `column`  - the column.
 * `footing` - the footing text to copy, or `NULL` for an empty footing.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * Pass NULL for an empty footing. Use \n to split the footing across lines. Call TBrowseConfigure() if the column is already attached to a browse.
 *
 * $SEEALSO$
 * TBColumnGetFooting
 *
 * $DOCEND$
 */
