#include "xdev-app-internal.h"

#include <limits.h>
#include <stdlib.h>
#include <string.h>

enum
{
   MEMO_TAB = 4
};

typedef struct
{
   char **lines;
   xBool *crlf;
   int    count;
   int    line;
   int    col;
   int    top;
   int    left;
   xBool  frame;
   xBool  changed;
   char  *text;
} MemoData;

static void memoAddLine( MemoData *memo, int position, char *line, xBool crlf )
{
   char **grown = realloc( memo->lines, ( size_t )( memo->count + 1 ) * sizeof( char * ) );
   xBool *ends  = IIF( grown, realloc( memo->crlf, ( size_t )( memo->count + 1 ) * sizeof( xBool ) ), NULL );

   if( !ends )
   {
      OutErr( "xdev-app: out of memory\n" );
      exit( 1 );
   }

   memmove( &grown[ position + 1 ], &grown[ position ], ( size_t )( memo->count - position ) * sizeof( char * ) );
   memmove( &ends[ position + 1 ], &ends[ position ], ( size_t )( memo->count - position ) * sizeof( xBool ) );
   grown[ position ] = line;
   ends[ position ]  = crlf;
   memo->lines       = grown;
   memo->crlf        = ends;
   ++memo->count;
}

static void memoRemoveLine( MemoData *memo, int position )
{
   free( memo->lines[ position ] );
   memmove( &memo->lines[ position ], &memo->lines[ position + 1 ], ( size_t )( memo->count - position - 1 ) * sizeof( char * ) );
   memmove( &memo->crlf[ position ], &memo->crlf[ position + 1 ], ( size_t )( memo->count - position - 1 ) * sizeof( xBool ) );
   --memo->count;
}

static void memoClear( MemoData *memo )
{
   for( int i = 0; i < memo->count; ++i )
      free( memo->lines[ i ] );

   free( memo->lines );
   free( memo->crlf );
   memo->lines = NULL;
   memo->crlf  = NULL;
   memo->count = 0;
}

static char *memoLine( const char *text, size_t length, xBool returns )
{
   char  *line = appGrab( length + 1 );
   size_t used = 0;

   for( size_t i = 0; i < length; ++i )
   {
      if( text[ i ] != '\r' || returns )
         line[ used++ ] = text[ i ];
   }

   return line;
}

static int memoWidth( const char *text, int cell )
{
   return IIF( *text == '\t', MEMO_TAB - cell % MEMO_TAB, 1 );
}

static int memoCell( const char *line, int col )
{
   int cell = 0;

   for( ; col > 0 && *line; --col, line += appBytes( line ) )
      cell += memoWidth( line, cell );

   return cell;
}

static int memoCharacter( const char *line, int cell )
{
   int col  = 0;
   int next = 0;

   for( ; *line; line += appBytes( line ), ++col )
   {
      next += memoWidth( line, next );
      if( next > cell )
         break;
   }

   return col;
}

static char *memoShown( const char *line )
{
   char  *shown = appGrab( strlen( line ) * MEMO_TAB + 1 );
   size_t used  = 0;
   int    cell  = 0;

   for( ; *line; line += appBytes( line ) )
   {
      int width = memoWidth( line, cell );

      cell += width;
      if( *line == '\t' || *line == '\r' )
      {
         memset( shown + used, ' ', ( size_t )width );
         used += ( size_t )width;
      }
      else
      {
         memcpy( shown + used, line, ( size_t )appBytes( line ) );
         used += ( size_t )appBytes( line );
      }
   }

   return shown;
}

static void memoLoad( MemoData *memo, const char *text )
{
   const char *end;
   xBool       crlf = F;

   memoClear( memo );
   text = IIF( text, text, "" );
   for( ; ( end = strchr( text, '\n' ) ) != NULL; text = end + 1 )
   {
      crlf = end > text && end[ -1 ] == '\r';
      memoAddLine( memo, memo->count, memoLine( text, ( size_t )( end - text ) - IIF( crlf, 1, 0 ), T ), crlf );
   }

   memoAddLine( memo, memo->count, memoLine( text, strlen( text ), T ), crlf );
   memo->line = 0;
   memo->col  = 0;
   memo->top  = 0;
   memo->left = 0;
}

