/*
 * $DOC$
 * $NAME$
 * GetSetReader
 *
 * $ONELINER$
 * Set the reader of the Get, or pass NULL for GetReader()
 *
 * $SYNTAX$
 * xBool GetSetReader( Get *get, GetReaderBlock reader );
 *
 * $ARGUMENTS$
 * `get`    - the Get object.
 * `reader` - the reader callback, or `NULL` to use `GetReader()`.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * ReadModal() calls the reader to read the Get. It receives the same arguments as GetReader() and may call it.
 *
 * $SEEALSO$
 * GetGetReader, GetReader, ReadModal
 *
 * $DOCEND$
 */
