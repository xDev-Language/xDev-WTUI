/*
 * $DOC$
 * $NAME$
 * TopBarGetColorSpec
 *
 * $ONELINER$
 * Return the color specification of the menu
 *
 * $SYNTAX$
 * const char *TopBarGetColorSpec( const TopBarMenu *topBar );
 *
 * $ARGUMENTS$
 * `topBar` - the top bar menu.
 *
 * $RETURNS$
 * The stored color specification, or NULL if the object is NULL.
 *
 * $DESCRIPTION$
 * The returned text belongs to the bar and stays valid until the color specification is replaced or the bar is freed.
 *
 * $SEEALSO$
 * TopBarSetColorSpec, TopBarDisplay
 *
 * $DOCEND$
 */
