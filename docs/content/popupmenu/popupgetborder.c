/*
 * $DOC$
 * $NAME$
 * PopUpGetBorder
 *
 * $ONELINER$
 * Return the frame and separator characters of the menu
 *
 * $SYNTAX$
 * const char *PopUpGetBorder( const PopUpMenu *popUp );
 *
 * $ARGUMENTS$
 * `popUp` - the pop-up menu.
 *
 * $RETURNS$
 * The stored UTF-8 border string, or NULL if the object is NULL. An empty string means the frame is drawn with spaces.
 *
 * $DESCRIPTION$
 * The returned text belongs to the menu and stays valid until the border is replaced or the menu is freed.
 *
 * $SEEALSO$
 * PopUpSetBorder, PopUpDisplay
 *
 * $DOCEND$
 */
