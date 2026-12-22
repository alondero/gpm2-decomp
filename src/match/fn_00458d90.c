// MATCH: exact
// Oracle function at virtual address 0x00458d90.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "team.h"

extern short page_context;
extern int page_choice_1;
extern char text_buffer;
extern short player_team;
extern int app_instance;
extern int control_count;
extern char DAT_00717940;
extern char DAT_00717944;
extern char DAT_00717948;
extern char DAT_0071794c;
extern char DAT_00717950;
extern char DAT_00717954;
int no_key_action(void);
int ignore_key(void);
int open_page(unsigned int draw, unsigned int handler, unsigned int key_handler);
int add_control(unsigned int value, unsigned int label, unsigned int x, int y, int tiles, unsigned int key, unsigned int key_position, unsigned int picture, unsigned int flags);
int show_page(unsigned int flags);
int disable_control(int control);
int add_icon_bar(void);
int draw_driver_aids_page(void);
int driver_aids_page_action(void);
int show_advice_panel(int advice);

void show_driver_aids_page(void)
{
    int value_n;
    char *label_n;
    unsigned int local_4c [18];

    value_n = 0;
    local_4c[9] = 0x87;
    local_4c[10] = 300;
    local_4c[0xb] = 0x1d1;
    local_4c[0xc] = 0x87;
    local_4c[0xd] = 300;
    local_4c[0xe] = 0x1d1;
    local_4c[0xf] = 0x87;
    local_4c[0x10] = 300;
    local_4c[0x11] = 0x1d1;
    local_4c[0] = 0x77;
    local_4c[1] = 0x77;
    local_4c[2] = 0x77;
    local_4c[3] = 0xd7;
    local_4c[4] = 0xd7;
    local_4c[5] = 0xd7;
    local_4c[6] = 0x136;
    local_4c[7] = 0x136;
    local_4c[8] = 0x136;
    if ((page_context == 5) || (page_context == 7)) {
        open_page(draw_driver_aids_page, driver_aids_page_action, no_key_action);
    }
    else {
        open_page(draw_driver_aids_page, driver_aids_page_action, ignore_key);
    }
    if (page_context == 6) {
        add_control(0, &DAT_00717940, 0x23a, 0x167, 4, 0x71, 0, 0xfffffff7, 0);
        add_control(0, &DAT_00717944, 0x23a, 0x135, 4, 0x66, 0, 0xfffffff5, 0);
    }
    else {
        add_control(0, &DAT_00717948, 0x23a, 0x167, 4, 0x6c, 0, 0xfffffff7, 0);
        LoadStringA(app_instance, 0x19e7, &text_buffer, 0xff);
        label_n = &text_buffer;
        add_control(0, label_n, 0x1e0, 0x1a9, 2, 0x70, 1, 0, 0);
        disable_control(control_count - 1);
    }
    if ((page_context == 5) || (page_context == 7)) {
        disable_control(control_count - 1);
        disable_control(control_count - 2);
    }
    add_control(0, &DAT_0071794c, 0x23a, 0x199, 4, 0x400d, 0, 0xfffffff9, 0);
    add_control(0, &DAT_00717950, 0x92, 0x1a9, 0, 0x20, 0, 0, 2);
    if ((page_context == 5) || (page_context == 6)) {
        disable_control(control_count - 1);
    }
    for (; value_n < 9; value_n = value_n + 1) {
        add_control(value_n, &DAT_00717954, local_4c[value_n + 9], local_4c[value_n], 0, value_n + 0x31,
            0, value_n * 2 + 1, 0);
        if ((teams[page_choice_1].line_progress[value_n] != 0) && (player_team == page_choice_1)
            ) {
        }
        else {
            disable_control(control_count - 1);
        }
    }
    if (page_context == 0) {
        add_icon_bar();
    }
    if (teams[player_team].difficulty != 0) {
        disable_control(1);
    }
    show_page(0);
    if (page_context == 0) {
        show_advice_panel(0x18);
    }
}
