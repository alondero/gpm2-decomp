// MATCH: exact
// Oracle function at virtual address 0x0041f210.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern int page_choice_1;
extern unsigned char text_buffer;
extern char staff_kind;
extern int app_instance;
extern short current_year;
int draw_panel_text(unsigned int param_1, int param_2, int param_3, unsigned int param_4, unsigned char param_5);
int FUN_0041ec30(int param_1, int param_2);
int frame_controls(int param_1, int param_2, unsigned int param_3);
int sprintf();

void draw_recruitment_panel(void)
{
    struct frame {
        char *slot4;
        char *slot3;
        char *slot2;
        char *slot1;
        char *slot0;
        int loop_index;
        int base_index;
        int dead_39;
        int dead_e6;
        int bound;
        char text [200];
        unsigned int local_8;
    } f;

    f.base_index = 0;
    f.dead_39 = 0x39;
    f.local_8 = 0x99;
    f.dead_e6 = 0xe6;
    frame_controls(3, 0x12, 1);
    switch(staff_kind) {
    case 4:
        LoadStringA(app_instance, 0x193e, &text_buffer, 0xff);
        f.slot0 = &text_buffer;
        draw_panel_text(f.slot0, 0x14, 0x23, 0, 0xdc);
        break;
    case 5:
        LoadStringA(app_instance, 0x193f, &text_buffer, 0xff);
        f.slot1 = &text_buffer;
        draw_panel_text(f.slot1, 0x14, 0x23, 0, 0xdc);
        break;
    case 6:
        LoadStringA(app_instance, 0x1940, &text_buffer, 0xff);
        f.slot2 = &text_buffer;
        draw_panel_text(f.slot2, 0x14, 0x23, 0, 0xdc);
        break;
    case 7:
        LoadStringA(app_instance, 0x1941, &text_buffer, 0xff);
        f.slot3 = &text_buffer;
        draw_panel_text(f.slot3, 0x14, 0x23, 0, 0xdc);
        break;
    }
    LoadStringA(app_instance, 0x200a, &text_buffer, 0xff);
    f.slot4 = &text_buffer;
    sprintf(f.text, f.slot4, current_year + 1);
    draw_panel_text(f.text, 0x14, 0x14f, 0, 100);
    if (page_choice_1 == 0) {
        f.base_index = 0;
        f.bound = 0xf;
    }
    else {
        f.base_index = 0x10;
        f.bound = 0x1f;
    }
    switch(staff_kind) {
    case 4:
        for (f.loop_index = f.base_index - 1; (f.loop_index + 0) < f.bound; f.loop_index = f.loop_index + 1) {
            FUN_0041ec30(f.loop_index - f.base_index, 0);
        }
        break;
    case 5:
        for (f.loop_index = f.base_index - 1; (f.loop_index + 0) < f.bound; f.loop_index = f.loop_index + 1) {
            FUN_0041ec30(f.loop_index - f.base_index, 0);
        }
        break;
    case 6:
        for (f.loop_index = f.base_index - 1; (f.loop_index + 0) < f.bound; f.loop_index = f.loop_index + 1) {
            FUN_0041ec30(f.loop_index - f.base_index, 0);
        }
        break;
    case 7:
        for (f.loop_index = f.base_index - 1; (f.loop_index + 0) < f.bound; f.loop_index = f.loop_index + 1) {
            FUN_0041ec30(f.loop_index - f.base_index, 0);
        }
        break;
    }
}
