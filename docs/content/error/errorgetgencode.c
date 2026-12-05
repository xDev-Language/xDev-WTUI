/*
 * $DOC$
 * $NAME$
 * ErrorGetGenCode
 *
 * $ONELINER$
 * Return the generic error code
 *
 * $SYNTAX$
 * int         ErrorGetGenCode( const Error *error );
 *
 * $ARGUMENTS$
 * `error` - the error object.
 *
 * $RETURNS$
 * An `EG_...` constant of xdev-wtui-error.h, 0 when the error has no generic code, or 0 if the object is NULL.
 *
 * $DESCRIPTION$
 * Generic codes let a program handle similar errors from different subsystems in the same way.
 *
 * $SEEALSO$
 * ErrorSetGenCode, ErrorGetSubCode, ErrorGetSubSystem
 *
 * $DOCEND$
 */
