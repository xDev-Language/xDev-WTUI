/*
 * Copyright (c) 2024-2026 xDev-Language
 *
 * Library...: xDev-WTUI
 * File......: xdev-wtui-error.c
 *
 */

#include "xdev-wtui-classes-internal.h"

#include <stdarg.h>

/* ---------------------------------------------------------------------------------------------
   Error: creating and freeing
   --------------------------------------------------------------------------------------------- */

// Create an Error object with the values of instance; instance NULL, or its NULL texts and items,
// F and 0, keep the defaults: args NIL, canDefault, canRetry and canSubstitute F, the texts "",
// genCode, osCode, subCode and tries 0; severity is always ES_ERROR; args of another type than
// an array give NIL; NIL in genCode, osCode or subCode and tries below 0 give 0
Error *ErrorNew( const ErrorInstance *instance )
{
   static const ErrorInstance standard;
   Error                     *error = xgrabz( sizeof( Error ) );

   if( !instance )
      instance = &standard;

   if( instance->args && ItemType( instance->args ) == IT_ARRAY )
      error->args = ItemNew( instance->args );
   error->canDefault = IIF( instance->canDefault, T, F );
   error->canRetry = IIF( instance->canRetry, T, F );
   error->canSubstitute = IIF( instance->canSubstitute, T, F );
   error->cargo = instance->cargo;
   error->description = xstrdup( IIF( instance->description, instance->description, "" ) );
   error->filename = xstrdup( IIF( instance->filename, instance->filename, "" ) );
   error->genCode = IIF( instance->genCode == NIL, 0, instance->genCode );
   error->operation = xstrdup( IIF( instance->operation, instance->operation, "" ) );
   error->osCode = IIF( instance->osCode == NIL, 0, instance->osCode );
   error->severity = ES_ERROR;
   error->subCode = IIF( instance->subCode == NIL, 0, instance->subCode );
   error->subSystem = xstrdup( IIF( instance->subSystem, instance->subSystem, "" ) );
   error->tries = IIF( instance->tries < 0, 0, instance->tries );

   return error;
}

// Release an Error object, its texts and its args
void ErrorFree( Error *error )
{
   if( !error )
      return;

   ItemRelease( error->args );
   xfree( error->description );
   xfree( error->filename );
   xfree( error->operation );
   xfree( error->subSystem );
   xfree( error );
}

/* ---------------------------------------------------------------------------------------------
   Error: ErrorBlock() and the default handler (DefError() of ERRORSYS.PRG)
   --------------------------------------------------------------------------------------------- */

static ITEM *errorDefault( Error *error, void *cargo );

static ErrorHandlerBlock errorBlock = errorDefault;
static void             *errorCargo;
static int               errorLevel;

// A new text made by the format, as sprintf(); xfree() releases it
static char *errorText( const char *format, ... )
{
   va_list args;
   char   *text;
   int     length;

   va_start( args, format );
   length = vsnprintf( NULL, 0, format, args );
   va_end( args );

   text = xgrab( ( size_t )MAX( length, 0 ) + 1 );
   va_start( args, format );
   vsnprintf( text, ( size_t )MAX( length, 0 ) + 1, format, args );
   va_end( args );

   return text;
}

// The message of the error, as ErrorMessage() of ERRORSYS.PRG: "Error subSystem/subCode
// description: filename", the operation when there is no file name
static char *errorMessage( const Error *error )
{
   const char *where = IIF( *error->filename, error->filename, error->operation );

   return errorText( "%s%s/%d  %s%s%s", IIF( error->severity > ES_WARNING, "Error ", "Warning " ),
                     error->subSystem, error->subCode, error->description, IIF( *where, ": ", "" ), where );
}

