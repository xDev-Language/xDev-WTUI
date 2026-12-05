/*
 * $DOC$
 * $NAME$
 * ErrorSetFilename
 *
 * $ONELINER$
 * Set the name of the file of the error
 *
 * $SYNTAX$
 * xBool       ErrorSetFilename( Error *error, const char *filename );
 *
 * $ARGUMENTS$
 * `error`    - the Error object to change.
 * `filename` - the text to copy, or `NULL` for an empty string.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $SEEALSO$
 * ErrorGetFilename
 *
 * $DOCEND$
 */
