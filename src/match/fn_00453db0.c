// MATCH: exact
// Oracle function at virtual address 0x00453db0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "team.h"

extern short page_context;
extern short race_index;
extern unsigned char season_number;
extern char text_buffer;
extern int control_pictures;
extern short player_team;
extern int page_button_pictures;
extern int app_instance;
extern int control_count;
extern char DAT_00717780;
extern char DAT_00717784;
extern char DAT_00717788;
extern char DAT_0071778c;
extern char DAT_00717790;
extern char DAT_00717794;
extern char DAT_00717798;
extern char DAT_0071779c;
extern char DAT_007177a0;
extern char DAT_007177a4;
extern char DAT_007177a8;
extern char DAT_007177ac;
extern char DAT_007177b0;
extern char DAT_007177b4;
extern char DAT_007177b8;
extern char DAT_007177bc;
extern char DAT_007177c0;
extern char DAT_007177c4;
extern char DAT_007177c8;
extern char DAT_007177cc;
int no_key_action(void);
int ignore_key(void);
int open_page(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int add_control(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int show_page_busy(unsigned int param_1);
int dim_control(int param_1, int param_2);
int disable_control(int param_1);
int add_icon_bar(void);
int draw_internals_page(void);
int internals_page_action(void);
int show_advice_panel(int param_1);

void show_internals_page(void)
{
    HCURSOR local_pad;
    int local_c;
    char *hCursor;

    local_pad = SetCursor(LoadCursorA((HINSTANCE)0x0, (LPCSTR)0x7f02));
    control_pictures = page_button_pictures;
    if ((page_context == 5) || (page_context == 7)) {
        open_page(draw_internals_page, internals_page_action, no_key_action);
    }
    else {
        open_page(draw_internals_page, internals_page_action, ignore_key);
    }
    if (page_context == 6) {
        add_control(0, &DAT_00717780, 0x23a, 0x167, 4, 0x6c, 0, 0xfffffff7, 0);
        add_control(0, &DAT_00717784, 0x23a, 0x135, 4, 0x6c, 0, 0xfffffff5, 0);
    }
    else {
        add_control(0, &DAT_00717788, 0x23a, 0x167, 4, 0x6c, 0, 0xfffffff7, 0);
        LoadStringA(app_instance, 0x19e7, &text_buffer, 0xff);
        hCursor = &text_buffer;
        add_control(0, hCursor, 0x1e0, 0x1a9, 2, 0x70, 1, 0, 0);
        disable_control(control_count - 1);
    }
    if ((page_context == 5) || (page_context == 7)) {
        disable_control(control_count - 1);
        disable_control(control_count - 2);
    }
    add_control(0, &DAT_0071778c, 0x23a, 0x199, 4, 0x400d, 0, 0xfffffff9, 0);
    add_control(0, &DAT_00717790, 0x92, 0x1a9, 0, 0x20, 0, 0, 2);
    if ((page_context == 5) || (page_context == 6)) {
        disable_control(control_count - 1);
    }
    add_control(0, &DAT_00717794, 0x1d4, 0x14e, 4, 0x39, 0, 1, 0);
    add_control(0, &DAT_00717798, 0x1b7, 0x58, 4, 0x34, 0, 3, 0);
    add_control(0, &DAT_0071779c, 0xd8, 0x14e, 4, 0x36, 0, 5, 0);
    add_control(0, &DAT_007177a0, 0xbb, 0x58, 4, 0x31, 0, 7, 0);
    add_control(0, &DAT_007177a4, 0x10f, 0x58, 4, 0x32, 0, 9, 0);
    add_control(0, &DAT_007177a8, 300, 0x14e, 4, 0x37, 0, 0xb, 0);
    add_control(0, &DAT_007177ac, 0x180, 0x14e, 4, 0x38, 0, 0xd, 0);
    add_control(0, &DAT_007177b0, 0x163, 0x58, 4, 0x33, 0, 0xf, 0);
    add_control(0, &DAT_007177b4, 0x20b, 0x58, 4, 0x35, 0, 0x11, 0);
    if ((teams[player_team].difficulty != 0) && (page_context != 6)) {
        dim_control(1, 0);
    }
    if ((page_context == 5) || (page_context == 7)) {
        add_control(0, &DAT_007177b8, 0x23a, 0x135, 4, 0x30, 0, 0x13, 0);
        if (page_context == 7) {
            disable_control(control_count - 1);
        }
        add_control(0, &DAT_007177bc, 0x43, 0x3a, 1, 0, 0, 0x57, 0x8000);
        add_control(0, &DAT_007177c0, 0x23a, 0x167, 4, 0x6c, 0, 0xfffffff5, 0);
    }
    else {
        add_control(0, &DAT_007177c4, 0x23a, 0x103, 4, 0x30, 0, 0x13, 0);
        if ((((page_context == 0) && (teams[player_team].tests_today == 0)) &&
            (race_index == 0)) && (season_number == 0)) {
            disable_control(control_count - 1);
        }
        add_control(0, &DAT_007177c8, 0x43, 0x3a, 1, 0, 0, 0x57, 0x8000);
        add_control(0, &DAT_007177cc, 0x23a, 0x135, 4, 0x6c, 0, 0xfffffff5, 0);
    }
    if (page_context == 6) {
        disable_control(control_count - 1);
    }
    if (page_context == 0) {
        add_icon_bar();
    }
    else if (page_context == 6) {
        for (local_c = 0; local_c < 0xb; local_c = local_c + 1) {
            disable_control(local_c + 5);
        }
    }
    else if ((page_context == 5) || (page_context == 7)) {
        disable_control(0xf);
    }
    show_page_busy(0);
    if (page_context == 0) {
        show_advice_panel(0x16);
    }
}
