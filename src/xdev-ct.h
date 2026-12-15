#ifndef XDEV_CT_H
#define XDEV_CT_H

#include "xdev-core.h"

extern int clearChar;

GT_BASE *ctScreen( GT_BASE *current );
void     ctScreenResize( GT_BASE *gt );
void     ctExit( void );
int      ctMoveKey( int key );

int  ctOpen( int top, int left, int bottom, int right, int clear );
int  ctClose( void );
int  ctCloseAll( void );
int  ctCurrent( void );
int  ctSelect( int handle );
int  ctMaxWindow( void );
int  ctMove( int top, int left );
int  ctCenter( int center );
void ctCoords( int center, int *top, int *left, int *bottom, int *right );
void ctFormatCoords( int relative, int *top, int *left, int *bottom, int *right );
int  ctFormat( int top, int left, int bottom, int right );
int  ctBox( const char *frame );
int  ctBoxType( int type );
int  ctBoard( int set, int top, int left, int bottom, int right );
int  ctMode( int top, int left, int bottom, int right );
int  ctSetShadow( int color );
int  ctShadow( void );
int  ctSetMove( int mode );
int  ctStep( int rows, int cols );

#endif
