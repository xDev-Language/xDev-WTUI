/*
 * $DOC$
 * $NAME$
 * ReadInsert
 *
 * $ONELINER$
 * Return, and optionally set, the insert mode of READ
 *
 * $SYNTAX$
 * xBool ReadInsert( int toggle );
 *
 * $ARGUMENTS$
 * `toggle` - T or F, or `NIL` to keep the setting.
 *
 * $RETURNS$
 * The setting before the call.
 *
 * $DESCRIPTION$
 * The same as Set( _SET_INSERT ). The Ins key toggles it during the READ and the scoreboard shows "Ins".
 *
 * $SEEALSO$
 * GetInsert, GetOverStrike, ReadExit
 *
 * $DOCEND$
 */
