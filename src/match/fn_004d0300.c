// MATCH: exact
// Oracle function at virtual address 0x004d0300.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "engine.h"
#include "team.h"

extern short page_context;
extern int page_choice_1;
extern char text_buffer;
extern short player_team;
extern int graphics_buffer;
extern int app_instance;
extern int control_count;
extern char DAT_00719a00;
extern char s_resulcar_edy_007199f0[];
unsigned int load_file_block(LPCSTR param_1, LPVOID param_2, UINT param_3, char param_4);
int no_key_action(void);
int open_page(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int add_control(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int show_page(unsigned int param_1);
int disable_control(int param_1);
int add_icon_bar(void);
int draw_buy_parts_page(void);
int buy_parts_page_action(void);

void show_buy_parts_page(void)
{
    struct {
        char *second;
        char *first;
        int dead14;
        int row;
        int y;
        int dead8;
        int flag;
    } s;

    s.dead8 = 0;
    s.dead14 = 0;
    s.y = 0x8f;
    s.flag = 0;
    load_file_block(s_resulcar_edy_007199f0, graphics_buffer, 0xf00,
        teams[player_team].livery);
    page_choice_1 = 0;
    open_page(draw_buy_parts_page, buy_parts_page_action, no_key_action);
    add_control(1, &DAT_00719a00, 0x23a, 0x199, 0, 0x400d, 0, 1, 0);
    if (engines[(unsigned int)teams[player_team].engine].price == 0) {
        s.flag = 1;
    }
    for (s.row = 0; s.row < 3; s.row = s.row + 1) {
        LoadStringA(app_instance, 0x26e9, &text_buffer, 0xff);
        s.first = &text_buffer;
        add_control(s.row, s.first, 0x10e, s.y, 3, 0, 0, 0, 0);
        LoadStringA(app_instance, 0x26e8, &text_buffer, 0xff);
        s.second = &text_buffer;
        add_control(s.row, s.second, 0x10e, s.y + 0x20, 3, 0, 0, 0, 0);
        if (s.flag != 0) {
            disable_control(control_count - 1);
        }
        s.y = s.y + 0x48;
    }
    if (page_context != 10) {
        add_icon_bar();
    }
    show_page(0);
}
