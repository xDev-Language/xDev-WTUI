/*
 * $DOC$
 * $NAME$
 * GetGetColorSpec
 *
 * $ONELINER$
 * Return the colors of the Get
 *
 * $SYNTAX$
 * const char *GetGetColorSpec( const Get *get );
 *
 * $ARGUMENTS$
 * `get` - the Get object.
 *
 * $RETURNS$
 * The color string, or NULL if the object is NULL.
 *
 * $DESCRIPTION$
 * Four colors separated by commas: unselected, enhanced, caption and accelerator. The default comes from SetColor(): its fifth, second, first and fourth colors.
 *
 * $SEEALSO$
 * GetSetColorSpec, GetColorDisp
 *
 * $DOCEND$
 */
