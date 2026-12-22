// MATCH: exact
// Oracle function at virtual address 0x00446130.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "team.h"

extern unsigned char team_names;
extern unsigned int common_button_pictures;
extern unsigned char text_buffer;
extern int control_pictures;
extern unsigned short player_team;
extern int graphics_buffer;
extern int app_instance;
extern unsigned char DAT_007172e0;
extern unsigned char DAT_007172e4;
extern unsigned char *manager_names;
extern char s_compicon_edy_007172d0[];
unsigned int load_file(LPCSTR name, LPVOID buffer, UINT size);
int no_key_action(void);
int load_team_logo(void);
int draw_quick_start_page(void);
int quick_start_page_action(void);
int open_page(unsigned int draw, unsigned int handler, unsigned int key_handler);
int add_control(unsigned int value, unsigned int label, unsigned int x, int y, int tiles, unsigned int key, unsigned int key_position, unsigned int picture, unsigned int flags);
int show_page(unsigned int flags);
int add_text_field(int left, int top, int right, int bottom, int text_y, unsigned int text_x, char *text, unsigned int length);

void show_quick_start_page(void)
{
    int the_label;
    int label;

    player_team = 0;
    load_file(s_compicon_edy_007172d0, graphics_buffer, 0xa000);
    load_team_logo();
    control_pictures = common_button_pictures;
    open_page(draw_quick_start_page, quick_start_page_action, no_key_action);
    add_control(3, &DAT_007172e0, 0x23a, 0x199, 2, 0x400d, 1, 5, 0);
    add_control(3, &DAT_007172e4, 500, 0x199, 2, 0x401b, 1, 9, 0);
    add_text_field(0x1c, 0x68, 0x9c, 0x7b, 0, 9, &team_names + (unsigned int)teams[0].name * 0x14, 8);
    add_text_field(0xa6, 0x68, 299, 0x7b, 0, 0x11, (&manager_names)[teams[0].manager], 8);
    LoadStringA(app_instance, 0x125f, &text_buffer, 0xff);
    the_label = (int)&text_buffer;
    add_control(3, the_label, 0xa6, 0x8c, 3, 0x6c, 8, 0, 0);
    LoadStringA(app_instance, 0x1260, &text_buffer, 0xff);
    label = (int)&text_buffer;
    add_control(3, label, 0x1c, 0x8c, 4, 0x73, 1, 0, 0);
    show_page(0);
}
