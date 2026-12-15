/*
 * $DOC$
 * $NAME$
 * PopUpOpen
 *
 * $ONELINER$
 * Place and draw a pop-up menu after saving the screen region
 *
 * $SYNTAX$
 * xBool       PopUpOpen( PopUpMenu *popUp );
 *
 * $ARGUMENTS$
 * `popUp` - the pop-up menu.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * Opening a closed menu resolves automatic coordinates and adjusts the top and left to place the frame within the screen when its size allows. It then saves the region before drawing. The final bottom and right edges follow the size of the menu. `PopUpClose()` restores the saved region.
 *
 * Opening a menu that is already open succeeds without saving or drawing it again. Call `PopUpDisplay()` to redraw it.
 *
 * $SEEALSO$
 * PopUpNew, PopUpClose, PopUpDisplay, PopUpIsOpen
 *
 * $DOCEND$
 */
