/*
 * $DOC$
 * $NAME$
 * GetSetPreBlock
 *
 * $ONELINER$
 * Set the WHEN callback of the Get, or pass NULL to remove it
 *
 * $SYNTAX$
 * xBool GetSetPreBlock( Get *get, GetBlock preBlock );
 *
 * $ARGUMENTS$
 * `get`      - the Get object.
 * `preBlock` - the `WHEN` callback, or `NULL` to remove it.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * GetPreValidate() calls it before the Get is entered; F skips the Get.
 *
 * $SEEALSO$
 * GetGetPreBlock, GetPreValidate
 *
 * $DOCEND$
 */
