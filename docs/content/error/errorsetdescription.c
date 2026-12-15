/*
 * $DOC$
 * $NAME$
 * ErrorSetDescription
 *
 * $ONELINER$
 * Set the description of the error
 *
 * $SYNTAX$
 * xBool       ErrorSetDescription( Error *error, const char *description );
 *
 * $ARGUMENTS$
 * `error`       - the Error object to change.
 * `description` - the text to copy, or `NULL` for an empty string.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * In xBase, an error with a genCode other than 0 always has a description.
 *
 * $SEEALSO$
 * ErrorGetDescription, ErrorSetGenCode
 *
 * $DOCEND$
 */
