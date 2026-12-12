#include "xdev-wtui-classes-internal.h"
#include "xdev-inkey.h"
#include "xdev-set.h"
#include "xdev-setcursor.h"

#define TEXTEDIT_RAW 0x110000

#define TEXTEDIT_UNDO 64

typedef struct
{
   uint32_t *chars;
   int       length;
   int       cursor;
   int       anchor;
} TextEditState;

typedef struct
{
   uint32_t     *chars;
   int           length;
   int           capacity;
   int           cursor;
   int           anchor;
   int           wanted;
   int           firstLine;
   int           firstCol;
   int           top;
   int           left;
   int           rows;
   int           cols;
   int           tabSize;
   xBool         editMode;
   xBool         insert;
   xBool         saved;
   xBool         finished;
   xBool         drag;
   xBool         typing;
   TextEditState undo[ TEXTEDIT_UNDO ];
   int           undoCount;
   TextEditState redo[ TEXTEDIT_UNDO ];
   int           redoCount;
   char          standard[ CLRSTR_LEN ];
   char          marked[ CLRSTR_LEN ];
} TextEditText;

static uint32_t *texteditDecode( const char *text, int *count )
{
   size_t    length = strlen( text );
   size_t    offset = 0;
   uint32_t *chars  = xgrab( ( length + 1 ) * sizeof( uint32_t ) );
   int       used   = 0;

   while( offset < length )
   {
      size_t   at = offset;
      uint32_t character;

      if( !utf8Decode( text, length, &offset, &character ) )
      {
         character = TEXTEDIT_RAW + ( unsigned char )text[ at ];
         offset    = at + 1;
      }

      if( ( character == 0x8D || character == TEXTEDIT_RAW + 0x8D ) && offset < length && text[ offset ] == '\n' )
      {
         ++offset;
         continue;
      }

      if( character == '\r' )
      {
         if( offset < length && text[ offset ] == '\n' )
            ++offset;

         character = '\n';
      }

      chars[ used++ ] = character;
   }

   *count = used;

   return chars;
}

static char *texteditEncode( const TextEditText *edit, int from, int to, const char *eol )
{
   size_t eolLength = strlen( eol );
   char  *text      = xgrab( ( size_t )( to - from ) * IIF( eolLength > 4, eolLength, 4 ) + 1 );
   char  *p         = text;

   for( int i = from; i < to; ++i )
   {
      uint32_t character = edit->chars[ i ];

      if( character == '\n' )
      {
         memcpy( p, eol, eolLength );
         p += eolLength;
      }
      else if( character >= TEXTEDIT_RAW )
         *p++ = ( char )( character - TEXTEDIT_RAW );
      else
         p += utf8Encode( p, character );
   }

   *p = '\0';

   return text;
}

static int texteditLineStart( const TextEditText *edit, int index )
{
   while( index > 0 && edit->chars[ index - 1 ] != '\n' )
      --index;

   return index;
}

static int texteditLineEnd( const TextEditText *edit, int index )
{
   while( index < edit->length && edit->chars[ index ] != '\n' )
      ++index;

   return index;
}

static int texteditWidth( const TextEditText *edit, uint32_t character, int col )
{
   return IIF( character == '\t', edit->tabSize - col % edit->tabSize, 1 );
}

static int texteditColumn( const TextEditText *edit, int index )
{
   int col = 0;

   for( int i = texteditLineStart( edit, index ); i < index; ++i )
      col += texteditWidth( edit, edit->chars[ i ], col );

   return col;
}

static int texteditIndexAt( const TextEditText *edit, int start, int col )
{
   int index = start;
   int at    = 0;

   while( index < edit->length && edit->chars[ index ] != '\n' )
   {
      int width = texteditWidth( edit, edit->chars[ index ], at );

      if( at + width > col )
         break;

      at += width;
      ++index;
   }

   return index;
}

static int texteditVertical( TextEditText *edit, int index, int lines )
{
   if( edit->wanted < 0 )
      edit->wanted = texteditColumn( edit, index );

   for( ; lines < 0; ++lines )
   {
      int start = texteditLineStart( edit, index );

      if( start == 0 )
         break;

      index = texteditIndexAt( edit, texteditLineStart( edit, start - 1 ), edit->wanted );
   }

   for( ; lines > 0; --lines )
   {
      int end = texteditLineEnd( edit, index );

      if( end == edit->length )
         break;

      index = texteditIndexAt( edit, end + 1, edit->wanted );
   }

   return index;
}

