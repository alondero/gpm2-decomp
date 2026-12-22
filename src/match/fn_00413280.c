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
int open_page(unsigned int draw, unsigned int handler, unsigned int key_handler);
int add_control(unsigned int value, unsigned int label, unsigned int x, int y, int tiles, unsigned int key, unsigned int key_position, unsigned int picture, unsigned int flags);
int show_page(unsigned int flags);
int disable_control(int control);

void show_team_drivers_page(void)
{
    int label_2;
    int label_3;
    int label_4;
    int the_label;
    int label_5;
    int label;

    if (page_context == 10) {
        open_page(draw_team_drivers_page, team_drivers_page_action, no_key_action);
    }
    else {
        open_page(draw_team_drivers_page, team_drivers_page_action, ignore_key);
    }
    LoadStringA(app_instance, 0x18e2, &text_buffer, 0xff);
    label_2 = (int)&text_buffer;
    add_control(0, label_2, 0x154, 0x1a9, 3, 0x6e, 1, 0, 0);
    LoadStringA(app_instance, 0x18e3, &text_buffer, 0xff);
    label_3 = (int)&text_buffer;
    add_control(0, label_3, 0x1c2, 0x1a9, 3, 0x6c, 1, 0, 0);
    LoadStringA(app_instance, 0x12f0, &text_buffer, 0xff);
    label_4 = (int)&text_buffer;
    add_control(0, label_4, 0x230, 0x1a9, 2, 0x6f, 1, 0, 0);
    LoadStringA(app_instance, 0xcb, &text_buffer, 0xff);
    label_5 = (int)&text_buffer;
    add_control(0, label_5, 5, 0x183, 3, 0x31, 0, 0, 0);
    LoadStringA(app_instance, 0xcb, &text_buffer, 0xff);
    the_label = (int)&text_buffer;
    add_control(0, the_label, 0xdd, 0x183, 3, 0x32, 0, 0, 0);
    LoadStringA(app_instance, 0xcb, &text_buffer, 0xff);
    label = (int)&text_buffer;
    add_control(0, label, 0x1b0, 0x183, 3, 0x33, 0, 0, 0);
    if (player_team != page_subject) {
        disable_control(control_count - 3);
        disable_control(control_count - 2);
        disable_control(control_count - 1);
    }
    show_page(0);
}
