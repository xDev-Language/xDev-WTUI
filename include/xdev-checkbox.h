#ifndef XDEV_CHECKBOX_H
#define XDEV_CHECKBOX_H

#ifdef __cplusplus
extern "C"
{
#endif

   typedef struct CheckBox CheckBox;

   typedef void ( *CheckBoxBlock )( CheckBox *checkBox );

   typedef struct
   {
      xBool         buffer;
      const char   *colorSpec;
      const char   *message;
      const char   *style;
      CheckBoxBlock fBlock;
      CheckBoxBlock sBlock;
      void         *cargo;
   } CheckBoxInstance;

   xBool         CheckBoxDisplay( CheckBox *checkBox );
   void          CheckBoxFree( CheckBox *checkBox );
   xBool         CheckBoxGetBuffer( const CheckBox *checkBox );
   int           CheckBoxGetCapCol( const CheckBox *checkBox );
   int           CheckBoxGetCapRow( const CheckBox *checkBox );
   const char   *CheckBoxGetCaption( const CheckBox *checkBox );
   void         *CheckBoxGetCargo( const CheckBox *checkBox );
   int           CheckBoxGetCol( const CheckBox *checkBox );
   const char   *CheckBoxGetColorSpec( const CheckBox *checkBox );
   CheckBoxBlock CheckBoxGetFBlock( const CheckBox *checkBox );
   xBool         CheckBoxGetHasFocus( const CheckBox *checkBox );
   const char   *CheckBoxGetMessage( const CheckBox *checkBox );
   int           CheckBoxGetRow( const CheckBox *checkBox );
   CheckBoxBlock CheckBoxGetSBlock( const CheckBox *checkBox );
   const char   *CheckBoxGetStyle( const CheckBox *checkBox );
   xBool         CheckBoxGetTypeOut( const CheckBox *checkBox );
   int           CheckBoxHitTest( CheckBox *checkBox, int row, int col );
   xBool         CheckBoxKillFocus( CheckBox *checkBox );
   CheckBox     *CheckBoxNew( int row, int col, const char *caption, const CheckBoxInstance *instance );
   xBool         CheckBoxSelect( CheckBox *checkBox, int newState );
   xBool         CheckBoxSetCapCol( CheckBox *checkBox, int capCol );
   xBool         CheckBoxSetCapRow( CheckBox *checkBox, int capRow );
   xBool         CheckBoxSetCaption( CheckBox *checkBox, const char *caption );
   xBool         CheckBoxSetCargo( CheckBox *checkBox, void *cargo );
   xBool         CheckBoxSetCol( CheckBox *checkBox, int col );
   xBool         CheckBoxSetColorSpec( CheckBox *checkBox, const char *colorSpec );
   xBool         CheckBoxSetFBlock( CheckBox *checkBox, CheckBoxBlock fBlock );
   xBool         CheckBoxSetFocus( CheckBox *checkBox );
   xBool         CheckBoxSetMessage( CheckBox *checkBox, const char *message );
   xBool         CheckBoxSetRow( CheckBox *checkBox, int row );
   xBool         CheckBoxSetSBlock( CheckBox *checkBox, CheckBoxBlock sBlock );
   xBool         CheckBoxSetStyle( CheckBox *checkBox, const char *style );

#ifdef __cplusplus
}
#endif

#endif
