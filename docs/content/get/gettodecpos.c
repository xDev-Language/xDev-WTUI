/*
 * $DOC$
 * $NAME$
 * GetToDecPos
 *
 * $ONELINER$
 * Move the cursor of a number Get behind the decimal point
 *
 * $SYNTAX$
 * xBool GetToDecPos( Get *get );
 *
 * $ARGUMENTS$
 * `get` - the Get object.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL, the Get does not have input focus or is not a number.
 *
 * $DESCRIPTION$
 * The digits typed so far go before the decimal point. The Get is drawn again. Meaningful only while the Get has input focus.
 *
 * $SEEALSO$
 * GetGetDecPos, GetNewN
 *
 * $DOCEND$
 */
