/*
 * Copyright (c) 2024-2026 xDev-Language
 *
 * Library...: xDev-WTUI
 * File......: app-03.c
 *
 */

/*
 * $DOC$
 * $IMAGE$
 * app-03.c.png
 * $DOCEND$
 */

// The framework, xdev-app.h: many documents in one program. The main window "MDI primary
// window" has the menus File and Window; every document is a window of its own with an editor,
// made while the program runs with the functions of the framework (WindowNew(), WindowAdd(),
// MemoNew()) and not with the macros. Ctrl+F6 goes to the next document, Ctrl+F4 closes it,
// the mouse moves a document by its title; Alt+F4 ends.

#include "xdev-app.h"
#include "xdev-inkey.h"

#define DOC_ROWS 10
#define DOC_COLS 40

static const char *textTest = "This is a test of the emergency\n"
                              "broadcasting system. With the\n"
                              "cooperation of your local and\n"
                              "federal authorities we have\n"
                              "developed this system to keep you\n"
                              "informed in the event of an\n"
                              "emergency.";

static const char *textLincoln = "Four score and seven years ago,\n"
                                 "our fathers brought forth upon\n"
                                 "this continent a new nation,\n"
                                 "conceived in liberty and dedicated\n"
                                 "to the proposition that all men\n"
                                 "are created equal.\n"
                                 "Now we are engaged in a great\n"
                                 "civil war.";

/* The number of the next document and the text of the dialog */
static int  documentNumber = 0;
static char askText[ 61 ];

/* ---------------------------------------------------------------------------------------------
   The documents
   --------------------------------------------------------------------------------------------- */

// A new document: a window with scroll bars and an editor that fills it; the cargo of the window
// is its editor
static Window *DocumentNew( App *app, const char *name, const char *text )
{
   int     step = documentNumber % 4;
   int     top  = 6 + step * 3;
   int     left = 23 + step * 6;
   Window *window;

   window = WindowNew( app, top, left, top + DOC_ROWS, left + DOC_COLS, StrF( "Document %d-[%s]", ++documentNumber, name ) );
   WindowSetScroll( window, T, T );
   WindowSetCargo( window, WindowAdd( window, MemoNew( 0, 0, 0, 0, text, NULL ) ) );
   AppSetActive( app, window );

   return window;
}

// The editor of the active document; NULL: the main window is active
static Control *DocumentEditor( App *app )
{
   return WindowGetCargo( AppGetActive( app ) );
}

/* ---------------------------------------------------------------------------------------------
   The dialog of one text
   --------------------------------------------------------------------------------------------- */

static APP( AskDialog ) FRAME( 9, 10, 15, 69 ) SAY( 1, 2, "" ) FIELD( 1, 9, askText, sizeof askText, "@S46" )
   BUTTON( 3, 20, "OK", 0, CLOSE( 1 ) ) BUTTON( 3, 30, "Cancel", 0, CLOSE( 0 ) ) END_APP

   // Ask for a text in a dialog with the title and the label; T: askText is the text given
   static xBool Ask( const char *title, const char *label )
{
   App *dialog = AskDialog();

   askText[ 0 ] = '\0';
   WindowSetTitle( AppWindow( dialog ), title );
   ControlSetLabel( WindowGetControl( AppWindow( dialog ), 0 ), label );

   return AppExec( dialog ) && *askText;
}

/* ---------------------------------------------------------------------------------------------
   The actions of the menus
   --------------------------------------------------------------------------------------------- */

static void OnNew( App *app, Control *ctrl )
{
   UNUSED( ctrl );
   if( Ask( "New", "Name:" ) )
      DocumentNew( app, askText, "" );
}

static void OnOpen( App *app, Control *ctrl )
{
   UNUSED( ctrl );
   if( !Ask( "Open", "File:" ) )
      return;

   if( File( askText ) )
      DocumentNew( app, askText, MemoRead( askText ) );
   else
      Alert( "There is no such file", NULL );
}

static void OnClose( App *app, Control *ctrl )
{
   UNUSED( ctrl );
   if( DocumentEditor( app ) )
      WindowClose( AppGetActive( app ) );
}

// "Save" and "Save as..." write the active document to a file whose name the dialog gives
static void OnSave( App *app, Control *ctrl )
{
   Control *editor = DocumentEditor( app );

   UNUSED( ctrl );
   if( !editor || !Ask( "Save as", "File:" ) )
      return;

   if( MemoWrit( askText, MemoGetText( editor ) ) )
      MemoSetChanged( editor, F );
   else
      Alert( "The file cannot be written", NULL );
}

static void OnPrint( App *app, Control *ctrl )
{
   UNUSED( app );
   UNUSED( ctrl );
   Alert( "This example has no printer", NULL );
}

static void OnNext( App *app, Control *ctrl )
{
   UNUSED( ctrl );
   AppNextWindow( app );
}

// Put the documents one over another, each a step down and right of the one under it
static void OnCascade( App *app, Control *ctrl )
{
   UNUSED( ctrl );
   for( int i = 0; i < AppGetWindowCount( app ); ++i )
   {
      int top  = 3 + ( i % 5 ) * 2;
      int left = 2 + ( i % 5 ) * 5;

      WindowSetFrame( AppGetWindow( app, i ), top, left, top + DOC_ROWS, left + DOC_COLS );
   }
}

static void OnCloseAll( App *app, Control *ctrl )
{
   UNUSED( ctrl );
   while( AppGetWindowCount( app ) )
      WindowClose( AppGetWindow( app, 0 ) );
}

/* ---------------------------------------------------------------------------------------------
   The screen
   --------------------------------------------------------------------------------------------- */

static APP( Words ) TITLE( "MDI primary window - Famous words" ) SCROLLBARS( T, T )

   MENU( "File", K_ALT_F ) MENU_ITEM( "New...", 0, ACTION( OnNew ) ) MENU_ITEM( "Open...", 0, ACTION( OnOpen ) )
      MENU_ITEM( "Close", K_CTRL_F4, ACTION( OnClose ) ) MENU_ITEM( "Save", 0, ACTION( OnSave ) )
         MENU_ITEM( "Save as...", 0, ACTION( OnSave ) ) MENU_LINE MENU_ITEM( "Print...", 0, ACTION( OnPrint ) ) MENU_LINE
   MENU_ITEM( "Exit", K_ALT_F4, CLOSE( 0 ) ) END_MENU

   MENU( "Window", K_ALT_W ) MENU_ITEM( "Next", K_CTRL_F6, ACTION( OnNext ) ) MENU_ITEM( "Cascade", 0, ACTION( OnCascade ) ) MENU_LINE
   MENU_ITEM( "Close all", 0, ACTION( OnCloseAll ) ) END_MENU

   DocumentNew( app_, "A test", textTest );
DocumentNew( app_, "Lincoln", textLincoln );
DocumentNew( app_, "Untitled", "" );
END_APP

int main( void )
{
   GtSetTitle( "xDev-WTUI app-03" );
   AppExec( Words() );

   return 0;
}
