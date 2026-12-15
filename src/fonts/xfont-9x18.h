#ifndef XFONT9X18_H
#define XFONT9X18_H

#include <stdint.h>

#define XFONT9X18_WIDTH        9
#define XFONT9X18_HEIGHT       18
#define XFONT9X18_GLYPH_COUNT  4766

extern const uint16_t gtFont9x18Codepoints[XFONT9X18_GLYPH_COUNT];

extern const uint16_t gtFont9x18Bitmaps[XFONT9X18_GLYPH_COUNT][XFONT9X18_HEIGHT];

int gtFindGlyphExact( uint16_t code );
int gtFindGlyph( uint16_t code );

#endif
