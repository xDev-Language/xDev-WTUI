#ifndef XDEV_GT_COMMON_H
#define XDEV_GT_COMMON_H

extern const uint8_t gtBoxArms[ 0x80 ];

extern const uint8_t gtBoxQuadrants[ 10 ];

typedef struct
{
   uint16_t code;
   int      width;
   int      height;
   uint8_t *pixels;
} GT_GLYPH;

#define GT_GLYPH_MAX 64

extern const uint8_t gtDefaultColors[ 16 ][ 3 ];

extern const int gtFloodDX[ 4 ];
extern const int gtFloodDY[ 4 ];

#define GT_DEFAULT_ROWS 25
#define GT_DEFAULT_COLS 80
#define GT_MIN_ROWS     1
#define GT_MIN_COLS     1
#define GT_MAX_ROWS     256
#define GT_MAX_COLS     256

int     gtPaletteValue( const uint8_t color[ 3 ] );
int     gtSetPaletteValue( uint8_t color[ 3 ], int64_t value );
int     gtInfoPalette( GT_INFO *info, uint8_t colors[ 16 ][ 3 ] );
void    gtCellColors( GT_BASE *gt, uint8_t colors[ 16 ][ 3 ], int row, int col, int color, uint32_t *fore, uint32_t *back );
int     gtInfoInteger( ITEM *item, int minimum, int maximum, int64_t *value );
void    gtInfoPairResult( GT_INFO *info, int first, int second );
int64_t gtEllipseOffset( int64_t position, int center, int radius, int otherRadius );

int             gtGlyphSet( int code, int width, int height, const char *picture );
const GT_GLYPH *gtGlyphFind( uint16_t code );
int             gtGlyphAlpha( const GT_GLYPH *glyph, int x, int y, int width, int height );

#endif
