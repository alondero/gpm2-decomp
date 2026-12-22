// MATCH: exact
// Oracle function at virtual address 0x0047ec10.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "team.h"

extern int page_choice_1;
extern char DAT_006b2e32;
extern char DAT_006b2e40;
extern int DAT_006b7430;
extern char text_buffer;
extern int control_pictures;
extern short player_team;
extern char text_colour;
extern char title_buffer;
extern int app_instance;
extern char DAT_00717ec8;
extern unsigned char *PTR_s_Alonso_Oil_0071e380;
extern unsigned char *country_names;
extern unsigned char *PTR_s_xxxxxxxxxx_00716050;
int draw_text(unsigned char *text, int x, int y, int font);
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int draw_page_background(char background);
unsigned int FUN_0047e350(int team, unsigned int param_2);
int FUN_0047f0a0(int redraw);
int FUN_0047f1a0(int redraw);
int FUN_0047f320(int param_1, int redraw);
unsigned int draw_text_pair(unsigned int label, unsigned int text, unsigned int x, unsigned int y);

void draw_sponsors_time_page(void)
{
    struct frame {
        char *slot8;
        char *slot7;
        char *slot6;
        char *slot5;
        char *cache_e8a00;
        char *slot4;
        char *slot3;
        char *slot2;
        char *slot1;
        char *slot0;
        int local_20;
        int i;
        int local_y;
        int local_14;
        int local_row;
        int x;
        int j;
    } f;

    f.local_20 = 0;
    f.i = page_choice_1;
    draw_page_background(0xd);
    FUN_0047f0a0(0);
    FUN_0047f1a0(0);
    f.local_y = 0x87;
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x1f41, &text_buffer, 0xff);
    f.slot0 = &text_buffer;
    draw_text(f.slot0, 0x32, f.local_y, 0);
    LoadStringA(app_instance, 0x1f42, &text_buffer, 0xff);
    f.slot1 = &text_buffer;
    draw_text(f.slot1, 0x8c, f.local_y, 0);
    LoadStringA(app_instance, 0x1f43, &text_buffer, 0xff);
    f.slot2 = &text_buffer;
    draw_text(f.slot2, 0xdc, f.local_y, 0);
    LoadStringA(app_instance, 0x1f44, &text_buffer, 0xff);
    f.slot3 = &text_buffer;
    draw_text(f.slot3, 0x13a, f.local_y, 0);
    LoadStringA(app_instance, 0x1f45, &text_buffer, 0xff);
    f.slot4 = &text_buffer;
    draw_text(f.slot4, 500, f.local_y, 0);
    for (; (f.local_20 < 10 && (f.i < 0x1a)); f.local_20 = f.local_20 + 1, f.i = f.i + 1) {
        FUN_0047f320(f.local_20, 0);
        f.local_y = f.local_20 * 0x14 + 0x9b;
        text_colour = 0xb;
        draw_text((&PTR_s_Alonso_Oil_0071e380)[(&DAT_006b7430)[f.i]], 0x32, f.local_y, 0);
        f.x = 0x89;
        f.local_row = f.local_20 * 0x14 + 0x9c;
        for (f.j = 0; f.j < 5 - *(short *)(&DAT_006b2e40 + (&DAT_006b7430)[f.i] * 0x1a);
            f.j = f.j + 1) {
            draw_picture(0, f.x, f.local_row, 0x10, 0x10, control_pictures + 0xa500);
            f.x = f.x + 0xe;
        }
        draw_text((&country_names)
            [*(short *)(&DAT_006b2e32 + (&DAT_006b7430)[f.i] * 0x1a)], 0xdc, f.local_y, 0);
        if (FUN_0047e350((int)player_team, (&DAT_006b7430)[f.i], 0x10) != 0) {
            if (*(int *)(&DAT_00717ec8 +
                *(short *)(&DAT_006b2e40 + (&DAT_006b7430)[f.i] * 0x1a) * 4) != 0) {
                f.local_14 = (int)((int)
                    (unsigned int)
                    ((unsigned int)teams[player_team].sponsor_interest[(&DAT_006b7430)[f.i]] * 10) /
                    (int)
                    *(int *)(&DAT_00717ec8 +
                    *(short *)(&DAT_006b2e40 + (&DAT_006b7430)[f.i] * 0x1a) * 4));
                f.local_14 = ((f.local_14 < 9 ? f.local_14 : 9) > 0) ?
                    (f.local_14 < 9 ? f.local_14 : 9) : 0;
            }
            else {
                f.local_14 = 9;
            }
        }
        else {
            f.local_14 = 0;
        }
        draw_text((&PTR_s_xxxxxxxxxx_00716050)[f.local_14], 0x1eb, f.local_20 * 0x14 + 0x9d, 0);
    }
    text_colour = 0xb;
    LoadStringA(app_instance, 0x26a2, &title_buffer, 0xff);
    f.cache_e8a00 = &title_buffer;
    LoadStringA(app_instance, 0x3b3c, &text_buffer, 0xff);
    f.slot5 = &text_buffer;
    draw_text_pair(f.slot5, f.cache_e8a00, 0x1e, 0x40);
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x1f46, &text_buffer, 0xff);
    f.slot6 = &text_buffer;
    draw_text(f.slot6, 0x1e, 0x50, 0);
    LoadStringA(app_instance, 0x1f47, &text_buffer, 0xff);
    f.slot7 = &text_buffer;
    draw_text(f.slot7, 0x1e, 0x60, 0);
    LoadStringA(app_instance, 0x1f48, &text_buffer, 0xff);
    f.slot8 = &text_buffer;
    draw_text(f.slot8, 0x1e, 0x70, 0);
}
