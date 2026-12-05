/*
 * $DOC$
 * $NAME$
 * GetSetExitState
 *
 * $ONELINER$
 * Set how the Get was left
 *
 * $SYNTAX$
 * xBool GetSetExitState( Get *get, int exitState );
 *
 * $ARGUMENTS$
 * `get`       - the Get object.
 * `exitState` - a GE_* constant of xdev-wtui-getexit.h.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * A reader of its own sets exitState to tell ReadModal() which Get comes next.
 *
 * $SEEALSO$
 * GetGetExitState, GetSetReader
 *
 * $DOCEND$
 */
