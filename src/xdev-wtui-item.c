#include "xdev-wtui-internal.h"

int setCancel = 1;

void *xgrab( size_t bytes )
{
   void *area = malloc( IIF( bytes, bytes, 1 ) );

   if( !area )
   {
      fputs( "xDev-WTUI: out of memory\n", stderr );
      exit( 1 );
   }

   return area;
}

void *xgrabz( size_t bytes )
{
   void *area = xgrab( bytes );

   memset( area, 0, IIF( bytes, bytes, 1 ) );

   return area;
}

void *xgrabArray( size_t count, size_t itemSize )
{
   if( itemSize && count > SIZE_MAX / itemSize )
   {
      fputs( "xDev-WTUI: out of memory\n", stderr );
      exit( 1 );
   }

   return xgrab( count * itemSize );
}

void *xmemdup( const void *source, size_t bytes )
{
   void *copy = xgrab( bytes );

   if( bytes != 0 && source != NULL )
      memcpy( copy, source, bytes );

   return copy;
}

char *xstrdup( const char *text )
{
   return ( char * )xmemdup( text, strlen( text ) + 1 );
}

void *xgrabzArray( size_t count, size_t itemSize )
{
   void *area = xgrabArray( count, itemSize );

   memset( area, 0, IIF( count * itemSize != 0, count * itemSize, 1 ) );

   return area;
}

void *xrealloc( void *area, size_t bytes )
{
   void *result = realloc( area, IIF( bytes, bytes, 1 ) );

   if( !result )
   {
      fputs( "xDev-WTUI: out of memory\n", stderr );
      exit( 1 );
   }

   return result;
}

void xfree( void *area )
{
   free( area );
}

void quitRaise( void )
{
   exit( ErrorLevel( NIL ) );
}

size_t utf8Encode( char *destination, uint32_t codepoint )
{
   unsigned char *p = ( unsigned char * )destination;

   if( codepoint > 0x10FFFF || ( codepoint >= 0xD800 && codepoint <= 0xDFFF ) )
      codepoint = 0xFFFD;

   if( codepoint < 0x80 )
   {
      p[ 0 ] = ( unsigned char )codepoint;
      return 1;
   }

   if( codepoint < 0x800 )
   {
      p[ 0 ] = ( unsigned char )( 0xC0 | ( codepoint >> 6 ) );
      p[ 1 ] = ( unsigned char )( 0x80 | ( codepoint & 0x3F ) );
      return 2;
   }

   if( codepoint < 0x10000 )
   {
      p[ 0 ] = ( unsigned char )( 0xE0 | ( codepoint >> 12 ) );
      p[ 1 ] = ( unsigned char )( 0x80 | ( ( codepoint >> 6 ) & 0x3F ) );
      p[ 2 ] = ( unsigned char )( 0x80 | ( codepoint & 0x3F ) );
      return 3;
   }

   p[ 0 ] = ( unsigned char )( 0xF0 | ( codepoint >> 18 ) );
   p[ 1 ] = ( unsigned char )( 0x80 | ( ( codepoint >> 12 ) & 0x3F ) );
   p[ 2 ] = ( unsigned char )( 0x80 | ( ( codepoint >> 6 ) & 0x3F ) );
   p[ 3 ] = ( unsigned char )( 0x80 | ( codepoint & 0x3F ) );

   return 4;
}

int utf8Decode( const char *source, size_t length, size_t *offset, uint32_t *codepoint )
{
   const unsigned char *bytes = ( const unsigned char * )source;
   size_t               index = *offset;
   uint32_t             value, minimum;
   unsigned int         count;

   if( index >= length )
      return 0;

   value      = bytes[ index++ ];
   *offset    = index;
   *codepoint = 0xFFFD;
   if( value < 0x80 )
   {
      *codepoint = value;
      return 1;
   }

   if( value >= 0xC2 && value <= 0xDF )
   {
      value &= 0x1F;
      minimum = 0x80;
      count   = 1;
   }
   else if( value >= 0xE0 && value <= 0xEF )
   {
      value &= 0x0F;
      minimum = 0x800;
      count   = 2;
   }
   else if( value >= 0xF0 && value <= 0xF4 )
   {
      value &= 0x07;
      minimum = 0x10000;
      count   = 3;
   }
   else
      return 0;

   if( length - index < count )
      return 0;

   for( unsigned int i = 0; i < count; ++i )
   {
      if( ( bytes[ index + i ] & 0xC0 ) != 0x80 )
         return 0;

      value = value << 6 | ( bytes[ index + i ] & 0x3F );
   }

   if( value < minimum || value > 0x10FFFF || ( value >= 0xD800 && value <= 0xDFFF ) )
      return 0;

   *offset    = index + count;
   *codepoint = value;

   return 1;
}

