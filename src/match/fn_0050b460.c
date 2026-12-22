// MATCH: exact
// Oracle function at virtual address 0x0050b460.

#define WIN32_LEAN_AND_MEAN
#define strcpy strcpy_hidden
#include <windows.h>
#undef strcpy
#include "track.h"

typedef int code();

extern char target_weather;
extern unsigned char session_type;
extern unsigned char text_buffer;
extern unsigned char text_colour;
extern unsigned int graphics_buffer;
extern unsigned int app_instance;
extern unsigned int icon_bar_pictures;
extern unsigned char page_background;
extern unsigned char DAT_0071becc;
extern char s_pit_boy_pcx_0071bec0[];
int no_key_action(void);
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int palette_is_black(void);
int load_backdrop(char *name, unsigned int flags);
int save_screen(void);
int fill_area(int x, int y, int width, int height, int colour);
int fade_to_black(code *callback);
int draw_big_letters(char *text, int x, unsigned int y);
int strcpy();

void draw_start_lights_page(void)
{
    char this_text[32];
    int this_coords[6];
    int i;
    int the_string_id;
    int j;
    int first_y_2;
    int format_2;
    int step_a;

    this_coords[0] = 0;
    this_coords[1] = 0x1b4;
    this_coords[2] = 0x170;
    this_coords[3] = 0x130;
    this_coords[4] = 0xf0;
    this_coords[5] = 0xb0;
    j = 0x80;
    first_y_2 = 0x15b;
    i = 0x15a;
    step_a = 0;
    if (palette_is_black() != 0) {
        fade_to_black((void *)no_key_action);
    }
    load_backdrop(s_pit_boy_pcx_0071bec0, 4);
    if (session_type == 5) {
        for (step_a = 0; step_a < 5; step_a = step_a + 1) {
            draw_picture(step_a + 5, this_coords[5 - step_a], 0x7c, 0x18, 0x1c, graphics_buffer + 20000);
        }
    }
    save_screen();
    page_background = 0xff;
    text_colour = 0xb;
    draw_big_letters(current_track.name, j, first_y_2);
    strcpy(this_text, &DAT_0071becc);
    the_string_id = (unsigned int)session_type * 3 + 0x912;
    for (step_a = 0; step_a < 2; step_a = step_a + 1) {
        i = i + 0x1a;
        LoadStringA(app_instance, the_string_id++, &text_buffer, 0xff);
        format_2 = (int)&text_buffer;
        draw_big_letters(format_2, j, i);
    }
    fill_area(j, i + 0x16, 0x14, 0x14, 0xb);
    draw_picture(target_weather + 0x4e, j, i + 0x16, 0x14, 0x14, icon_bar_pictures);
}
