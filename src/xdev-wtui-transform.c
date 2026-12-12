#include "xdev-wtui-internal.h"

int transformDecode( const char *text, uint32_t *out )
{
   size_t   length = strlen( text );
   size_t   offset = 0;
   uint32_t codepoint;
   int      count = 0;

   while( offset < length )
   {
      utf8Decode( text, length, &offset, &codepoint );
      out[ count++ ] = codepoint;
   }

   return count;
}

xBool transformIsDigit( uint32_t character )
{
   return character >= '0' && character <= '9';
}

uint32_t transformUpper( uint32_t character )
{
   if( character >= 'a' && character <= 'z' )
      return character - 0x20;

   if( character < 0xE0 )
      return character;

   if( character <= 0xFE )
      return IIF( character == 0xF7, character, character - 0x20 );

   if( character == 0xFF )
      return 0x178;

   if( character >= 0x100 && character <= 0x17F )
   {
      if( character == 0x131 )
         return 'I';

      if( character == 0x17F )
         return 'S';

      if( ( character >= 0x139 && character <= 0x148 ) || ( character >= 0x179 && character <= 0x17E ) )
         return IIF( character % 2 == 0, character - 1, character );

      if( character <= 0x137 || ( character >= 0x14A && character <= 0x177 ) )
         return IIF( character % 2 == 1, character - 1, character );

      return character;
   }

   if( character == 0x3C2 )
      return 0x3A3;

   if( character >= 0x3B1 && character <= 0x3C9 )
      return character - 0x20;

   if( character >= 0x430 && character <= 0x44F )
      return character - 0x20;

   if( character >= 0x450 && character <= 0x45F )
      return character - 0x50;

   return character;
}

uint32_t transformLower( uint32_t character )
{
   if( character >= 'A' && character <= 'Z' )
      return character + 0x20;

   if( character < 0xC0 )
      return character;

   if( character <= 0xDE )
      return IIF( character == 0xD7, character, character + 0x20 );

   if( character == 0x178 )
      return 0xFF;

   if( character >= 0x100 && character <= 0x17F )
   {
      if( character == 0x130 )
         return 'i';

      if( ( character >= 0x139 && character <= 0x148 ) || ( character >= 0x179 && character <= 0x17E ) )
         return IIF( character % 2 == 1, character + 1, character );

      if( character <= 0x137 || ( character >= 0x14A && character <= 0x177 ) )
         return IIF( character % 2 == 0, character + 1, character );

      return character;
   }

   if( character >= 0x391 && character <= 0x3A9 && character != 0x3A2 )
      return character + 0x20;

   if( character >= 0x410 && character <= 0x42F )
      return character + 0x20;

   if( character >= 0x400 && character <= 0x40F )
      return character + 0x50;

   return character;
}

xBool transformIsTemplate( uint32_t character )
{
   return character < 0x80 && strchr( "!#9aAlLnNxXyY", ( int )character ) != NULL;
}

static xBool transformIsNumberSlot( uint32_t character )
{
   return character == '9' || character == '#' || character == '$' || character == '*';
}

const char *transformParse( const char *picture, char *functions, int *width, xBool *blankZero )
{
   char *function = functions;

   *width     = 0;
   *blankZero = F;
   *function  = 0;
   if( *picture != '@' )
      return picture;

   ++picture;
   while( *picture && *picture != ' ' )
   {
      char letter = ( char )toupper( ( unsigned char )*picture++ );

      if( letter == 'S' )
      {
         int size = 0;

         while( isdigit( ( unsigned char )*picture ) )
         {
            size = IIF( size < 100000000, size * 10 + *picture - '0', size );
            ++picture;
         }

         if( size > 0 )
            *width = size;
      }
      else if( letter == 'Z' )
         *blankZero = T;
      else if( function - functions < TRANSFORM_FUNCTIONS - 1 )
         *function++ = letter;
   }

   *function = 0;

   return IIF( *picture, picture + 1, picture );
}

uint32_t *transformMask( const char *picture, char *functions, int *width, xBool *blankZero, int *maskLength )
{
   const char *mask  = transformParse( IIF( picture, picture, "" ), functions, width, blankZero );
   uint32_t   *chars = xgrab( ( strlen( mask ) + 1 ) * sizeof( uint32_t ) );

   *maskLength = transformDecode( mask, chars );

   return chars;
}

