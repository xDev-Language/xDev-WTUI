/*
 * $DOC$
 * $NAME$
 * ReadKill
 *
 * $ONELINER$
 * Return, and optionally set, whether the READ in progress ends
 *
 * $SYNTAX$
 * xBool ReadKill( int toggle );
 *
 * $ARGUMENTS$
 * `toggle` - T ends the READ at the next Get, or `NIL` to keep the setting.
 *
 * $RETURNS$
 * The setting before the call.
 *
 * $DESCRIPTION$
 * Call it from a callback of a Get, such as a VALID callback.
 *
 * $SEEALSO$
 * ReadModal, ReadUpdated
 *
 * $DOCEND$
 */
