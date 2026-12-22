// MATCH: exact
// Oracle function at virtual address 0x004695a0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "team.h"

extern char DAT_00680f70;
extern int page_choice_1;
extern char text_buffer;
extern int control_pictures;
extern short player_team;
extern int page_button_pictures;
extern int graphics_buffer;
extern int app_instance;
extern int scratch_buffer;
extern char DAT_00717b74;
extern char DAT_00717b78;
extern char s_chasbutt_edy_00717b54[];
extern char s_colflags_edy_00717b64[];
extern char s_general_edy_00717b48[];
extern char s_helm1_edy_00717b8c[];
extern char s_redbloks_edy_00717b7c[];
extern char s_redbloks_edy_00717b98[];
unsigned int load_file(LPCSTR param_1, LPVOID param_2, UINT param_3);
unsigned int load_file_block(LPCSTR param_1, LPVOID param_2, UINT param_3, char param_4);
int ignore_key(void);
unsigned int helmet_number(int param_1);
int find_driver(unsigned int param_1, unsigned int param_2);
int open_page(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int add_control(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int show_page_busy(unsigned int param_1);
int disable_control(int param_1);
int add_icon_bar(void);
int draw_seat_and_car_page(void);
int seat_and_car_page_action(void);

void show_seat_and_car_page(void)
{
    struct {
        char *slot5;
        char *slot4;
        char *slot3;
        char *slot2;
        char *slot1;
        char *slot0;
        int index;
        int graphics;
        int result;
    } s;

    control_pictures = page_button_pictures;
    page_choice_1 = (int)player_team;
    load_file(s_general_edy_00717b48, page_button_pictures, 0x14a0);
    load_file(s_chasbutt_edy_00717b54, page_button_pictures + 0x14a0, 0x2940);
    load_file(s_colflags_edy_00717b64, graphics_buffer + 15000, 0x1b80);
    open_page(draw_seat_and_car_page, seat_and_car_page_action, ignore_key);
    add_control(2, &DAT_00717b74, 0x23a, 0x199, 2, 0x400d, 1, 1, 0);
    add_control(2, &DAT_00717b78, 0x23a, 0x167, 2, 0x400d, 1, 5, 0);
    LoadStringA(app_instance, 0x1bfb, &text_buffer, 0xff);
    s.slot0 = &text_buffer;
    add_control(2, s.slot0, 6, 0x1a3, 2, 0x31, 0, 0, 0);
    LoadStringA(app_instance, 0x1bfb, &text_buffer, 0xff);
    s.slot1 = &text_buffer;
    add_control(2, s.slot1, 200, 0x1a3, 2, 0x32, 0, 0, 0);
    LoadStringA(app_instance, 0x1bfb, &text_buffer, 0xff);
    s.slot2 = &text_buffer;
    add_control(2, s.slot2, 0x1a4, 0x1a3, 2, 0x33, 0, 0, 0);
    LoadStringA(app_instance, 0x3ae0, &text_buffer, 0xff);
    s.slot3 = &text_buffer;
    add_control(2, s.slot3, 6, 0x182, 2, 0x71, 0, 0, 0);
    LoadStringA(app_instance, 0x3ae0, &text_buffer, 0xff);
    s.slot4 = &text_buffer;
    add_control(2, s.slot4, 200, 0x182, 2, 0x77, 0, 0, 0);
    LoadStringA(app_instance, 0x3ae0, &text_buffer, 0xff);
    s.slot5 = &text_buffer;
    add_control(2, s.slot5, 0x1a4, 0x182, 2, 0x65, 0, 0, 0);
    s.graphics = graphics_buffer;
    for (s.index = 0; s.index < 3; s.index = s.index + 1) {
        load_file_block(s_redbloks_edy_00717b7c, s.index * 0x441 + scratch_buffer, 0x441,
            teams[player_team].car_number[s.index]);
        s.result = find_driver((int)player_team, s.index);
        if (s.result != 0) {
            s.result = s.result - 1;
            *(int *)(&DAT_00680f70 + s.index * 4) = s.result;
            load_file_block(s_helm1_edy_00717b8c, s.graphics, 0x1000, helmet_number(s.result));
            s.graphics = s.graphics + 0x1000;
        }
        else {
            disable_control(s.index + 3);
            disable_control(s.index + 6);
        }
    }
    load_file_block(s_redbloks_edy_00717b98, scratch_buffer + 0x882, 0x441, 0x1c);
    add_icon_bar();
    show_page_busy(0);
}
