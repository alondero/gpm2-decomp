// MATCH: exact
// Oracle function at virtual address 0x004d8ab0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy
#include "driver.h"

extern unsigned char DAT_005beb92;
extern unsigned char DAT_005beb96;
extern unsigned int page_choice_3;
extern unsigned char text_buffer;
extern unsigned char text_colour;
extern unsigned int app_instance;
extern unsigned char *PTR_s_Alonso_Oil_0071e380;
int draw_text(unsigned char *text, int x, int y, int font);
int draw_coloured_panel_text(unsigned int text, int x, int y, unsigned char colour);
int find_driver(unsigned int team, unsigned int seat);
int sprintf();
int strcpy();

void FUN_004d8ab0(int team)
{
    struct {
        char *slot_a18_second;
        char *slot_a18_first;
        char *slot_8fe;
        char *slot_8fc_third;
        char *slot_a16_third;
        char *slot_136;
        char *slot_8fc_second;
        char *slot_a16_second;
        char *slot_135;
        char *slot_8fc_first;
        char *slot_a16_first;
        char *slot_134;
        char *slot_69;
        char *slot_68;
        char *slot_67;
        char *slot_66;
        char *slot_8fd;
        char *slot_a15;
        char *slot_a14;
        unsigned int flags;
        int row;
        char text [300];
        unsigned int contract_races_left;
        int index;
    } fr;

    fr.row = 0x6e;
    LoadStringA(app_instance, 0xa14, &text_buffer, 0xff);
    fr.slot_a14 = &text_buffer;
    draw_text(fr.slot_a14, 0x78, 100, 0);
    LoadStringA(app_instance, 0xa15, &text_buffer, 0xff);
    fr.slot_a15 = &text_buffer;
    sprintf(fr.text, fr.slot_a15,
        (&PTR_s_Alonso_Oil_0071e380)
        [*(int *)&((unsigned char (*)[0xb7c])(&DAT_005beb92 + page_choice_3 * 0x2a))[team][0]]);
    draw_text(fr.text, 0x78, 0x57, 0);
    fr.row = fr.row + 0x14;
    LoadStringA(app_instance, 0x8fd, &text_buffer, 0xff);
    fr.slot_8fd = &text_buffer;
    draw_text(fr.slot_8fd, 0x78, fr.row, 0);
    fr.flags = *(unsigned int *)&((unsigned char (*)[0xb7c])(&DAT_005beb96 + page_choice_3 * 0x2a))[team][0];
    if ((fr.flags & 1) != 0) {
        fr.row = fr.row + 0x10;
        LoadStringA(app_instance, 0x66, &text_buffer, 0xff);
        fr.slot_66 = &text_buffer;
        draw_text(fr.slot_66, 0x96, fr.row, 0);
    }
    if ((fr.flags & 2) != 0) {
        fr.row = fr.row + 0x10;
        LoadStringA(app_instance, 0x67, &text_buffer, 0xff);
        fr.slot_67 = &text_buffer;
        draw_text(fr.slot_67, 0x96, fr.row, 0);
    }
    if ((fr.flags & 4) != 0) {
        fr.row = fr.row + 0x10;
        LoadStringA(app_instance, 0x68, &text_buffer, 0xff);
        fr.slot_68 = &text_buffer;
        draw_text(fr.slot_68, 0x96, fr.row, 0);
    }
    if ((fr.flags & 8) != 0) {
        fr.row = fr.row + 0x10;
        LoadStringA(app_instance, 0x69, &text_buffer, 0xff);
        fr.slot_69 = &text_buffer;
        draw_text(fr.slot_69, 0x96, fr.row, 0);
    }
    if ((fr.flags & 0x10) != 0) {
        fr.row = fr.row + 0x10;
        LoadStringA(app_instance, 0x134, &text_buffer, 0xff);
        fr.slot_134 = &text_buffer;
        draw_text(fr.slot_134, 0x96, fr.row, 0);
        fr.contract_races_left = (unsigned int)drivers[find_driver(team, 0) - 1].contract_races_left;
        LoadStringA(app_instance, 0xa16, &text_buffer, 0xff);
        fr.slot_a16_first = &text_buffer;
        sprintf(fr.text, fr.slot_a16_first, fr.contract_races_left);
        if (fr.contract_races_left == 1) {
            LoadStringA(app_instance, 0x8fc, &text_buffer, 0xff);
            fr.slot_8fc_first = &text_buffer;
            strcpy(fr.text, fr.slot_8fc_first);
        }
        draw_text(fr.text, 0x10e, fr.row, 0);
    }
    if ((fr.flags & 0x20) != 0) {
        fr.row = fr.row + 0x10;
        LoadStringA(app_instance, 0x135, &text_buffer, 0xff);
        fr.slot_135 = &text_buffer;
        draw_text(fr.slot_135, 0x96, fr.row, 0);
        fr.contract_races_left = (unsigned int)drivers[find_driver(team, 1) - 1].contract_races_left;
        LoadStringA(app_instance, 0xa16, &text_buffer, 0xff);
        fr.slot_a16_second = &text_buffer;
        sprintf(fr.text, fr.slot_a16_second, fr.contract_races_left);
        if (fr.contract_races_left == 1) {
            LoadStringA(app_instance, 0x8fc, &text_buffer, 0xff);
            fr.slot_8fc_second = &text_buffer;
            strcpy(fr.text, fr.slot_8fc_second);
        }
        draw_text(fr.text, 0x10e, fr.row, 0);
    }
    if ((fr.flags & 0x40) != 0) {
        fr.row = fr.row + 0x10;
        LoadStringA(app_instance, 0x136, &text_buffer, 0xff);
        fr.slot_136 = &text_buffer;
        draw_text(fr.slot_136, 0x96, fr.row, 0);
        fr.index = find_driver(team, 2) - 1;
        if (fr.index >= 0) {
            fr.contract_races_left = (unsigned int)drivers[fr.index].contract_races_left;
            LoadStringA(app_instance, 0xa16, &text_buffer, 0xff);
            fr.slot_a16_third = &text_buffer;
            sprintf(fr.text, fr.slot_a16_third, fr.contract_races_left);
            if (fr.contract_races_left == 1) {
                LoadStringA(app_instance, 0x8fc, &text_buffer, 0xff);
                fr.slot_8fc_third = &text_buffer;
                strcpy(fr.text, fr.slot_8fc_third);
            }
            draw_text(fr.text, 0x10e, fr.row, 0);
        }
    }
    fr.row = fr.row + 0x10;
    LoadStringA(app_instance, 0x8fe, &text_buffer, 0xff);
    fr.slot_8fe = &text_buffer;
    draw_text(fr.slot_8fe, 0x78, fr.row, 0);
    LoadStringA(app_instance, 0xa18, &text_buffer, 0xff);
    fr.slot_a18_first = &text_buffer;
    draw_coloured_panel_text(fr.slot_a18_first, 0x122, fr.row + 0x20, 0xb);
    text_colour = 0xb;
    LoadStringA(app_instance, 0xa18, &text_buffer, 0xff);
    fr.slot_a18_second = &text_buffer;
    draw_text(fr.slot_a18_second, 0x122, fr.row + 0x32, 0);
}
