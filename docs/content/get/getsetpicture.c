/*
 * $DOC$
 * $NAME$
 * GetSetPicture
 *
 * $ONELINER$
 * Set the picture of the Get, or pass NULL to remove it
 *
 * $SYNTAX$
 * xBool GetSetPicture( Get *get, const char *picture );
 *
 * $ARGUMENTS$
 * `get`     - the Get object.
 * `picture` - the `TransformC()` picture, or `NULL` to remove it.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * The picture has the format of TransformC(): function letters after `@`, such as `@!`, `@R`, `@E`, `@K`, `@A` or `@S<n>`, then a template. With input focus the editing buffer is made again.
 *
 * $SEEALSO$
 * GetGetPicture, TransformC, TransformN
 *
 * $DOCEND$
 */
