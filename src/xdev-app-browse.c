#include "xdev-app-internal.h"

#include <stdlib.h>

#define BROWSE_MARGIN 2

typedef struct
{
   Control *ctrl;
   int      index;
} BrowseCell;

typedef struct
{
   TBrowse         *browse;
   BrowseCountBlock count;
   BrowseCellBlock  cell;
   BrowseDimBlock   dim;
   BrowseCell     **cells;
   int              columns;
   int              current;
   int              row;
} BrowseData;

static int browseRows( Control *ctrl )
{
   BrowseData *data = ctrl->data;
   int         rows = data->count( ctrl );

   return IIF( rows < 0, 0, rows );
}

static int browseSkip( TBrowse *browse, int rows )
{
   Control    *ctrl   = TBrowseGetCargo( browse );
   BrowseData *data   = ctrl->data;
   int         last   = browseRows( ctrl ) - 1;
   int         target = data->current + rows;

   last          = IIF( last < 0, 0, last );
   target        = IIF( target < 0, 0, IIF( target > last, last, target ) );
   rows          = target - data->current;
   data->current = target;

   return rows;
}

static void browseGoTop( TBrowse *browse )
{
   Control    *ctrl = TBrowseGetCargo( browse );
   BrowseData *data = ctrl->data;

   data->current = 0;
}

static void browseGoBottom( TBrowse *browse )
{
   Control    *ctrl = TBrowseGetCargo( browse );
   BrowseData *data = ctrl->data;
   int         rows = browseRows( ctrl );

   data->current = IIF( rows, rows - 1, 0 );
}

static const char *browseValue( TBColumn *column )
{
   BrowseCell *cell = TBColumnGetCargo( column );
   BrowseData *data = cell->ctrl->data;
   const char *text = NULL;

   if( data->current < browseRows( cell->ctrl ) )
      text = data->cell( cell->ctrl, data->current, cell->index );

   return IIF( text, text, "" );
}

static void browseColor( TBColumn *column, const ITEM *value, int colors[ 4 ] )
{
   BrowseCell *cell = TBColumnGetCargo( column );
   BrowseData *data = cell->ctrl->data;

   UNUSED( value );
   if( data->dim && data->current < browseRows( cell->ctrl ) && data->dim( cell->ctrl, data->current ) )
   {
      colors[ 0 ] = 3;
      colors[ 1 ] = 4;
   }
}

static BrowseData *browseOf( const Control *ctrl )
{
   return IIF( ctrl && ctrl->kind == CK_BROWSE, ctrl->data, NULL );
}

static xBool browseStable( Control *ctrl )
{
   BrowseData *data   = ctrl->data;
   int         before = data->row;

   TBrowseForceStable( data->browse );
   data->row = data->current;

   return data->row != before;
}

static int browseMargin( const Control *ctrl )
{
   return IIF( ctrl->right - ctrl->left >= BROWSE_MARGIN * 4, BROWSE_MARGIN, 0 );
}

static void browseDisplay( Control *ctrl )
{
   BrowseData *data   = ctrl->data;
   int         rows   = browseRows( ctrl );
   int         margin = browseMargin( ctrl );
   const char *color  = appControlColor( ctrl, APP_CLR_BROWSE );

   if( !data->columns )
      return;

   if( data->current >= rows )
      data->current = IIF( rows, rows - 1, 0 );

   if( margin )
   {
      appFill( ctrl->top, ctrl->left, ctrl->bottom, ctrl->left + margin - 1, color );
      appOut( ctrl->top + 1, ctrl->left, Replicate( "─", margin ), margin, color );
   }

   TBrowseInvalidate( data->browse );
   TBrowseRefreshAll( data->browse );
   browseStable( ctrl );
}

static void browsePlace( Control *ctrl )
{
   BrowseData *data = ctrl->data;

   TBrowseSetNTop( data->browse, ctrl->top );
   TBrowseSetNLeft( data->browse, ctrl->left + browseMargin( ctrl ) );
   TBrowseSetNBottom( data->browse, ctrl->bottom );
   TBrowseSetNRight( data->browse, ctrl->right );
}

static xBool browseMoved( Control *ctrl )
{
   char *screen = appKeep( ctrl );
   xBool moved  = browseStable( ctrl );

   appKeepEnd( screen );

   return moved;
}

static int browseEvent( Control *ctrl, int key )
{
   BrowseData *data = ctrl->data;

   if( !data->columns || key == K_ESC )
      return CE_IGNORED;

   if( key == K_ENTER && ( ctrl->action || ctrl->closes ) )
   {
      if( browseRows( ctrl ) > 0 )
         appAction( ControlGetApp( ctrl ), ctrl );

      return CE_HANDLED;
   }

   if( TBrowseApplyKey( data->browse, key ) != TBR_CONTINUE )
      return CE_IGNORED;

   if( browseMoved( ctrl ) )
      appChange( ctrl );
   else
      ControlRefresh( ctrl );

   return CE_HANDLED;
}