// The default handler: division by zero gives 0; an open error of the network (osCode 32) and a
// lock error of APPEND BLANK recover by default when they can; otherwise Alert() with Quit, Retry
// (canRetry) and Default (canDefault); Quit writes the message and ends the program with
// ErrorLevel() 1. NetErr() and the list of the calls (ProcName()) are not there
static ITEM *errorDefault( Error *error, void *cargo )
{
   const char *options[ 4 ];
   const char *chosen;
   char       *message;
   char       *text;
   int         count = 0;
   int         choice;

   UNUSED( cargo );

   if( !error )
      return ItemPutL( NULL, F );

   if( error->genCode == EG_ZERODIV )
      return ItemPutNI( NULL, 0 );

   if( ( error->genCode == EG_OPEN && error->osCode == 32 && error->canDefault ) ||
       ( error->genCode == EG_APPENDLOCK && error->canDefault ) )
      return ItemPutL( NULL, F );

   message = errorMessage( error );

   options[ count++ ] = "Quit";
   if( error->canRetry )
      options[ count++ ] = "Retry";
   if( error->canDefault )
      options[ count++ ] = "Default";
   options[ count ] = NULL;

   if( error->osCode )
      text = errorText( "%s\n(DOS Error %d)", message, error->osCode );
   else
      text = xstrdup( message );

   do
      choice = Alert( text, options );
   while( choice == 0 );

   xfree( text );

   chosen = IIF( choice > 0 && choice <= count, options[ choice - 1 ], "Quit" );
   if( strcmp( chosen, "Retry" ) == 0 || strcmp( chosen, "Default" ) == 0 )
   {
      xfree( message );
      return ItemPutL( NULL, chosen[ 0 ] == 'R' );
   }

   if( error->osCode )
      text = errorText( "%s (DOS Error %d) ", message, error->osCode );
   else
      text = xstrdup( message );

   QOut( text );
   xfree( text );
   xfree( message );

   ErrorLevel( 1 );
   quitRaise();
}

// Set the block that the errors go to, with its cargo; NULL sets the default handler again;
// the block before
ErrorHandlerBlock ErrorBlock( ErrorHandlerBlock block, void *cargo )
{
   ErrorHandlerBlock old = errorBlock;

   errorBlock = IIF( block, block, errorDefault );
   errorCargo = IIF( block, cargo, NULL );

   return old;
}

// The block that the errors go to and its cargo into cargo (may be NULL), without a change
ErrorHandlerBlock ErrorBlockGet( void **cargo )
{
   if( cargo )
      *cargo = errorCargo;

   return errorBlock;
}

// Set the code that the program ends with, by QUIT (Alt+C, the close button) or by the default
// handler; newLevel NIL leaves it; the code before. The end of main() gives what main() returns
int ErrorLevel( int newLevel )
{
   int old = errorLevel;

   if( newLevel != NIL )
      errorLevel = newLevel;

   return old;
}

/* ---------------------------------------------------------------------------------------------
   Error: BEGIN SEQUENCE, RECOVER and Break()
   --------------------------------------------------------------------------------------------- */

static SequenceFrame *sequenceTop;

// Begin a sequence: BEGIN_SEQUENCE
void SequenceBegin( SequenceFrame *frame )
{
   frame->previous = sequenceTop;
   frame->value = NULL;
   sequenceTop = frame;
}

// End a sequence: RECOVER and END_SEQUENCE; the value of Break() is released
void SequenceEnd( SequenceFrame *frame )
{
   if( sequenceTop == frame )
      sequenceTop = frame->previous;

   ItemRelease( frame->value );
   frame->value = NULL;
}

// Leave the newest sequence for its RECOVER, or for its END_SEQUENCE when it has none; value
// (NULL: NIL) goes to RECOVER and is released at END_SEQUENCE: Break( ItemPutPtr( NULL, error ) )
// passes an Error, which RECOVER then frees with ErrorFree(). Without a sequence the program
// ends, as QUIT does
void Break( ITEM *value )
{
   SequenceFrame *frame = sequenceTop;

   if( !frame )
   {
      ItemRelease( value );
      quitRaise();
   }

   sequenceTop = frame->previous;
   frame->value = IIF( value, value, ItemNew( NULL ) );
   longjmp( frame->jump, 1 );
}

/* ---------------------------------------------------------------------------------------------
   Error: instance variables
   --------------------------------------------------------------------------------------------- */

// The arguments of the operation that failed, an array; NULL for NIL or when the object is NULL
const ITEM *ErrorGetArgs( const Error *error )
{
   return error ? error->args : NULL;
}

// T: the subsystem can recover by default when the error block returns F
xBool ErrorGetCanDefault( const Error *error )
{
   return error ? error->canDefault : F;
}

// T: the operation can be tried again when the error block returns T
xBool ErrorGetCanRetry( const Error *error )
{
   return error ? error->canRetry : F;
}

// T: the result of the error block can stand for the result of the operation
xBool ErrorGetCanSubstitute( const Error *error )
{
   return error ? error->canSubstitute : F;
}

// The application data pointer stored on the Error
void *ErrorGetCargo( const Error *error )
{
   return error ? error->cargo : NULL;
}

// The description of the error; "" when there is none
const char *ErrorGetDescription( const Error *error )
{
   return error ? error->description : NULL;
}

// The name of the file of the error; "" when there is none
const char *ErrorGetFilename( const Error *error )
{
   return error ? error->filename : NULL;
}