uint32_t *transformDateMask( uint32_t slot, int *length )
{
   const char *format = SetC( _SET_DATEFORMAT, NULL );
   uint32_t   *mask   = xgrab( ( strlen( format ) + 1 ) * sizeof( uint32_t ) );

   *length = transformDecode( format, mask );
   for( int i = 0; i < *length; ++i )
   {
      if( mask[ i ] < 0x80 && strchr( "DdMmYy", ( int )mask[ i ] ) )
         mask[ i ] = slot;
   }

   return mask;
}

void transformBritish( uint32_t *chars, int length )
{
   if( length >= 5 )
   {
      uint32_t swap[ 2 ] = { chars[ 0 ], chars[ 1 ] };

      chars[ 0 ] = chars[ 3 ];
      chars[ 1 ] = chars[ 4 ];
      chars[ 3 ] = swap[ 0 ];
      chars[ 4 ] = swap[ 1 ];
   }
}

int transformText( const uint32_t *value, int count, const char *functions, const uint32_t *mask, int maskLength, uint32_t *out )
{
   xBool upper  = strchr( functions, '!' ) != NULL;
   xBool remain = strchr( functions, 'R' ) != NULL;
   int   used   = 0;
   int   length = 0;

   if( maskLength == 0 )
   {
      for( ; used < count; ++used )
         out[ length++ ] = IIF( upper, transformUpper( value[ used ] ), value[ used ] );

      return length;
   }

   for( int i = 0; i < maskLength; ++i )
   {
      uint32_t picture = mask[ i ];

      if( used < count )
      {
         uint32_t character = value[ used++ ];

         switch( picture )
         {
         case '!':
            out[ length++ ] = transformUpper( character );
            break;

         case '#':
         case '9':
         case 'a':
         case 'A':
         case 'l':
         case 'L':
         case 'n':
         case 'N':
         case 'x':
         case 'X':
            out[ length++ ] = IIF( upper, transformUpper( character ), character );
            break;

         case 'y':
         case 'Y':
            out[ length++ ] = IIF( character == 't' || character == 'T' || character == 'y' || character == 'Y', 'Y', 'N' );
            break;

         default:
            out[ length++ ] = picture;
            if( remain )
               --used;
         }
      }
      else if( !remain )
         break;
      else
         out[ length++ ] = IIF( transformIsTemplate( picture ), ' ', picture );
   }

   if( remain && used == 0 )
   {
      for( ; used < count; ++used )
         out[ length++ ] = IIF( upper, transformUpper( value[ used ] ), value[ used ] );
   }

   return length;
}

void transformStr( double value, int width, int decimals, char *out )
{
   int length =
      IIF( isfinite( value ), snprintf( out, ( size_t )width + 1, "%*.*f", width, decimals, Round( value, decimals ) ), width + 1 );

   if( length > width )
   {
      memset( out, '*', ( size_t )width );
      out[ width ] = 0;
   }
}

void transformNumberSize( double value, int *width, int *decimals )
{
   *width    = IIF( value >= 1e10 || value <= -1e9, 20, 10 );
   *decimals = 0;
   if( Set( _SET_FIXED, NIL ) || value != floor( value ) )
      *decimals = Set( _SET_DECIMALS, NIL );

   if( *decimals )
      *width += *decimals + 1;
}

