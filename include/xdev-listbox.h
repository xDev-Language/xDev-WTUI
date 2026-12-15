#ifndef XDEV_LISTBOX_H
#define XDEV_LISTBOX_H

#include "xdev-scrollbar.h"

#ifdef __cplusplus
extern "C"
{
#endif

   typedef struct ListBox   ListBox;
   typedef struct ScrollBar ScrollBar;

   typedef void ( *ListBoxBlock )( ListBox *listBox );

   typedef struct
   {
      const char  *caption;
      const char  *colorSpec;
      const char  *coldBox;
      const char  *hotBox;
      const char  *message;
      ListBoxBlock fBlock;
      ListBoxBlock sBlock;
      void        *cargo;
   } ListBoxInstance;

   typedef struct
   {
      const char *text;
      const char *data;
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
   const char  *ListBoxGetTextValue( const ListBox *listBox );
   int          ListBoxGetTop( const ListBox *listBox );
   int          ListBoxGetTopItem( const ListBox *listBox );
   xBool        ListBoxGetTypeOut( const ListBox *listBox );
   int          ListBoxGetValue( const ListBox *listBox );
   ScrollBar   *ListBoxGetVScroll( const ListBox *listBox );
   int          ListBoxHitTest( const ListBox *listBox, int row, int col );
   xBool        ListBoxInsItem( ListBox *listBox, int position, const char *text, const char *data );
   xBool        ListBoxKillFocus( ListBox *listBox );
   ListBox     *ListBoxNew( int top, int left, int bottom, int right, int dropDown, const ListBoxInstance *instance );
   xBool        ListBoxNextItem( ListBox *listBox );
   xBool        ListBoxOpen( ListBox *listBox );
   xBool        ListBoxPrevItem( ListBox *listBox );
   ScrollBar   *ListBoxRemoveVScroll( ListBox *listBox );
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

#ifdef __cplusplus
}
#endif

#endif
