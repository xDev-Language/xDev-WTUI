/*
 * $DOC$
 * $NAME$
 * ReadExit
 *
 * $ONELINER$
 * Return, and optionally set, whether Up and Down can leave the READ
 *
 * $SYNTAX$
 * xBool ReadExit( int toggle );
 *
 * $ARGUMENTS$
 * `toggle` - T or F, or `NIL` to keep the setting.
 *
 * $RETURNS$
 * The setting before the call.
 *
 * $DESCRIPTION$
 * The same as Set( _SET_EXIT ). When it is on, Up at the first Get and Down at the last Get end the READ.
 *
 * $SEEALSO$
 * ReadModal, ReadInsert
 *
 * $DOCEND$
 */
