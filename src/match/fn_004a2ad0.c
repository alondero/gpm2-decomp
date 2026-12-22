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
extern char DAT_00715080;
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
    struct {
        int third;
        int second;
        int first;
        int counter;
        char buffer[52];
    } local_44;

    local_44.counter = 0;
    sprintf(local_44.buffer, s_tracks_track_d_pcx_00718a74, (int)track_number);
    if (DAT_00715080 != 18) {
        load_backdrop(local_44.buffer, 4);
        save_screen();
        DAT_00715080 = 18;
    }
    else {
        restore_screen();
    }
    for (; local_44.counter < 0x1a; local_44.counter = local_44.counter + 1) {
        draw_picture((int)cars[local_44.counter].heading,
            (int)cars[local_44.counter].x,
            (int)cars[local_44.counter].y, 8, 8, &DAT_00638d00);
        draw_number((int)cars[local_44.counter].x, 0x14, local_44.counter * 0xf + 0x14, 0);
        draw_number((int)cars[local_44.counter].y, 0x46, local_44.counter * 0xf + 0x14, 0);
    }
    LoadStringA(app_instance, 0x1c0c, &text_buffer, 0xff);
    local_44.first = (int)&text_buffer;
    draw_text(local_44.first, 0xbe, 0xfe, 0);
    LoadStringA(app_instance, 0x1c0d, &text_buffer, 0xff);
    local_44.second = (int)&text_buffer;
    draw_text(local_44.second, 0xbe, 0xd6, 0);
    LoadStringA(app_instance, 0x1c0e, &text_buffer, 0xff);
    local_44.third = (int)&text_buffer;
    draw_text(local_44.third, 0x1cc, 0x168, 0);
    draw_number((int)focus_car, 0x1cc, 0x186, 0);
}