static void memoInsert( MemoData *memo, const char *piece )
{
   char  *line   = memo->lines[ memo->line ];
   size_t offset = ( size_t )( appAt( line, memo->col ) - line );
   size_t extra  = strlen( piece );
   size_t length = strlen( line );
   char  *grown  = appGrab( length + extra + 1 );

   memcpy( grown, line, offset );
   memcpy( grown + offset, piece, extra );
   memcpy( grown + offset + extra, line + offset, length - offset + 1 );
   free( line );
   memo->lines[ memo->line ] = grown;
   memo->col += appLength( piece );
}

static void memoSplit( MemoData *memo )
{
   char *line = memo->lines[ memo->line ];
   char *at   = ( char * )appAt( line, memo->col );

   memoAddLine( memo, memo->line + 1, appDup( at ), memo->crlf[ memo->line ] );
   *at = '\0';
   ++memo->line;
   memo->col = 0;
}

static void memoJoin( MemoData *memo, int position )
{
   char  *first  = memo->lines[ position ];
   char  *second = memo->lines[ position + 1 ];
   size_t length = strlen( first );
   char  *joined = appGrab( length + strlen( second ) + 1 );

   memcpy( joined, first, length );
   memcpy( joined + length, second, strlen( second ) + 1 );
   free( first );
   memo->lines[ position ] = joined;
   memo->crlf[ position ]  = memo->crlf[ position + 1 ];
   memoRemoveLine( memo, position + 1 );
}

static xBool memoDelete( MemoData *memo )
{
   char *at    = ( char * )appAt( memo->lines[ memo->line ], memo->col );
   int   bytes = appBytes( at );

   if( bytes )
      memmove( at, at + bytes, strlen( at + bytes ) + 1 );
   else if( memo->line + 1 < memo->count )
      memoJoin( memo, memo->line );
   else
      return F;

   return T;
}

static void memoPaste( MemoData *memo, const char *text )
{
   const char *end;
   char       *piece;

   for( text = IIF( text, text, "" ); ( end = strchr( text, '\n' ) ) != NULL; text = end + 1 )
   {
      piece = memoLine( text, ( size_t )( end - text ), F );
      memoInsert( memo, piece );
      memoSplit( memo );
      free( piece );
   }

   piece = memoLine( text, strlen( text ), F );
   memoInsert( memo, piece );
   free( piece );
}

static void memoArea( const Control *ctrl, int *top, int *left, int *bottom, int *right )
{
   const MemoData *memo = ctrl->data;
   int             edge = IIF( memo->frame, 1, 0 );

   *top    = ctrl->top + edge;
   *left   = ctrl->left + edge;
   *bottom = ctrl->bottom - edge;
   *right  = ctrl->right - edge;
}

static void memoScroll( Control *ctrl )
{
   MemoData *memo = ctrl->data;
   int       top, left, bottom, right;
   int       length;
   int       cell;

   memoArea( ctrl, &top, &left, &bottom, &right );
   memo->line = IIF( memo->line < 0, 0, IIF( memo->line >= memo->count, memo->count - 1, memo->line ) );
   length     = appLength( memo->lines[ memo->line ] );
   memo->col  = IIF( memo->col < 0, 0, IIF( memo->col > length, length, memo->col ) );
   if( memo->line < memo->top )
      memo->top = memo->line;

   if( memo->line > memo->top + bottom - top )
      memo->top = memo->line - ( bottom - top );

   cell = memoCell( memo->lines[ memo->line ], memo->col );
   if( cell < memo->left )
      memo->left = cell;

   if( cell > memo->left + right - left )
      memo->left = cell - ( right - left );
}

static void memoMove( MemoData *memo, int rows )
{
   int cell = memoCell( memo->lines[ memo->line ], memo->col );
   int line = memo->line + rows;

   memo->line = IIF( line < 0, 0, IIF( line >= memo->count, memo->count - 1, line ) );
   memo->col  = memoCharacter( memo->lines[ memo->line ], cell );
}

static void memoDisplay( Control *ctrl )
{
   MemoData   *memo  = ctrl->data;
   const char *color = IIF( ctrl->enabled, appControlColor( ctrl, APP_CLR_MEMO ), APP_CLR_OFF );
   int         top, left, bottom, right;

   memoArea( ctrl, &top, &left, &bottom, &right );
   if( memo->frame && ctrl->bottom > ctrl->top && ctrl->right > ctrl->left )
      DispBox( ctrl->top, ctrl->left, ctrl->bottom, ctrl->right, B_SINGLE, color );

   memoScroll( ctrl );
   for( int row = top; row <= bottom; ++row )
   {
      int   line  = memo->top + row - top;
      char *shown = memoShown( IIF( line < memo->count, memo->lines[ line ], "" ) );

      appOut( row, left, appAt( shown, memo->left ), right - left + 1, color );
      free( shown );
   }
}

