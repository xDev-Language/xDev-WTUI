/*
 * $DOC$
 * $NAME$
 * GetGetOriginalC
 *
 * $ONELINER$
 * Return the text variable as it was when the Get got input focus
 *
 * $SYNTAX$
 * const char *GetGetOriginalC( const Get *get );
 *
 * $ARGUMENTS$
 * `get` - the Get object.
 *
 * $RETURNS$
 * The text, or NULL without input focus, for another type, or if the object is NULL.
 *
 * $DESCRIPTION$
 * GetUndo() puts this value back into the variable.
 *
 * $SEEALSO$
 * GetGetOriginalD, GetGetOriginalL, GetGetOriginalN, GetUndo
 *
 * $DOCEND$
 */
