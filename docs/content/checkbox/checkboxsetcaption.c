/*
 * $DOC$
 * $NAME$
 * CheckBoxSetCaption
 *
 * $ONELINER$
 * Set the caption of the check box
 *
 * $SYNTAX$
 * xBool         CheckBoxSetCaption( CheckBox *checkBox, const char *caption );
 *
 * $ARGUMENTS$
 * `checkBox` - the check box.
 * `caption`  - the UTF-8 text to copy, or `NULL` for an empty string. `&` marks the following character as the accelerator.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * The check box copies the text and keeps its caption coordinates. Call `CheckBoxDisplay()` to draw the new text.
 *
 * $SEEALSO$
 * CheckBoxGetCaption, CheckBoxSetCapCol, CheckBoxSetCapRow, CheckBoxDisplay
 *
 * $DOCEND$
 */
