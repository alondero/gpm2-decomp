// MATCH: exact
// Oracle function at virtual address 0x00424d80.

#define WIN32_LEAN_AND_MEAN
#define rand rand_hidden
#define sprintf sprintf_hidden
#include <windows.h>
#undef rand
#undef sprintf
#include "staff.h"
#include "team.h"

extern int page_choice_1;
extern int page_choice_2;
extern char mechanic_names;
extern char team_names;
extern char engineer_names;
extern char designer_names;
extern char commercial_manager_names;
extern int DAT_006b742c;
extern int DAT_006ba6e4;
extern unsigned char text_buffer;
extern short player_team;
extern char text_colour;
extern char staff_kind;
extern int app_instance;
extern char DAT_00715f00;
extern int control_count;
int draw_text(unsigned char *text, int x, int y, int font);
int refresh_area(int x, int y, int width, int height);
int shade_control(int control, int redraw);
int restore_control_area(int control, int redraw);
char *prefixed_money_text(int prefix, int amount);
int last_name(int name);
int rand();
int sprintf();

void FUN_00424d80(int letter_number, unsigned int amount, unsigned int param_3)
{
    char *this_slot9;
    char *this_slot8;
    char *slot7_2;
    char *slot6_2;
    char *slot5_2;
    char *slot4_2;
    char *slot3_2;
    char *slot2_2;
    char *slot1_2;
    char *slot0_2;
    unsigned char *name_2;
    char roll_3;
    int i;
    char the_text[200];

    roll_3 = (char)((rand() << 2) / 0x7fff);
    if (letter_number == -1 || letter_number == 0x47) {
        return;
    }
    if (letter_number == 0x48) {
        return;
    }
    text_colour = 100;
    i = draw_text(&team_names + (unsigned int)teams[player_team].name * 0x14, 0x1e
        , DAT_006b742c + 0xf, 0);
    LoadStringA(app_instance, 0x197b, &text_buffer, 0xff);
    slot0_2 = &text_buffer;
    sprintf(the_text, slot0_2, prefixed_money_text(&DAT_00715f00, amount), param_3);
    DAT_006b742c = DAT_006b742c + 0xf;
    draw_text(the_text, i + 10, DAT_006b742c, 0);
    text_colour = 0xb;
    switch(staff_kind) {
    case 4:
        name_2 = &designer_names + (char)designers[page_choice_1].id * 0x14;
        break;
    case 5:
        name_2 = &engineer_names + (char)engineers[page_choice_1].id * 0x14;
        break;
    case 6:
        name_2 = &mechanic_names + (char)mechanics[page_choice_1].id * 0x14;
        break;
    case 7:
        name_2 = &commercial_manager_names + (char)commercial_managers[page_choice_1].id * 0x14;
        break;
    }
    name_2 = (unsigned char *)last_name((int)name_2);
    i = draw_text(name_2, 0x1e, DAT_006b742c + 0xf, 0);
    switch(letter_number) {
    case 0xe:
        DAT_006b742c = DAT_006b742c + 0xf;
        LoadStringA(app_instance, 0x2cc, &text_buffer, 0xff);
        slot1_2 = &text_buffer;
        draw_text(slot1_2, i + 10, DAT_006b742c, 0);
        break;
    default:
        DAT_006b742c = DAT_006b742c + 0xf;
        LoadStringA(app_instance, (int)roll_3 + (letter_number * 1 - 1) * 4 + 0x2ef, &text_buffer, 0xff);
        slot2_2 = &text_buffer;
        draw_text(slot2_2, i + 10, DAT_006b742c, 0);
        break;
    }
    switch(letter_number) {
    case 4:
        DAT_006b742c = DAT_006b742c + 0xf;
        LoadStringA(app_instance, 0x197c, &text_buffer, 0xff);
        slot3_2 = &text_buffer;
        draw_text(slot3_2, i + 10, DAT_006b742c, 0);
        break;
    case 6:
        switch(roll_3) {
        case 0:
        case 1:
            DAT_006b742c = DAT_006b742c + 0xf;
            LoadStringA(app_instance, 0x197d, &text_buffer, 0xff);
            slot4_2 = &text_buffer;
            draw_text(slot4_2, i + 10, DAT_006b742c, 0);
            break;
        case 2:
            DAT_006b742c = DAT_006b742c + 0xf;
            LoadStringA(app_instance, 0x197e, &text_buffer, 0xff);
            slot5_2 = &text_buffer;
            draw_text(slot5_2, i + 10, DAT_006b742c, 0);
            break;
        default:
            DAT_006b742c = DAT_006b742c + 0xf;
            LoadStringA(app_instance, 0x197f, &text_buffer, 0xff);
            slot6_2 = &text_buffer;
            draw_text(slot6_2, i + 10, DAT_006b742c, 0);
            break;
        }
        break;
    default:
        DAT_006b742c = DAT_006b742c + 0xf;
        LoadStringA(app_instance, 0x1980, &text_buffer, 0xff);
        slot7_2 = &text_buffer;
        draw_text(slot7_2, i + 10, DAT_006b742c, 0);
        break;
    }
    if (page_choice_2 == 1) {
        DAT_006b742c = DAT_006b742c + 0xf;
        LoadStringA(app_instance, 0x1981, &text_buffer, 0xff);
        this_slot8 = &text_buffer;
        draw_text(this_slot8, i + 10, DAT_006b742c, 0);
        DAT_006b742c = DAT_006b742c + 0xf;
        LoadStringA(app_instance, 0x1982, &text_buffer, 0xff);
        this_slot9 = &text_buffer;
        draw_text(this_slot9, i + 10, DAT_006b742c, 0);
        shade_control(control_count - 1, 0);
        restore_control_area(control_count - 1, 1);
        control_count = DAT_006ba6e4 - 5;
        refresh_area(0, 0x122, 0x280, 0x1cc);
    }
    refresh_area(0x1e, 0xfa, 0x1c2, 0x1ea);
}
