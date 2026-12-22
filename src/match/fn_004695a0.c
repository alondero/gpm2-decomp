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
unsigned int load_file(LPCSTR name, LPVOID buffer, UINT size);
unsigned int load_file_block(LPCSTR name, LPVOID buffer, UINT size, char block);
int ignore_key(void);
unsigned int helmet_number(int driver);
int find_driver(unsigned int team, unsigned int seat);
int open_page(unsigned int draw, unsigned int handler, unsigned int key_handler);
int add_control(unsigned int value, unsigned int label, unsigned int x, int y, int tiles, unsigned int key, unsigned int key_position, unsigned int picture, unsigned int flags);
int show_page_busy(unsigned int flags);
int disable_control(int control);
int add_icon_bar(void);
int draw_seat_and_car_page(void);
int seat_and_car_page_action(void);

void show_seat_and_car_page(void)
{
    int this_graphics;
    char *this_slot0;
    int the_index;
    char *this_slot1;
    int result_2;
    char *this_slot2;
    char *this_slot4;
    char *this_slot5;
    char *this_slot3;

    control_pictures = page_button_pictures;
    page_choice_1 = (int)player_team;
    load_file(s_general_edy_00717b48, page_button_pictures, 0x14a0);
    load_file(s_chasbutt_edy_00717b54, page_button_pictures + 0x14a0, 0x2940);
    load_file(s_colflags_edy_00717b64, graphics_buffer + 15000, 0x1b80);
    open_page(draw_seat_and_car_page, seat_and_car_page_action, ignore_key);
    add_control(2, &DAT_00717b74, 0x23a, 0x199, 2, 0x400d, 1, 1, 0);
    add_control(2, &DAT_00717b78, 0x23a, 0x167, 2, 0x400d, 1, 5, 0);
    LoadStringA(app_instance, 0x1bfb, &text_buffer, 0xff);
    this_slot0 = &text_buffer;
    add_control(2, this_slot0, 6, 0x1a3, 2, 0x31, 0, 0, 0);
    LoadStringA(app_instance, 0x1bfb, &text_buffer, 0xff);
    this_slot1 = &text_buffer;
    add_control(2, this_slot1, 200, 0x1a3, 2, 0x32, 0, 0, 0);
    LoadStringA(app_instance, 0x1bfb, &text_buffer, 0xff);
    this_slot2 = &text_buffer;
    add_control(2, this_slot2, 0x1a4, 0x1a3, 2, 0x33, 0, 0, 0);
    LoadStringA(app_instance, 0x3ae0, &text_buffer, 0xff);
    this_slot3 = &text_buffer;
    add_control(2, this_slot3, 6, 0x182, 2, 0x71, 0, 0, 0);
    LoadStringA(app_instance, 0x3ae0, &text_buffer, 0xff);
    this_slot4 = &text_buffer;
    add_control(2, this_slot4, 200, 0x182, 2, 0x77, 0, 0, 0);
    LoadStringA(app_instance, 0x3ae0, &text_buffer, 0xff);
    this_slot5 = &text_buffer;
    add_control(2, this_slot5, 0x1a4, 0x182, 2, 0x65, 0, 0, 0);
    this_graphics = graphics_buffer;
    for (the_index = 0; the_index < 3; the_index = the_index + 1) {
        load_file_block(s_redbloks_edy_00717b7c, the_index * 0x441 + scratch_buffer, 0x441,
            teams[player_team].car_number[the_index]);
        result_2 = find_driver((int)player_team, the_index);
        if (result_2 != 0) {
            result_2 = result_2 - 1;
            *(int *)(&DAT_00680f70 + the_index * 4) = result_2;
            load_file_block(s_helm1_edy_00717b8c, this_graphics, 0x1000, helmet_number(result_2));
            this_graphics = this_graphics + 0x1000;
        }
        else {
            disable_control(the_index + 3);
            disable_control(the_index + 6);
        }
    }
    load_file_block(s_redbloks_edy_00717b98, scratch_buffer + 0x882, 0x441, 0x1c);
    add_icon_bar();
    show_page_busy(0);
}
