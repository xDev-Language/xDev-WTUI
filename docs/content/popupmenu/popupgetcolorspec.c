/*
 * $DOC$
 * $NAME$
 * PopUpGetColorSpec
 *
 * $ONELINER$
 * Return the color specification of the menu
 *
 * $SYNTAX$
 * const char *PopUpGetColorSpec( const PopUpMenu *popUp );
 *
 * $ARGUMENTS$
 * `popUp` - the pop-up menu.
 *
 * $RETURNS$
 * The stored color specification, or NULL if the object is NULL.
 *
 * $DESCRIPTION$
 * The returned text belongs to the menu and stays valid until the color specification is replaced or the menu is freed.
 *
 * $SEEALSO$
 * PopUpSetColorSpec, PopUpDisplay
 *
 * $DOCEND$
 */
