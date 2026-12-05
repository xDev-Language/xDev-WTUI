/*
 * $DOC$
 * $NAME$
 * ErrorSetArgs
 *
 * $ONELINER$
 * Set the arguments of the operation that failed
 *
 * $SYNTAX$
 * xBool       ErrorSetArgs( Error *error, const ITEM *args );
 *
 * $ARGUMENTS$
 * `error` - the Error object to change.
 * `args`  - an array item, or `NULL` or a NIL item for NIL.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL or args is neither an array nor NIL.
 *
 * $DESCRIPTION$
 * The Error keeps its own item that refers to the same array, as an assignment in xBase does: a change to the elements is seen through both, and the caller may release its item.
 *
 * $SEEALSO$
 * ErrorGetArgs, ItemArrayNew, ArraySet
 *
 * $DOCEND$
 */
