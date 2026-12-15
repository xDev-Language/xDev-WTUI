/*
 * $DOC$
 * $DESCRIPTION$
 * An editor of a text file in one window with the menus File and Edit. It opens the file given as the first argument. Without an argument it opens its own source, or a short text when the source is not there.
 *
 * The program reads the file with `MemoRead()`, writes it with `MemoWrit()` and asks about a changed text with `Alert()`. Alt+F, Alt+E or F10 open the menus. Alt+F4 ends the program.
 *
 * $IMAGE$
 * app-04.c.png
 *
 * $DOCEND$
 */

#include "xdev-app.h"
#include "xdev-inkey.h"

#include <stdio.h>

static const char *sample = "/*\n"
                            " * Textedit\n"
                            " */\n"
                            "\n"
                            "#include \"xdev-app.h\"\n"
                            "\n"
                            "int main( void )\n"
                            "{\n"
                            "   AppExec( Editor() );\n"
                            "\n"
                            "   return 0;\n"
                            "}\n";

static Control *editor;
static Window  *mainWindow;

static char fileName[ 201 ] = "";
static char askName[ 201 ];

static App *FileDialog( const char *title )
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
   WindowAdd( window, LabelNew( 1, 2, "File:", NULL ) );
   WindowAdd( window, FieldNew( 1, 9, askName, ( int )sizeof( askName ), "@S46", NULL ) );
   WindowAdd( window, ButtonNew( 3, 20, "OK", 0, &ok ) );
   WindowAdd( window, ButtonNew( 3, 30, "Cancel", 0, &cancel ) );

   return app;
}

static xBool FileAsk( const char *title )
{
   snprintf( askName, sizeof( askName ), "%s", fileName );

   return AppExec( FileDialog( title ) ) && askName[ 0 ];
}

static void TitleShow( void )
{
   if( fileName[ 0 ] )
      WindowSetTitle( mainWindow, StrF( "Textedit - %s", fileName ) );
   else
      WindowSetTitle( mainWindow, "Textedit" );
}

static void FileLoad( const char *name )
{
   snprintf( fileName, sizeof( fileName ), "%s", name );
   MemoSetText( editor, MemoRead( fileName ) );
   TitleShow();
}

static xBool FileSave( xBool always )
{
   if( always || !fileName[ 0 ] )
   {
      if( !FileAsk( "Save as" ) )
         return F;

      snprintf( fileName, sizeof( fileName ), "%s", askName );
   }

   if( !MemoWrit( fileName, MemoGetText( editor ) ) )
   {
      Alert( "The file cannot be written", NULL );
      return F;
   }

   MemoSetChanged( editor, F );
   TitleShow();

   return T;
}

static xBool FileLeave( void )
{
   static const char *options[] = { "Save", "Discard", "Cancel", NULL };
   int                choice;

   if( !MemoGetChanged( editor ) )
      return T;

   choice = Alert( "The text has changed", options );

   return choice == 2 || ( choice == 1 && FileSave( F ) );
}

static void OnNew( App *app, Control *ctrl )
{
   ( void )app;
   ( void )ctrl;

   if( FileLeave() )
   {
      fileName[ 0 ] = '\0';
      MemoSetText( editor, "" );
      TitleShow();
   }
}

static void OnOpen( App *app, Control *ctrl )
{
   ( void )app;
   ( void )ctrl;

   if( FileLeave() && FileAsk( "Open" ) )
   {
      if( File( askName ) )
         FileLoad( askName );
      else
         Alert( "There is no such file", NULL );
   }
}

static void OnSave( App *app, Control *ctrl )
{
   ( void )app;
   ( void )ctrl;

   FileSave( F );
}

static void OnSaveAs( App *app, Control *ctrl )
{
   ( void )app;
   ( void )ctrl;

   FileSave( T );
}

static void OnExit( App *app, Control *ctrl )
{
   ( void )ctrl;

   if( FileLeave() )
      AppClose( app, 0 );
}

static void OnPaste( App *app, Control *ctrl )
{
   ( void )app;
   ( void )ctrl;

   MemoInsert( editor, GtGetClipboard() );
}

static void OnCopyAll( App *app, Control *ctrl )
{
   ( void )app;
   ( void )ctrl;

   GtSetClipboard( MemoGetText( editor ) );
}

static void OnClear( App *app, Control *ctrl )
{
   ( void )app;
   ( void )ctrl;

   MemoSetText( editor, "" );
   MemoSetChanged( editor, T );
}

static xBool OnKey( App *app, int key )
{
   if( key != K_ESC && key != K_CLOSE )
      return F;

   if( FileLeave() )
      AppClose( app, 0 );

   return T;
}

static App *Editor( void )
{
   App        *app = AppNew();
   Menu       *menu;
   ControlOpts newOpts     = { 0 };
   ControlOpts openOpts    = { 0 };
   ControlOpts saveOpts    = { 0 };
   ControlOpts saveAsOpts  = { 0 };
   ControlOpts exitOpts    = { 0 };
   ControlOpts pasteOpts   = { 0 };
   ControlOpts copyAllOpts = { 0 };
   ControlOpts clearOpts   = { 0 };

   newOpts.action     = OnNew;
   openOpts.action    = OnOpen;
   saveOpts.action    = OnSave;
   saveAsOpts.action  = OnSaveAs;
   exitOpts.action    = OnExit;
   pasteOpts.action   = OnPaste;
   copyAllOpts.action = OnCopyAll;
   clearOpts.action   = OnClear;

   mainWindow = AppWindow( app );
   WindowSetTitle( mainWindow, "Textedit" );
   WindowSetScroll( mainWindow, T, T );
   AppOnKey( app, OnKey );

   menu = WindowAddMenu( mainWindow, MenuNew( "File", K_ALT_F, NULL ) );
   MenuAdd( menu, "New", 0, &newOpts );
   MenuAdd( menu, "Open...", K_F3, &openOpts );
   MenuAdd( menu, "Save", K_F2, &saveOpts );
   MenuAdd( menu, "Save as...", 0, &saveAsOpts );
   MenuAddLine( menu );
   MenuAdd( menu, "Exit", K_ALT_F4, &exitOpts );

   menu = WindowAddMenu( mainWindow, MenuNew( "Edit", K_ALT_E, NULL ) );
   MenuAdd( menu, "Paste", AK_SH_INS, &pasteOpts );
   MenuAdd( menu, "Copy all", K_CTRL_INS, &copyAllOpts );
   MenuAddLine( menu );
   MenuAdd( menu, "Clear", 0, &clearOpts );

   editor = WindowAdd( mainWindow, MemoNew( 0, 0, 0, 0, sample, NULL ) );

   return app;
}

int main( int argc, char *argv[] )
{
   App *app = Editor();

   GtSetTitle( "xDev-WTUI app-04" );
   if( argc > 1 && File( argv[ 1 ] ) )
      FileLoad( argv[ 1 ] );
   else if( File( "app-04.c" ) )
      FileLoad( "app-04.c" );

   AppExec( app );

   return 0;
}