static xBool texteditBlank( uint32_t character )
{
   return IIF( character == ' ' || character == '\t' || character == '\n', T, F );
}

static int texteditWordRight( const TextEditText *edit, int index )
{
   while( index < edit->length && !texteditBlank( edit->chars[ index ] ) )
      ++index;

   while( index < edit->length && texteditBlank( edit->chars[ index ] ) )
      ++index;

   return index;
}

static int texteditWordLeft( const TextEditText *edit, int index )
{
   while( index > 0 && texteditBlank( edit->chars[ index - 1 ] ) )
      --index;

   while( index > 0 && !texteditBlank( edit->chars[ index - 1 ] ) )
      --index;

   return index;
}

static int texteditAt( const TextEditText *edit, int row, int col )
{
   int start = edit->firstLine;

   row = MAX( 0, MIN( row - edit->top, edit->rows - 1 ) );
   col = MAX( 0, MIN( col - edit->left, edit->cols - 1 ) ) + edit->firstCol;
   for( ; row > 0; --row )
   {
      int end = texteditLineEnd( edit, start );

      if( end == edit->length )
         break;

      start = end + 1;
   }

   return texteditIndexAt( edit, start, col );
}

static xBool texteditMarked( const TextEditText *edit, int *from, int *to )
{
   xBool marked = IIF( edit->anchor >= 0 && edit->anchor != edit->cursor, T, F );

   *from = IIF( marked && edit->anchor < edit->cursor, edit->anchor, edit->cursor );
   *to   = IIF( marked && edit->anchor > edit->cursor, edit->anchor, edit->cursor );

   return marked;
}

static void texteditFlush( const TextEditText *edit, int row, int col, char *text, char **p, xBool marked )
{
   if( *p == text )
      return;

   **p = '\0';
   classesWrite( edit->top + row, edit->left + col, text, IIF( marked, edit->marked, edit->standard ) );
   *p = text;
}

static void texteditDisplay( const TextEditText *edit )
{
   char *text      = xgrab( ( size_t )edit->cols * 4 + 1 );
   int   last      = edit->firstCol + edit->cols;
   int   start     = edit->firstLine;
   int   cursorRow = 0;
   int   cursorCol = edit->firstCol;
   int   from, to;

   texteditMarked( edit, &from, &to );
   DispBegin();
   for( int row = 0; row < edit->rows; ++row )
   {
      char *p      = text;
      int   col    = 0;
      int   cells  = 0;
      int   run    = 0;
      xBool marked = F;

      for( int index = start; start >= 0 && col < last; ++index )
      {
         xBool    end       = IIF( index == edit->length || edit->chars[ index ] == '\n', T, F );
         uint32_t character = IIF( end, ' ', edit->chars[ index ] );
         int      width     = IIF( end, 1, texteditWidth( edit, character, col ) );
         xBool    inside    = IIF( index >= from && index < to, T, F );

         if( index == edit->cursor )
         {
            cursorRow = row;
            cursorCol = col;
         }

         if( end && !inside )
            break;

         if( character >= TEXTEDIT_RAW )
            character = 0xFFFD;
         else if( character < ' ' )
            character = ' ';

         for( ; width > 0 && col < last; --width, ++col )
         {
            if( col < edit->firstCol )
               continue;

            if( inside != marked )
            {
               texteditFlush( edit, row, run, text, &p, marked );
               run    = cells;
               marked = inside;
            }

            p += utf8Encode( p, character );
            ++cells;
         }

         if( end )
            break;
      }

      if( marked )
      {
         texteditFlush( edit, row, run, text, &p, T );
         run = cells;
      }

      for( ; cells < edit->cols; ++cells )
         *p++ = ' ';

      texteditFlush( edit, row, run, text, &p, F );
      if( start >= 0 )
      {
         int end = texteditLineEnd( edit, start );

         start = IIF( end < edit->length, end + 1, -1 );
      }
   }

   SetPos( edit->top + cursorRow, edit->left + cursorCol - edit->firstCol );
   DispEnd();
   xfree( text );
}

