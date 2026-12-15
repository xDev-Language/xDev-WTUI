/*
 * $DOC$
 * $NAME$
 * RadioGroupSetCaption
 *
 * $ONELINER$
 * Set the caption of the radio group
 *
 * $SYNTAX$
 * xBool           RadioGroupSetCaption( RadioGroup *radioGroup, const char *caption );
 *
 * $ARGUMENTS$
 * `radioGroup` - the radio group.
 * `caption`    - the UTF-8 text to copy, or `NULL` for an empty string. `&` marks the following character as the accelerator.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * The group copies the text and keeps its caption coordinates. Call `RadioGroupDisplay()` to draw the new text.
 *
 * $SEEALSO$
 * RadioGroupGetCaption, RadioGroupSetCapCol, RadioGroupSetCapRow, RadioGroupDisplay
 *
 * $DOCEND$
 */
