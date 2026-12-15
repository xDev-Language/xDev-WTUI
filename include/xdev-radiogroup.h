#ifndef XDEV_RADIOGROUP_H
#define XDEV_RADIOGROUP_H

#include "xdev-radiobutto.h"

#ifdef __cplusplus
extern "C"
{
#endif

   typedef struct RadioGroup RadioGroup;

   typedef void ( *RadioGroupBlock )( RadioGroup *radioGroup );

   typedef struct
   {
      const char     *caption;
      const char     *colorSpec;
      const char     *coldBox;
      const char     *hotBox;
      const char     *message;
      RadioGroupBlock fBlock;
      void           *cargo;
   } RadioGroupInstance;

   xBool           RadioGroupAddItem( RadioGroup *radioGroup, RadioButto *radioButto );
   xBool           RadioGroupDelItem( RadioGroup *radioGroup, int position );
   xBool           RadioGroupDisplay( RadioGroup *radioGroup );
   void            RadioGroupFree( RadioGroup *radioGroup );
   int             RadioGroupGetAccel( const RadioGroup *radioGroup, int key );
   int             RadioGroupGetBottom( const RadioGroup *radioGroup );
   int             RadioGroupGetBuffer( const RadioGroup *radioGroup );
   int             RadioGroupGetCapCol( const RadioGroup *radioGroup );
   int             RadioGroupGetCapRow( const RadioGroup *radioGroup );
   const char     *RadioGroupGetCaption( const RadioGroup *radioGroup );
   void           *RadioGroupGetCargo( const RadioGroup *radioGroup );
   const char     *RadioGroupGetColdBox( const RadioGroup *radioGroup );
   const char     *RadioGroupGetColorSpec( const RadioGroup *radioGroup );
   RadioGroupBlock RadioGroupGetFBlock( const RadioGroup *radioGroup );
   xBool           RadioGroupGetHasFocus( const RadioGroup *radioGroup );
   const char     *RadioGroupGetHotBox( const RadioGroup *radioGroup );
   RadioButto     *RadioGroupGetItem( const RadioGroup *radioGroup, int position );
   int             RadioGroupGetItemCount( const RadioGroup *radioGroup );
   int             RadioGroupGetLeft( const RadioGroup *radioGroup );
   const char     *RadioGroupGetMessage( const RadioGroup *radioGroup );
   int             RadioGroupGetRight( const RadioGroup *radioGroup );
   const char     *RadioGroupGetTextValue( const RadioGroup *radioGroup );
   int             RadioGroupGetTop( const RadioGroup *radioGroup );
   xBool           RadioGroupGetTypeOut( const RadioGroup *radioGroup );
   int             RadioGroupGetValue( const RadioGroup *radioGroup );
   int             RadioGroupHitTest( const RadioGroup *radioGroup, int row, int col );
   xBool           RadioGroupInsItem( RadioGroup *radioGroup, int position, RadioButto *radioButto );
   xBool           RadioGroupKillFocus( RadioGroup *radioGroup );
   RadioGroup     *RadioGroupNew( int top, int left, int bottom, int right, const RadioGroupInstance *instance );
   xBool           RadioGroupNextItem( RadioGroup *radioGroup );
   xBool           RadioGroupPrevItem( RadioGroup *radioGroup );
   RadioButto     *RadioGroupRemoveItem( RadioGroup *radioGroup, int position );
   xBool           RadioGroupSelect( RadioGroup *radioGroup, int position );
   xBool           RadioGroupSetBottom( RadioGroup *radioGroup, int bottom );
   xBool           RadioGroupSetCapCol( RadioGroup *radioGroup, int capCol );
   xBool           RadioGroupSetCapRow( RadioGroup *radioGroup, int capRow );
   xBool           RadioGroupSetCaption( RadioGroup *radioGroup, const char *caption );
   xBool           RadioGroupSetCargo( RadioGroup *radioGroup, void *cargo );
   xBool           RadioGroupSetColdBox( RadioGroup *radioGroup, const char *coldBox );
   xBool           RadioGroupSetColor( RadioGroup *radioGroup, const char *colorSpec );
   xBool           RadioGroupSetColorSpec( RadioGroup *radioGroup, const char *colorSpec );
   xBool           RadioGroupSetFBlock( RadioGroup *radioGroup, RadioGroupBlock fBlock );
   xBool           RadioGroupSetFocus( RadioGroup *radioGroup );
   xBool           RadioGroupSetHotBox( RadioGroup *radioGroup, const char *hotBox );
   xBool           RadioGroupSetLeft( RadioGroup *radioGroup, int left );
   xBool           RadioGroupSetMessage( RadioGroup *radioGroup, const char *message );
   xBool           RadioGroupSetRight( RadioGroup *radioGroup, int right );
   xBool           RadioGroupSetStyle( RadioGroup *radioGroup, const char *style );
   xBool           RadioGroupSetTop( RadioGroup *radioGroup, int top );

#ifdef __cplusplus
}
#endif

#endif
