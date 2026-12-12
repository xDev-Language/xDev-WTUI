/*
 * $DOC$
 * $NAME$
 * ScrollBarGetSBlock
 *
 * $ONELINER$
 * Return the callback used before moving the thumb
 *
 * $SYNTAX$
 * ScrollBarBlock ScrollBarGetSBlock( const ScrollBar *scrollBar );
 *
 * $ARGUMENTS$
 * `scrollBar` - the scroll bar.
 *
 * $RETURNS$
 * The stored ScrollBarBlock, or NULL if no update callback is set or the object is NULL.
 *
 * $DESCRIPTION$
 * The callback receives the bar while the old thumb position is still stored. `ScrollBarUpdate()` calls it before recalculating the position.
 *
 * $SEEALSO$
 * ScrollBarSetSBlock, ScrollBarGetThumbPos, ScrollBarUpdate
 *
 * $DOCEND$
 */
