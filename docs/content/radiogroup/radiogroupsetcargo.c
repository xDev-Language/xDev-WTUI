/*
 * $DOC$
 * $NAME$
 * RadioGroupSetCargo
 *
 * $ONELINER$
 * Store an application data pointer on the radio group
 *
 * $SYNTAX$
 * xBool           RadioGroupSetCargo( RadioGroup *radioGroup, void *cargo );
 *
 * $ARGUMENTS$
 * `radioGroup` - the radio group.
 * `cargo`      - the application data pointer, or `NULL` to clear it.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * The application manages the lifetime of the data. A focus callback can retrieve it with `RadioGroupGetCargo()`.
 *
 * $SEEALSO$
 * RadioGroupGetCargo, RadioGroupSetFBlock
 *
 * $DOCEND$
 */
