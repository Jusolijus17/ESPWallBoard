/*******************************************************************************
 * Size: 16 px
 * Bpp: 4
 * Opts: --bpp 4 --size 16 --font /Users/justinlefrancois/SquareLine/assets/SF-Compact-Display-Regular.otf -o /Users/justinlefrancois/SquareLine/assets/ui_font_SFCompactDisplayRegular_16.c --format lvgl --symbols HomeCntrl --no-compress --no-prefilter
 ******************************************************************************/

#include "../ui.h"

#ifndef UI_FONT_SFCOMPACTDISPLAYREGULAR_16
#define UI_FONT_SFCOMPACTDISPLAYREGULAR_16 1
#endif

#if UI_FONT_SFCOMPACTDISPLAYREGULAR_16

/*-----------------
 *    BITMAPS
 *----------------*/

/*Store the image of the glyphs*/
static LV_ATTRIBUTE_LARGE_CONST const uint8_t glyph_bitmap[] = {
    /* U+0043 "C" */
    0x0, 0x3b, 0xee, 0xb4, 0x0, 0x3f, 0xa4, 0x38,
    0xf5, 0xc, 0xb0, 0x0, 0x9, 0xc0, 0xf5, 0x0,
    0x0, 0x14, 0x2f, 0x30, 0x0, 0x0, 0x2, 0xf3,
    0x0, 0x0, 0x0, 0xf, 0x50, 0x0, 0x0, 0x10,
    0xca, 0x0, 0x0, 0x9d, 0x4, 0xfa, 0x43, 0x8f,
    0x50, 0x3, 0xbe, 0xec, 0x40,

    /* U+0048 "H" */
    0xba, 0x0, 0x0, 0xf, 0x6b, 0xa0, 0x0, 0x0,
    0xf6, 0xba, 0x0, 0x0, 0xf, 0x6b, 0xa0, 0x0,
    0x0, 0xf6, 0xbf, 0xff, 0xff, 0xff, 0x6b, 0xb2,
    0x22, 0x22, 0xf6, 0xba, 0x0, 0x0, 0xf, 0x6b,
    0xa0, 0x0, 0x0, 0xf6, 0xba, 0x0, 0x0, 0xf,
    0x6b, 0xa0, 0x0, 0x0, 0xf6,

    /* U+0065 "e" */
    0x0, 0x8d, 0xfc, 0x30, 0x8, 0xd4, 0x28, 0xf1,
    0xf, 0x50, 0x0, 0xd7, 0x1f, 0xff, 0xff, 0xf9,
    0x1f, 0x62, 0x22, 0x21, 0xf, 0x70, 0x0, 0x52,
    0x8, 0xf5, 0x28, 0xf2, 0x0, 0x7d, 0xfc, 0x40,

    /* U+006C "l" */
    0xb9, 0xb9, 0xb9, 0xb9, 0xb9, 0xb9, 0xb9, 0xb9,
    0xb9, 0xb9, 0xb9,

    /* U+006D "m" */
    0xc9, 0xae, 0xd5, 0x3b, 0xfd, 0x50, 0xcf, 0x74,
    0xaf, 0xe5, 0x4b, 0xf2, 0xca, 0x0, 0x1f, 0xa0,
    0x1, 0xf5, 0xc8, 0x0, 0xe, 0x70, 0x0, 0xf6,
    0xc8, 0x0, 0xd, 0x70, 0x0, 0xf6, 0xc8, 0x0,
    0xd, 0x70, 0x0, 0xf6, 0xc8, 0x0, 0xd, 0x70,
    0x0, 0xf6, 0xc8, 0x0, 0xd, 0x70, 0x0, 0xf6,

    /* U+006E "n" */
    0xc8, 0x9e, 0xe9, 0xc, 0xf7, 0x36, 0xf8, 0xcb,
    0x0, 0x8, 0xdc, 0x80, 0x0, 0x6e, 0xc8, 0x0,
    0x6, 0xec, 0x80, 0x0, 0x6e, 0xc8, 0x0, 0x6,
    0xec, 0x80, 0x0, 0x6e,

    /* U+006F "o" */
    0x0, 0x7d, 0xfc, 0x50, 0x7, 0xe5, 0x27, 0xf4,
    0xe, 0x70, 0x0, 0xab, 0x1f, 0x30, 0x0, 0x7e,
    0x1f, 0x40, 0x0, 0x7e, 0xe, 0x70, 0x0, 0xab,
    0x7, 0xe5, 0x27, 0xf4, 0x0, 0x7d, 0xfc, 0x50,

    /* U+0072 "r" */
    0xc9, 0xaf, 0x1c, 0xf7, 0x30, 0xcb, 0x0, 0xc,
    0x80, 0x0, 0xc8, 0x0, 0xc, 0x80, 0x0, 0xc8,
    0x0, 0xc, 0x80, 0x0,

    /* U+0074 "t" */
    0x4, 0xf0, 0x0, 0x4f, 0x0, 0x6f, 0xff, 0xa0,
    0x5f, 0x10, 0x4, 0xf0, 0x0, 0x4f, 0x0, 0x4,
    0xf0, 0x0, 0x4f, 0x0, 0x3, 0xf6, 0x10, 0xa,
    0xfb
};


