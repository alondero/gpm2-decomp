// MATCH: exact
// Oracle function at virtual address 0x004d8ab0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy
#include "mail.h"
#include "window.h"
#include "driver.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_6;
extern unsigned int page_choice_3;
extern unsigned char text_buffer;
extern unsigned char text_colour;
extern unsigned int app_instance;
extern unsigned char *sponsor_names;
int draw_text(unsigned char *text, int x, int y, int font);
int draw_coloured_panel_text(unsigned int text, int x, int y, unsigned char colour);
int find_driver(unsigned int team, unsigned int seat);
int sprintf();
int strcpy();

void draw_personnel_mail(int team)
{
    char *the_slot_a18_second;
    char *slot_a18_first_8;
    char *slot_8fe_8;
    char *slot_8fc_third_4;
    char *slot_a16_third_8;
    char *slot_136;
    char *slot_8fc_second_a;
    char *the_slot_a16_second;
    char *slot_135;
    char *slot_8fc_first_5;
    char *the_slot_a16_first;
    char *slot_134;
    char *slot_4;
    char *slot_3;
    char *slot_2;
    char *the_slot;
    char *the_slot_8fd;
    char *slot_a15_5;
    char *slot_a14_5;
    unsigned int this_flags;
    int row_4;
    char this_text[300];
    unsigned int contract_races_left_9;
    int index_9;

    row_4 = 0x6e;
    LoadStringA(app_instance, 0xa14, &text_buffer, 0xff);
    slot_a14_5 = &text_buffer;
    draw_text(slot_a14_5, 0x78, 100, 0);
    LoadStringA(app_instance, 0xa15, &text_buffer, 0xff);
    slot_a15_5 = &text_buffer;
    sprintf(this_text, slot_a15_5,
        (&sponsor_names)
        [*(int *)mail[team][page_choice_3].values]);
    draw_text(this_text, 0x78, 0x57, 0);
    row_4 = row_4 + 0x14;
    LoadStringA(app_instance, 0x8fd, &text_buffer, 0xff);
    the_slot_8fd = &text_buffer;
    draw_text(the_slot_8fd, 0x78, row_4, 0);
    this_flags = *(unsigned int *)&mail[team][page_choice_3].values[1];
    if ((this_flags & 1) != 0) {
        row_4 = row_4 + 0x10;
        LoadStringA(app_instance, 0x66, &text_buffer, 0xff);
        the_slot = &text_buffer;
        draw_text(the_slot, 0x96, row_4, 0);
    }
    if ((this_flags & 2) != 0) {
        row_4 = row_4 + 0x10;
        LoadStringA(app_instance, 0x67, &text_buffer, 0xff);
        slot_2 = &text_buffer;
        draw_text(slot_2, 0x96, row_4, 0);
    }
    if ((this_flags & 4) != 0) {
        row_4 = row_4 + 0x10;
        LoadStringA(app_instance, 0x68, &text_buffer, 0xff);
        slot_3 = &text_buffer;
        draw_text(slot_3, 0x96, row_4, 0);
    }
    if ((this_flags & 8) != 0) {
        row_4 = row_4 + 0x10;
        LoadStringA(app_instance, 0x69, &text_buffer, 0xff);
        slot_4 = &text_buffer;
        draw_text(slot_4, 0x96, row_4, 0);
    }
    if ((this_flags & 0x10) != 0) {
        row_4 = row_4 + 0x10;
        LoadStringA(app_instance, 0x134, &text_buffer, 0xff);
        slot_134 = &text_buffer;
        draw_text(slot_134, 0x96, row_4, 0);
        contract_races_left_9 = (unsigned int)drivers[find_driver(team, 0) - 1].contract_races_left;
        LoadStringA(app_instance, 0xa16, &text_buffer, 0xff);
        the_slot_a16_first = &text_buffer;
        sprintf(this_text, the_slot_a16_first, contract_races_left_9);
        if (contract_races_left_9 == 1) {
            LoadStringA(app_instance, 0x8fc, &text_buffer, 0xff);
            slot_8fc_first_5 = &text_buffer;
            strcpy(this_text, slot_8fc_first_5);
        }
        draw_text(this_text, 0x10e, row_4, 0);
    }
    if ((this_flags & 0x20) != 0) {
        row_4 = row_4 + 0x10;
        LoadStringA(app_instance, 0x135, &text_buffer, 0xff);
        slot_135 = &text_buffer;
        draw_text(slot_135, 0x96, row_4, 0);
        contract_races_left_9 = (unsigned int)drivers[find_driver(team, 1) - 1].contract_races_left;
        LoadStringA(app_instance, 0xa16, &text_buffer, 0xff);
        the_slot_a16_second = &text_buffer;
        sprintf(this_text, the_slot_a16_second, contract_races_left_9);
        if (contract_races_left_9 == 1) {
            LoadStringA(app_instance, 0x8fc, &text_buffer, 0xff);
            slot_8fc_second_a = &text_buffer;
            strcpy(this_text, slot_8fc_second_a);
        }
        draw_text(this_text, 0x10e, row_4, 0);
    }
    if ((this_flags & 0x40) != 0) {
        row_4 = row_4 + 0x10;
        LoadStringA(app_instance, 0x136, &text_buffer, 0xff);
        slot_136 = &text_buffer;
        draw_text(slot_136, 0x96, row_4, 0);
        index_9 = find_driver(team, 2) - 1;
        if (index_9 >= 0) {
            contract_races_left_9 = (unsigned int)drivers[index_9].contract_races_left;
            LoadStringA(app_instance, 0xa16, &text_buffer, 0xff);
            slot_a16_third_8 = &text_buffer;
            sprintf(this_text, slot_a16_third_8, contract_races_left_9);
            if (contract_races_left_9 == 1) {
                LoadStringA(app_instance, 0x8fc, &text_buffer, 0xff);
                slot_8fc_third_4 = &text_buffer;
                strcpy(this_text, slot_8fc_third_4);
            }
            draw_text(this_text, 0x10e, row_4, 0);
        }
    }
    row_4 = row_4 + 0x10;
    LoadStringA(app_instance, 0x8fe, &text_buffer, 0xff);
    slot_8fe_8 = &text_buffer;
    draw_text(slot_8fe_8, 0x78, row_4, 0);
    LoadStringA(app_instance, 0xa18, &text_buffer, 0xff);
    slot_a18_first_8 = &text_buffer;
    draw_coloured_panel_text(slot_a18_first_8, 0x122, row_4 + 0x20, 0xb);
    text_colour = 0xb;
    LoadStringA(app_instance, 0xa18, &text_buffer, 0xff);
    the_slot_a18_second = &text_buffer;
    draw_text(the_slot_a18_second, 0x122, row_4 + 0x32, 0);
}
