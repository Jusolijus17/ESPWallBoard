SET(SOURCES screens/ui_Screen1.c
    ui.c
    components/ui_comp_hook.c
    ui_helpers.c
    images/ui_img_snow_png.c
    images/ui_img_lightbulb_slash_fill_png.c
    images/ui_img_sunset_fill_png.c
    images/ui_img_dial_medium_fill_png.c
    images/ui_img_1580211238.c
    images/ui_img_cloudy_png.c
    images/ui_img_partlysunny_png.c
    images/ui_img_rainy_png.c
    images/ui_img_starnight_png.c
    images/ui_img_sunny_png.c
    images/ui_img_thunderstorm_png.c
    fonts/ui_font_SFCompactDisplayRegular_16.c
    fonts/ui_font_SFProDisplayLight_16.c
    fonts/ui_font_SFProDisplayLight_52.c
    fonts/ui_font_SFProDisplayLight_72.c
    fonts/ui_font_SFProDisplayThin_112.c)

add_library(ui ${SOURCES})