static void browseClick( Control *ctrl, int row, int col, xBool twice )
{
   BrowseData *data = ctrl->data;
   xBool       cell;

   if( !data->columns )
      return;

   cell = TBrowseHitTest( data->browse, row, col ) == HTCELL;
   TBrowseApplyKey( data->browse, K_LBUTTONDOWN );
   if( browseMoved( ctrl ) )
      appChange( ctrl );

   if( twice && cell && ( ctrl->action || ctrl->closes ) && browseRows( ctrl ) > 0 )
      appAction( ControlGetApp( ctrl ), ctrl );
}

static xBool browseInfo( Control *ctrl, int info[ SI_COUNT ] )
{
   BrowseData *data = ctrl->data;

   info[ SI_VPOS ]   = data->row;
   info[ SI_VPAGE ]  = TBrowseGetRowCount( data->browse );
   info[ SI_VTOTAL ] = browseRows( ctrl );
   info[ SI_HPOS ]   = TBrowseGetColPos( data->browse ) - 1;
   info[ SI_HPAGE ]  = TBrowseGetRightVisible( data->browse ) - TBrowseGetLeftVisible( data->browse ) + 1;
   info[ SI_HTOTAL ] = data->columns;

   return T;
}

static void browseSeek( Control *ctrl, xBool vertical, int pos )
{
   BrowseData *data   = ctrl->data;
   int         before = data->row;

   if( !vertical )
   {
      TBrowseSetColPos( data->browse, pos + 1 );
      ControlRefresh( ctrl );
   }
   else if( BrowseSetRow( ctrl, pos ) && data->row != before )
      appChange( ctrl );
}

static void browseRelease( Control *ctrl )
{
   BrowseData *data = ctrl->data;

   TBrowseFree( data->browse );
   for( int i = 0; i < data->columns; ++i )
      free( data->cells[ i ] );

   free( data->cells );
   free( data );
}

xBool BrowseAddColumn( Control *browse, const char *heading, int width )
{
   BrowseData      *data     = browseOf( browse );
   TBColumnInstance instance = { 0 };
   BrowseCell      *cell;

   if( !data )
      return F;

   cell                = appGrab( sizeof( BrowseCell ) );
   cell->ctrl          = browse;
   cell->index         = data->columns;
   instance.width      = width;
   instance.cargo      = cell;
   instance.colorBlock = browseColor;
   TBrowseAddColumn( data->browse, TBColumnNewC( IIF( heading, heading, "" ), browseValue, &instance ) );
   data->cells = appAppend( data->cells, &data->columns, cell );
   ControlRefresh( browse );

   return T;
}

int BrowseGetCol( const Control *browse )
{
   const BrowseData *data = browseOf( browse );

   return IIF( data, TBrowseGetColPos( data->browse ) - 1, 0 );
}

int BrowseGetRow( const Control *browse )
{
   const BrowseData *data = browseOf( browse );

   return IIF( data, data->row, 0 );
}

struct TBrowse *BrowseGetTBrowse( const Control *browse )
{
   const BrowseData *data = browseOf( browse );

   return IIF( data, data->browse, NULL );
}

Control *BrowseNew( int row, int col, int height, int width, BrowseCountBlock count, BrowseCellBlock cell, const ControlOpts *opts )
{
   TBrowseInstance instance = { 0 };
   Control        *ctrl;
   BrowseData     *data;

   if( !count || !cell )
      return NULL;

   ctrl                   = appControlNew( CK_BROWSE, row, col, "", 0, opts );
   data                   = appGrab( sizeof( BrowseData ) );
   data->count            = count;
   data->cell             = cell;
   instance.colorSpec     = appControlColor( ctrl, APP_CLR_BROWSE );
   instance.colSep        = " │ ";
   instance.headSep       = "─┬─";
   instance.skipBlock     = browseSkip;
   instance.goTopBlock    = browseGoTop;
   instance.goBottomBlock = browseGoBottom;
   instance.cargo         = ctrl;
   data->browse           = TBrowseNew( row, col, row + 1, col + 1, &instance );
   ctrl->data             = data;
   ctrl->height           = height;
   ctrl->width            = width;
   ctrl->canFocus         = T;
   ctrl->display          = browseDisplay;
   ctrl->event            = browseEvent;
   ctrl->place            = browsePlace;
   ctrl->click            = browseClick;
   ctrl->scroll           = browseInfo;
   ctrl->seek             = browseSeek;
   ctrl->release          = browseRelease;

   return ctrl;
}

xBool BrowseSetDimBlock( Control *browse, BrowseDimBlock block )
{
   BrowseData *data = browseOf( browse );

   if( !data )
      return F;

   data->dim = block;
   ControlRefresh( browse );

   return T;
}

xBool BrowseSetRow( Control *browse, int row )
{
   BrowseData *data = browseOf( browse );
   int         rows;

   if( !data )
      return F;

   rows = browseRows( browse );
   row  = IIF( row >= rows, rows - 1, row );
   row  = IIF( row < 0, 0, row );
   if( row == 0 )
      TBrowseGoTop( data->browse );

   data->current = row;
   data->row     = row;
   ControlRefresh( browse );

   return T;
}
