/*
 * $DOC$
 * $NAME$
 * PushButtonGetStyle
 *
 * $ONELINER$
 * Return the delimiting characters of the button
 *
 * $SYNTAX$
 * const char     *PushButtonGetStyle( const PushButton *pushButton );
 *
 * $ARGUMENTS$
 * `pushButton` - the push button.
 *
 * $RETURNS$
 * The stored UTF-8 style string, or NULL if the object is NULL.
 *
 * $DESCRIPTION$
 * An empty string gives a bare caption, two characters give left and right delimiters, and eight characters give a three-row frame. The pointer belongs to the button and stays valid until the style is replaced or the button is freed.
 *
 * $SEEALSO$
 * PushButtonSetStyle, PushButtonDisplay, PushButtonHitTest
 *
 * $DOCEND$
 */
