#include "xdev-wtui-internal.h"
#include "xdev-ct.h"

int GetClearA( void )
{
   return clearColor;
}

int GetClearB( void )
{
   return clearChar;
}

const char *SetClearA( int color )
{
   if( color == NIL )
      clearColor = 7;
   else if( color >= 0 && color <= 255 )
      clearColor = color;

   return "";
}

const char *SetClearB( int character )
{
   if( character == NIL )
      clearChar = ' ';
   else if( character >= 0 && character <= 0xFFFF )
      clearChar = character;

   return "";
}

int WAClose( void )
{
   wtuiStart();

   return ctCloseAll();
}

int WBoard( int top, int left, int bottom, int right )
{
   wtuiStart();

   if( top == NIL && left == NIL && bottom == NIL && right == NIL )
      return ctBoard( 0, 0, 0, 0, 0 );

   return ctBoard( 1, wtuiDefault( top, 0 ), wtuiDefault( left, 0 ), wtuiDefault( bottom, gtMaxRow() ), wtuiDefault( right, gtMaxCol() ) );
}

int WBox( const char *frame, int frameType )
{
   wtuiStart();

   if( frame && *frame )
      return ctBox( frame );

   return ctBoxType( wtuiDefault( frameType, 0 ) );
}

int WCenter( xBool center )
{
   wtuiStart();

   return ctCenter( center );
}

int WClose( void )
{
   wtuiStart();

   return ctClose();
}

int WCol( xBool centered )
{
   int top, left, bottom, right;

   wtuiStart();
   ctCoords( centered, &top, &left, &bottom, &right );

   return left;
}

int WFCol( xBool relative )
{
   int top, left, bottom, right;

   wtuiStart();
   ctFormatCoords( relative, &top, &left, &bottom, &right );

   return left;
}

int WFLastCol( xBool relative )
{
   int top, left, bottom, right;

   wtuiStart();
   ctFormatCoords( relative, &top, &left, &bottom, &right );

   return right;
}

int WFLastRow( xBool relative )
{
   int top, left, bottom, right;

   wtuiStart();
   ctFormatCoords( relative, &top, &left, &bottom, &right );

   return bottom;
}

int WFormat( int top, int left, int bottom, int right )
{
   int marginTop, marginLeft, marginBottom, marginRight;

   wtuiStart();

   if( top == NIL && left == NIL && bottom == NIL && right == NIL )
   {
      ctFormatCoords( 1, &marginTop, &marginLeft, &marginBottom, &marginRight );
      return ctFormat( -marginTop, -marginLeft, -marginBottom, -marginRight );
   }

   return ctFormat( wtuiDefault( top, 0 ), wtuiDefault( left, 0 ), wtuiDefault( bottom, 0 ), wtuiDefault( right, 0 ) );
}

int WFRow( xBool relative )
{
   int top, left, bottom, right;

   wtuiStart();
   ctFormatCoords( relative, &top, &left, &bottom, &right );

   return top;
}

int WLastCol( xBool centered )
{
   int top, left, bottom, right;

   wtuiStart();
   ctCoords( centered, &top, &left, &bottom, &right );

   return right;
}

int WLastRow( xBool centered )
{
   int top, left, bottom, right;

   wtuiStart();
   ctCoords( centered, &top, &left, &bottom, &right );

   return bottom;
}

int WMode( int top, int left, int bottom, int right )
{
   return ctMode( IIF( top == NIL, -1, top != 0 ), IIF( left == NIL, -1, left != 0 ), IIF( bottom == NIL, -1, bottom != 0 ),
                  IIF( right == NIL, -1, right != 0 ) );
}

int WMove( int top, int left )
{
   int nowTop, nowLeft, bottom, right;

   wtuiStart();
   ctCoords( 0, &nowTop, &nowLeft, &bottom, &right );

   return ctMove( wtuiDefault( top, nowTop ), wtuiDefault( left, nowLeft ) );
}

int WNum( void )
{
   return ctMaxWindow();
}

int WOpen( int top, int left, int bottom, int right, xBool clear )
{
   wtuiStart();

   if( top == NIL || left == NIL || bottom == NIL || right == NIL )
      return -1;

   return ctOpen( top, left, bottom, right, clear );
}

int WRow( xBool centered )
{
   int top, left, bottom, right;

   wtuiStart();
   ctCoords( centered, &top, &left, &bottom, &right );

   return top;
}

int WSelect( int window )
{
   wtuiStart();

   if( window == NIL )
      return ctCurrent();

   return ctSelect( window );
}

xBool WSetMove( int on )
{
   return ctSetMove( IIF( on == NIL, -1, on != 0 ) ) ? T : F;
}

int WSetShadow( int color )
{
   if( color < -1 || color > 255 )
      return ctShadow();

   return ctSetShadow( color );
}

int WStep( int rows, int cols )
{
   return ctStep( rows, cols );
}