uint32_t *transformNumber( double value, const char *functions, xBool blankZero, const uint32_t *mask, int maskLength, int *length )
{
   xBool     exchange = strchr( functions, 'E' ) != NULL;
   int       width    = 0;
   int       decimals = 0;
   int       count    = 0;
   int       offset   = 0;
   int       i;
   double    shown = value;
   char     *text;
   uint32_t *out;

   for( i = 0; i < maskLength; ++i )
   {
      if( mask[ i ] == '.' )
      {
         while( ++i < maskLength )
         {
            if( transformIsNumberSlot( mask[ i ] ) )
            {
               ++width;
               ++decimals;
            }
         }

         if( decimals )
            ++width;

         break;
      }

      if( transformIsNumberSlot( mask[ i ] ) )
         ++width;
   }

   if( width == 0 )
      transformNumberSize( value, &width, &decimals );
   else if( decimals > 0 && width - decimals == 1 )
   {
      count = 1;
      ++width;
   }

   if( ( strchr( functions, 'X' ) || strchr( functions, '(' ) || strchr( functions, ')' ) ) && value < 0 )
      shown = -value;

   if( value != 0 )
      blankZero = F;

   text = xgrab( ( size_t )width + 8 );
   transformStr( shown, width, decimals, text );
   if( count )
   {
      --width;
      if( *text != '0' )
      {
         memset( text + 1, '*', ( size_t )width );
         *text = '.';
      }
      else
         memmove( text, text + 1, ( size_t )width );

      text[ width ] = 0;
   }

   out = xgrab( ( size_t )( IIF( maskLength > width, maskLength, width ) + 5 ) * sizeof( uint32_t ) );
   if( maskLength == 0 )
   {
      xBool done = F;

      for( i = 0; i < width; ++i )
      {
         out[ i ] = ( unsigned char )text[ i ];
         if( exchange && !done && text[ i ] == '.' )
         {
            out[ i ] = ',';
            done     = T;
         }
      }
   }
   else
   {
      count = 0;
      for( i = 0; i < maskLength; ++i )
      {
         uint32_t picture = mask[ i ];

         if( picture == '9' || picture == '#' )
            out[ i ] = IIF( count < width, ( unsigned char )text[ count++ ], ' ' );
         else if( picture == '$' || picture == '*' )
         {
            out[ i ] = ' ';
            if( count < width )
            {
               out[ i ] = IIF( text[ count ] == ' ', picture, ( unsigned char )text[ count ] );
               ++count;
            }
         }
         else if( picture == '.' && count < width )
         {
            out[ i ] = IIF( exchange, ',', '.' );
            ++count;
         }
         else if( picture == ',' && i > 0 && count < width )
         {
            if( transformIsDigit( out[ i - 1 ] ) )
               out[ i ] = IIF( exchange, '.', ',' );
            else
            {
               out[ i ] = out[ i - 1 ];
               if( out[ i - 1 ] == '-' )
                  out[ i - 1 ] = IIF( i > 1 && out[ i - 2 ] != '$', out[ i - 2 ], ' ' );
            }
         }
         else
            out[ i ] = picture;
      }
   }

   if( value < 0 )
   {
      if( strchr( functions, ')' ) )
      {
         int first = 0;

         if( maskLength > 0 && i > 1 && mask[ 0 ] == out[ 0 ] && ( mask[ 0 ] == '*' || mask[ 0 ] == '$' ) && out[ 1 ] == ' ' )
            ++first;

         while( first + 1 < i && out[ first + 1 ] == ' ' )
            ++first;

         out[ first ] = '(';
         out[ i++ ]   = ')';
      }
      else if( strchr( functions, '(' ) )
      {
         out[ 0 ]   = '(';
         out[ i++ ] = ')';
         offset     = 1;
      }

      if( strchr( functions, 'X' ) )
      {
         out[ i++ ] = ' ';
         out[ i++ ] = 'D';
         out[ i++ ] = 'B';
      }
   }
   else if( strchr( functions, 'C' ) && value > 0 )
   {
      out[ i++ ] = ' ';
      out[ i++ ] = 'C';
      out[ i++ ] = 'R';
   }

   if( blankZero )
   {
      for( int j = 0; j < i; ++j )
         out[ j ] = ' ';
   }
   else if( strchr( functions, 'B' ) )
   {
      int first = offset;

      while( first < i && out[ first ] == ' ' )
         ++first;

      if( first > offset && first < i )
      {
         memmove( &out[ offset ], &out[ first ], ( size_t )( i - first ) * sizeof( uint32_t ) );
         for( int j = offset + i - first; j < i; ++j )
            out[ j ] = ' ';
      }
   }

   xfree( text );
   *length = i;

   return out;
}

int transformDate( int date, xBool british, uint32_t *out )
{
   char text[ 48 ];
   int  length;

   wtuiDateFormat( date, SetC( _SET_DATEFORMAT, NULL ), text );
   length = transformDecode( text, out );

   if( british )
      transformBritish( out, length );

   return length;
}

int transformLogical( xBool value, xBool remain, const uint32_t *mask, int maskLength, uint32_t *out )
{
   xBool done   = F;
   int   length = 0;

   for( int i = 0; i <= maskLength; ++i )
   {
      uint32_t picture;

      if( i < maskLength )
         picture = mask[ i ];
      else if( !done )
         picture = 'L';
      else
         break;

      if( picture == 'y' || picture == 'Y' )
      {
         out[ length++ ] = IIF( done, ' ', IIF( value, 'Y', 'N' ) );
         done            = T;
      }
      else if( picture == '#' || picture == 'l' || picture == 'L' )
      {
         out[ length++ ] = IIF( done, ' ', IIF( value, 'T', 'F' ) );
         done            = T;
      }
      else
         out[ length++ ] = picture;

      if( !remain )
         break;
   }

   return length;
}

