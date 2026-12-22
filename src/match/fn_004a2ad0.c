// MATCH: exact
// Oracle function at virtual address 0x004a2ad0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "car.h"

extern char DAT_00638d00;
extern short focus_car;
extern char text_buffer;
extern int app_instance;
extern char page_background;
extern short track_number;
extern char s_tracks_track_d_pcx_00718a74[];
int draw_number(int number, unsigned int x, unsigned int y, unsigned int font);
int draw_text(unsigned char *text, int x, int y, int font);
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int load_backdrop(char *name, unsigned int flags);
int save_screen(void);
int restore_screen(void);
int sprintf();

void draw_grid_editor_page(void)
{
    char the_buffer[52];
    int first_8;
    int the_counter;
    int the_second;
    int this_third;

    the_counter = 0;
    sprintf(the_buffer, s_tracks_track_d_pcx_00718a74, (int)track_number);
    if (page_background != 18) {
        load_backdrop(the_buffer, 4);
        save_screen();
        page_background = 18;
    }
    else {
        restore_screen();
    }
    for (; the_counter < 0x1a; the_counter = the_counter + 1) {
        draw_picture((int)cars[the_counter].heading,
            (int)cars[the_counter].x,
            (int)cars[the_counter].y, 8, 8, &DAT_00638d00);
        draw_number((int)cars[the_counter].x, 0x14, the_counter * 0xf + 0x14, 0);
        draw_number((int)cars[the_counter].y, 0x46, the_counter * 0xf + 0x14, 0);
    }
    LoadStringA(app_instance, 0x1c0c, &text_buffer, 0xff);
    first_8 = (int)&text_buffer;
    draw_text(first_8, 0xbe, 0xfe, 0);
    LoadStringA(app_instance, 0x1c0d, &text_buffer, 0xff);
    the_second = (int)&text_buffer;
    draw_text(the_second, 0xbe, 0xd6, 0);
    LoadStringA(app_instance, 0x1c0e, &text_buffer, 0xff);
    this_third = (int)&text_buffer;
    draw_text(this_third, 0x1cc, 0x168, 0);
    draw_number((int)focus_car, 0x1cc, 0x186, 0);
}
