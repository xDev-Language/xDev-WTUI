/*
 * $DOC$
 * $NAME$
 * PushButtonGetTypeOut
 *
 * $ONELINER$
 * Return F for the push button type-out flag
 *
 * $SYNTAX$
 * xBool           PushButtonGetTypeOut( const PushButton *pushButton );
 *
 * $ARGUMENTS$
 * `pushButton` - the push button.
 *
 * $DESCRIPTION$
 * The flag always returns `F`, including for a `NULL` object. It provides the button's xBase-compatible type-out value for READ handling.
 *
 * $SEEALSO$
 * PushButtonGetBuffer, PushButtonGetHasFocus
 *
 * $DOCEND$
 */
