/*
 * $DOC$
 * $NAME$
 * RadioButtoSetCaption
 *
 * $ONELINER$
 * Set the caption of the radio button
 *
 * $SYNTAX$
 * xBool           RadioButtoSetCaption( RadioButto *radioButto, const char *caption );
 *
 * $ARGUMENTS$
 * `radioButto` - the radio button.
 * `caption`    - the UTF-8 text to copy, or `NULL` for an empty string. `&` marks the following character as the accelerator.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * The button copies the text and keeps its caption coordinates. `RadioButtoIsAccel()` uses the new caption immediately. Call `RadioButtoDisplay()` to draw the new text.
 *
 * $SEEALSO$
 * RadioButtoGetCaption, RadioButtoSetCapCol, RadioButtoSetCapRow, RadioButtoIsAccel, RadioButtoDisplay
 *
 * $DOCEND$
 */
