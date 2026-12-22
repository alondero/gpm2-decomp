// MATCH: exact
// Oracle function at virtual address 0x00477b50.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "team.h"

extern char DAT_00680396;
extern unsigned char unsaved_changes;
extern int common_button_pictures;
extern char text_buffer;
extern int control_pictures;
extern short player_team;
extern int app_instance;
extern char DAT_00717e6c;
int no_key_action(void);
int open_page(unsigned int draw, unsigned int handler, unsigned int key_handler);
int add_control(unsigned int value, unsigned int label, unsigned int x, int y, int tiles, unsigned int key, unsigned int key_position, unsigned int picture, unsigned int flags);
int show_page(unsigned int flags);
int draw_research_menu_page(void);
int research_menu_page_action(void);

void show_research_menu_page(void)
{
    int label_2;
    int label_3;
    int the_label;
    int label;

    unsaved_changes = 1;
    teams[player_team].technology_enquiries++;
    DAT_00680396 = 0;
    control_pictures = common_button_pictures;
    open_page(draw_research_menu_page, research_menu_page_action, no_key_action);
    LoadStringA(app_instance, 0x19d2, &text_buffer, 0xff);
    label_2 = (int)&text_buffer;
    add_control(0, label_2, 0x1e, 0x50, 5, 0x69, 5, 0, 0);
    LoadStringA(app_instance, 0x19d3, &text_buffer, 0xff);
    label_3 = (int)&text_buffer;
    add_control(1, label_3, 0x1e, 0x78, 5, 0x65, 5, 0, 0);
    LoadStringA(app_instance, 0x19d7, &text_buffer, 0xff);
    the_label = (int)&text_buffer;
    add_control(2, the_label, 0x1e, 0xa0, 5, 0x61, 8, 0, 0);
    LoadStringA(app_instance, 0x26bc, &text_buffer, 0xff);
    label = (int)&text_buffer;
    add_control(2, label, 0x1e, 200, 5, 0x61, 1, 0, 0);
    add_control(0, &DAT_00717e6c, 0x23a, 0x199, 5, 0x400d, 1, 5, 0);
    show_page(0);
}