/*---------------------
 *  GLYPH DESCRIPTION
 *--------------------*/

static const lv_font_fmt_txt_glyph_dsc_t glyph_dsc[] = {
    {.bitmap_index = 0, .adv_w = 0, .box_w = 0, .box_h = 0, .ofs_x = 0, .ofs_y = 0} /* id = 0 reserved */,
    {.bitmap_index = 0, .adv_w = 156, .box_w = 9, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 45, .adv_w = 171, .box_w = 9, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 90, .adv_w = 136, .box_w = 8, .box_h = 8, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 122, .adv_w = 61, .box_w = 2, .box_h = 11, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 133, .adv_w = 217, .box_w = 12, .box_h = 8, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 181, .adv_w = 144, .box_w = 7, .box_h = 8, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 209, .adv_w = 141, .box_w = 8, .box_h = 8, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 241, .adv_w = 87, .box_w = 5, .box_h = 8, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 261, .adv_w = 86, .box_w = 5, .box_h = 10, .ofs_x = 0, .ofs_y = 0}
};

/*---------------------
 *  CHARACTER MAPPING
 *--------------------*/

static const uint16_t unicode_list_0[] = {
    0x0, 0x5, 0x22, 0x29, 0x2a, 0x2b, 0x2c, 0x2f,
    0x31
};

/*Collect the unicode lists and glyph_id offsets*/
static const lv_font_fmt_txt_cmap_t cmaps[] =
{
    {
        .range_start = 67, .range_length = 50, .glyph_id_start = 1,
        .unicode_list = unicode_list_0, .glyph_id_ofs_list = NULL, .list_length = 9, .type = LV_FONT_FMT_TXT_CMAP_SPARSE_TINY
    }
};



/*--------------------
 *  ALL CUSTOM DATA
 *--------------------*/

#if LVGL_VERSION_MAJOR == 8
/*Store all the custom data of the font*/
static  lv_font_fmt_txt_glyph_cache_t cache;
#endif

#if LVGL_VERSION_MAJOR >= 8
static const lv_font_fmt_txt_dsc_t font_dsc = {
#else
static lv_font_fmt_txt_dsc_t font_dsc = {
#endif
    .glyph_bitmap = glyph_bitmap,
    .glyph_dsc = glyph_dsc,
    .cmaps = cmaps,
    .kern_dsc = NULL,
    .kern_scale = 0,
    .cmap_num = 1,
    .bpp = 4,
    .kern_classes = 0,
    .bitmap_format = 0,
#if LVGL_VERSION_MAJOR == 8
    .cache = &cache
#endif
};



/*-----------------
 *  PUBLIC FONT
 *----------------*/

/*Initialize a public general font descriptor*/
#if LVGL_VERSION_MAJOR >= 8
const lv_font_t ui_font_SFCompactDisplayRegular_16 = {
#else
lv_font_t ui_font_SFCompactDisplayRegular_16 = {
#endif
    .get_glyph_dsc = lv_font_get_glyph_dsc_fmt_txt,    /*Function pointer to get glyph's data*/
    .get_glyph_bitmap = lv_font_get_bitmap_fmt_txt,    /*Function pointer to get glyph's bitmap*/
    .line_height = 11,          /*The maximum line height required by the font*/
    .base_line = 0,             /*Baseline measured from the bottom of the line*/
#if !(LVGL_VERSION_MAJOR == 6 && LVGL_VERSION_MINOR == 0)
    .subpx = LV_FONT_SUBPX_NONE,
#endif
#if LV_VERSION_CHECK(7, 4, 0) || LVGL_VERSION_MAJOR >= 8
    .underline_position = -1,
    .underline_thickness = 0,
#endif
    .dsc = &font_dsc,          /*The custom font data. Will be accessed by `get_glyph_bitmap/dsc` */
#if LV_VERSION_CHECK(8, 2, 0) || LVGL_VERSION_MAJOR >= 9
    .fallback = NULL,
#endif
    .user_data = NULL,
};



#endif /*#if UI_FONT_SFCOMPACTDISPLAYREGULAR_16*/

