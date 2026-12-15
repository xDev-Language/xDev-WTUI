/*
 * $DOC$
 * $NAME$
 * ErrorGetOsCode
 *
 * $ONELINER$
 * Return the error code of the operating system
 *
 * $SYNTAX$
 * int         ErrorGetOsCode( const Error *error );
 *
 * $ARGUMENTS$
 * `error` - the error object.
 *
 * $RETURNS$
 * The code of the operating system, 0 when the error does not come from it, or 0 if the object is NULL.
 *
 * $SEEALSO$
 * ErrorSetOsCode, ErrorGetFilename
 *
 * $DOCEND$
 */
