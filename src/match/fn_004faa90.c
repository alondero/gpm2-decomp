// MATCH: exact
// Oracle function at virtual address 0x004faa90.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#pragma intrinsic(memset)

extern int weather_picture_step;
extern unsigned int scratch_buffer;
int stop_page_timer();
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int show_area(int x, int y, int width, int height);
int show_page(int flags);
int restore_area(int x, int y, int width, int height);

void weather_picture_step_down(void)
{
    int j;
    int i;
    int pictures;
    int pp [64];

    pp[0] = 0;
    pp[1] = 1;
    pp[2] = 2;
    pp[3] = 3;
    pp[4] = 4;
    pp[5] = 5;
    pp[6] = 6;
    pp[7] = 7;
    pp[8] = 0xffffffff;
    pp[9] = 0;
    pp[10] = 1;
    pp[0xb] = 3;
    pp[0xc] = 4;
    pp[0xd] = 6;
    pp[0xe] = 7;
    pp[0xf] = 0xffffffff;
    pp[0x10] = 0xffffffff;
    pp[0x11] = 0xffffffff;
    pp[0x12] = 0;
    pp[0x13] = 2;
    pp[0x14] = 4;
    pp[0x15] = 6;
    pp[0x16] = 0xffffffff;
    pp[0x17] = 0xffffffff;
    pp[0x18] = 0xffffffff;
    pp[0x19] = 0xffffffff;
    pp[0x1a] = 0xffffffff;
    pp[0x1b] = 0;
    pp[0x1c] = 6;
    pp[0x1d] = 0xffffffff;
    pp[0x1e] = 0xffffffff;
    pp[0x1f] = 0xffffffff;
    pp[0x20] = 0xffffffff;
    pp[0x21] = 0xffffffff;
    pp[0x22] = 0xffffffff;
    pp[0x23] = 0;
    pp[0x24] = 0xffffffff;
    pp[0x25] = 0xffffffff;
    pp[0x26] = 0xffffffff;
    pp[0x27] = 0xffffffff;
    memset(pp + 0x28, 0, 0x18 * 4);
    restore_area(0x113, 0x4c, 0x40, 0x40);
    if (weather_picture_step < 5) {
        for (i = 0; i < 8; i = i + 1) {
            for (j = 0; j < 8; j = j + 1) {
                pictures = scratch_buffer + 0x1000;
                pictures = pictures +
                    *(int *)((int)pp + (weather_picture_step * 8) * 4 + j * 4) * 0x40 + i * 0x200;
                if (((int (*)[8])pp)[weather_picture_step][j] >= 0) {
                    draw_picture(0, 0x113, i * 8 + j + 0x4c, 0x40, 1, (char *)pictures);
                }
            }
        }
    }
    else if (weather_picture_step < 10) {
        for (i = 0; i < 8; i = i + 1) {
            for (j = 0; j < 8; j = j + 1) {
                pictures = scratch_buffer;
                pictures = pictures +
                    ((int (*)[8])pp)[9 - weather_picture_step][j] * 0x40 + i * 0x200;
                if (((int (*)[8])pp)[9 - weather_picture_step][j] >= 0) {
                    draw_picture(0, 0x113, i * 8 + j + 0x4c, 0x40, 1, (char *)pictures);
                }
            }
        }
    }
    else {
        stop_page_timer();
        show_page(0);
    }
    weather_picture_step = weather_picture_step + 1;
    show_area(0x113, 0x4c, 0x40, 0x40);
}
