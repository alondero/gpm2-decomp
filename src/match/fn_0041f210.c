// MATCH: exact
// Oracle function at virtual address 0x0041f210.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_6;
extern int unused_7;
extern int unused_8;
extern int unused_9;
extern int unused_10;
extern int unused_11;
extern int unused_12;
extern int unused_13;
extern int page_choice_1;
extern unsigned char text_buffer;
extern char staff_kind;
extern int app_instance;
extern short current_year;
int draw_panel_text(unsigned int text, int x, int y, unsigned int font, unsigned char colour);
int draw_recruitment_row(int row, int redraw);
int frame_controls(int first, int last, unsigned int flags);
int sprintf();

void draw_recruitment_panel(void)
{
    char *this_slot4;
    char *this_slot3;
    char *this_slot2;
    char *this_slot1;
    char *this_slot0;
    int loop_index_4;
    int the_base_index;
    int dead_39;
    int this_dead_e6;
    int bound_7;
    char text_9[200];
    unsigned int local_8;

    the_base_index = 0;
    dead_39 = 0x39;
    local_8 = 0x99;
    this_dead_e6 = 0xe6;
    frame_controls(3, 0x12, 1);
    switch(staff_kind) {
    case 4:
        LoadStringA(app_instance, 0x193e, &text_buffer, 0xff);
        this_slot0 = &text_buffer;
        draw_panel_text(this_slot0, 0x14, 0x23, 0, 0xdc);
        break;
    case 5:
        LoadStringA(app_instance, 0x193f, &text_buffer, 0xff);
        this_slot1 = &text_buffer;
        draw_panel_text(this_slot1, 0x14, 0x23, 0, 0xdc);
        break;
    case 6:
        LoadStringA(app_instance, 0x1940, &text_buffer, 0xff);
        this_slot2 = &text_buffer;
        draw_panel_text(this_slot2, 0x14, 0x23, 0, 0xdc);
        break;
    case 7:
        LoadStringA(app_instance, 0x1941, &text_buffer, 0xff);
        this_slot3 = &text_buffer;
        draw_panel_text(this_slot3, 0x14, 0x23, 0, 0xdc);
        break;
    }
    LoadStringA(app_instance, 0x200a, &text_buffer, 0xff);
    this_slot4 = &text_buffer;
    sprintf(text_9, this_slot4, current_year + 1);
    draw_panel_text(text_9, 0x14, 0x14f, 0, 100);
    if (page_choice_1 == 0) {
        the_base_index = 0;
        bound_7 = 0xf;
    }
    else {
        the_base_index = 0x10;
        bound_7 = 0x1f;
    }
    switch(staff_kind) {
    case 4:
        for (loop_index_4 = the_base_index - 1; loop_index_4 < bound_7; loop_index_4 = loop_index_4 + 1) {
            draw_recruitment_row(loop_index_4 - the_base_index, 0);
        }
        break;
    case 5:
        for (loop_index_4 = the_base_index - 1; loop_index_4 < bound_7; loop_index_4 = loop_index_4 + 1) {
            draw_recruitment_row(loop_index_4 - the_base_index, 0);
        }
        break;
    case 6:
        for (loop_index_4 = the_base_index - 1; loop_index_4 < bound_7; loop_index_4 = loop_index_4 + 1) {
            draw_recruitment_row(loop_index_4 - the_base_index, 0);
        }
        break;
    case 7:
        for (loop_index_4 = the_base_index - 1; loop_index_4 < bound_7; loop_index_4 = loop_index_4 + 1) {
            draw_recruitment_row(loop_index_4 - the_base_index, 0);
        }
        break;
    }
}