static void memoCursor( Control *ctrl )
{
   MemoData *memo = ctrl->data;
   int       top, left, bottom, right;

   memoArea( ctrl, &top, &left, &bottom, &right );
   memoScroll( ctrl );
   SetPos( top + memo->line - memo->top, left + memoCell( memo->lines[ memo->line ], memo->col ) - memo->left );
   SetCursor( SC_NORMAL );
}

static xBool memoInfo( Control *ctrl, int info[ SI_COUNT ] )
{
   MemoData *memo = ctrl->data;
   int       top, left, bottom, right;
   int       longest = 1;

   memoArea( ctrl, &top, &left, &bottom, &right );
   for( int i = 0; i < memo->count; ++i )
   {
      int length = memoCell( memo->lines[ i ], INT_MAX );

      longest = IIF( length > longest, length, longest );
   }

   info[ SI_VPOS ]   = memo->line;
   info[ SI_VPAGE ]  = bottom - top + 1;
   info[ SI_VTOTAL ] = memo->count;
   info[ SI_HPOS ]   = memoCell( memo->lines[ memo->line ], memo->col );
   info[ SI_HPAGE ]  = right - left + 1;
   info[ SI_HTOTAL ] = longest + 1;

   return T;
}

static void memoSeek( Control *ctrl, xBool vertical, int pos )
{
   MemoData *memo = ctrl->data;

   if( vertical )
      memoMove( memo, pos - memo->line );
   else
      memo->col = memoCharacter( memo->lines[ memo->line ], pos );

   memoScroll( ctrl );
}

static void memoClick( Control *ctrl, int row, int col, xBool twice )
{
   MemoData *memo = ctrl->data;
   int       top, left, bottom, right;

   UNUSED( twice );
   memoArea( ctrl, &top, &left, &bottom, &right );
   if( row < top || row > bottom || col < left || col > right )
      return;

   memoMove( memo, memo->top + row - top - memo->line );
   memo->col = memoCharacter( memo->lines[ memo->line ], memo->left + col - left );
   memoScroll( ctrl );
}

static xBool memoIsSpace( const MemoData *memo, int col )
{
   const char *at = appAt( memo->lines[ memo->line ], col );

   return *at == ' ' || *at == '\t' || !*at;
}

static int memoEvent( Control *ctrl, int key )
{
   MemoData   *memo = ctrl->data;
   const char *text = GtKeyChar( key );
   int         top, left, bottom, right;
   int         length = appLength( memo->lines[ memo->line ] );
   xBool       edited = F;

   memoArea( ctrl, &top, &left, &bottom, &right );
   switch( key )
   {
   case K_UP:
      memoMove( memo, -1 );
      break;

   case K_DOWN:
      memoMove( memo, 1 );
      break;

   case K_LEFT:
      if( memo->col > 0 )
         --memo->col;
      else if( memo->line > 0 )
         memo->col = appLength( memo->lines[ --memo->line ] );

      break;

   case K_RIGHT:
      if( memo->col < length )
         ++memo->col;
      else if( memo->line + 1 < memo->count )
      {
         ++memo->line;
         memo->col = 0;
      }

      break;

   case K_HOME:
      memo->col = 0;
      break;

   case K_END:
      memo->col = length;
      break;

   case K_PGUP:
      memoMove( memo, -( bottom - top + 1 ) );
      memo->top -= bottom - top + 1;
      memo->top = IIF( memo->top < 0, 0, memo->top );
      break;

   case K_PGDN:
      memoMove( memo, bottom - top + 1 );
      break;

   case K_CTRL_PGUP:
      memo->line = 0;
      memo->col  = 0;
      break;

   case K_CTRL_PGDN:
      memo->line = memo->count - 1;
      memo->col  = appLength( memo->lines[ memo->line ] );
      break;

   case K_CTRL_LEFT:
      while( memo->col > 0 && memoIsSpace( memo, memo->col - 1 ) )
         --memo->col;

      while( memo->col > 0 && !memoIsSpace( memo, memo->col - 1 ) )
         --memo->col;

      break;

   case K_CTRL_RIGHT:
      while( memo->col < length && !memoIsSpace( memo, memo->col ) )
         ++memo->col;

      while( memo->col < length && memoIsSpace( memo, memo->col ) )
         ++memo->col;

      break;

   case K_ENTER:
      memoSplit( memo );
      edited = T;
      break;

   case K_BS:
      if( memo->col > 0 )
      {
         --memo->col;
         edited = memoDelete( memo );
      }
      else if( memo->line > 0 )
      {
         memo->col = appLength( memo->lines[ --memo->line ] );
         edited    = memoDelete( memo );
      }

      break;

   case K_DEL:
   case AK_SH_DEL:
      edited = memoDelete( memo );
      break;

   case K_CTRL_Y:
      if( memo->count > 1 )
         memoRemoveLine( memo, memo->line );
      else
         memo->lines[ 0 ][ 0 ] = '\0';

      memo->col = 0;
      edited    = T;
      break;

   case AK_SH_INS:
      memoPaste( memo, GtGetClipboard() );
      edited = T;
      break;

   default:
      if( !*text )
         return CE_IGNORED;

      memoInsert( memo, text );
      edited = T;
      break;
   }

   memoScroll( ctrl );
   if( edited )
   {
      memo->changed = T;
      appChange( ctrl );
   }
   else
      ControlRefresh( ctrl );

   return CE_HANDLED;
}

