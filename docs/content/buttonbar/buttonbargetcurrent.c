/*
 * $DOC$
 * $NAME$
 * ButtonBarGetCurrent
 *
 * $ONELINER$
 * Return the position of the highlighted button
 *
 * $SYNTAX$
 * int         ButtonBarGetCurrent( const ButtonBar *buttonBar );
 *
 * $ARGUMENTS$
 * `buttonBar` - the button bar.
 *
 * $RETURNS$
 * The stored one-based position highlighted by mouse input, or 0 if no button is highlighted or the object is NULL.
 *
 * $DESCRIPTION$
 * `ButtonBarApplyKey()` refreshes the highlight on mouse and resize events. Disabled items and separators give a highlighted position of `0`.
 *
 * $SEEALSO$
 * ButtonBarApplyKey, ButtonBarHitTest, ButtonBarGetItem
 *
 * $DOCEND$
 */