static void texteditClamp( TextEditText *edit )
{
   int start = texteditLineStart( edit, edit->cursor );
   int col   = texteditColumn( edit, edit->cursor );
   int lines = 0;

   edit->firstLine = texteditLineStart( edit, MIN( edit->firstLine, edit->length ) );
   if( start < edit->firstLine )
      edit->firstLine = start;

   for( int i = edit->firstLine; i < start; ++i )
   {
      if( edit->chars[ i ] == '\n' )
         ++lines;
   }

   for( ; lines >= edit->rows; --lines )
      edit->firstLine = texteditLineEnd( edit, edit->firstLine ) + 1;

   if( col < edit->firstCol )
      edit->firstCol = col;
   else if( col > edit->firstCol + edit->cols - 1 )
      edit->firstCol = col - edit->cols + 1;
}

static void texteditStatesFree( TextEditState *states, int *count )
{
   for( int i = 0; i < *count; ++i )
      xfree( states[ i ].chars );

   *count = 0;
}

static void texteditKeep( const TextEditText *edit, TextEditState *states, int *count )
{
   TextEditState *state;

   if( *count == TEXTEDIT_UNDO )
   {
      xfree( states[ 0 ].chars );
      memmove( &states[ 0 ], &states[ 1 ], ( TEXTEDIT_UNDO - 1 ) * sizeof( TextEditState ) );
      --*count;
   }

   state        = &states[ ( *count )++ ];
   state->chars = xgrab( ( size_t )( edit->length + 1 ) * sizeof( uint32_t ) );
   memcpy( state->chars, edit->chars, ( size_t )edit->length * sizeof( uint32_t ) );
   state->length = edit->length;
   state->cursor = edit->cursor;
   state->anchor = edit->anchor;
}

static void texteditStep( TextEditText *edit, TextEditState *from, int *fromCount, TextEditState *to, int *toCount )
{
   TextEditState *state;

   if( !*fromCount )
      return;

   texteditKeep( edit, to, toCount );
   state = &from[ --*fromCount ];
   xfree( edit->chars );
   edit->chars    = state->chars;
   edit->length   = state->length;
   edit->capacity = state->length + 1;
   edit->cursor   = state->cursor;
   edit->anchor   = state->anchor;
}

static void texteditChange( TextEditText *edit, xBool typing )
{
   if( !( typing && edit->typing ) )
      texteditKeep( edit, edit->undo, &edit->undoCount );

   texteditStatesFree( edit->redo, &edit->redoCount );
   edit->typing = typing;
}

static void texteditReplace( TextEditText *edit, int from, int to, const uint32_t *chars, int count )
{
   int length = edit->length - ( to - from ) + count;

   if( length + 1 > edit->capacity )
   {
      edit->capacity = length + 256;
      edit->chars    = xrealloc( edit->chars, ( size_t )edit->capacity * sizeof( uint32_t ) );
   }

   memmove( &edit->chars[ from + count ], &edit->chars[ to ], ( size_t )( edit->length - to ) * sizeof( uint32_t ) );
   if( count )
      memcpy( &edit->chars[ from ], chars, ( size_t )count * sizeof( uint32_t ) );

   edit->length = length;
   edit->cursor = from + count;
   edit->anchor = -1;
}

static void texteditDelete( TextEditText *edit, int from, int to )
{
   if( to <= from )
      return;

   texteditChange( edit, F );
   texteditReplace( edit, from, to, NULL, 0 );
}

static void texteditType( TextEditText *edit, uint32_t character )
{
   int   from, to;
   xBool marked = texteditMarked( edit, &from, &to );

   if( !marked && !edit->insert && character != '\n' && to < edit->length && edit->chars[ to ] != '\n' )
      ++to;

   texteditChange( edit, IIF( !marked && !texteditBlank( character ), T, F ) );
   texteditReplace( edit, from, to, &character, 1 );
}

static void texteditCopy( const TextEditText *edit )
{
   int   from, to;
   char *text;

   if( !texteditMarked( edit, &from, &to ) )
      return;

   text = texteditEncode( edit, from, to, Eol( NULL ) );
   GtSetClipboard( text );
   xfree( text );
}

