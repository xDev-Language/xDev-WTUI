/*
 * $DOC$
 * $NAME$
 * TBrowseSetMessage
 *
 * $ONELINER$
 * Store a message for the application to display
 *
 * $SYNTAX$
 * xBool TBrowseSetMessage( TBrowse *browse, const char *message );
 *
 * $ARGUMENTS$
 * `browse`  - the browse.
 * `message` - the message for the application to display, or `NULL` to clear it.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * Pass NULL to clear it.
 *
 * $SEEALSO$
 * TBrowseGetMessage
 *
 * $DOCEND$
 */