int utf8Validate( const char *source, size_t length )
{
   size_t   offset = 0;
   uint32_t codepoint;

   if( source == NULL )
      return length == 0;

   while( offset < length )
   {
      if( !utf8Decode( source, length, &offset, &codepoint ) )
         return 0;
   }

   return 1;
}

size_t utf8ToU16( const char *source, size_t length, uint16_t *destination, size_t capacity )
{
   size_t   offset = 0;
   size_t   count  = 0;
   uint32_t codepoint;

   if( source == NULL )
      return 0;

   while( offset < length )
   {
      utf8Decode( source, length, &offset, &codepoint );
      if( count < capacity && destination != NULL )
         destination[ count ] = ( uint16_t )IIF( codepoint <= 0xFFFF, codepoint, 0xFFFD );

      ++count;
   }

   return count;
}

uint16_t *utf8ToUtf16Alloc( const char *source, size_t length, size_t *resultLength )
{
   uint16_t *result = xgrabArray( length + 1, sizeof( uint16_t ) * 2 );
   size_t    offset = 0, count = 0;
   uint32_t  codepoint;

   while( offset < length )
   {
      utf8Decode( source, length, &offset, &codepoint );
      if( codepoint > 0xFFFF )
      {
         codepoint -= 0x10000;
         result[ count++ ] = ( uint16_t )( 0xD800 | ( codepoint >> 10 ) );
         result[ count++ ] = ( uint16_t )( 0xDC00 | ( codepoint & 0x3FF ) );
      }
      else
         result[ count++ ] = ( uint16_t )codepoint;
   }

   result[ count ] = 0;
   if( resultLength )
      *resultLength = count;

   return result;
}

char *utf16ToUtf8Alloc( const uint16_t *source, size_t length, size_t *resultLength )
{
   char  *result = xgrabArray( length + 1, 4 );
   size_t count  = 0;

   for( size_t i = 0; i < length; ++i )
   {
      uint32_t codepoint = source[ i ];

      if( codepoint >= 0xD800 && codepoint <= 0xDBFF && i + 1 < length && source[ i + 1 ] >= 0xDC00 && source[ i + 1 ] <= 0xDFFF )
      {
         codepoint = 0x10000 + ( ( codepoint - 0xD800 ) << 10 ) + ( source[ i + 1 ] - 0xDC00 );
         ++i;
      }

      count += utf8Encode( result + count, codepoint );
   }

   result[ count ] = '\0';
   if( resultLength )
      *resultLength = count;

   return result;
}

static ARRAYDATA *itemDrop( const ITEM *value )
{
   if( value->type == IT_STRING )
      xfree( value->value.string.text );
   else if( value->type == IT_ARRAY && --value->value.array->refs == 0 )
      return value->value.array;

   return NULL;
}

void ItemClear( ITEM *item )
{
   ITEM       value;
   ARRAYDATA *data;
   ARRAYDATA *parent = NULL;

   if( !item )
      return;

   value      = *item;
   item->type = IT_NIL;
   memset( &item->value, 0, sizeof( item->value ) );

   data = itemDrop( &value );
   while( data )
   {
      if( data->length > 0 )
      {
         ITEM      *slot  = &data->items[ --data->length ];
         ARRAYDATA *child = itemDrop( slot );

         if( child )
         {
            slot->value.array = parent;
            parent            = data;
            data              = child;
         }
      }
      else
      {
         xfree( data->items );
         xfree( data );
         data = parent;
         if( data )
            parent = data->items[ data->length ].value.array;
      }
   }
}

