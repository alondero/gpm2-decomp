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
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
int draw_picture(int param_1, int param_2, int param_3, int param_4, int param_5, char *param_6);
int draw_page_background(char param_1);
unsigned int FUN_0047e350(int param_1, unsigned int param_2);
int FUN_0047f0a0(int param_1);
int FUN_0047f1a0(int param_1);
int FUN_0047f320(int param_1, int param_2);
unsigned int FUN_004e4810(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);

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
        int local_1c;
        int local_y;
        int local_14;
        int local_row;
        int local_c;
        int local_8;
    } f;

    f.local_20 = 0;
    f.local_1c = page_choice_1;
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
    for (; (f.local_20 < 10 && (f.local_1c < 0x1a)); f.local_20 = f.local_20 + 1, f.local_1c = f.local_1c + 1) {
        FUN_0047f320(f.local_20, 0);
        f.local_y = f.local_20 * 0x14 + 0x9b;
        text_colour = 0xb;
        draw_text((&PTR_s_Alonso_Oil_0071e380)[(&DAT_006b7430)[f.local_1c]], 0x32, f.local_y, 0);
        f.local_c = 0x89;
        f.local_row = f.local_20 * 0x14 + 0x9c;
        for (f.local_8 = 0; f.local_8 < 5 - *(short *)(&DAT_006b2e40 + (&DAT_006b7430)[f.local_1c] * 0x1a);
            f.local_8 = f.local_8 + 1) {
            draw_picture(0, f.local_c, f.local_row, 0x10, 0x10, control_pictures + 0xa500);
            f.local_c = f.local_c + 0xe;
        }
        draw_text((&country_names)
            [*(short *)(&DAT_006b2e32 + (&DAT_006b7430)[f.local_1c] * 0x1a)], 0xdc, f.local_y, 0);
        if (FUN_0047e350((int)player_team, (&DAT_006b7430)[f.local_1c], 0x10) != 0) {
            if (*(int *)(&DAT_00717ec8 +
                *(short *)(&DAT_006b2e40 + (&DAT_006b7430)[f.local_1c] * 0x1a) * 4) != 0) {
                f.local_14 = (int)((int)
                    (unsigned int)
                    ((unsigned int)teams[player_team].sponsor_interest[(&DAT_006b7430)[f.local_1c]] * 10) /
                    (int)
                    *(int *)(&DAT_00717ec8 +
                    *(short *)(&DAT_006b2e40 + (&DAT_006b7430)[f.local_1c] * 0x1a) * 4));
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
    FUN_004e4810(f.slot5, f.cache_e8a00, 0x1e, 0x40);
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
