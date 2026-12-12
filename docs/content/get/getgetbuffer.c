/*
 * $DOC$
 * $NAME$
 * GetGetBuffer
 *
 * $ONELINER$
 * Return the editing buffer as text
 *
 * $SYNTAX$
 * const char *GetGetBuffer( const Get *get );
 *
 * $ARGUMENTS$
 * `get` - the Get object.
 *
 * $RETURNS$
 * The editing buffer as UTF-8, or NULL without input focus or if the object is NULL. The text stays valid until the next call that changes the Get.
 *
 * $SEEALSO$
 * GetSetBuffer, GetUnTransformC, GetSetFocus
 *
 * $DOCEND$
 */