static void texteditPaste( TextEditText *edit )
{
   const char *text = GtGetClipboard();
   uint32_t   *chars;
   int         count;
   int         from, to;

   if( !text || !*text )
      return;

   chars = texteditDecode( text, &count );
   texteditMarked( edit, &from, &to );
   texteditChange( edit, F );
   texteditReplace( edit, from, to, chars, count );
   xfree( chars );
}

static int texteditKx( int extended, int key, int *flags )
{
   static const int keypad[ 10 ] = { KX_INS, KX_END, KX_DOWN, KX_PGDN, KX_LEFT, KX_CENTER, KX_RIGHT, KX_HOME, KX_UP, KX_PGUP };
   static const int plain[][ 2 ] = {
      { K_UP,    KX_UP    },
      { K_DOWN,  KX_DOWN  },
      { K_LEFT,  KX_LEFT  },
      { K_RIGHT, KX_RIGHT },
      { K_HOME,  KX_HOME  },
      { K_END,   KX_END   },
      { K_PGUP,  KX_PGUP  },
      { K_PGDN,  KX_PGDN  },
      { K_INS,   KX_INS   },
      { K_DEL,   KX_DEL   },
      { K_BS,    KX_BS    },
      { K_TAB,   KX_TAB   },
      { K_ENTER, KX_ENTER },
      { K_ESC,   KX_ESC   }
   };
   static const int held[][ 2 ] = {
      { K_CTRL_LEFT,  KX_LEFT  },
      { K_CTRL_RIGHT, KX_RIGHT },
      { K_CTRL_HOME,  KX_HOME  },
      { K_CTRL_END,   KX_END   },
      { K_CTRL_PGUP,  KX_PGUP  },
      { K_CTRL_PGDN,  KX_PGDN  },
      { K_CTRL_INS,   KX_INS   }
   };

   if( INKEY_ISKEY( extended ) )
   {
      int value = INKEY_VALUE( extended );

      if( value >= '0' && value <= '9' && ( *flags & KF_KEYPAD ) && ( *flags & KF_CTRL ) )
         return keypad[ value - '0' ];

      return IIF( value < 32, value, 0 );
   }

   if( INKEY_ISEXT( extended ) && !INKEY_ISUNICODE( extended ) && !INKEY_ISCHAR( extended ) )
      return 0;

   for( size_t i = 0; i < sizeof( plain ) / sizeof( plain[ 0 ] ); ++i )
   {
      if( key == plain[ i ][ 0 ] )
         return plain[ i ][ 1 ];
   }

   for( size_t i = 0; i < sizeof( held ) / sizeof( held[ 0 ] ); ++i )
   {
      if( key == held[ i ][ 0 ] )
      {
         *flags |= KF_CTRL;
         return held[ i ][ 1 ];
      }
   }

   return 0;
}

static int texteditLetter( int extended, int flags )
{
   int value;

   if( !( flags & KF_CTRL ) || ( flags & KF_ALT ) ||
       !( INKEY_ISKEY( extended ) || INKEY_ISUNICODE( extended ) || INKEY_ISCHAR( extended ) ) )
      return 0;

   value = INKEY_VALUE( extended );
   if( value >= 1 && value <= 26 && !INKEY_ISKEY( extended ) )
      value += 'a' - 1;
   else if( value >= 'A' && value <= 'Z' )
      value += 'a' - 'A';

   return IIF( value >= 'a' && value <= 'z', value, 0 );
}

static uint32_t texteditCharacter( int extended, int key, int flags )
{
   int held  = flags & ( KF_CTRL | KF_ALT );
   int value = IIF( INKEY_ISEXT( extended ), INKEY_VALUE( extended ), key );

   if( INKEY_ISUNICODE( extended ) )
      return IIF( ( held == 0 || held == ( KF_CTRL | KF_ALT ) ) && value >= 32 && value != 127, ( uint32_t )value, 0 );

   if( INKEY_ISEXT( extended ) && !INKEY_ISKEY( extended ) )
      value = key;

   return IIF( held == 0 && value >= 32 && value < 127, ( uint32_t )value, 0 );
}

