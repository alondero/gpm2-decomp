// MATCH: exact
// Oracle function at virtual address 0x0043cf50.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int panel_y;
extern unsigned char text_buffer;
extern int panel_x;
extern int app_instance;
extern int panel_flags;
int open_panel(char *param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned int param_6);
int add_panel_control(unsigned int param_1, char *param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6 , int param_7, int param_8, unsigned int param_9);
int show_panel(unsigned char param_1);
int draw_page_background(char param_1);
int draw_customise_game_panel(void);
int customise_game_panel_action(void);
int add_customise_buttons(unsigned char param_1);

void show_customise_game_panel(void)
{
    int local_38[14];

    draw_page_background(99);
    LoadStringA(app_instance, 0x116c, &text_buffer, 0xff);
    local_38[13] = (int)&text_buffer;
    open_panel(local_38[13], 0x1e0, 0x120, 8, draw_customise_game_panel, customise_game_panel_action);
    panel_flags = panel_flags | 0x20;
    panel_x = 0xf;
    panel_y = 0x22;
    add_customise_buttons(1);
    LoadStringA(app_instance, 0x254c, (int)&text_buffer, 0xff);
    local_38[12] = (int)&text_buffer;
    add_panel_control(3, local_38[12], 0, 0x3c, 6, 0x72, 2, 0, 0x400);
    LoadStringA(app_instance, 0x254d, &text_buffer, 0xff);
    local_38[11] = (int)&text_buffer;
    add_panel_control(3, local_38[11], 0, 0x61, 6, 0x72, 3, 0, 0x400);
    LoadStringA(app_instance, 0x116e, &text_buffer, 0xff);
    local_38[10] = (int)&text_buffer;
    add_panel_control(3, local_38[10], 0, 0x3c, 6, 100, 7, 0, 0x800);
    LoadStringA(app_instance, 0x116f, &text_buffer, 0xff);
    local_38[9] = (int)&text_buffer;
    add_panel_control(3, local_38[9], 0, 0x61, 6, 0x65, 7, 0, 0x800);
    LoadStringA(app_instance, 0x1170, &text_buffer, 0xff);
    local_38[8] = (int)&text_buffer;
    add_panel_control(3, local_38[8], 0, 0x86, 6, 0x6d, 7, 0, 0x800);
    LoadStringA(app_instance, 0x1171, &text_buffer, 0xff);
    local_38[7] = (int)&text_buffer;
    add_panel_control(3, local_38[7], 0, 0xab, 6, 99, 1, 0, 0x800);
    LoadStringA(app_instance, 0x1172, &text_buffer, 0xff);
    local_38[6] = (int)&text_buffer;
    add_panel_control(3, local_38[6], 0, 0x86, 6, 0x6d, 0xc, 0, 0x400);
    LoadStringA(app_instance, 0x1173, &text_buffer, 0xff);
    local_38[5] = (int)&text_buffer;
    add_panel_control(3, local_38[5], 0, 0xab, 6, 0x69, 3, 0, 0x400);
    LoadStringA(app_instance, 0x3b09, &text_buffer, 0xff);
    local_38[4] = (int)&text_buffer;
    add_panel_control(3, local_38[4], 0x20, 0, 4, 0x6c, 1, 0, 0x4000);
    LoadStringA(app_instance, 0x3b0a, &text_buffer, 0xff);
    local_38[3] = (int)&text_buffer;
    add_panel_control(3, local_38[3], 0xb2, 0, 4, 0x73, 1, 0, 0x4000);
    LoadStringA(app_instance, 0x3b0b, &text_buffer, 0xff);
    local_38[2] = (int)&text_buffer;
    add_panel_control(3, local_38[2], 0x140, 0, 4, 0x73, 5, 0, 0x4000);
    LoadStringA(app_instance, 0x1177, &text_buffer, 0xff);
    local_38[1] = (int)&text_buffer;
    add_panel_control(3, local_38[1], 0, 0xd0, 6, 0x74, 1, 0, 0x400);
    LoadStringA(app_instance, 0x3af1, &text_buffer, 0xff);
    local_38[0] = (int)&text_buffer;
    add_panel_control(3, local_38[0], 0, 0xd0, 6, 0x74, 10, 0, 0x800);
    show_panel(0);
}
