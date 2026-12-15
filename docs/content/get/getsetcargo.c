/*
 * $DOC$
 * $NAME$
 * GetSetCargo
 *
 * $ONELINER$
 * Store an application data pointer on the Get
 *
 * $SYNTAX$
 * xBool GetSetCargo( Get *get, void *cargo );
 *
 * $ARGUMENTS$
 * `get`   - the Get object.
 * `cargo` - the application data pointer to store on the Get.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * The callbacks of the Get receive the Get and read their data from its cargo.
 *
 * $SEEALSO$
 * GetGetCargo
 *
 * $DOCEND$
 */
