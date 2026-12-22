// MATCH: exact
// Oracle function at virtual address 0x004572b0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "team.h"

extern short page_context;
extern short race_index;
extern unsigned char season_number;
extern char text_buffer;
extern unsigned int control_pictures;
extern short player_team;
extern int page_button_pictures;
extern int app_instance;
extern int control_count;
extern char DAT_00717890;
extern char DAT_00717894;
extern char DAT_00717898;
extern char DAT_0071789c;
extern char DAT_007178a0;
extern char DAT_007178a4;
extern char DAT_007178a8;
extern char DAT_007178ac;
extern char DAT_007178b0;
extern char DAT_007178b4;
extern char DAT_007178b8;
extern char DAT_007178bc;
extern char DAT_007178c0;
extern char DAT_007178c4;
extern char DAT_007178c8;
extern char DAT_007178cc;
extern char DAT_007178d0;
extern char DAT_007178d4;
extern char DAT_007178d8;
extern char DAT_007178dc;
extern char DAT_007178e0;
int no_key_action(void);
int ignore_key(void);
int open_page(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int add_control(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int show_page_busy(unsigned int param_1);
int dim_control(int param_1, int param_2);
int disable_control(int param_1);
int add_icon_bar(void);
int draw_externals_page(void);
int externals_page_action(void);
int show_advice_panel(int param_1);

void show_externals_page(void)
{
    unsigned int iVar1;

    int local_8;

    control_pictures = page_button_pictures;
    if ((page_context == 5) || (page_context == 7)) {
        open_page(draw_externals_page, externals_page_action, no_key_action);
    }
    else {
        open_page(draw_externals_page, externals_page_action, ignore_key);
    }
    if (page_context == 6) {
        add_control(0, &DAT_00717890, 0x23a, 0x167, 4, 0x6c, 0, 0xfffffff5, 0);
        add_control(0, &DAT_00717894, 0x23a, 0x135, 4, 0x6c, 0, 0xfffffff3, 0);
    }
    else {
        add_control(0, &DAT_00717898, 0x23a, 0x167, 0, 0x6c, 0, 0xfffffff5, 0);
        LoadStringA(app_instance, 0x19e7, &text_buffer, 0xff);
        iVar1 = (int)&text_buffer;
        add_control(0, iVar1, 0x1e0, 0x1a9, 2, 0x70, 1, 0, 0);
        disable_control(-1 + control_count);
    }
    if ((page_context == 5) || (page_context == 7)) {
        disable_control(-1 + control_count);
        disable_control(-2 + control_count);
    }
    add_control(0, &DAT_0071789c, 0x23a, 0x199, 0, 0x400d, 0, 0xfffffff7, 0);
    add_control(0, &DAT_007178a0, 0x92, 0x1a9, 0, 0x20, 0, 0, 2);
    if ((page_context == 5) || (page_context == 6)) {
        disable_control(control_count - 1);
    }
    add_control(0, &DAT_007178a4, 0xb6, 0x41, 0, 0x33, 0, 1, 0);
    add_control(0, &DAT_007178a8, 0x106, 0x41, 0, 0x32, 0, 3, 0);
    add_control(0, &DAT_007178ac, 0xb6, 0xf5, 0, 0x31, 0, 5, 0);
    add_control(0, &DAT_007178b0, 0x1a6, 0x41, 0, 0x34, 0, 7, 0);
    add_control(0, &DAT_007178b4, 0x156, 0x41, 0, 0x35, 0, 9, 0);
    add_control(0, &DAT_007178b8, 0, 0, 0, 0x36, 0, 0xb, 0);
    disable_control(control_count - 1);
    add_control(0, &DAT_007178bc, 0xb6, 0x9b, 0, 0x37, 0, 0xd, 0);
    add_control(0, &DAT_007178c0, 0xb6, 0x14f, 0, 0x38, 0, 0xf, 0);
    if ((page_context == 5) || (page_context == 7)) {
        add_control(0, &DAT_007178c4, 0x23a, 0x135, 0, 0x61, 0, 0xfffffff9, 0);
        if (page_context == 7) {
            disable_control(control_count - 1);
        }
        add_control(0, &DAT_007178c8, 0, 0, 0, 0x77, 0, 0x15, 0);
        disable_control(control_count - 1);
        add_control(0, &DAT_007178cc, 0x43, 0x3a, 1, 0, 0, 0x57, 0x8000);
        add_control(0, &DAT_007178d0, 0x23a, 0x167, 4, 0x6e, 0, 0xfffffff3, 0);
    }
    else {
        add_control(0, &DAT_007178d4, 0x23a, 0xd1, 0, 0x61, 0, 0xfffffff9, 0);
        if ((((page_context == 0) && (teams[player_team].tests_today == 0)) &&
            (race_index == 0)) && (season_number == 0)) {
            disable_control(control_count - 1);
        }
        add_control(0, &DAT_007178d8, 0x23a, 0x135, 0, 0x77, 0, 0x15, 0);
        add_control(0, &DAT_007178dc, 0x43, 0x3a, 1, 0, 0, 0x57, 0x8000);
        add_control(0, &DAT_007178e0, 0x23a, 0x103, 4, 0x6e, 0, 0xfffffff3, 0);
    }
    if (page_context == 6) {
        for (local_8 = 5; local_8 < control_count + 0; local_8 = local_8 + 1) {
            disable_control(local_8);
        }
    }
    else if ((page_context == 5) || (page_context == 7)) {
        disable_control(0xf);
    }
    if ((teams[player_team].difficulty != 0) && (page_context != 6)) {
        dim_control(1, 0);
    }
    if (page_context == 0) {
        add_icon_bar();
    }
    show_page_busy(0);
    if (page_context == 0) {
        show_advice_panel(0x17);
    }
}
