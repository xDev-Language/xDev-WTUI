/*
 * Copyright (c) 2024-2026 xDev-Language
 *
 * Library...: xDev-WTUI
 * File......: xdev-wtui-classes.h
 *
 */

#ifndef XDEV_WTUI_CLASSES_H
#define XDEV_WTUI_CLASSES_H

#include <setjmp.h>

#include "xdev-wtui.h"
#include "xdev-wtui-error.h"
#include "xdev-wtui-getexit.h"
#include "xdev-wtui-tbrowse.h"

#ifdef __cplusplus
extern "C"
{
#endif

/* ---------------------------------------------------------------------------------------------
   The objects of xBase as C: an object is an opaque pointer that <Class>New() creates and
   <Class>Free() releases; a method is <Class><Method>( object, ... ); an instance variable is
   <Class>Get<Name>() and <Class>Set<Name>(); the library keeps its own copy of every text
   --------------------------------------------------------------------------------------------- */

/* ---------------------------------------------------------------------------------------------
   ButtonBar
   --------------------------------------------------------------------------------------------- */

/* A row of buttons on the last screen row, MaxRow(), across its whole width; not in xBase */
typedef struct ButtonBar ButtonBar;

/* The buttons are menu items: see MenuItem */
typedef struct MenuItem MenuItem;

/* The starting values of the instance variables for ButtonBarNew() (not the ButtonBar object
   itself); a NULL text keeps the default */
typedef struct
{
   const char *colorSpec; /* NULL: from SetColor() */
   void       *cargo;     /* NULL */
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

/* ---------------------------------------------------------------------------------------------
   CheckBox
   --------------------------------------------------------------------------------------------- */

typedef struct CheckBox CheckBox;

/* The block of a CheckBox: fBlock when the focus changes, sBlock when the state changes */
typedef void ( *CheckBoxBlock )( CheckBox *checkBox );

/* The starting values of the instance variables for CheckBoxNew() (not the CheckBox object
   itself); a NULL text or block, or F, keeps the default */
typedef struct
{
   xBool         buffer;    /* F: unchecked */
   const char   *colorSpec; /* NULL: from SetColor() */
   const char   *message;   /* "" */
   const char   *style;     /* "[√ ]"; not 4 characters: the default */
   CheckBoxBlock fBlock;    /* NULL */
   CheckBoxBlock sBlock;    /* NULL */
   void         *cargo;     /* NULL */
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

/* ---------------------------------------------------------------------------------------------
   Error
   --------------------------------------------------------------------------------------------- */

typedef struct Error Error;

/* The values of severity, ES_..., and of genCode, EG_...: xdev-wtui-error.h */

/* The starting values of the instance variables for ErrorNew() (not the Error object itself);
   a NULL text or item, F or 0 keeps the default; severity only by ErrorSetSeverity() */
typedef struct
{
   const ITEM *args;          /* NULL: NIL; an array, kept by reference; another type: NIL */
   xBool       canDefault;    /* F */
   xBool       canRetry;      /* F */
   xBool       canSubstitute; /* F */
   void       *cargo;         /* NULL */
   const char *description;   /* "" */
   const char *filename;      /* "" */
   int         genCode;       /* 0, EG_...; NIL: 0 */
   const char *operation;     /* "" */
   int         osCode;        /* 0; NIL: 0 */
   int         subCode;       /* 0; NIL: 0 */
   const char *subSystem;     /* "" */
   int         tries;         /* 0; below 0: 0 */
} ErrorInstance;

/* The block of ErrorBlock(): its result is a new item that the caller releases with
   ItemRelease(); T: try the operation again (canRetry), F: the subsystem recovers by default
   (canDefault), another value: the result of the operation (canSubstitute) */
typedef ITEM *( *ErrorHandlerBlock )( Error *error, void *cargo );

ErrorHandlerBlock ErrorBlock( ErrorHandlerBlock block, void *cargo );
ErrorHandlerBlock ErrorBlockGet( void **cargo );
void        ErrorFree( Error *error );
const ITEM *ErrorGetArgs( const Error *error );
xBool       ErrorGetCanDefault( const Error *error );
xBool       ErrorGetCanRetry( const Error *error );
xBool       ErrorGetCanSubstitute( const Error *error );
void       *ErrorGetCargo( const Error *error );
const char *ErrorGetDescription( const Error *error );
const char *ErrorGetFilename( const Error *error );
int         ErrorGetGenCode( const Error *error );
const char *ErrorGetOperation( const Error *error );
int         ErrorGetOsCode( const Error *error );
int         ErrorGetSeverity( const Error *error );
int         ErrorGetSubCode( const Error *error );
const char *ErrorGetSubSystem( const Error *error );
int         ErrorGetTries( const Error *error );
Error      *ErrorNew( const ErrorInstance *instance );
xBool       ErrorSetArgs( Error *error, const ITEM *args );
xBool       ErrorSetCanDefault( Error *error, xBool canDefault );
xBool       ErrorSetCanRetry( Error *error, xBool canRetry );
xBool       ErrorSetCanSubstitute( Error *error, xBool canSubstitute );
xBool       ErrorSetCargo( Error *error, void *cargo );
xBool       ErrorSetDescription( Error *error, const char *description );
xBool       ErrorSetFilename( Error *error, const char *filename );
xBool       ErrorSetGenCode( Error *error, int genCode );
xBool       ErrorSetOperation( Error *error, const char *operation );
xBool       ErrorSetOsCode( Error *error, int osCode );
xBool       ErrorSetSeverity( Error *error, int severity );
xBool       ErrorSetSubCode( Error *error, int subCode );
xBool       ErrorSetSubSystem( Error *error, const char *subSystem );
xBool       ErrorSetTries( Error *error, int tries );

/* ---------------------------------------------------------------------------------------------
   Error: BEGIN SEQUENCE, RECOVER and Break()

      BEGIN_SEQUENCE
         ... Break( value ) here, or in a function called from here, goes on at RECOVER
      RECOVER( value )
         ... value: the ITEM of Break(); NIL when Break() had NULL
      END_SEQUENCE

   RECOVER( value ) may be left out: Break() then goes on after END_SEQUENCE. The sequence is
   left only through its end or Break(), never by return, goto or break. A local variable that
   is changed in the sequence and read after Break() must be volatile (setjmp()).
   --------------------------------------------------------------------------------------------- */

/* A sequence on the stack of the macros below; not for the program */
typedef struct SequenceFrame
{
   jmp_buf               jump;
   struct SequenceFrame *previous;
   ITEM                 *value;  /* the value of Break() */
} SequenceFrame;

#define BEGIN_SEQUENCE \
   { \
      SequenceFrame sequenceFrame_; \
      SequenceBegin( &sequenceFrame_ ); \
      if( setjmp( sequenceFrame_.jump ) == 0 ) \
      {

#define RECOVER( value ) \
         SequenceEnd( &sequenceFrame_ ); \
      } \
      else \
      { \
         ITEM *value = sequenceFrame_.value; \
         UNUSED( value );

#define END_SEQUENCE \
      } \
      SequenceEnd( &sequenceFrame_ ); \
   }

void  Break( ITEM *value ) XDEV_NORETURN;
void  SequenceBegin( SequenceFrame *frame );
void  SequenceEnd( SequenceFrame *frame );

/* ---------------------------------------------------------------------------------------------
   Get
   --------------------------------------------------------------------------------------------- */

typedef struct Get        Get;
typedef struct TopBarMenu TopBarMenu;   /* the menu of READ */

/* The controls a Get can own: a CheckBox or a PushButton for a logical variable, a ListBox or
   a RadioGroup for a number variable, a TBrowse for a variable of any type */
typedef struct ListBox    ListBox;
typedef struct PushButton PushButton;
typedef struct RadioGroup RadioGroup;
typedef struct TBrowse    TBrowse;

/* The block of a Get: preBlock (when) and postBlock (valid); F refuses */
typedef xBool ( *GetBlock )( Get *get );

/* The reader of a Get: ReadModal() calls it to read the Get instead of GetReader() or, for a Get
   with a control, GuiReader(), for a Get with a browse, TBReader() */
typedef void ( *GetReaderBlock )( Get *get, Get *getList[], int count, TopBarMenu *menu, int msgRow, int msgLeft, int msgRight, const char *msgColor );

/* The values of exitState, GE_...: xdev-wtui-getexit.h */

/* The starting values of the instance variables for GetNew…() (not the Get object itself);
   NULL or 0 in a field means the default of xBase */
typedef struct
{
   const char    *picture;   /* NULL: none */
   const char    *colorSpec; /* NULL: from SetColor() */
   GetBlock       preBlock;  /* when */
   GetBlock       postBlock; /* valid */
   GetReaderBlock reader;    /* NULL: GetReader(), GuiReader() for a Get with a control, TBReader() for a browse */
   const char    *caption;   /* "" */
   const char    *message;   /* "" */
   void          *cargo;     /* NULL */
} GetInstance;

/* The Get edits the variable value points to; a text needs the size of its buffer with the 0 */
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

/* ---------------------------------------------------------------------------------------------
   GetSys
   --------------------------------------------------------------------------------------------- */

/* READ with a list of count Gets; the Gets stay owned by the program */

/* The block of ReadFormat(), called by ReadModal() before the READ */
typedef void ( *ReadFormatBlock )( void );

Get            *GetActive( Get *get );
xBool           GetApplyKey( Get *get, int key, Get *getList[], int count, TopBarMenu *menu, int msgRow, int msgLeft, int msgRight, const char *msgColor );
xBool           GetDoSetKey( SetKeyBlock block, Get *get, void *cargo );
xBool           GetPostValidate( Get *get );
xBool           GetPreValidate( Get *get );
void            GetReader( Get *get, Get *getList[], int count, TopBarMenu *menu, int msgRow, int msgLeft, int msgRight, const char *msgColor );
xBool           GuiApplyKey( Get *get, int key, Get *getList[], int count, TopBarMenu *menu, int msgRow, int msgLeft, int msgRight, const char *msgColor );
xBool           GuiPostValidate( Get *get );
xBool           GuiPreValidate( Get *get );
void            GuiReader( Get *get, Get *getList[], int count, TopBarMenu *menu, int msgRow, int msgLeft, int msgRight, const char *msgColor );
xBool           RangeCheckC( Get *get, const char *low, const char *high );
xBool           RangeCheckD( Get *get, int low, int high );
xBool           RangeCheckN( Get *get, double low, double high );
xBool           ReadExit( int toggle );
ReadFormatBlock ReadFormat( ReadFormatBlock block );
xBool           ReadInsert( int toggle );
xBool           ReadKill( int toggle );
int             ReadMenuId( void );
xBool           ReadModal( Get *getList[], int count, int pos, TopBarMenu *menu, int msgRow, int msgLeft, int msgRight, const char *msgColor );
xBool           ReadUpdated( int toggle );
const char     *ReadVar( void );
xBool           TBApplyKey( Get *get, TBrowse *browse, int key, Get *getList[], int count, TopBarMenu *menu, int msgRow, int msgLeft, int msgRight, const char *msgColor );
void            TBReader( Get *get, Get *getList[], int count, TopBarMenu *menu, int msgRow, int msgLeft, int msgRight, const char *msgColor );
xBool           Updated( void );

/* ---------------------------------------------------------------------------------------------
   ListBox
   --------------------------------------------------------------------------------------------- */

typedef struct ListBox   ListBox;
typedef struct ScrollBar ScrollBar;

/* The block of a ListBox: fBlock when the focus changes, sBlock when the selected item changes */
typedef void ( *ListBoxBlock )( ListBox *listBox );

/* The starting values of the instance variables for ListBoxNew() (not the ListBox object
   itself); a NULL text or block keeps the default; vScroll only by ListBoxSetVScroll() */
typedef struct
{
   const char  *caption;   /* "" */
   const char  *colorSpec; /* NULL: from SetColor(), 7 colors, 8 for a drop-down list */
   const char  *coldBox;   /* B_SINGLE; "" no box; not 0, 8 or 9 characters: the default */
   const char  *hotBox;    /* B_DOUBLE; "" no box; not 0, 8 or 9 characters: the default */
   const char  *message;   /* "" */
   ListBoxBlock fBlock;    /* NULL */
   ListBoxBlock sBlock;    /* NULL */
   void        *cargo;     /* NULL */
} ListBoxInstance;

/* An item of a ListBox, as ListBoxGetItem() gives it and ListBoxSetItem() takes it */
typedef struct
{
   const char *text;
   const char *data;     /* NULL: none */
} ListBoxItem;

xBool        ListBoxAddItem( ListBox *listBox, const char *text, const char *data );
xBool        ListBoxClose( ListBox *listBox );
xBool        ListBoxDelItem( ListBox *listBox, int position );
xBool        ListBoxDisplay( ListBox *listBox );
int          ListBoxFindText( const ListBox *listBox, const char *text, int position, int caseSensitive, int exact );
void         ListBoxFree( ListBox *listBox );
int          ListBoxGetBottom( const ListBox *listBox );
int          ListBoxGetBuffer( const ListBox *listBox );
int          ListBoxGetCapCol( const ListBox *listBox );
int          ListBoxGetCapRow( const ListBox *listBox );
const char  *ListBoxGetCaption( const ListBox *listBox );
void        *ListBoxGetCargo( const ListBox *listBox );
const char  *ListBoxGetColdBox( const ListBox *listBox );
const char  *ListBoxGetColorSpec( const ListBox *listBox );
const char  *ListBoxGetData( const ListBox *listBox, int position );
xBool        ListBoxGetDropDown( const ListBox *listBox );
ListBoxBlock ListBoxGetFBlock( const ListBox *listBox );
xBool        ListBoxGetHasFocus( const ListBox *listBox );
const char  *ListBoxGetHotBox( const ListBox *listBox );
xBool        ListBoxGetIsOpen( const ListBox *listBox );
ListBoxItem  ListBoxGetItem( const ListBox *listBox, int position );
int          ListBoxGetItemCount( const ListBox *listBox );
int          ListBoxGetLeft( const ListBox *listBox );
const char  *ListBoxGetMessage( const ListBox *listBox );
int          ListBoxGetRight( const ListBox *listBox );
ListBoxBlock ListBoxGetSBlock( const ListBox *listBox );
const char  *ListBoxGetText( const ListBox *listBox, int position );
int          ListBoxGetTop( const ListBox *listBox );
int          ListBoxGetTopItem( const ListBox *listBox );
xBool        ListBoxGetTypeOut( const ListBox *listBox );
ScrollBar   *ListBoxGetVScroll( const ListBox *listBox );
int          ListBoxHitTest( const ListBox *listBox, int row, int col );
xBool        ListBoxInsItem( ListBox *listBox, int position, const char *text, const char *data );
xBool        ListBoxKillFocus( ListBox *listBox );
ListBox     *ListBoxNew( int top, int left, int bottom, int right, int dropDown, const ListBoxInstance *instance );
xBool        ListBoxNextItem( ListBox *listBox );
xBool        ListBoxOpen( ListBox *listBox );
xBool        ListBoxPrevItem( ListBox *listBox );
xBool        ListBoxScroll( ListBox *listBox, int method );
xBool        ListBoxSelect( ListBox *listBox, int position );
xBool        ListBoxSetBottom( ListBox *listBox, int bottom );
xBool        ListBoxSetCapCol( ListBox *listBox, int capCol );
xBool        ListBoxSetCapRow( ListBox *listBox, int capRow );
xBool        ListBoxSetCaption( ListBox *listBox, const char *caption );
xBool        ListBoxSetCargo( ListBox *listBox, void *cargo );
xBool        ListBoxSetColdBox( ListBox *listBox, const char *coldBox );
xBool        ListBoxSetColorSpec( ListBox *listBox, const char *colorSpec );
xBool        ListBoxSetData( ListBox *listBox, int position, const char *data );
xBool        ListBoxSetFBlock( ListBox *listBox, ListBoxBlock fBlock );
xBool        ListBoxSetFocus( ListBox *listBox );
xBool        ListBoxSetHotBox( ListBox *listBox, const char *hotBox );
xBool        ListBoxSetItem( ListBox *listBox, int position, ListBoxItem item );
xBool        ListBoxSetLeft( ListBox *listBox, int left );
xBool        ListBoxSetMessage( ListBox *listBox, const char *message );
xBool        ListBoxSetRight( ListBox *listBox, int right );
xBool        ListBoxSetSBlock( ListBox *listBox, ListBoxBlock sBlock );
xBool        ListBoxSetText( ListBox *listBox, int position, const char *text );
xBool        ListBoxSetTop( ListBox *listBox, int top );
xBool        ListBoxSetTopItem( ListBox *listBox, int topItem );
xBool        ListBoxSetVScroll( ListBox *listBox, ScrollBar *vScroll );

/* ---------------------------------------------------------------------------------------------
   MenuItem
   --------------------------------------------------------------------------------------------- */

typedef struct MenuItem  MenuItem;
typedef struct PopUpMenu PopUpMenu;

/* The block of a MenuItem: called when the item is selected */
typedef void ( *MenuItemBlock )( MenuItem *item );

/* The caption of a separator */
#define MENU_SEPARATOR "─"

/* The starting values of the instance variables for MenuItemNewB() and MenuItemNewO() (not the
   MenuItem object itself); a NULL text, or F, keeps the default; enabled only by
   MenuItemSetEnabled() */
typedef struct
{
   xBool       checked;   /* F */
   const char *style;     /* "√►"; not 2 characters: the default */
   void       *cargo;     /* NULL */
} MenuItemInstance;

void          MenuItemFree( MenuItem *item );
MenuItemBlock MenuItemGetBlock( const MenuItem *item );
const char   *MenuItemGetCaption( const MenuItem *item );
void         *MenuItemGetCargo( const MenuItem *item );
xBool         MenuItemGetChecked( const MenuItem *item );
xBool         MenuItemGetEnabled( const MenuItem *item );
int           MenuItemGetId( const MenuItem *item );
const char   *MenuItemGetMessage( const MenuItem *item );
PopUpMenu    *MenuItemGetPopUp( const MenuItem *item );
int           MenuItemGetShortcut( const MenuItem *item );
const char   *MenuItemGetStyle( const MenuItem *item );
xBool         MenuItemIsPopUp( const MenuItem *item );
MenuItem     *MenuItemNewB( const char *caption, MenuItemBlock block, int shortcut, const char *message, int id, const MenuItemInstance *instance );
MenuItem     *MenuItemNewO( const char *caption, PopUpMenu *popUp, int shortcut, const char *message, int id, const MenuItemInstance *instance );
xBool         MenuItemSetBlock( MenuItem *item, MenuItemBlock block );
xBool         MenuItemSetCaption( MenuItem *item, const char *caption );
xBool         MenuItemSetCargo( MenuItem *item, void *cargo );
xBool         MenuItemSetChecked( MenuItem *item, xBool checked );
xBool         MenuItemSetEnabled( MenuItem *item, xBool enabled );
xBool         MenuItemSetId( MenuItem *item, int id );
xBool         MenuItemSetMessage( MenuItem *item, const char *message );
xBool         MenuItemSetPopUp( MenuItem *item, PopUpMenu *popUp );
xBool         MenuItemSetShortcut( MenuItem *item, int shortcut );
xBool         MenuItemSetStyle( MenuItem *item, const char *style );

/* ---------------------------------------------------------------------------------------------
   MenuSys
   --------------------------------------------------------------------------------------------- */

typedef struct TopBarMenu TopBarMenu;

xBool IsShortCut( TopBarMenu *topBar, int key, int *id );
int   MenuModal( TopBarMenu *topBar, int selection, int msgRow, int msgLeft, int msgRight, const char *msgColor, Get *getList[], int count );

/* ---------------------------------------------------------------------------------------------
   PopUpMenu
   --------------------------------------------------------------------------------------------- */

typedef struct PopUpMenu PopUpMenu;

/* The separators for the border of a PopUpMenu: the left, middle and right characters */
#define SEPARATOR_DOUBLE        "╠═╣"
#define SEPARATOR_SINGLE        "├" MENU_SEPARATOR "┤"
#define SEPARATOR_DOUBLE_SINGLE "╟" MENU_SEPARATOR "╢"

/* The starting values of the instance variables for PopUpNew() (not the PopUpMenu object
   itself); a NULL text keeps the default */
typedef struct
{
   const char *border;    /* B_SINGLE SEPARATOR_SINGLE; "" no border; not 0 or 11 characters:
                             the default */
   const char *colorSpec; /* NULL: from SetColor() */
   void       *cargo;     /* NULL */
} PopUpInstance;

xBool       PopUpAddItem( PopUpMenu *popUp, MenuItem *item );
xBool       PopUpClose( PopUpMenu *popUp, int closeChild );
xBool       PopUpDelItem( PopUpMenu *popUp, int position );
xBool       PopUpDisplay( PopUpMenu *popUp );
void        PopUpFree( PopUpMenu *popUp );
int         PopUpGetAccel( const PopUpMenu *popUp, int key );
const char *PopUpGetBorder( const PopUpMenu *popUp );
int         PopUpGetBottom( const PopUpMenu *popUp );
void       *PopUpGetCargo( const PopUpMenu *popUp );
const char *PopUpGetColorSpec( const PopUpMenu *popUp );
int         PopUpGetCurrent( const PopUpMenu *popUp );
int         PopUpGetFirst( const PopUpMenu *popUp );
MenuItem   *PopUpGetItem( const PopUpMenu *popUp, int position );
int         PopUpGetItemCount( const PopUpMenu *popUp );
int         PopUpGetLast( const PopUpMenu *popUp );
int         PopUpGetLeft( const PopUpMenu *popUp );
int         PopUpGetNext( const PopUpMenu *popUp );
int         PopUpGetPrev( const PopUpMenu *popUp );
int         PopUpGetRight( const PopUpMenu *popUp );
int         PopUpGetShortct( const PopUpMenu *popUp, int key );
int         PopUpGetTop( const PopUpMenu *popUp );
int         PopUpGetWidth( const PopUpMenu *popUp );
int         PopUpHitTest( const PopUpMenu *popUp, int row, int col );
xBool       PopUpInsItem( PopUpMenu *popUp, int position, MenuItem *item );
xBool       PopUpIsOpen( const PopUpMenu *popUp );
PopUpMenu  *PopUpNew( int top, int left, int bottom, int right, const PopUpInstance *instance );
xBool       PopUpOpen( PopUpMenu *popUp );
xBool       PopUpSelect( PopUpMenu *popUp, int position );
xBool       PopUpSetBorder( PopUpMenu *popUp, const char *border );
xBool       PopUpSetBottom( PopUpMenu *popUp, int bottom );
xBool       PopUpSetCargo( PopUpMenu *popUp, void *cargo );
xBool       PopUpSetColorSpec( PopUpMenu *popUp, const char *colorSpec );
xBool       PopUpSetItem( PopUpMenu *popUp, int position, MenuItem *item );
xBool       PopUpSetLeft( PopUpMenu *popUp, int left );
xBool       PopUpSetRight( PopUpMenu *popUp, int right );
xBool       PopUpSetTop( PopUpMenu *popUp, int top );

/* ---------------------------------------------------------------------------------------------
   PushButton
   --------------------------------------------------------------------------------------------- */

typedef struct PushButton PushButton;

/* The block of a PushButton: fBlock when the focus changes, sBlock when the button is pushed */
typedef void ( *PushButtonBlock )( PushButton *pushButton );

/* The starting values of the instance variables for PushButtonNew() (not the PushButton object
   itself); a NULL text or block keeps the default */
typedef struct
{
   const char     *colorSpec; /* NULL: from SetColor() */
   const char     *message;   /* "" */
   const char     *style;     /* "<>"; "" the caption only; not 0, 2 or 8 characters: the default */
   PushButtonBlock fBlock;    /* NULL */
   PushButtonBlock sBlock;    /* NULL */
   void           *cargo;     /* NULL */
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

/* ---------------------------------------------------------------------------------------------
   RadioButto
   --------------------------------------------------------------------------------------------- */

typedef struct RadioButto RadioButto;

/* The block of a RadioButto: fBlock when the focus changes, sBlock when the state changes */
typedef void ( *RadioButtoBlock )( RadioButto *radioButto );

/* The starting values of the instance variables for RadioButtoNew() (not the RadioButto object
   itself); a NULL text or block keeps the default */
typedef struct
{
   const char     *colorSpec; /* NULL: from SetColor() */
   const char     *style;     /* "(* )"; not 4 characters: the default */
   RadioButtoBlock fBlock;    /* NULL */
   RadioButtoBlock sBlock;    /* NULL */
   void           *cargo;     /* NULL */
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
xBool           RadioButtoSetFBlock( RadioButto *radioButto, RadioButtoBlock fBlock );
xBool           RadioButtoSetFocus( RadioButto *radioButto );
xBool           RadioButtoSetRow( RadioButto *radioButto, int row );
xBool           RadioButtoSetSBlock( RadioButto *radioButto, RadioButtoBlock sBlock );
xBool           RadioButtoSetStyle( RadioButto *radioButto, const char *style );

/* ---------------------------------------------------------------------------------------------
   RadioGroup
   --------------------------------------------------------------------------------------------- */

typedef struct RadioGroup RadioGroup;

/* The block of a RadioGroup: fBlock when the focus changes */
typedef void ( *RadioGroupBlock )( RadioGroup *radioGroup );

/* The starting values of the instance variables for RadioGroupNew() (not the RadioGroup object
   itself); a NULL text or block keeps the default */
typedef struct
{
   const char     *caption;   /* "" */
   const char     *colorSpec; /* NULL: from SetColor() */
   const char     *coldBox;   /* B_SINGLE; "" no box; not 0, 8 or 9 characters: the default */
   const char     *hotBox;    /* B_DOUBLE; "" no box; not 0, 8 or 9 characters: the default */
   const char     *message;   /* "" */
   RadioGroupBlock fBlock;    /* NULL */
   void           *cargo;     /* NULL */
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
int             RadioGroupGetTop( const RadioGroup *radioGroup );
xBool           RadioGroupGetTypeOut( const RadioGroup *radioGroup );
int             RadioGroupHitTest( const RadioGroup *radioGroup, int row, int col );
xBool           RadioGroupInsItem( RadioGroup *radioGroup, int position, RadioButto *radioButto );
xBool           RadioGroupKillFocus( RadioGroup *radioGroup );
RadioGroup     *RadioGroupNew( int top, int left, int bottom, int right, const RadioGroupInstance *instance );
xBool           RadioGroupNextItem( RadioGroup *radioGroup );
xBool           RadioGroupPrevItem( RadioGroup *radioGroup );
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

/* ---------------------------------------------------------------------------------------------
   ScrollBar
   --------------------------------------------------------------------------------------------- */

/* The orientation of a ScrollBar */
#define SCROLL_VERTICAL    1
#define SCROLL_HORIZONTAL  2

typedef struct ScrollBar ScrollBar;

/* The block of a ScrollBar: sBlock, called by ScrollBarUpdate() before the thumb moves */
typedef void ( *ScrollBarBlock )( ScrollBar *scrollBar );

/* The starting values of the instance variables for ScrollBarNew() (not the ScrollBar object
   itself); a NULL text or a zero number keeps the default */
typedef struct
{
   const char *colorSpec; /* NULL: from SetColor() */
   const char *style;     /* "↑░▓↓" or "←░▓→" by the orientation; not 4 characters: the default */
   int         current;   /* 1; below 1: 1 */
   int         total;     /* 100; below 1: 100 */
   void       *cargo;     /* NULL */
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

/* ---------------------------------------------------------------------------------------------
   Sidebar
   --------------------------------------------------------------------------------------------- */

/* A menu at the side of the screen, from its row down to MaxRow(), with groups that open their
   items under them; not in xBase */
typedef struct Sidebar Sidebar;

/* The items are menu items, a group is an item with a submenu: see MenuItem */
typedef struct MenuItem MenuItem;

/* The starting values of the instance variables for SidebarNew() (not the Sidebar object
   itself); a NULL text keeps the default */
typedef struct
{
   const char *colorSpec; /* NULL: from SetColor() */
   void       *cargo;     /* NULL */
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

/* ---------------------------------------------------------------------------------------------
   TBColumn
   --------------------------------------------------------------------------------------------- */

typedef struct TBColumn TBColumn;

/* The block of a column gives the value of the current row, of the type of the column; it takes
   its data from the cargo of the column, TBColumnGetCargo() */
typedef const char *( *TBColumnBlockC )( TBColumn *column );
typedef int ( *TBColumnBlockD )( TBColumn *column );
typedef xBool ( *TBColumnBlockL )( TBColumn *column );
typedef double ( *TBColumnBlockN )( TBColumn *column );

/* The color block gets the value just given by the block of the column and changes the four
   colors, which come in as the defColor of the column */
typedef void ( *TBColumnColorBlock )( TBColumn *column, const ITEM *value, int colors[ 4 ] );

/* The styles of TBColumnSetStyle(), TBC_...: xdev-wtui-tbrowse.h */

/* The starting values of the instance variables for TBColumnNewC/D/L/N() (not the TBColumn
   object itself); a NULL text or block, or 0, keeps the default */
typedef struct
{
   const char        *footing;       /* "" */
   const char        *colSep;        /* NULL: the one of the TBrowse */
   const char        *headSep;       /* NULL: the one of the TBrowse */
   const char        *footSep;       /* NULL: the one of the TBrowse */
   const char        *picture;       /* NULL: none */
   int                width;         /* below 1: from the heading, footing and values */
   int                defColor[ 4 ]; /* { 1, 2, 1, 1 }; 0 in an element: its default */
   TBColumnColorBlock colorBlock;    /* NULL: defColor */
   GetBlock           preBlock;      /* NULL */
   GetBlock           postBlock;     /* NULL */
   void              *cargo;         /* NULL */
} TBColumnInstance;

void               TBColumnFree( TBColumn *column );
TBColumnBlockC     TBColumnGetBlockC( const TBColumn *column );
TBColumnBlockD     TBColumnGetBlockD( const TBColumn *column );
TBColumnBlockL     TBColumnGetBlockL( const TBColumn *column );
TBColumnBlockN     TBColumnGetBlockN( const TBColumn *column );
void              *TBColumnGetCargo( const TBColumn *column );
TBColumnColorBlock TBColumnGetColorBlock( const TBColumn *column );
const char        *TBColumnGetColSep( const TBColumn *column );
xBool              TBColumnGetDefColor( const TBColumn *column, int colors[ 4 ] );
const char        *TBColumnGetFooting( const TBColumn *column );
const char        *TBColumnGetFootSep( const TBColumn *column );
const char        *TBColumnGetHeading( const TBColumn *column );
const char        *TBColumnGetHeadSep( const TBColumn *column );
const char        *TBColumnGetPicture( const TBColumn *column );
GetBlock           TBColumnGetPostBlock( const TBColumn *column );
GetBlock           TBColumnGetPreBlock( const TBColumn *column );
char               TBColumnGetType( const TBColumn *column );
int                TBColumnGetWidth( const TBColumn *column );
TBColumn          *TBColumnNewC( const char *heading, TBColumnBlockC block, const TBColumnInstance *instance );
TBColumn          *TBColumnNewD( const char *heading, TBColumnBlockD block, const TBColumnInstance *instance );
TBColumn          *TBColumnNewL( const char *heading, TBColumnBlockL block, const TBColumnInstance *instance );
TBColumn          *TBColumnNewN( const char *heading, TBColumnBlockN block, const TBColumnInstance *instance );
xBool              TBColumnSetBlockC( TBColumn *column, TBColumnBlockC block );
xBool              TBColumnSetBlockD( TBColumn *column, TBColumnBlockD block );
xBool              TBColumnSetBlockL( TBColumn *column, TBColumnBlockL block );
xBool              TBColumnSetBlockN( TBColumn *column, TBColumnBlockN block );
xBool              TBColumnSetCargo( TBColumn *column, void *cargo );
xBool              TBColumnSetColorBlock( TBColumn *column, TBColumnColorBlock block );
xBool              TBColumnSetColSep( TBColumn *column, const char *colSep );
xBool              TBColumnSetDefColor( TBColumn *column, const int colors[ 4 ] );
xBool              TBColumnSetFooting( TBColumn *column, const char *footing );
xBool              TBColumnSetFootSep( TBColumn *column, const char *footSep );
xBool              TBColumnSetHeading( TBColumn *column, const char *heading );
xBool              TBColumnSetHeadSep( TBColumn *column, const char *headSep );
xBool              TBColumnSetPicture( TBColumn *column, const char *picture );
xBool              TBColumnSetPostBlock( TBColumn *column, GetBlock block );
xBool              TBColumnSetPreBlock( TBColumn *column, GetBlock block );
xBool              TBColumnSetStyle( TBColumn *column, int style, int setting );
xBool              TBColumnSetWidth( TBColumn *column, int width );

/* ---------------------------------------------------------------------------------------------
   TBrowse
   --------------------------------------------------------------------------------------------- */

typedef struct TBrowse TBrowse;

/* The blocks of the data source; they take the data from the cargo of the browse,
   TBrowseGetCargo(): the skip block moves rows forward (backward if negative) and gives the
   number of rows it really moved; the go blocks move to the first or to the last row */
typedef void ( *TBrowseGoBlock )( TBrowse *browse );
typedef int ( *TBrowseSkipBlock )( TBrowse *browse, int rows );

/* The block of a key of TBrowseSetKey(); it gives TBR_EXIT, TBR_CONTINUE or TBR_EXCEPTION, the
   values of TBrowseApplyKey(): xdev-wtui-tbrowse.h */
typedef int ( *TBrowseKeyBlock )( TBrowse *browse, int key );

/* The values of the HitTest() functions of TBrowse, Get and the controls */
#define HTNOWHERE           0
#define HTTOPLEFT          -1
#define HTTOP              -2
#define HTTOPRIGHT         -3
#define HTRIGHT            -4
#define HTBOTTOMRIGHT      -5
#define HTBOTTOM           -6
#define HTBOTTOMLEFT       -7
#define HTLEFT             -8
#define HTCAPTION          -1025
#define HTCLIENT           -2049
#define HTCELL             -5121
#define HTHEADING          -5122
#define HTFOOTING          -5123
#define HTHEADSEP          -5124
#define HTFOOTSEP          -5125
#define HTCOLSEP           -5126
#define HTSCROLLTHUMBDRAG  -3073
#define HTSCROLLUNITDEC    -3074
#define HTSCROLLUNITINC    -3075
#define HTSCROLLBLOCKDEC   -3076
#define HTSCROLLBLOCKINC   -3077
#define HTDROPBUTTON       -4097
#define HTSEPARATOR        -4098

/* The starting values of the instance variables for TBrowseNew() (not the TBrowse object
   itself); a NULL text or a zero number keeps the default */
typedef struct
{
   const char      *colorSpec;     /* NULL: from SetColor() */
   const char      *border;        /* "" no border; not 0 or 8 characters: the default */
   const char      *colSep;        /* " " */
   const char      *headSep;       /* "" */
   const char      *footSep;       /* "" */
   const char      *message;       /* "" */
   int              freeze;        /* 0 */
   int              rowPos;        /* 1 */
   int              colPos;        /* 1 */
   TBrowseGoBlock   goTopBlock;    /* NULL */
   TBrowseGoBlock   goBottomBlock; /* NULL */
   TBrowseSkipBlock skipBlock;     /* NULL */
   void            *cargo;         /* NULL */
} TBrowseInstance;

xBool            TBrowseAddColumn( TBrowse *browse, TBColumn *column );
int              TBrowseApplyKey( TBrowse *browse, int key );
xBool            TBrowseColorRect( TBrowse *browse, const int rect[ 4 ], const int colors[ 2 ] );
int              TBrowseColWidth( TBrowse *browse, int column );
xBool            TBrowseConfigure( TBrowse *browse );
xBool            TBrowseDeHilite( TBrowse *browse );
TBColumn        *TBrowseDelColumn( TBrowse *browse, int position );
xBool            TBrowseDown( TBrowse *browse );
xBool            TBrowseEnd( TBrowse *browse );
xBool            TBrowseForceStable( TBrowse *browse );
void             TBrowseFree( TBrowse *browse );
xBool            TBrowseGetAutoLite( const TBrowse *browse );
const char      *TBrowseGetBorder( const TBrowse *browse );
void            *TBrowseGetCargo( const TBrowse *browse );
int              TBrowseGetColCount( const TBrowse *browse );
const char      *TBrowseGetColorSpec( const TBrowse *browse );
int              TBrowseGetColPos( const TBrowse *browse );
const char      *TBrowseGetColSep( const TBrowse *browse );
TBColumn        *TBrowseGetColumn( const TBrowse *browse, int position );
const char      *TBrowseGetFootSep( const TBrowse *browse );
int              TBrowseGetFreeze( const TBrowse *browse );
TBrowseGoBlock   TBrowseGetGoBottomBlock( const TBrowse *browse );
TBrowseGoBlock   TBrowseGetGoTopBlock( const TBrowse *browse );
const char      *TBrowseGetHeadSep( const TBrowse *browse );
xBool            TBrowseGetHitBottom( const TBrowse *browse );
xBool            TBrowseGetHitTop( const TBrowse *browse );
TBrowseKeyBlock  TBrowseGetKey( const TBrowse *browse, int key );
int              TBrowseGetLeftVisible( const TBrowse *browse );
int              TBrowseGetMColPos( const TBrowse *browse );
const char      *TBrowseGetMessage( const TBrowse *browse );
int              TBrowseGetMRowPos( const TBrowse *browse );
int              TBrowseGetNBottom( const TBrowse *browse );
int              TBrowseGetNLeft( const TBrowse *browse );
int              TBrowseGetNRight( const TBrowse *browse );
int              TBrowseGetNTop( const TBrowse *browse );
int              TBrowseGetRightVisible( const TBrowse *browse );
int              TBrowseGetRowCount( const TBrowse *browse );
int              TBrowseGetRowPos( const TBrowse *browse );
TBrowseSkipBlock TBrowseGetSkipBlock( const TBrowse *browse );
xBool            TBrowseGetStable( const TBrowse *browse );
xBool            TBrowseGoBottom( TBrowse *browse );
xBool            TBrowseGoTop( TBrowse *browse );
xBool            TBrowseHilite( TBrowse *browse );
int              TBrowseHitTest( TBrowse *browse, int row, int col );
xBool            TBrowseHome( TBrowse *browse );
xBool            TBrowseInsColumn( TBrowse *browse, int position, TBColumn *column );
xBool            TBrowseInvalidate( TBrowse *browse );
xBool            TBrowseLeft( TBrowse *browse );
TBrowse         *TBrowseNew( int top, int left, int bottom, int right, const TBrowseInstance *instance );
xBool            TBrowsePageDown( TBrowse *browse );
xBool            TBrowsePageUp( TBrowse *browse );
xBool            TBrowsePanEnd( TBrowse *browse );
xBool            TBrowsePanHome( TBrowse *browse );
xBool            TBrowsePanLeft( TBrowse *browse );
xBool            TBrowsePanRight( TBrowse *browse );
xBool            TBrowseRefreshAll( TBrowse *browse );
xBool            TBrowseRefreshCurrent( TBrowse *browse );
xBool            TBrowseRight( TBrowse *browse );
xBool            TBrowseSetAutoLite( TBrowse *browse, xBool autoLite );
xBool            TBrowseSetBorder( TBrowse *browse, const char *border );
xBool            TBrowseSetCargo( TBrowse *browse, void *cargo );
xBool            TBrowseSetColorSpec( TBrowse *browse, const char *colorSpec );
xBool            TBrowseSetColPos( TBrowse *browse, int colPos );
xBool            TBrowseSetColSep( TBrowse *browse, const char *colSep );
TBColumn        *TBrowseSetColumn( TBrowse *browse, int position, TBColumn *column );
xBool            TBrowseSetFootSep( TBrowse *browse, const char *footSep );
xBool            TBrowseSetFreeze( TBrowse *browse, int freeze );
xBool            TBrowseSetGoBottomBlock( TBrowse *browse, TBrowseGoBlock block );
xBool            TBrowseSetGoTopBlock( TBrowse *browse, TBrowseGoBlock block );
xBool            TBrowseSetHeadSep( TBrowse *browse, const char *headSep );
TBrowseKeyBlock  TBrowseSetKey( TBrowse *browse, int key, TBrowseKeyBlock block );
xBool            TBrowseSetMessage( TBrowse *browse, const char *message );
xBool            TBrowseSetNBottom( TBrowse *browse, int nBottom );
xBool            TBrowseSetNLeft( TBrowse *browse, int nLeft );
xBool            TBrowseSetNRight( TBrowse *browse, int nRight );
xBool            TBrowseSetNTop( TBrowse *browse, int nTop );
xBool            TBrowseSetRowPos( TBrowse *browse, int rowPos );
xBool            TBrowseSetSkipBlock( TBrowse *browse, TBrowseSkipBlock block );
xBool            TBrowseSetStyle( TBrowse *browse, int style, int setting );
xBool            TBrowseStabilize( TBrowse *browse );
xBool            TBrowseUp( TBrowse *browse );

/* ---------------------------------------------------------------------------------------------
   TopBarMenu
   --------------------------------------------------------------------------------------------- */

typedef struct TopBarMenu TopBarMenu;

/* The starting values of the instance variables for TopBarNew() (not the TopBarMenu object
   itself); a NULL text keeps the default */
typedef struct
{
   const char *colorSpec; /* NULL: from SetColor() */
   void       *cargo;     /* NULL */
} TopBarInstance;

xBool       TopBarAddItem( TopBarMenu *topBar, MenuItem *item );
xBool       TopBarDelItem( TopBarMenu *topBar, int position );
xBool       TopBarDisplay( TopBarMenu *topBar );
void        TopBarFree( TopBarMenu *topBar );
int         TopBarGetAccel( const TopBarMenu *topBar, int key );
void       *TopBarGetCargo( const TopBarMenu *topBar );
const char *TopBarGetColorSpec( const TopBarMenu *topBar );
int         TopBarGetCurrent( const TopBarMenu *topBar );
int         TopBarGetFirst( const TopBarMenu *topBar );
MenuItem   *TopBarGetItem( const TopBarMenu *topBar, int position );
int         TopBarGetItemCount( const TopBarMenu *topBar );
int         TopBarGetLast( const TopBarMenu *topBar );
int         TopBarGetLeft( const TopBarMenu *topBar );
int         TopBarGetNext( const TopBarMenu *topBar );
int         TopBarGetPrev( const TopBarMenu *topBar );
int         TopBarGetRight( const TopBarMenu *topBar );
int         TopBarGetRow( const TopBarMenu *topBar );
int         TopBarGetShortct( const TopBarMenu *topBar, int key );
int         TopBarHitTest( const TopBarMenu *topBar, int row, int col );
xBool       TopBarInsItem( TopBarMenu *topBar, int position, MenuItem *item );
TopBarMenu *TopBarNew( int row, int left, int right, const TopBarInstance *instance );
xBool       TopBarSelect( TopBarMenu *topBar, int position );
xBool       TopBarSetCargo( TopBarMenu *topBar, void *cargo );
xBool       TopBarSetColorSpec( TopBarMenu *topBar, const char *colorSpec );
xBool       TopBarSetCurrent( TopBarMenu *topBar, int current );
xBool       TopBarSetItem( TopBarMenu *topBar, int position, MenuItem *item );
xBool       TopBarSetLeft( TopBarMenu *topBar, int left );
xBool       TopBarSetRight( TopBarMenu *topBar, int right );
xBool       TopBarSetRow( TopBarMenu *topBar, int row );

#ifdef __cplusplus
}
#endif

#endif /* XDEV_WTUI_CLASSES_H */