void ItemCopy( ITEM *destination, const ITEM *source )
{
   ITEM copy = ITEM_NIL_INIT;

   if( !destination || destination == source )
      return;

   if( source )
   {
      copy = *source;
      if( source->type == IT_STRING )
      {
         copy.value.string.text = xgrab( source->value.string.length + 1 );
         memcpy( copy.value.string.text, source->value.string.text, source->value.string.length + 1 );
      }
      else if( source->type == IT_ARRAY )
         ++copy.value.array->refs;
   }

   ItemClear( destination );
   *destination = copy;
}

ITEM *ItemNew( const ITEM *source )
{
   ITEM *item = xgrabz( sizeof( ITEM ) );

   if( source )
      ItemCopy( item, source );

   return item;
}

void ItemRelease( ITEM *item )
{
   if( item )
   {
      ItemClear( item );
      xfree( item );
   }
}

unsigned int ItemType( const ITEM *item )
{
   return IIF( item, item->type, IT_NIL );
}

static ITEM *itemTarget( ITEM *item )
{
   if( !item )
      return ItemNew( NULL );

   ItemClear( item );

   return item;
}

ITEM *ItemPutL( ITEM *item, int value )
{
   item                = itemTarget( item );
   item->type          = IT_LOGICAL;
   item->value.logical = value != 0;

   return item;
}

ITEM *ItemPutNI( ITEM *item, int value )
{
   return ItemPutNInt( item, value );
}

ITEM *ItemPutNInt( ITEM *item, int64_t value )
{
   item                = itemTarget( item );
   item->type          = IT_INTEGER;
   item->value.integer = value;

   return item;
}

ITEM *ItemPutND( ITEM *item, double value )
{
   item               = itemTarget( item );
   item->type         = IT_DOUBLE;
   item->value.number = value;

   return item;
}

ITEM *ItemPutD( ITEM *item, int date )
{
   item                = itemTarget( item );
   item->type          = IT_DATE;
   item->value.integer = date;

   return item;
}

ITEM *ItemPutC( ITEM *item, const char *value )
{
   return ItemPutCL( item, IIF( value, value, "" ), IIF( value, strlen( value ), 0 ) );
}

ITEM *ItemPutCL( ITEM *item, const char *value, size_t length )
{
   char *text = xgrab( length + 1 );

   memcpy( text, value, length );
   text[ length ] = '\0';

   return ItemPutCLPtr( item, text, length );
}

ITEM *ItemPutCLPtr( ITEM *item, char *value, size_t length )
{
   item                      = itemTarget( item );
   item->type                = IT_STRING;
   item->value.string.text   = value;
   item->value.string.length = length;

   return item;
}

ITEM *ItemPutStrUTF8( ITEM *item, const char *value )
{
   return ItemPutC( item, value );
}

ITEM *ItemPutPtr( ITEM *item, void *value )
{
   item                = itemTarget( item );
   item->type          = IT_POINTER;
   item->value.pointer = value;

   return item;
}

ITEM *ItemPutBlock( ITEM *item, ItemBlock block )
{
   item              = itemTarget( item );
   item->type        = IT_BLOCK;
   item->value.block = block;

   return item;
}

int ItemGetL( const ITEM *item )
{
   return item && item->type == IT_LOGICAL && item->value.logical;
}

int ItemGetNI( const ITEM *item )
{
   int64_t value = ItemGetNInt( item );

   return ( int )IIF( value < INT_MIN, INT_MIN, IIF( value > INT_MAX, INT_MAX, value ) );
}

int64_t ItemGetNInt( const ITEM *item )
{
   if( !item )
      return 0;

   if( item->type == IT_INTEGER )
      return item->value.integer;

   if( item->type == IT_DOUBLE && isfinite( item->value.number ) )
   {
      double number = item->value.number;

      if( number >= 9223372036854775808.0 )
         return INT64_MAX;

      if( number <= -9223372036854775808.0 )
         return INT64_MIN;

      return ( int64_t )number;
   }

   return 0;
}

double ItemGetND( const ITEM *item )
{
   if( !item )
      return 0.0;

   if( item->type == IT_DOUBLE )
      return item->value.number;

   return IIF( item->type == IT_INTEGER, ( double )item->value.integer, 0.0 );
}

