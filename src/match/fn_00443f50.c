// MATCH: exact
// Oracle function at virtual address 0x00443f50.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "team.h"

extern unsigned char new_game_is_open;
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
unsigned int load_file(LPCSTR name, LPVOID buffer, UINT size);
int open_panel(char *title, unsigned int width, unsigned int height, unsigned char place, unsigned int draw, unsigned int handler);
int add_panel_control(unsigned int value, char *label, unsigned int x, int y, int tiles, unsigned int key, int key_position, int picture, unsigned int flags);
int add_panel_area(unsigned int value, unsigned int left, unsigned int top, unsigned int right, unsigned int bottom);
int show_panel(unsigned char flags);
int load_backdrop(char *name, unsigned int flags);
int draw_customise_teams_panel(void);
int customise_teams_panel_action(void);
int add_customise_buttons(unsigned char buttons);
int add_panel_text_field(int left, int top, int right, int bottom, int text_y, unsigned int text_x, char *text, unsigned int length);
char * trim_name(char *name, char *trimmed);

void show_customise_teams_panel(void)
{
    char *this_else_text;
    char *the_third_text;
    char *this_second_text;
    char *this_first_text;
    char *the_menu_text;
    int the_index;
    char this_text[32];
    int row_4;
    int lower_4;
    int the_base;

    the_base = 0xea;
    load_file(s_minibutt_edy_00717208, page_button_pictures, 0x18a0);
    load_file(s_compicon_edy_00717218, graphics_buffer, 0xa000);
    load_file(s_logo_eng_edy_00717228, graphics_buffer + 0xa000, 0x1000);
    load_backdrop(s_custom_pcx_00717238, 0x14);
    LoadStringA(app_instance, 0x1234, &text_buffer, 0xff);
    the_menu_text = &text_buffer;
    open_panel(the_menu_text, 0x260, 0x165, 0, draw_customise_teams_panel, customise_teams_panel_action);
    panel_x = 0xf;
    panel_y = 0x22;
    add_customise_buttons(1);
    add_panel_area(6, 0x205, 0x5b, 0x224, the_base + 0x57);
    add_panel_area(7, 0x237, 0x5b, 0x256, the_base + 0x57);
    add_panel_area(8, 0x1d6, 0x5b, 0x1fe, the_base + 0x57);
    add_panel_area(9, 0x184, 0x5b, 0x1cc, the_base + 0x57);
    for (the_index = 0; the_index < 0xd; the_index = the_index + 1) {
        row_4 = the_index * 0x12 + 0x37;
        trim_name(&team_names + (unsigned int)teams[the_index].name * 0x14, this_text);
        add_panel_text_field(0x14, row_4, 0xd2, row_4 + 0x10, 0, 9, this_text, 8);
        trim_name((&manager_names)[teams[the_index].manager], this_text
            );
        add_panel_text_field(0xe0, row_4, 0x168, row_4 + 0x10, 0, 0x11, this_text, 8);
    }
    lower_4 = 0x1ce;
    if (new_game_is_open != 0) {
        LoadStringA(app_instance, 0x114f, &text_buffer, 0xff);
        this_first_text = &text_buffer;
        add_panel_control(0, this_first_text, lower_4 - 0x85, 0, 4, 0x73, 1, 0, 0x4000);
        LoadStringA(app_instance, 0x1150, &text_buffer, 0xff);
        this_second_text = &text_buffer;
        add_panel_control(0, this_second_text, lower_4 - 0x10a, 0, 4, 0x6c, 1, 0, 0x4000);
        LoadStringA(app_instance, 0x1235, &text_buffer, 0xff);
        the_third_text = &text_buffer;
        add_panel_control(0, the_third_text, lower_4 - 399, 0, 4, 0x73, 2, 0, 0x4000);
    }
    else {
        LoadStringA(app_instance, 0x1235, &text_buffer, 0xff);
        this_else_text = &text_buffer;
        add_panel_control(1, this_else_text, lower_4 - 0x10, 0, 4, 0x73, 1, 0, 0x4000);
    }
    show_panel(0);
}
