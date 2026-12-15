#ifndef XDEV_CLASSES_H
#define XDEV_CLASSES_H

#include <setjmp.h>

#include "xdev-wtui.h"
#include "xdev-error.h"
#include "xdev-getexit.h"

#include "xdev-button.h"
#include "xdev-checkbox.h"
#include "xdev-listbox.h"
#include "xdev-menuitem.h"
#include "xdev-popupmenu.h"
#include "xdev-pushbutton.h"
#include "xdev-radiobutto.h"
#include "xdev-radiogroup.h"
#include "xdev-scrollbar.h"
#include "xdev-tbcolumn.h"
#include "xdev-tbrowse.h"
#include "xdev-topbarmenu.h"

#ifdef __cplusplus
extern "C"
{
#endif

   typedef struct ButtonBar ButtonBar;

   typedef struct MenuItem MenuItem;

   typedef struct
   {
      const char *colorSpec;
      void       *cargo;
   } ButtonBarInstance;

   xBool       ButtonBarAddItem( ButtonBar *buttonBar, MenuItem *item );
   xBool       ButtonBarApplyKey( ButtonBar *buttonBar, int key, int *id );
   xBool       ButtonBarDisplay( ButtonBar *buttonBar );
   void        ButtonBarFree( ButtonBar *buttonBar );
   void       *ButtonBarGetCargo( const ButtonBar *buttonBar );
   const char *ButtonBarGetColorSpec( const ButtonBar *buttonBar );
   int         ButtonBarGetCurrent( const ButtonBar *buttonBar );
   MenuItem   *ButtonBarGetItem( const ButtonBar *buttonBar, int position );
   int         ButtonBarGetItemCount( const ButtonBar *buttonBar );
   int         ButtonBarGetShortct( const ButtonBar *buttonBar, int key );
   int         ButtonBarHitTest( const ButtonBar *buttonBar, int row, int col );
   ButtonBar  *ButtonBarNew( const ButtonBarInstance *instance );
   xBool       ButtonBarSetCargo( ButtonBar *buttonBar, void *cargo );
   xBool       ButtonBarSetColorSpec( ButtonBar *buttonBar, const char *colorSpec );

   typedef struct Error Error;

   typedef struct
   {
      const ITEM *args;
      xBool       canDefault;
      xBool       canRetry;
      xBool       canSubstitute;
      void       *cargo;
      const char *description;
      const char *filename;
      int         genCode;
      const char *operation;
      int         osCode;
      int         subCode;
      const char *subSystem;
      int         tries;
   } ErrorInstance;

   typedef ITEM *( *ErrorHandlerBlock )( Error *error, void *cargo );

   ErrorHandlerBlock ErrorBlock( ErrorHandlerBlock block, void *cargo );
   ErrorHandlerBlock ErrorBlockGet( void **cargo );
   void              ErrorFree( Error *error );
   const ITEM       *ErrorGetArgs( const Error *error );
   xBool             ErrorGetCanDefault( const Error *error );
   xBool             ErrorGetCanRetry( const Error *error );
   xBool             ErrorGetCanSubstitute( const Error *error );
   void             *ErrorGetCargo( const Error *error );
   const char       *ErrorGetDescription( const Error *error );
   const char       *ErrorGetFilename( const Error *error );
   int               ErrorGetGenCode( const Error *error );
   const char       *ErrorGetOperation( const Error *error );
   int               ErrorGetOsCode( const Error *error );
   int               ErrorGetSeverity( const Error *error );
   int               ErrorGetSubCode( const Error *error );
   const char       *ErrorGetSubSystem( const Error *error );
   int               ErrorGetTries( const Error *error );
   Error            *ErrorNew( const ErrorInstance *instance );
   xBool             ErrorSetArgs( Error *error, const ITEM *args );
   xBool             ErrorSetCanDefault( Error *error, xBool canDefault );
   xBool             ErrorSetCanRetry( Error *error, xBool canRetry );
   xBool             ErrorSetCanSubstitute( Error *error, xBool canSubstitute );
   xBool             ErrorSetCargo( Error *error, void *cargo );
   xBool             ErrorSetDescription( Error *error, const char *description );
   xBool             ErrorSetFilename( Error *error, const char *filename );
   xBool             ErrorSetGenCode( Error *error, int genCode );
   xBool             ErrorSetOperation( Error *error, const char *operation );
   xBool             ErrorSetOsCode( Error *error, int osCode );
   xBool             ErrorSetSeverity( Error *error, int severity );
   xBool             ErrorSetSubCode( Error *error, int subCode );
   xBool             ErrorSetSubSystem( Error *error, const char *subSystem );
   xBool             ErrorSetTries( Error *error, int tries );

   typedef struct SequenceFrame
   {
      jmp_buf               jump;
      struct SequenceFrame *previous;
      ITEM                 *value;
   } SequenceFrame;

#define BEGIN_SEQUENCE                         \
   {                                           \
      SequenceFrame sequenceFrame_;            \
      SequenceBegin( &sequenceFrame_ );        \
      if( setjmp( sequenceFrame_.jump ) == 0 ) \
      {
#define RECOVER( value )                  \
   SequenceEnd( &sequenceFrame_ );        \
   }                                      \
   else                                   \
   {                                      \
      ITEM *value = sequenceFrame_.value; \
      UNUSED( value );

#define END_SEQUENCE               \
   }                               \
   SequenceEnd( &sequenceFrame_ ); \
   }

   void Break( ITEM *value ) XDEV_NORETURN;
   void SequenceBegin( SequenceFrame *frame );
   void SequenceEnd( SequenceFrame *frame );

   typedef struct Get        Get;
   typedef struct TopBarMenu TopBarMenu;

   typedef struct ListBox    ListBox;
   typedef struct PushButton PushButton;
   typedef struct RadioGroup RadioGroup;
   typedef struct TBrowse    TBrowse;

   typedef xBool ( *GetBlock )( Get *get );

   typedef void ( *GetReaderBlock )( Get *get, Get *getList[], int count, TopBarMenu *menu, int msgRow, int msgLeft, int msgRight,
                                     const char *msgColor );

   typedef struct
   {
      const char    *picture;
      const char    *colorSpec;
      GetBlock       preBlock;
      GetBlock       postBlock;
      GetReaderBlock reader;
      const char    *caption;
      const char    *message;
      void          *cargo;
   } GetInstance;

   Get           *AtGet( Get *get );
   xBool          GetAssign( Get *get );
   xBool          GetBackspace( Get *get );
   xBool          GetColorDisp( Get *get, const char *colorSpec );
   xBool          GetDelEnd( Get *get );
   xBool          GetDelete( Get *get );
   xBool          GetDelLeft( Get *get );
   xBool          GetDelRight( Get *get );
   xBool          GetDelWordLeft( Get *get );
   xBool          GetDelWordRight( Get *get );
   xBool          GetDisplay( Get *get );
   xBool          GetEnd( Get *get );
   void           GetFree( Get *get );
   xBool          GetGetBadDate( const Get *get );
   const char    *GetGetBuffer( const Get *get );
   int            GetGetCapCol( const Get *get );
   int            GetGetCapRow( const Get *get );
   const char    *GetGetCaption( const Get *get );
   void          *GetGetCargo( const Get *get );
   xBool          GetGetChanged( const Get *get );
   CheckBox      *GetGetCheckBox( const Get *get );
   xBool          GetGetClear( const Get *get );
   int            GetGetCol( const Get *get );
   const char    *GetGetColorSpec( const Get *get );
   int            GetGetDecPos( const Get *get );
   int            GetGetExitState( const Get *get );
   xBool          GetGetHasFocus( const Get *get );
   ListBox       *GetGetListBox( const Get *get );
   const char    *GetGetMessage( const Get *get );
   xBool          GetGetMinus( const Get *get );
   const char    *GetGetName( const Get *get );
   const char    *GetGetOriginalC( const Get *get );
   int            GetGetOriginalD( const Get *get );
   xBool          GetGetOriginalL( const Get *get );
   double         GetGetOriginalN( const Get *get );
   const char    *GetGetPicture( const Get *get );
   int            GetGetPos( const Get *get );
   GetBlock       GetGetPostBlock( const Get *get );
   GetBlock       GetGetPreBlock( const Get *get );
   PushButton    *GetGetPushButton( const Get *get );
   RadioGroup    *GetGetRadioGroup( const Get *get );
   GetReaderBlock GetGetReader( const Get *get );
   xBool          GetGetRejected( const Get *get );
   int            GetGetRow( const Get *get );
   TBrowse       *GetGetTBrowse( const Get *get );
   char           GetGetType( const Get *get );
   xBool          GetGetTypeOut( const Get *get );
   int            GetHitTest( Get *get, int row, int col );
   xBool          GetHome( Get *get );
   xBool          GetInsert( Get *get, const char *text );
   xBool          GetKillFocus( Get *get );
   xBool          GetLeft( Get *get );
   Get           *GetNewC( int row, int col, char *value, int size, const char *name, const GetInstance *instance );
   Get           *GetNewD( int row, int col, int *value, const char *name, const GetInstance *instance );
   Get           *GetNewL( int row, int col, xBool *value, const char *name, const GetInstance *instance );
   Get           *GetNewN( int row, int col, double *value, const char *name, const GetInstance *instance );
   xBool          GetOverStrike( Get *get, const char *text );
   xBool          GetReset( Get *get );
   xBool          GetRight( Get *get );
   xBool          GetSetBuffer( Get *get, const char *buffer );
   xBool          GetSetCapCol( Get *get, int capCol );
   xBool          GetSetCapRow( Get *get, int capRow );
   xBool          GetSetCaption( Get *get, const char *caption );
   xBool          GetSetCargo( Get *get, void *cargo );
   xBool          GetSetCheckBox( Get *get, CheckBox *checkBox );
   xBool          GetSetClear( Get *get, xBool clear );
   xBool          GetSetCol( Get *get, int col );
   xBool          GetSetColorSpec( Get *get, const char *colorSpec );
   xBool          GetSetExitState( Get *get, int exitState );
   xBool          GetSetFocus( Get *get );
   xBool          GetSetListBox( Get *get, ListBox *listBox );
   xBool          GetSetMessage( Get *get, const char *message );
   xBool          GetSetMinus( Get *get, xBool minus );
   xBool          GetSetName( Get *get, const char *name );
   xBool          GetSetPicture( Get *get, const char *picture );
   xBool          GetSetPostBlock( Get *get, GetBlock postBlock );
   xBool          GetSetPreBlock( Get *get, GetBlock preBlock );
   xBool          GetSetPushButton( Get *get, PushButton *pushButton );
   xBool          GetSetRadioGroup( Get *get, RadioGroup *radioGroup );
   xBool          GetSetReader( Get *get, GetReaderBlock reader );
   xBool          GetSetRow( Get *get, int row );
   xBool          GetSetTBrowse( Get *get, TBrowse *browse );
   xBool          GetToDecPos( Get *get );
   xBool          GetUndo( Get *get );
   const char    *GetUnTransformC( Get *get );
   int            GetUnTransformD( Get *get );
   xBool          GetUnTransformL( Get *get );
   double         GetUnTransformN( Get *get );
   xBool          GetUpdateBuffer( Get *get );
   const char    *GetVarGetC( Get *get );
   int            GetVarGetD( Get *get );
   xBool          GetVarGetL( Get *get );
   double         GetVarGetN( Get *get );
   xBool          GetVarPutC( Get *get, const char *value );
   xBool          GetVarPutD( Get *get, int value );
   xBool          GetVarPutL( Get *get, xBool value );
   xBool          GetVarPutN( Get *get, double value );
   xBool          GetWordLeft( Get *get );
   xBool          GetWordRight( Get *get );

   typedef void ( *ReadFormatBlock )( void );

   Get  *GetActive( Get *get );
   xBool GetApplyKey( Get *get, int key, Get *getList[], int count, TopBarMenu *menu, int msgRow, int msgLeft, int msgRight,
                      const char *msgColor );
   xBool GetDoSetKey( SetKeyBlock block, Get *get, void *cargo );
   xBool GetPostValidate( Get *get );
   xBool GetPreValidate( Get *get );
   void  GetReader( Get *get, Get *getList[], int count, TopBarMenu *menu, int msgRow, int msgLeft, int msgRight, const char *msgColor );
   xBool GuiApplyKey( Get *get, int key, Get *getList[], int count, TopBarMenu *menu, int msgRow, int msgLeft, int msgRight,
                      const char *msgColor );
   xBool GuiPostValidate( Get *get );
   xBool GuiPreValidate( Get *get );
   void  GuiReader( Get *get, Get *getList[], int count, TopBarMenu *menu, int msgRow, int msgLeft, int msgRight, const char *msgColor );
   xBool RangeCheckC( Get *get, const char *low, const char *high );
   xBool RangeCheckD( Get *get, int low, int high );
   xBool RangeCheckN( Get *get, double low, double high );
   xBool ReadExit( int toggle );
   ReadFormatBlock ReadFormat( ReadFormatBlock block );
   xBool           ReadInsert( int toggle );
   xBool           ReadKill( int toggle );
   int             ReadMenuId( void );
   xBool ReadModal( Get *getList[], int count, int pos, TopBarMenu *menu, int msgRow, int msgLeft, int msgRight, const char *msgColor );
   xBool ReadUpdated( int toggle );
   const char *ReadVar( void );
   xBool TBApplyKey( Get *get, TBrowse *browse, int key, Get *getList[], int count, TopBarMenu *menu, int msgRow, int msgLeft, int msgRight,
                     const char *msgColor );
   void  TBReader( Get *get, Get *getList[], int count, TopBarMenu *menu, int msgRow, int msgLeft, int msgRight, const char *msgColor );
   xBool Updated( void );

   typedef struct TopBarMenu TopBarMenu;

   xBool IsShortCut( TopBarMenu *topBar, int key, int *id );
   int   MenuModal( TopBarMenu *topBar, int selection, int msgRow, int msgLeft, int msgRight, const char *msgColor, Get *getList[],
                    int count );

   typedef struct Sidebar Sidebar;

   typedef struct MenuItem MenuItem;

   typedef struct
   {
      const char *colorSpec;
      void       *cargo;
   } SidebarInstance;

   xBool       SidebarAddItem( Sidebar *sidebar, MenuItem *item );
   xBool       SidebarApplyKey( Sidebar *sidebar, int key, int *id );
   xBool       SidebarDisplay( Sidebar *sidebar );
   void        SidebarFree( Sidebar *sidebar );
   int         SidebarGetActive( const Sidebar *sidebar );
   void       *SidebarGetCargo( const Sidebar *sidebar );
   const char *SidebarGetColorSpec( const Sidebar *sidebar );
   int         SidebarGetCurrent( const Sidebar *sidebar );
   MenuItem   *SidebarGetItem( const Sidebar *sidebar, int position );
   int         SidebarGetItemCount( const Sidebar *sidebar );
   const char *SidebarGetTitle( const Sidebar *sidebar );
   int         SidebarHitTest( const Sidebar *sidebar, int row, int col );
   Sidebar    *SidebarNew( int row, int col, int width, const char *title, const SidebarInstance *instance );
   xBool       SidebarSetCargo( Sidebar *sidebar, void *cargo );
   xBool       SidebarSetColorSpec( Sidebar *sidebar, const char *colorSpec );
   xBool       SidebarSetTitle( Sidebar *sidebar, const char *title );

#ifdef __cplusplus
}
#endif

#endif