static void memoRelease( Control *ctrl )
{
   MemoData *memo = ctrl->data;

   memoClear( memo );
   free( memo->text );
   free( memo );
}

static MemoData *memoOf( const Control *ctrl )
{
   return IIF( ctrl && ctrl->kind == CK_MEMO, ctrl->data, NULL );
}

xBool MemoGetChanged( const Control *memo )
{
   const MemoData *data = memoOf( memo );

   return IIF( data, data->changed, F );
}

int MemoGetCol( const Control *memo )
{
   const MemoData *data = memoOf( memo );

   if( !data )
      return 0;

   return memoCell( data->lines[ data->line ], data->col ) + 1;
}

int MemoGetLine( const Control *memo )
{
   const MemoData *data = memoOf( memo );

   return IIF( data, data->line + 1, 0 );
}

const char *MemoGetText( Control *memo )
{
   MemoData *data = memoOf( memo );
   size_t    size = 1;
   size_t    used = 0;

   if( !data )
      return NULL;

   for( int i = 0; i < data->count; ++i )
      size += strlen( data->lines[ i ] ) + 2;

   free( data->text );
   data->text = appGrab( size );
   for( int i = 0; i < data->count; ++i )
   {
      size_t length = strlen( data->lines[ i ] );

      memcpy( data->text + used, data->lines[ i ], length );
      used += length;
      if( i + 1 < data->count && data->crlf[ i ] )
         data->text[ used++ ] = '\r';

      if( i + 1 < data->count )
         data->text[ used++ ] = '\n';
   }

   data->text[ used ] = '\0';

   return data->text;
}

Control *MemoNew( int row, int col, int height, int width, const char *text, const ControlOpts *opts )
{
   Control  *ctrl = appControlNew( CK_MEMO, row, col, "", 0, opts );
   MemoData *memo = appGrab( sizeof( MemoData ) );

   memo->frame = opts && opts->frame;
   memoLoad( memo, text );
   ctrl->data     = memo;
   ctrl->height   = height;
   ctrl->width    = width;
   ctrl->canFocus = T;
   ctrl->display  = memoDisplay;
   ctrl->event    = memoEvent;
   ctrl->cursor   = memoCursor;
   ctrl->click    = memoClick;
   ctrl->scroll   = memoInfo;
   ctrl->seek     = memoSeek;
   ctrl->release  = memoRelease;

   return ctrl;
}

xBool MemoSetChanged( Control *memo, xBool changed )
{
   MemoData *data = memoOf( memo );

   if( !data )
      return F;

   data->changed = changed;

   return T;
}

xBool MemoSetText( Control *memo, const char *text )
{
   MemoData *data = memoOf( memo );

   if( !data )
      return F;

   memoLoad( data, text );
   data->changed = F;
   ControlRefresh( memo );

   return T;
}

xBool MemoInsert( Control *memo, const char *text )
{
   MemoData *data = memoOf( memo );

   if( !data || !text )
      return F;

   memoPaste( data, text );
   data->changed = T;
   appChange( memo );

   return T;
}