// The generic error code, EG_...; 0 when the error has none
int ErrorGetGenCode( const Error *error )
{
   return error ? error->genCode : 0;
}

// The operation that failed, such as the name of a function; "" when there is none
const char *ErrorGetOperation( const Error *error )
{
   return error ? error->operation : NULL;
}

// The error code of the operating system; 0 when the error does not come from it
int ErrorGetOsCode( const Error *error )
{
   return error ? error->osCode : 0;
}

// The severity of the error, ES_...
int ErrorGetSeverity( const Error *error )
{
   return error ? error->severity : 0;
}

// The error code of the subsystem; 0 when it gives none
int ErrorGetSubCode( const Error *error )
{
   return error ? error->subCode : 0;
}

// The name of the subsystem of the error; "" when there is none
const char *ErrorGetSubSystem( const Error *error )
{
   return error ? error->subSystem : NULL;
}

// The times the operation was tried; 0 when they are not counted
int ErrorGetTries( const Error *error )
{
   return error ? error->tries : 0;
}

// Set the arguments: an array, or NULL or a NIL item for NIL; the array is kept by reference;
// F for another type
xBool ErrorSetArgs( Error *error, const ITEM *args )
{
   ITEM *copy = NULL;

   if( !error )
      return F;

   if( args && ItemType( args ) != IT_NIL )
   {
      if( ItemType( args ) != IT_ARRAY )
         return F;

      copy = ItemNew( args );
   }

   ItemRelease( error->args );
   error->args = copy;

   return T;
}

// Set whether the subsystem can recover by default
xBool ErrorSetCanDefault( Error *error, xBool canDefault )
{
   if( !error )
      return F;

   error->canDefault = IIF( canDefault, T, F );

   return T;
}

// Set whether the operation can be tried again
xBool ErrorSetCanRetry( Error *error, xBool canRetry )
{
   if( !error )
      return F;

   error->canRetry = IIF( canRetry, T, F );

   return T;
}

// Set whether a new result can stand for the result of the operation
xBool ErrorSetCanSubstitute( Error *error, xBool canSubstitute )
{
   if( !error )
      return F;

   error->canSubstitute = IIF( canSubstitute, T, F );

   return T;
}

// Store an application data pointer on the Error
xBool ErrorSetCargo( Error *error, void *cargo )
{
   if( !error )
      return F;

   error->cargo = cargo;

   return T;
}

// Set the description; NULL gives ""
xBool ErrorSetDescription( Error *error, const char *description )
{
   if( !error )
      return F;

   classesText( &error->description, description, "" );

   return T;
}

// Set the name of the file; NULL gives ""
xBool ErrorSetFilename( Error *error, const char *filename )
{
   if( !error )
      return F;

   classesText( &error->filename, filename, "" );

   return T;
}

// Set the generic error code, EG_...; NIL gives 0
xBool ErrorSetGenCode( Error *error, int genCode )
{
   if( !error )
      return F;

   error->genCode = IIF( genCode == NIL, 0, genCode );

   return T;
}

// Set the operation; NULL gives ""
xBool ErrorSetOperation( Error *error, const char *operation )
{
   if( !error )
      return F;

   classesText( &error->operation, operation, "" );

   return T;
}

// Set the error code of the operating system; NIL gives 0
xBool ErrorSetOsCode( Error *error, int osCode )
{
   if( !error )
      return F;

   error->osCode = IIF( osCode == NIL, 0, osCode );

   return T;
}

// Set the severity, ES_WHOCARES to ES_CATASTROPHIC; F for another value
xBool ErrorSetSeverity( Error *error, int severity )
{
   if( !error || severity < ES_WHOCARES || severity > ES_CATASTROPHIC )
      return F;

   error->severity = severity;

   return T;
}

// Set the error code of the subsystem; NIL gives 0
xBool ErrorSetSubCode( Error *error, int subCode )
{
   if( !error )
      return F;

   error->subCode = IIF( subCode == NIL, 0, subCode );

   return T;
}

// Set the name of the subsystem; NULL gives ""
xBool ErrorSetSubSystem( Error *error, const char *subSystem )
{
   if( !error )
      return F;

   classesText( &error->subSystem, subSystem, "" );

   return T;
}

// Set the times the operation was tried, 0 or more; NIL gives 0; F for a negative number
xBool ErrorSetTries( Error *error, int tries )
{
   if( !error )
      return F;

   tries = IIF( tries == NIL, 0, tries );
   if( tries < 0 )
      return F;

   error->tries = tries;

   return T;
}
