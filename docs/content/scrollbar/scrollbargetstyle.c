/*
 * $DOC$
 * $NAME$
 * ScrollBarGetStyle
 *
 * $ONELINER$
 * Return the four characters used to draw the scroll bar
 *
 * $SYNTAX$
 * const char    *ScrollBarGetStyle( const ScrollBar *scrollBar );
 *
 * $ARGUMENTS$
 * `scrollBar` - the scroll bar.
 *
 * $RETURNS$
 * The stored four-character UTF-8 string, or NULL if the object is NULL.
 *
 * $DESCRIPTION$
 * The characters give the previous arrow, track, thumb and next arrow, in that order. The pointer belongs to the bar and stays valid until the style is replaced or the bar is freed.
 *
 * $SEEALSO$
 * ScrollBarSetStyle, ScrollBarDisplay
 *
 * $DOCEND$
 */
