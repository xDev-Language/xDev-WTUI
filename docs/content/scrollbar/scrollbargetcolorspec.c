/*
 * $DOC$
 * $NAME$
 * ScrollBarGetColorSpec
 *
 * $ONELINER$
 * Return the color specification of the scroll bar
 *
 * $SYNTAX$
 * const char    *ScrollBarGetColorSpec( const ScrollBar *scrollBar );
 *
 * $ARGUMENTS$
 * `scrollBar` - the scroll bar.
 *
 * $RETURNS$
 * The stored color specification, or NULL if the object is NULL.
 *
 * $DESCRIPTION$
 * The pointer belongs to the bar and stays valid until the color specification is replaced or the bar is freed.
 *
 * $SEEALSO$
 * ScrollBarSetColorSpec, ScrollBarDisplay
 *
 * $DOCEND$
 */
