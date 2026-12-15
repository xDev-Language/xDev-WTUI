/*
 * $DOC$
 * $NAME$
 * GetUnTransformC
 *
 * $ONELINER$
 * Return the editing buffer of a text Get without the characters of the template
 *
 * $SYNTAX$
 * const char *GetUnTransformC( Get *get );
 *
 * $ARGUMENTS$
 * `get` - the Get object.
 *
 * $RETURNS$
 * The text, or NULL without input focus, for another type, or if the object is NULL. The text stays valid until the next call.
 *
 * $DESCRIPTION$
 * With `@R` the characters of the template are removed.
 *
 * $SEEALSO$
 * GetUnTransformD, GetUnTransformL, GetUnTransformN, GetAssign
 *
 * $DOCEND$
 */