static void texteditGo( TextEditText *edit, int index, xBool mark )
{
   if( !mark )
      edit->anchor = -1;
   else if( edit->anchor < 0 )
      edit->anchor = edit->cursor;

   edit->cursor = index;
}

static xBool texteditKey( TextEditText *edit, int extended )
{
   int      key    = inkeyKeyStd( extended );
   int      flags  = IIF( INKEY_ISEXT( extended ) && !INKEY_ISMOUSEPOS( extended ), INKEY_FLAGS( extended ), 0 );
   int      kx     = texteditKx( extended, key, &flags );
   int      letter = texteditLetter( extended, flags );
   xBool    mark   = IIF( flags & KF_SHIFT, T, F );
   xBool    ctrl   = IIF( flags & KF_CTRL, T, F );
   xBool    typing = edit->typing;
   int      wanted = edit->wanted;
   int      from, to;
   xBool    marked = texteditMarked( edit, &from, &to );
   int      target = edit->cursor;
   uint32_t character;

   if( key == K_LBUTTONUP )
      edit->drag = F;

   if( key == K_LBUTTONUP || ( key == K_MOUSEMOVE && !edit->drag ) )
      return F;

   edit->wanted = -1;
   edit->typing = F;

   switch( key )
   {
   case K_MOUSEMOVE:
      target = texteditAt( edit, MRow(), MCol() );
      if( MRow() < edit->top || MRow() >= edit->top + edit->rows )
         target = texteditVertical( edit, target, IIF( MRow() < edit->top, -1, 1 ) );

      edit->wanted = -1;
      texteditGo( edit, target, T );
      return T;

   case K_LBUTTONDOWN:
   case K_LDBLCLK:
      if( MRow() < edit->top || MRow() >= edit->top + edit->rows || MCol() < edit->left || MCol() >= edit->left + edit->cols )
         return F;

      target = texteditAt( edit, MRow(), MCol() );
      if( key == K_LBUTTONDOWN )
      {
         texteditGo( edit, target, mark );
         edit->drag = T;
         return T;
      }

      for( from = target; from > 0 && !texteditBlank( edit->chars[ from - 1 ] ); --from )
         ;

      for( to = target; to < edit->length && !texteditBlank( edit->chars[ to ] ); ++to )
         ;

      edit->anchor = from;
      edit->cursor = to;
      return T;

   case K_MWFORWARD:
   case K_MWBACKWARD:
      edit->wanted = wanted;
      texteditGo( edit, texteditVertical( edit, edit->cursor, IIF( key == K_MWFORWARD, -3, 3 ) ), F );
      return T;

   default:
      break;
   }

   switch( letter )
   {
   case 'a':
      edit->anchor = 0;
      edit->cursor = edit->length;
      return T;

   case 'c':
      texteditCopy( edit );
      return F;

   case 'x':
      if( edit->editMode && marked )
      {
         texteditCopy( edit );
         texteditDelete( edit, from, to );
      }

      return T;

   case 'v':
      if( edit->editMode )
         texteditPaste( edit );

      return T;

   case 'z':
   case 'y':
      if( letter == 'z' && !mark )
         texteditStep( edit, edit->undo, &edit->undoCount, edit->redo, &edit->redoCount );
      else
         texteditStep( edit, edit->redo, &edit->redoCount, edit->undo, &edit->undoCount );

      return T;

   case 's':
      edit->saved    = T;
      edit->finished = T;
      return F;

   default:
      if( letter )
         return F;

      break;
   }

   switch( kx )
   {
   case KX_LEFT:
      target = IIF( ctrl, texteditWordLeft( edit, target ), IIF( marked && !mark, from, MAX( target - 1, 0 ) ) );
      break;

   case KX_RIGHT:
      target = IIF( ctrl, texteditWordRight( edit, target ), IIF( marked && !mark, to, MIN( target + 1, edit->length ) ) );
      break;

   case KX_UP:
   case KX_DOWN:
   case KX_PGUP:
   case KX_PGDN:
      edit->wanted = wanted;
      target =
         texteditVertical( edit, target, IIF( kx == KX_UP || kx == KX_PGUP, -1, 1 ) * IIF( kx == KX_UP || kx == KX_DOWN, 1, edit->rows ) );
      break;

   case KX_HOME:
      target = IIF( ctrl, 0, texteditLineStart( edit, target ) );
      break;

   case KX_END:
      target = IIF( ctrl, edit->length, texteditLineEnd( edit, target ) );
      break;

   case KX_ESC:
      edit->finished = T;
      return F;

   case KX_INS:
      if( ctrl )
         texteditCopy( edit );
      else if( mark && edit->editMode )
         texteditPaste( edit );
      else if( edit->editMode )
      {
         edit->insert = !edit->insert;
         SetCursor( IIF( edit->insert, SC_NORMAL, SC_SPECIAL1 ) );
      }

      return T;

   case KX_DEL:
   case KX_BS:
      if( !edit->editMode )
         return F;

      if( marked && mark && kx == KX_DEL )
         texteditCopy( edit );

      if( !marked && kx == KX_DEL )
         to = IIF( ctrl, texteditWordRight( edit, to ), MIN( to + 1, edit->length ) );
      else if( !marked )
         from = IIF( ctrl, texteditWordLeft( edit, from ), MAX( from - 1, 0 ) );

      texteditDelete( edit, from, to );
      return T;

   case KX_ENTER:
   case KX_TAB:
      if( edit->editMode && ( kx == KX_ENTER || !( mark || ctrl ) ) )
         texteditType( edit, IIF( kx == KX_ENTER, '\n', '\t' ) );

      return T;

   default:
      character = texteditCharacter( extended, key, flags );
      if( kx || !character || !edit->editMode )
         return F;

      edit->typing = typing;
      texteditType( edit, character );
      return T;
   }

   texteditGo( edit, target, mark );

   return T;
}