static const char *transformFinish( char **text, uint32_t *chars, int length, const char *functions, xBool blankZero, int width )
{
   char *p;

   if( blankZero )
   {
      for( int i = 0; i < length; ++i )
         chars[ i ] = ' ';
   }
   else if( strchr( functions, 'B' ) )
   {
      int first = 0;

      while( first < length && chars[ first ] == ' ' )
         ++first;

      if( first > 0 && first < length )
      {
         memmove( chars, &chars[ first ], ( size_t )( length - first ) * sizeof( uint32_t ) );
         for( int i = length - first; i < length; ++i )
            chars[ i ] = ' ';
      }
   }

   length = IIF( width > 0 && length > width, width, length );
   *text  = xrealloc( *text, ( size_t )length * 4 + 1 );
   p      = *text;
   for( int i = 0; i < length; ++i )
      p += utf8Encode( p, chars[ i ] );

   *p = 0;
   xfree( chars );

   return *text;
}

const char *TransformC( const char *value, const char *picture )
{
   static char *text;
   char         functions[ TRANSFORM_FUNCTIONS ];
   int          width;
   int          maskLength;
   int          count;
   int          length;
   xBool        blankZero;
   uint32_t    *mask = transformMask( picture, functions, &width, &blankZero, &maskLength );
   uint32_t    *chars;
   uint32_t    *out;

   value = IIF( value, value, "" );
   chars = xgrab( ( strlen( value ) + 1 ) * sizeof( uint32_t ) );
   count = transformDecode( value, chars );
   if( strchr( functions, 'D' ) || strchr( functions, 'E' ) )
   {
      xfree( mask );
      mask = transformDateMask( 'X', &maskLength );
   }

   out    = xgrab( ( size_t )( maskLength + count + 1 ) * sizeof( uint32_t ) );
   length = transformText( chars, count, functions, mask, maskLength, out );
   if( strchr( functions, 'E' ) )
      transformBritish( out, length );

   xfree( chars );
   xfree( mask );

   return transformFinish( &text, out, length, functions, blankZero, width );
}

const char *TransformD( int value, const char *picture )
{
   static char *text;
   char         functions[ TRANSFORM_FUNCTIONS ];
   int          width;
   int          maskLength;
   int          length;
   xBool        blankZero;
   uint32_t    *mask = transformMask( picture, functions, &width, &blankZero, &maskLength );
   uint32_t    *out  = xgrab( 40 * sizeof( uint32_t ) );

   xfree( mask );
   length = transformDate( value, strchr( functions, 'E' ) != NULL, out );

   return transformFinish( &text, out, length, functions, blankZero, width );
}

const char *TransformL( xBool value, const char *picture )
{
   static char *text;
   char         functions[ TRANSFORM_FUNCTIONS ];
   int          width;
   int          maskLength;
   int          length;
   xBool        blankZero;
   uint32_t    *mask = transformMask( picture, functions, &width, &blankZero, &maskLength );
   uint32_t    *out  = xgrab( ( size_t )( maskLength + 2 ) * sizeof( uint32_t ) );

   length = transformLogical( value, strchr( functions, 'R' ) != NULL, mask, maskLength, out );
   xfree( mask );

   return transformFinish( &text, out, length, functions, blankZero, width );
}

const char *TransformN( double value, const char *picture )
{
   static char *text;
   char         functions[ TRANSFORM_FUNCTIONS ];
   int          width;
   int          maskLength;
   int          length;
   xBool        blankZero;
   uint32_t    *mask = transformMask( picture, functions, &width, &blankZero, &maskLength );
   uint32_t    *out;

   if( strchr( functions, 'D' ) )
   {
      xfree( mask );
      mask = transformDateMask( '9', &maskLength );
   }

   out = transformNumber( value, functions, blankZero, mask, maskLength, &length );
   xfree( mask );

   return transformFinish( &text, out, length, "", F, width );
}

void DevOutPictC( const char *value, const char *picture, const char *color )
{
   DevOut( TransformC( value, picture ), color );
}

void DevOutPictD( int value, const char *picture, const char *color )
{
   DevOut( TransformD( value, picture ), color );
}

void DevOutPictL( xBool value, const char *picture, const char *color )
{
   DevOut( TransformL( value, picture ), color );
}

void DevOutPictN( double value, const char *picture, const char *color )
{
   DevOut( TransformN( value, picture ), color );
}