int ItemGetD( const ITEM *item )
{
   return IIF( item && item->type == IT_DATE, ( int )item->value.integer, 0 );
}

const char *ItemGetCPtr( const ITEM *item )
{
   return IIF( item && item->type == IT_STRING, item->value.string.text, "" );
}

size_t ItemGetCLen( const ITEM *item )
{
   return IIF( item && item->type == IT_STRING, item->value.string.length, 0 );
}

void *ItemGetPtr( const ITEM *item )
{
   return IIF( item && item->type == IT_POINTER, item->value.pointer, NULL );
}

ItemBlock ItemGetBlock( const ITEM *item )
{
   return IIF( item && item->type == IT_BLOCK, item->value.block, NULL );
}

const char *itemGetStrUTF8( const ITEM *item, void **handle, size_t *length )
{
   const char *text = ItemGetCPtr( item );
   size_t      size = ItemGetCLen( item );

   if( length != NULL )
      *length = size;

   if( handle != NULL )
   {
      char *copy = ( char * )xgrab( size + 1 );

      memcpy( copy, text, size );
      copy[ size ] = '\0';
      *handle      = copy;
      return copy;
   }

   return text;
}

int ArrayNew( ITEM *destination, int64_t length )
{
   ARRAYDATA *data;

   if( !destination || length < 0 )
      return 0;

   data         = xgrab( sizeof( ARRAYDATA ) );
   data->items  = xgrabArray( IIF( length, ( size_t )length, 1 ), sizeof( ITEM ) );
   data->length = ( size_t )length;
   data->refs   = 1;
   for( int64_t i = 0; i < length; ++i )
   {
      data->items[ i ].type = IT_NIL;
      memset( &data->items[ i ].value, 0, sizeof( data->items[ i ].value ) );
   }

   ItemClear( destination );
   destination->type        = IT_ARRAY;
   destination->value.array = data;

   return 1;
}

ITEM *ItemArrayNew( size_t length )
{
   ITEM *item = ItemNew( NULL );

   ArrayNew( item, ( int64_t )length );

   return item;
}

int64_t ArrayLen( const ITEM *array )
{
   return IIF( array && array->type == IT_ARRAY, ( int64_t )array->value.array->length, 0 );
}

int ArrayAdd( ITEM *array, const ITEM *value )
{
   ITEM       copy = ITEM_NIL_INIT;
   ARRAYDATA *data;
   size_t     length;

   if( !array || array->type != IT_ARRAY )
      return 0;

   ItemCopy( &copy, value );
   data                  = array->value.array;
   length                = data->length;
   data->items           = xrealloc( data->items, ( length + 1 ) * sizeof( ITEM ) );
   data->items[ length ] = copy;
   data->length          = length + 1;

   return 1;
}

int ArraySize( ITEM *array, size_t length )
{
   ARRAYDATA *data;
   size_t     current;

   if( !array || array->type != IT_ARRAY || length > SIZE_MAX / sizeof( ITEM ) )
      return 0;

   data    = array->value.array;
   current = data->length;
   if( length < current )
   {
      ITEM *cut = xgrabArray( current - length, sizeof( ITEM ) );

      memcpy( cut, &data->items[ length ], ( current - length ) * sizeof( ITEM ) );
      data->items  = xrealloc( data->items, IIF( length, length, 1 ) * sizeof( ITEM ) );
      data->length = length;
      for( size_t i = 0; i < current - length; ++i )
         ItemClear( &cut[ i ] );

      xfree( cut );
      return 1;
   }

   data->items = xrealloc( data->items, IIF( length, length, 1 ) * sizeof( ITEM ) );
   for( size_t i = current; i < length; ++i )
   {
      data->items[ i ].type = IT_NIL;
      memset( &data->items[ i ].value, 0, sizeof( data->items[ i ].value ) );
   }

   data->length = length;

   return 1;
}

int ArrayDel( ITEM *array, size_t index )
{
   ITEM  *items;
   ITEM   removed;
   size_t length;

   if( !ArrayGetItemPtr( array, index ) )
      return 0;

   items   = array->value.array->items;
   length  = array->value.array->length;
   removed = items[ index - 1 ];
   memmove( &items[ index - 1 ], &items[ index ], ( length - index ) * sizeof( ITEM ) );
   items[ length - 1 ].type = IT_NIL;
   memset( &items[ length - 1 ].value, 0, sizeof( items[ length - 1 ].value ) );
   ItemClear( &removed );

   return 1;
}

