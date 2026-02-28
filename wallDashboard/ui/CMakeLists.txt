SET(SOURCES ui_Screen1.c
    ui.c
    ui_comp_hook.c
    ui_helpers.c
    ui_img_1090607343.c
    ui_img_678835822.c
    ui_img_vector_png.c
    fonts/ui_font_SFProDisplayLight_16.c
    fonts/ui_font_SFProDisplayThin_112.c
    fonts/ui_font_SFProDisplayLight_72.c
    fonts/ui_font_SFProDisplayLight_52.c
    fonts/ui_font_SFCompactDisplayRegular_16.c)

add_library(ui ${SOURCES})
