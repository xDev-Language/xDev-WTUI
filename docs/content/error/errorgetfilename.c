/*
 * $DOC$
 * $NAME$
 * ErrorGetFilename
 *
 * $ONELINER$
 * Return the name of the file of the error
 *
 * $SYNTAX$
 * const char *ErrorGetFilename( const Error *error );
 *
 * $ARGUMENTS$
 * `error` - the error object.
 *
 * $RETURNS$
 * The name used to open the file, "" when the error has no file, or NULL if the object is NULL.
 *
 * $SEEALSO$
 * ErrorSetFilename, ErrorGetOsCode
 *
 * $DOCEND$
 */
