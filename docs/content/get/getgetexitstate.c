/*
 * $DOC$
 * $NAME$
 * GetGetExitState
 *
 * $ONELINER$
 * Return how the Get was left
 *
 * $SYNTAX$
 * int GetGetExitState( const Get *get );
 *
 * $ARGUMENTS$
 * `get` - the Get object.
 *
 * $RETURNS$
 * A GE_* constant of xdev-wtui-getexit.h; GE_NOEXIT if the object is NULL.
 *
 * $DESCRIPTION$
 * GetApplyKey() sets exitState from the key: GE_UP, GE_DOWN, GE_TOP, GE_BOTTOM, GE_ENTER, GE_WRITE, GE_ESCAPE, GE_SHORTCUT or GE_MOUSEHIT. GetPreValidate() sets GE_WHEN when the WHEN callback refuses. ReadModal() chooses the next Get from it.
 *
 * $SEEALSO$
 * GetSetExitState, GetApplyKey, ReadModal
 *
 * $DOCEND$
 */
