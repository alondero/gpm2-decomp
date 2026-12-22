// MATCH: exact
// Oracle function at virtual address 0x00443f50.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "team.h"

extern unsigned char DAT_00697439;
extern unsigned char team_names;
extern unsigned int panel_y;
extern unsigned char text_buffer;
extern unsigned int page_button_pictures;
extern unsigned int panel_x;
extern unsigned int graphics_buffer;
extern unsigned int app_instance;
extern unsigned char *manager_names;
extern char s_compicon_edy_00717218[];
extern char s_custom_pcx_00717238[];
extern char s_logo_eng_edy_00717228[];
extern char s_minibutt_edy_00717208[];
unsigned int load_file(LPCSTR param_1, LPVOID param_2, UINT param_3);
int open_panel(char *param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned int param_6);
int add_panel_control(unsigned int param_1, char *param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6 , int param_7, int param_8, unsigned int param_9);
int add_panel_area(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);
int show_panel(unsigned char param_1);
int load_backdrop(char *param_1, unsigned int param_2);
int draw_customise_teams_panel(void);
int customise_teams_panel_action(void);
int add_customise_buttons(unsigned char param_1);
int add_panel_text_field(int param_1, int param_2, int param_3, int param_4, int param_5, unsigned int param_6, char *param_7, unsigned int param_8);
char * trim_name(char *param_1, char *param_2);

void show_customise_teams_panel(void)
{
    struct {
        char *else_text;
        char *third_text;
        char *second_text;
        char *first_text;
        char *menu_text;
        int index;
        char text[32];
        int row;
        int lower;
        int base;
    } local;

    local.base = 0xea;
    load_file(s_minibutt_edy_00717208, page_button_pictures, 0x18a0);
    load_file(s_compicon_edy_00717218, graphics_buffer, 0xa000);
    load_file(s_logo_eng_edy_00717228, graphics_buffer + 0xa000, 0x1000);
    load_backdrop(s_custom_pcx_00717238, 0x14);
    LoadStringA(app_instance, 0x1234, &text_buffer, 0xff);
    local.menu_text = &text_buffer;
    open_panel(local.menu_text, 0x260, 0x165, 0, draw_customise_teams_panel, customise_teams_panel_action);
    panel_x = 0xf;
    panel_y = 0x22;
    add_customise_buttons(1);
    add_panel_area(6, 0x205, 0x5b, 0x224, local.base + 0x57);
    add_panel_area(7, 0x237, 0x5b, 0x256, local.base + 0x57);
    add_panel_area(8, 0x1d6, 0x5b, 0x1fe, local.base + 0x57);
    add_panel_area(9, 0x184, 0x5b, 0x1cc, local.base + 0x57);
    for (local.index = 0; local.index < 0xd; local.index = local.index + 1) {
        local.row = local.index * 0x12 + 0x37;
        trim_name(&team_names + (unsigned int)teams[local.index].name * 0x14, local.text);
        add_panel_text_field(0x14, local.row, 0xd2, local.row + 0x10, 0, 9, local.text, 8);
        trim_name((&manager_names)[teams[local.index].manager], local.text
            );
        add_panel_text_field(0xe0, local.row, 0x168, local.row + 0x10, 0, 0x11, local.text, 8);
    }
    local.lower = 0x1ce;
    if (DAT_00697439 != 0) {
        LoadStringA(app_instance, 0x114f, &text_buffer, 0xff);
        local.first_text = &text_buffer;
        add_panel_control(0, local.first_text, local.lower - 0x85, 0, 4, 0x73, 1, 0, 0x4000);
        LoadStringA(app_instance, 0x1150, &text_buffer, 0xff);
        local.second_text = &text_buffer;
        add_panel_control(0, local.second_text, local.lower - 0x10a, 0, 4, 0x6c, 1, 0, 0x4000);
        LoadStringA(app_instance, 0x1235, &text_buffer, 0xff);
        local.third_text = &text_buffer;
        add_panel_control(0, local.third_text, local.lower - 399, 0, 4, 0x73, 2, 0, 0x4000);
    }
    else {
        LoadStringA(app_instance, 0x1235, &text_buffer, 0xff);
        local.else_text = &text_buffer;
        add_panel_control(1, local.else_text, local.lower - 0x10, 0, 4, 0x73, 1, 0, 0x4000);
    }
    show_panel(0);
}
