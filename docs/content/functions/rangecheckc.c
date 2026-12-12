/*
 * $DOC$
 * $NAME$
 * RangeCheckC
 *
 * $ONELINER$
 * Check that a changed text variable is between two texts
 *
 * $SYNTAX$
 * xBool RangeCheckC( Get *get, const char *low, const char *high );
 *
 * $ARGUMENTS$
 * `get`  - the Get being checked.
 * `low`  - the inclusive lower text limit, compared byte by byte.
 * `high` - the inclusive upper text limit, compared byte by byte.
 *
 * $RETURNS$
 * T when the Get did not change or the value is between low and high; otherwise F.
 *
 * $DESCRIPTION$
 * For a VALID callback. A value out of range shows "Range: low - high" on the scoreboard until a key is pressed.
 *
 * $SEEALSO$
 * RangeCheckD, RangeCheckN, GetSetPostBlock
 *
 * $DOCEND$
 */
