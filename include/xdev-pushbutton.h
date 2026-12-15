#ifndef XDEV_PUSHBUTTON_H
#define XDEV_PUSHBUTTON_H

#ifdef __cplusplus
extern "C"
{
#endif

   typedef struct PushButton PushButton;

   typedef void ( *PushButtonBlock )( PushButton *pushButton );

   typedef struct
   {
      const char     *colorSpec;
      const char     *message;
      const char     *style;
      PushButtonBlock fBlock;
      PushButtonBlock sBlock;
      void           *cargo;
   } PushButtonInstance;

   xBool           PushButtonDisplay( PushButton *pushButton );
   void            PushButtonFree( PushButton *pushButton );
   xBool           PushButtonGetBuffer( const PushButton *pushButton );
   const char     *PushButtonGetCaption( const PushButton *pushButton );
   void           *PushButtonGetCargo( const PushButton *pushButton );
   int             PushButtonGetCol( const PushButton *pushButton );
   const char     *PushButtonGetColorSpec( const PushButton *pushButton );
   PushButtonBlock PushButtonGetFBlock( const PushButton *pushButton );
   xBool           PushButtonGetHasFocus( const PushButton *pushButton );
   const char     *PushButtonGetMessage( const PushButton *pushButton );
   int             PushButtonGetRow( const PushButton *pushButton );
   PushButtonBlock PushButtonGetSBlock( const PushButton *pushButton );
   const char     *PushButtonGetStyle( const PushButton *pushButton );
   xBool           PushButtonGetTypeOut( const PushButton *pushButton );
   int             PushButtonHitTest( PushButton *pushButton, int row, int col );
   xBool           PushButtonKillFocus( PushButton *pushButton );
   PushButton     *PushButtonNew( int row, int col, const char *caption, const PushButtonInstance *instance );
   xBool           PushButtonSelect( PushButton *pushButton, int key );
   xBool           PushButtonSetCaption( PushButton *pushButton, const char *caption );
   xBool           PushButtonSetCargo( PushButton *pushButton, void *cargo );
   xBool           PushButtonSetCol( PushButton *pushButton, int col );
   xBool           PushButtonSetColorSpec( PushButton *pushButton, const char *colorSpec );
   xBool           PushButtonSetFBlock( PushButton *pushButton, PushButtonBlock fBlock );
   xBool           PushButtonSetFocus( PushButton *pushButton );
   xBool           PushButtonSetMessage( PushButton *pushButton, const char *message );
   xBool           PushButtonSetRow( PushButton *pushButton, int row );
   xBool           PushButtonSetSBlock( PushButton *pushButton, PushButtonBlock sBlock );
   xBool           PushButtonSetStyle( PushButton *pushButton, const char *style );

#ifdef __cplusplus
}
#endif

#endif
