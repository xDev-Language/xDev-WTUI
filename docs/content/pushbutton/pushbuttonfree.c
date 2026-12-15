/*
 * $DOC$
 * $NAME$
 * PushButtonFree
 *
 * $ONELINER$
 * Release a push button and its stored texts
 *
 * $SYNTAX$
 * void            PushButtonFree( PushButton *pushButton );
 *
 * $ARGUMENTS$
 * `pushButton` - the button to release, or `NULL` to do nothing.
 *
 * $DESCRIPTION$
 * Call `PushButtonKillFocus()` before releasing a focused button to restore the saved cursor shape. The application manages the lifetime of the data pointed to by the button's cargo.
 *
 * $SEEALSO$
 * PushButtonNew, PushButtonKillFocus, PushButtonSetCargo
 *
 * $DOCEND$
 */
