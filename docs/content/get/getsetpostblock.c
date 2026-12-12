/*
 * $DOC$
 * $NAME$
 * GetSetPostBlock
 *
 * $ONELINER$
 * Set the VALID callback of the Get, or pass NULL to remove it
 *
 * $SYNTAX$
 * xBool GetSetPostBlock( Get *get, GetBlock postBlock );
 *
 * $ARGUMENTS$
 * `get`       - the Get object.
 * `postBlock` - the `VALID` callback, or `NULL` to remove it.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * GetPostValidate() calls it after the editing buffer was stored in the variable; F keeps the cursor in the Get.
 *
 * $SEEALSO$
 * GetGetPostBlock, GetPostValidate, RangeCheckN
 *
 * $DOCEND$
 */
