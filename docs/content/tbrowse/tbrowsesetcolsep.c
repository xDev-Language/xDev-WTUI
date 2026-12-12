/*
 * $DOC$
 * $NAME$
 * TBrowseSetColSep
 *
 * $ONELINER$
 * Set the default column separator
 *
 * $SYNTAX$
 * xBool TBrowseSetColSep( TBrowse *browse, const char *colSep );
 *
 * $ARGUMENTS$
 * `browse` - the browse.
 * `colSep` - the default column separator, or `NULL` to restore a single space.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * Pass NULL to restore a single space.
 *
 * $SEEALSO$
 * TBrowseGetColSep
 *
 * $DOCEND$
 */
