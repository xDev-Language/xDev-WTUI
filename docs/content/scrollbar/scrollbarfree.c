/*
 * $DOC$
 * $NAME$
 * ScrollBarFree
 *
 * $ONELINER$
 * Release a scroll bar and its stored texts
 *
 * $SYNTAX$
 * void           ScrollBarFree( ScrollBar *scrollBar );
 *
 * $ARGUMENTS$
 * `scrollBar` - the scroll bar to release, or `NULL` to do nothing.
 *
 * $DESCRIPTION$
 * Free the bar directly while the application owns it. The application manages the lifetime of the data pointed to by the bar's cargo.
 *
 * $SEEALSO$
 * ScrollBarNew, ScrollBarSetCargo
 *
 * $DOCEND$
 */
