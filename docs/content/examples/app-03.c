/*
 * $DOC$
 * $DESCRIPTION$
 * Many documents in one program. Each document is a window of its own with an editor, made while the program runs with `WindowNew()`, `WindowAdd()` and `MemoNew()`. The menus File and Window belong to the main window.
 *
 * Ctrl+F6 goes to the next document and Ctrl+F4 closes it. The mouse moves a document by its title. Alt+F4 ends the program.
 *
 * $IMAGE$
 * app-03.c.png
 *
 * $DOCEND$
 */

#include "xdev-app.h"
#include "xdev-inkey.h"

enum
{
   DOC_ROWS = 10,
   DOC_COLS = 40
};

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

static int  documentNumber = 0;
static char askText[ 61 ];

static Window *DocumentNew( App *app, const char *name, const char *text )
{
   int      step = documentNumber % 4;
   int      top  = 6 + step * 3;
   int      left = 23 + step * 6;
   Window  *window;
   Control *editor;

   ++documentNumber;
   window = WindowNew( app, top, left, top + DOC_ROWS, left + DOC_COLS, StrF( "Document %d-[%s]", documentNumber, name ) );
   WindowSetScroll( window, T, T );
   editor = WindowAdd( window, MemoNew( 0, 0, 0, 0, text, NULL ) );
   WindowSetCargo( window, editor );
   AppSetActive( app, window );

   return window;
}

static Control *DocumentEditor( App *app )
{
   return WindowGetCargo( AppGetActive( app ) );
}

static App *AskDialog( const char *title, const char *label )
{
   App        *app    = AppNew();
   Window     *window = AppWindow( app );
   ControlOpts ok     = { 0 };
   ControlOpts cancel = { 0 };

   ok.close      = T;
   ok.result     = 1;
   cancel.close  = T;
   cancel.result = 0;

   WindowSetFrame( window, 9, 10, 15, 69 );
   WindowSetTitle( window, title );
   WindowAdd( window, LabelNew( 1, 2, label, NULL ) );
   WindowAdd( window, FieldNew( 1, 9, askText, ( int )sizeof( askText ), "@S46", NULL ) );
   WindowAdd( window, ButtonNew( 3, 20, "OK", 0, &ok ) );
   WindowAdd( window, ButtonNew( 3, 30, "Cancel", 0, &cancel ) );

   return app;
}

static xBool Ask( const char *title, const char *label )
{
   askText[ 0 ] = '\0';

   return AppExec( AskDialog( title, label ) ) && askText[ 0 ];
}

static void OnNew( App *app, Control *ctrl )
{
   ( void )ctrl;

   if( Ask( "New", "Name:" ) )
      DocumentNew( app, askText, "" );
}

static void OnOpen( App *app, Control *ctrl )
{
   ( void )ctrl;

   if( !Ask( "Open", "File:" ) )
      return;

   if( File( askText ) )
      DocumentNew( app, askText, MemoRead( askText ) );
   else
      Alert( "There is no such file", NULL );
}

static void OnClose( App *app, Control *ctrl )
{
   ( void )ctrl;

   if( DocumentEditor( app ) )
      WindowClose( AppGetActive( app ) );
}

static void OnSave( App *app, Control *ctrl )
{
   Control *editor = DocumentEditor( app );

   ( void )ctrl;

   if( !editor || !Ask( "Save as", "File:" ) )
      return;

   if( MemoWrit( askText, MemoGetText( editor ) ) )
      MemoSetChanged( editor, F );
   else
      Alert( "The file cannot be written", NULL );
}

static void OnPrint( App *app, Control *ctrl )
{
   ( void )app;
   ( void )ctrl;

   Alert( "This example has no printer", NULL );
}

static void OnNext( App *app, Control *ctrl )
{
   ( void )ctrl;

   AppNextWindow( app );
}

static void OnCascade( App *app, Control *ctrl )
{
   ( void )ctrl;

   for( int i = 0; i < AppGetWindowCount( app ); ++i )
   {
      int top  = 3 + ( i % 5 ) * 2;
      int left = 2 + ( i % 5 ) * 5;

      WindowSetFrame( AppGetWindow( app, i ), top, left, top + DOC_ROWS, left + DOC_COLS );
   }
}

static void OnCloseAll( App *app, Control *ctrl )
{
   ( void )ctrl;

   while( AppGetWindowCount( app ) )
      WindowClose( AppGetWindow( app, 0 ) );
}

static App *Words( void )
{
   App        *app    = AppNew();
   Window     *window = AppWindow( app );
   Menu       *menu;
   ControlOpts newOpts      = { 0 };
   ControlOpts openOpts     = { 0 };
   ControlOpts closeOpts    = { 0 };
   ControlOpts saveOpts     = { 0 };
   ControlOpts printOpts    = { 0 };
   ControlOpts exitOpts     = { 0 };
   ControlOpts nextOpts     = { 0 };
   ControlOpts cascadeOpts  = { 0 };
   ControlOpts closeAllOpts = { 0 };

   newOpts.action      = OnNew;
   openOpts.action     = OnOpen;
   closeOpts.action    = OnClose;
   saveOpts.action     = OnSave;
   printOpts.action    = OnPrint;
   exitOpts.close      = T;
   nextOpts.action     = OnNext;
   cascadeOpts.action  = OnCascade;
   closeAllOpts.action = OnCloseAll;

   WindowSetTitle( window, "MDI primary window - Famous words" );
   WindowSetScroll( window, T, T );

   menu = WindowAddMenu( window, MenuNew( "File", K_ALT_F, NULL ) );
   MenuAdd( menu, "New...", 0, &newOpts );
   MenuAdd( menu, "Open...", 0, &openOpts );
   MenuAdd( menu, "Close", K_CTRL_F4, &closeOpts );
   MenuAdd( menu, "Save", 0, &saveOpts );
   MenuAdd( menu, "Save as...", 0, &saveOpts );
   MenuAddLine( menu );
   MenuAdd( menu, "Print...", 0, &printOpts );
   MenuAddLine( menu );
   MenuAdd( menu, "Exit", K_ALT_F4, &exitOpts );

   menu = WindowAddMenu( window, MenuNew( "Window", K_ALT_W, NULL ) );
   MenuAdd( menu, "Next", K_CTRL_F6, &nextOpts );
   MenuAdd( menu, "Cascade", 0, &cascadeOpts );
   MenuAddLine( menu );
   MenuAdd( menu, "Close all", 0, &closeAllOpts );

   DocumentNew( app, "A test", textTest );
   DocumentNew( app, "Lincoln", textLincoln );
   DocumentNew( app, "Untitled", "" );

   return app;
}

int main( void )
{
   GtSetTitle( "xDev-WTUI app-03" );
   AppExec( Words() );

   return 0;
}
