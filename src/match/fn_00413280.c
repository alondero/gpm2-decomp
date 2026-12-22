// MATCH: exact
// Oracle function at virtual address 0x00413280.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern short page_context;
extern char text_buffer;
extern short player_team;
extern int page_subject;
extern int app_instance;
extern int control_count;
int no_key_action(void);
int ignore_key(void);
int draw_team_drivers_page(void);
int team_drivers_page_action(void);
int open_page(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int add_control(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int show_page(unsigned int param_1);
int disable_control(int param_1);

void show_team_drivers_page(void)
{
    int pp;
    int mm;
    int jj;
    int ww;
    int gg;
    int tt;

    if (page_context == 10) {
        open_page(draw_team_drivers_page, team_drivers_page_action, no_key_action);
    }
    else {
        open_page(draw_team_drivers_page, team_drivers_page_action, ignore_key);
    }
    LoadStringA(app_instance, 0x18e2, &text_buffer, 0xff);
    pp = (int)&text_buffer;
    add_control(0, pp, 0x154, 0x1a9, 3, 0x6e, 1, 0, 0);
    LoadStringA(app_instance, 0x18e3, &text_buffer, 0xff);
    mm = (int)&text_buffer;
    add_control(0, mm, 0x1c2, 0x1a9, 3, 0x6c, 1, 0, 0);
    LoadStringA(app_instance, 0x12f0, &text_buffer, 0xff);
    jj = (int)&text_buffer;
    add_control(0, jj, 0x230, 0x1a9, 2, 0x6f, 1, 0, 0);
    LoadStringA(app_instance, 0xcb, &text_buffer, 0xff);
    gg = (int)&text_buffer;
    add_control(0, gg, 5, 0x183, 3, 0x31, 0, 0, 0);
    LoadStringA(app_instance, 0xcb, &text_buffer, 0xff);
    ww = (int)&text_buffer;
    add_control(0, ww, 0xdd, 0x183, 3, 0x32, 0, 0, 0);
    LoadStringA(app_instance, 0xcb, &text_buffer, 0xff);
    tt = (int)&text_buffer;
    add_control(0, tt, 0x1b0, 0x183, 3, 0x33, 0, 0, 0);
    if (player_team != page_subject) {
        disable_control(control_count - 3);
        disable_control(control_count - 2);
        disable_control(control_count - 1);
    }
    show_page(0);
}
