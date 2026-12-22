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
unsigned int load_file(LPCSTR param_1, LPVOID param_2, UINT param_3);
int no_key_action(void);
int load_team_logo(void);
int draw_quick_start_page(void);
int quick_start_page_action(void);
int open_page(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int add_control(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int show_page(unsigned int param_1);
int add_text_field(int param_1, int param_2, int param_3, int param_4, int param_5, unsigned int param_6, char *param_7, unsigned int param_8);

void show_quick_start_page(void)
{
    int iVar1;
    int iVar2;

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
    iVar1 = (int)&text_buffer;
    add_control(3, iVar1, 0xa6, 0x8c, 3, 0x6c, 8, 0, 0);
    LoadStringA(app_instance, 0x1260, &text_buffer, 0xff);
    iVar2 = (int)&text_buffer;
    add_control(3, iVar2, 0x1c, 0x8c, 4, 0x73, 1, 0, 0);
    show_page(0);
}
