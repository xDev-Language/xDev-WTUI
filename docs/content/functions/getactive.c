/*
 * $DOC$
 * $NAME$
 * GetActive
 *
 * $ONELINER$
 * Return the active Get of the READ, or make another Get the active one
 *
 * $SYNTAX$
 * Get *GetActive( Get *get );
 *
 * $ARGUMENTS$
 * `get` - the new active Get, or `NULL` to keep the current one.
 *
 * $RETURNS$
 * The active Get before the call, or NULL outside READ.
 *
 * $SEEALSO$
 * ReadModal, ReadVar
 *
 * $DOCEND$
 */
