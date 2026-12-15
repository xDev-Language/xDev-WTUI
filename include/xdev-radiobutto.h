#ifndef XDEV_RADIOBUTTO_H
#define XDEV_RADIOBUTTO_H

#ifdef __cplusplus
extern "C"
{
#endif

   typedef struct RadioButto RadioButto;

   typedef void ( *RadioButtoBlock )( RadioButto *radioButto );

   typedef struct
   {
      const char     *colorSpec;
      const char     *style;
      RadioButtoBlock fBlock;
      RadioButtoBlock sBlock;
      void           *cargo;
   } RadioButtoInstance;

   xBool           RadioButtoDisplay( RadioButto *radioButto );
   void            RadioButtoFree( RadioButto *radioButto );
   xBool           RadioButtoGetBuffer( const RadioButto *radioButto );
   int             RadioButtoGetCapCol( const RadioButto *radioButto );
   int             RadioButtoGetCapRow( const RadioButto *radioButto );
   const char     *RadioButtoGetCaption( const RadioButto *radioButto );
   void           *RadioButtoGetCargo( const RadioButto *radioButto );
   int             RadioButtoGetCol( const RadioButto *radioButto );
   const char     *RadioButtoGetColorSpec( const RadioButto *radioButto );
   const char     *RadioButtoGetData( const RadioButto *radioButto );
   RadioButtoBlock RadioButtoGetFBlock( const RadioButto *radioButto );
   xBool           RadioButtoGetHasFocus( const RadioButto *radioButto );
   int             RadioButtoGetRow( const RadioButto *radioButto );
   RadioButtoBlock RadioButtoGetSBlock( const RadioButto *radioButto );
   const char     *RadioButtoGetStyle( const RadioButto *radioButto );
   int             RadioButtoHitTest( RadioButto *radioButto, int row, int col );
   xBool           RadioButtoIsAccel( RadioButto *radioButto, int key );
   xBool           RadioButtoKillFocus( RadioButto *radioButto );
   RadioButto     *RadioButtoNew( int row, int col, const char *caption, const RadioButtoInstance *instance );
   xBool           RadioButtoSelect( RadioButto *radioButto, int newState );
   xBool           RadioButtoSetCapCol( RadioButto *radioButto, int capCol );
   xBool           RadioButtoSetCapRow( RadioButto *radioButto, int capRow );
   xBool           RadioButtoSetCaption( RadioButto *radioButto, const char *caption );
   xBool           RadioButtoSetCargo( RadioButto *radioButto, void *cargo );
   xBool           RadioButtoSetCol( RadioButto *radioButto, int col );
   xBool           RadioButtoSetColorSpec( RadioButto *radioButto, const char *colorSpec );
   xBool           RadioButtoSetData( RadioButto *radioButto, const char *data );
   xBool           RadioButtoSetFBlock( RadioButto *radioButto, RadioButtoBlock fBlock );
   xBool           RadioButtoSetFocus( RadioButto *radioButto );
   xBool           RadioButtoSetRow( RadioButto *radioButto, int row );
   xBool           RadioButtoSetSBlock( RadioButto *radioButto, RadioButtoBlock sBlock );
   xBool           RadioButtoSetStyle( RadioButto *radioButto, const char *style );

#ifdef __cplusplus
}
#endif

#endif