int ArrayIns( ITEM *array, size_t index )
{
   ITEM  *items;
   ITEM   removed;
   size_t length;

   if( !ArrayGetItemPtr( array, index ) )
      return 0;

   items   = array->value.array->items;
   length  = array->value.array->length;
   removed = items[ length - 1 ];
   memmove( &items[ index ], &items[ index - 1 ], ( length - index ) * sizeof( ITEM ) );
   items[ index - 1 ].type = IT_NIL;
   memset( &items[ index - 1 ].value, 0, sizeof( items[ index - 1 ].value ) );
   ItemClear( &removed );

   return 1;
}

ITEM *ArrayGetItemPtr( const ITEM *array, size_t index )
{
   if( !array || array->type != IT_ARRAY || index < 1 || index > array->value.array->length )
      return NULL;

   return &array->value.array->items[ index - 1 ];
}

int ArrayGetL( const ITEM *array, size_t index )
{
   return ItemGetL( ArrayGetItemPtr( array, index ) );
}

int ArrayGetNI( const ITEM *array, size_t index )
{
   return ItemGetNI( ArrayGetItemPtr( array, index ) );
}

int64_t ArrayGetNInt( const ITEM *array, size_t index )
{
   return ItemGetNInt( ArrayGetItemPtr( array, index ) );
}

double ArrayGetND( const ITEM *array, size_t index )
{
   return ItemGetND( ArrayGetItemPtr( array, index ) );
}

int ArrayGetD( const ITEM *array, size_t index )
{
   return ItemGetD( ArrayGetItemPtr( array, index ) );
}

const char *ArrayGetCPtr( const ITEM *array, size_t index )
{
   ITEM *element = ArrayGetItemPtr( array, index );

   return IIF( element, ItemGetCPtr( element ), NULL );
}

size_t ArrayGetCLen( const ITEM *array, size_t index )
{
   return ItemGetCLen( ArrayGetItemPtr( array, index ) );
}

const char *arrayGetStrUTF8( const ITEM *array, size_t index, void **handle, size_t *length )
{
   return itemGetStrUTF8( ArrayGetItemPtr( array, index ), handle, length );
}

int ArraySet( ITEM *array, size_t index, const ITEM *value )
{
   ITEM *element = ArrayGetItemPtr( array, index );

   if( !element )
      return 0;

   ItemCopy( element, value );

   return 1;
}

int ArraySetL( ITEM *array, size_t index, int value )
{
   ITEM *element = ArrayGetItemPtr( array, index );

   if( !element )
      return 0;

   ItemPutL( element, value );

   return 1;
}

int ArraySetNI( ITEM *array, size_t index, int value )
{
   ITEM *element = ArrayGetItemPtr( array, index );

   if( !element )
      return 0;

   ItemPutNI( element, value );

   return 1;
}

int ArraySetNInt( ITEM *array, size_t index, int64_t value )
{
   ITEM *element = ArrayGetItemPtr( array, index );

   if( !element )
      return 0;

   ItemPutNInt( element, value );

   return 1;
}

int ArraySetND( ITEM *array, size_t index, double value )
{
   ITEM *element = ArrayGetItemPtr( array, index );

   if( !element )
      return 0;

   ItemPutND( element, value );

   return 1;
}

int ArraySetD( ITEM *array, size_t index, int date )
{
   ITEM *element = ArrayGetItemPtr( array, index );

   if( !element )
      return 0;

   ItemPutD( element, date );

   return 1;
}

int ArraySetC( ITEM *array, size_t index, const char *value )
{
   ITEM *element = ArrayGetItemPtr( array, index );

   if( !element )
      return 0;

   ItemPutC( element, value );

   return 1;
}

int arraySetStrUTF8( ITEM *array, size_t index, const char *value )
{
   ITEM *element = ArrayGetItemPtr( array, index );

   if( !element )
      return 0;

   ItemPutC( element, value );

   return 1;
}
