#ifndef XDEV_SCROLLBAR_H
#define XDEV_SCROLLBAR_H

#ifdef __cplusplus
extern "C"
{
#endif

#define SCROLL_VERTICAL   1
#define SCROLL_HORIZONTAL 2

   typedef struct ScrollBar ScrollBar;

   typedef void ( *ScrollBarBlock )( ScrollBar *scrollBar );

   typedef struct
   {
      const char *colorSpec;
      const char *style;
      int         current;
      int         total;
      void       *cargo;
   } ScrollBarInstance;

   xBool          ScrollBarDisplay( ScrollBar *scrollBar );
   void           ScrollBarFree( ScrollBar *scrollBar );
   int            ScrollBarGetBarLength( const ScrollBar *scrollBar );
   void          *ScrollBarGetCargo( const ScrollBar *scrollBar );
   const char    *ScrollBarGetColorSpec( const ScrollBar *scrollBar );
   int            ScrollBarGetCurrent( const ScrollBar *scrollBar );
   int            ScrollBarGetEnd( const ScrollBar *scrollBar );
   int            ScrollBarGetOffset( const ScrollBar *scrollBar );
   int            ScrollBarGetOrient( const ScrollBar *scrollBar );
   ScrollBarBlock ScrollBarGetSBlock( const ScrollBar *scrollBar );
   int            ScrollBarGetStart( const ScrollBar *scrollBar );
   const char    *ScrollBarGetStyle( const ScrollBar *scrollBar );
   int            ScrollBarGetThumbPos( const ScrollBar *scrollBar );
   int            ScrollBarGetTotal( const ScrollBar *scrollBar );
   int            ScrollBarHitTest( const ScrollBar *scrollBar, int row, int col );
   ScrollBar     *ScrollBarNew( int start, int end, int offset, ScrollBarBlock sBlock, int orient, const ScrollBarInstance *instance );
   xBool          ScrollBarSetCargo( ScrollBar *scrollBar, void *cargo );
   xBool          ScrollBarSetColorSpec( ScrollBar *scrollBar, const char *colorSpec );
   xBool          ScrollBarSetCurrent( ScrollBar *scrollBar, int current );
   xBool          ScrollBarSetEnd( ScrollBar *scrollBar, int end );
   xBool          ScrollBarSetOffset( ScrollBar *scrollBar, int offset );
   xBool          ScrollBarSetOrient( ScrollBar *scrollBar, int orient );
   xBool          ScrollBarSetSBlock( ScrollBar *scrollBar, ScrollBarBlock sBlock );
   xBool          ScrollBarSetStart( ScrollBar *scrollBar, int start );
   xBool          ScrollBarSetStyle( ScrollBar *scrollBar, const char *style );
   xBool          ScrollBarSetTotal( ScrollBar *scrollBar, int total );
   xBool          ScrollBarUpdate( ScrollBar *scrollBar );

#ifdef __cplusplus
}
#endif

#endif