static const char *texteditResult( char **buffer, char *result )
{
   xfree( *buffer );
   *buffer = result;

   return result;
}

const char *TextEdit( const char *text, int top, int left, int bottom, int right, int editMode, int tabSize )
{
   static char *buffer;
   TextEditText edit;
   char        *result;
   char        *own;
   int          cursor;

   text   = IIF( text, text, "" );
   top    = IIF( top == NIL || top < 0, 0, top );
   left   = IIF( left == NIL || left < 0, 0, left );
   bottom = IIF( bottom == NIL || bottom > MaxRow(), MaxRow(), bottom );
   right  = IIF( right == NIL || right > MaxCol(), MaxCol(), right );
   if( bottom < top || right < left )
      return texteditResult( &buffer, xstrdup( text ) );

   own  = xstrdup( text );
   text = own;

   memset( &edit, 0, sizeof( edit ) );
   edit.top      = top;
   edit.left     = left;
   edit.rows     = bottom - top + 1;
   edit.cols     = right - left + 1;
   edit.tabSize  = IIF( tabSize == NIL || tabSize < 1, 4, tabSize );
   edit.editMode = IIF( editMode == NIL || editMode, T, F );
   edit.anchor   = -1;
   edit.wanted   = -1;
   edit.chars    = texteditDecode( text, &edit.length );
   edit.capacity = edit.length + 1;
   classesColor( SetColor( NULL ), 1, edit.standard, sizeof( edit.standard ) );
   classesColor( SetColor( NULL ), 2, edit.marked, sizeof( edit.marked ) );

   edit.insert = T;
   cursor      = SetCursor( NIL );
   SetCursor( SC_NORMAL );
   texteditDisplay( &edit );
   while( !edit.finished )
   {
      int extended = Inkey( 0, INKEY_ALL | INKEY_MWHEEL | INKEY_EXT );

      if( !INKEY_ISMOUSEPOS( extended ) && !INKEY_ISMOUSEKEY( extended ) && classesSetKey( inkeyKeyStd( extended ) ) )
         continue;

      if( texteditKey( &edit, extended ) )
      {
         texteditClamp( &edit );
         texteditDisplay( &edit );
      }
   }

   SetCursor( cursor );
   if( edit.saved )
   {
      result = texteditEncode( &edit, 0, edit.length, Eol( text ) );
      xfree( own );
   }
   else
      result = own;

   texteditStatesFree( edit.undo, &edit.undoCount );
   texteditStatesFree( edit.redo, &edit.redoCount );
   xfree( edit.chars );

   return texteditResult( &buffer, result );
}
