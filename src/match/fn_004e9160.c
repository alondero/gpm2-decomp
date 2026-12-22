// MATCH: exact
// Oracle function at virtual address 0x004e9160.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy
#include "driver.h"
#include "team.h"

extern int unused_0;
extern int page_choice_2;
extern int page_choice_3;
extern unsigned char team_names;
extern short race_index;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_006adb21;
extern unsigned char DAT_006adb5a;
extern unsigned int DAT_006b7430;
extern unsigned int DAT_006b7434;
extern unsigned char text_buffer;
extern unsigned char text_colour;
extern unsigned int app_instance;
extern unsigned int scratch_buffer;
extern short current_year;
extern unsigned char DAT_0071b074;
extern unsigned char DAT_0071b078;
extern char s___2d__0071b06c[];
int draw_text();
int draw_centred_text();
unsigned char * driver_name(int param_1);
int draw_picture(int param_1, int param_2, int param_3, int param_4, int param_5, char *param_6);
int draw_page_background(char param_1);
int draw_aligned_text(unsigned int param_1, int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned char param_6);
int load_helmet(unsigned int param_1);
int sprintf();
int strcpy();

void draw_drivers_championship_page(void)
{
    struct frame {
        char *slot7;
        char *slot6;
        char *slot5;
        char *slot4;
        char *slot3;
        char *slot2;
        char *slot1;
        char *slot0;
        int row;
        int index;
        int y;
        unsigned int same_high;
        int x;
        unsigned int high;
        char text[100];
        unsigned int driver;
        int limit;
    } f;

    f.index = 0;
    f.row = 0;
    draw_page_background(0x23);
    text_colour = 0xb;
    LoadStringA(app_instance, 0x1bbc, &text_buffer, 0xff);
    f.slot0 = &text_buffer;
    sprintf(f.text, f.slot0, (int)current_year);
    draw_aligned_text(f.text, 0x27, 0x37, 10, 0, 0);
    draw_aligned_text(f.text, 0x25, 0x35, 0xe0, 0, 0);
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x1b99, &text_buffer, 0xff);
    f.slot1 = &text_buffer;
    draw_text(f.slot1, 0xac, 100, 0);
    LoadStringA(app_instance, 0x1b9a, &text_buffer, 0xff);
    f.slot2 = &text_buffer;
    draw_text(f.slot2, 0x14f, 100, 0);
    LoadStringA(app_instance, 0x1197, &text_buffer, 0xff);
    f.slot3 = &text_buffer;
    draw_text(f.slot3, 0x1b8, 100, 0);
    text_colour = 0xb;
    f.limit = page_choice_3 <= page_choice_2 + 0x10 ? page_choice_3 : page_choice_2 + 0x10;
    for (f.index = page_choice_2; f.index < f.limit; f.index = f.index + 1) {
        f.driver = (unsigned int)(unsigned short)(&DAT_006b7430)[f.index];
        f.high = (unsigned int)(unsigned short)((&DAT_006b7430)[f.index] >> 0x10);
        f.x = 0xac;
        f.y = f.row * 0x10 + 0x74;
        if ((f.same_high == 0) || ((page_choice_2 + 0) == f.index)) {
            sprintf(f.text, s___2d__0071b06c, f.high + 1);
        }
        else {
            strcpy(f.text, &DAT_0071b074);
        }
        f.same_high = (unsigned int)((unsigned int)(unsigned short)((&DAT_006b7434)[f.index] >> 0x10) == f.high);
        if ((drivers[f.driver].team < 0xe) &&
            (teams[(unsigned int)drivers[f.driver].team].control == 1)) {
            text_colour = 0xdc;
        }
        else {
            text_colour = 0xb;
        }
        draw_text(f.text, f.x, f.y, 0);
        draw_text(driver_name(f.driver), 0xc3, f.y, 0);
        if (drivers[f.driver].team == 14) {
            LoadStringA(app_instance, 0x22f9, &text_buffer, 0xff);
            f.slot4 = &text_buffer;
            draw_text(f.slot4, 0x14f, f.y, 0);
        }
        else {
            draw_text(&team_names +
                (unsigned int)teams[(unsigned int)drivers[f.driver].team].name
                * 0x14, 0x14f, f.y, 0);
        }
        sprintf(f.text, &DAT_0071b078, (unsigned int)drivers[f.driver].season_points);
        draw_text(f.text, 0x1c2, f.y, 0);
        f.row = f.row + 1;
    }
    if (race_index != 0) {
        f.driver = (unsigned int)(unsigned short)DAT_006b7430;
        f.row = f.driver;
        load_helmet(f.driver);
        draw_picture(0, 0x48, 0x8c, 0x40, 0x40, scratch_buffer);
        text_colour = 0xdc;
        LoadStringA(app_instance, 0x2770, &text_buffer, 0xff);
        f.slot5 = &text_buffer;
        draw_centred_text(f.slot5, 0x66, 0xd2, 3);
        draw_centred_text(driver_name(f.driver), 0x66, 0xe6, 0);
        f.driver = (unsigned int)(unsigned short)DAT_006b7434;
        load_helmet(f.driver);
        draw_picture(0, 0x204, 0x8c, 0x40, 0x40, scratch_buffer);
        text_colour = 0xdc;
        if (drivers[f.row].season_points == drivers[f.driver].season_points) {
            LoadStringA(app_instance, 0x277f, &text_buffer, 0xff);
            f.slot6 = &text_buffer;
            draw_centred_text(f.slot6, 0x224, 0xd2, 3);
        }
        else {
            LoadStringA(app_instance, 0x2771, &text_buffer, 0xff);
            f.slot7 = &text_buffer;
            draw_centred_text(f.slot7, 0x224, 0xd2, 3);
        }
        draw_centred_text(driver_name(f.driver), 0x224, 0xe6, 0);
    }
}
