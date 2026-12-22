// MATCH: exact
// Oracle function at virtual address 0x0052bd30.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "control.h"
#include "car.h"
#include "team.h"

typedef int code();

extern int network_player;
extern int network_mode;
extern short race_screen;
extern short race_team;
extern short race_view_on;
extern char shown_cars;
extern short DAT_0067d9d2;
extern short DAT_0067d9d4;
extern short two_cars_view_on;
extern int control_pictures;
extern short player_team;
extern int page_button_pictures;
extern int main_window;
extern int scratch_buffer;
extern int control_count;
extern int DAT_0071be78;
extern char DAT_0071c5c4;
extern char DAT_0071c5c8;
extern char DAT_0071c5cc;
extern char DAT_0071c5d0;
extern char DAT_0071c5d4;
extern char DAT_0071c5d8;
extern char DAT_0071c5dc;
extern char DAT_0071c5e0;
extern char DAT_0071c5e4;
extern char s_dumgame_pcx_0071c598[];
extern char s_lrgslide_edy_0071c5b4[];
extern char s_studbutt_edy_0071c5a4[];
unsigned int load_file(LPCSTR name, LPVOID buffer, UINT size);
int no_key_action(void);
int palette_is_black(void);
int load_backdrop(char *name, unsigned int flags);
int open_page(unsigned int draw, unsigned int handler, unsigned int key_handler);
int add_control(unsigned int value, unsigned int label, unsigned int x, int y, int tiles, unsigned int key, unsigned int key_position, unsigned int picture, unsigned int flags);
int add_hotspot(unsigned int value, unsigned int x, unsigned int y, int width, int height);
int add_press_hotspot(unsigned int value, unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int show_page(unsigned int flags);
int find_control(int value);
int disable_control(int control);
int add_text_field(int left, int top, int right, int bottom, int text_y, unsigned int text_x, char *text, unsigned int length);
int start_race_clock(void);
int fade_to_black(code *callback);
int count_human_teams(void);
int stop_movie(int run_callback);
int close_windows(void);
int store_window(int window, unsigned int handle);
HCURSOR set_cursor(LPCSTR cursor_id);
int refresh_race_pages(void);
unsigned int car_is_running(int car);
int choose_race_drivers(void);
int draw_two_cars_page(void);
int weather_button_picture(void);
int two_cars_page_action(void);
int sprintf();

void show_two_cars_page(void)
{
    unsigned int local_15[9];
    int the_xpos;
    int i;
    int stop_index;
    char this_text[12];
    int this_consty;

    local_15[0] = 7;
    local_15[1] = 0x19;
    local_15[2] = 0x1b;
    local_15[3] = 0x31;
    local_15[4] = 0x2d;
    local_15[5] = 0x1d;
    local_15[6] = 0x2b;
    local_15[7] = 0x2f;
    local_15[8] = 0;
    choose_race_drivers();
    DAT_0071be78 = 0;
    for (i = 0; i < 3; i = i + 1) {
        player_team = race_team;
        *(short *)(&shown_cars + i * 2) =
            (short)teams[player_team].race_driver[i];
    }
    if (DAT_0067d9d2 == -1) {
        DAT_0067d9d2 = DAT_0067d9d4;
        DAT_0067d9d4 = -1;
    }
    close_windows();
    if (palette_is_black() != 0) {
        fade_to_black((void *)no_key_action);
        load_backdrop(s_dumgame_pcx_0071c598, 0x104);
    }
    stop_movie(0);
    control_pictures = page_button_pictures;
    load_file(s_studbutt_edy_0071c5a4, control_pictures, 0x2940);
    load_file(s_lrgslide_edy_0071c5b4, scratch_buffer + 25000, 300);
    race_screen = 7;
    open_page((void *)draw_two_cars_page, (void *)two_cars_page_action, (void *)no_key_action);
    add_control(1, &DAT_0071c5c4, 0x23a, 0x199, 2, 0x400d, 0, 1, 0);
    add_control(2, &DAT_0071c5c8, 500, 0x199, 2, 0x400d, 0, 3, 0);
    if ((network_mode != 0) && (network_player != 0)) {
        disable_control(control_count - 1);
    }
    this_consty = 0x177;
    for (i = 0; i < 2; i = i + 1) {
        if (i == 0) {
            the_xpos = 0xf6;
        }
        else {
            the_xpos = 0x1b9;
        }
        the_xpos = the_xpos + 0x1e;
        add_control(i + 10, &DAT_0071c5cc, the_xpos, this_consty, 1, 0, 0, 1, 0x11);
        the_xpos = the_xpos + 0x1e;
        add_control(i + 0xc, &DAT_0071c5d0, the_xpos, this_consty, 1, 0, 0, 3, 0x11);
        the_xpos = the_xpos + 0x1e;
        add_control(i + 0xe, &DAT_0071c5d4, the_xpos, this_consty, 1, i + 0x31, 0, 0x1f, 0x11);
        the_xpos = the_xpos + 0x1e;
        add_control(i + 0x10, &DAT_0071c5d8, the_xpos, this_consty, 1, i + 0x31, 0, 0x21, 0x11);
        the_xpos = the_xpos + 0x1e;
        add_control(i + 0x12, &DAT_0071c5dc, the_xpos, this_consty, 1, i + 0x31, 0, 0x23, 0x11);
    }
    this_consty = 0x164;
    for (i = 0; i < 2; i = i + 1) {
        if (*(short *)(&shown_cars + i * 2) != -1) {
            if (i == 0) {
                the_xpos = 0x11e;
            }
            else {
                the_xpos = 0x1e2;
            }
            for (stop_index = 0; stop_index < 4; stop_index = stop_index + 1) {
                sprintf(this_text, &DAT_0071c5e0,
                    (unsigned int)cars[*(short *)(&shown_cars + i * 2)].pit_lap[stop_index]);
                add_text_field(the_xpos, this_consty, the_xpos + 0x19, this_consty + 0x10, this_consty, 2, this_text, 0x580);
                page_controls[control_count - 1].value = i * 5 + stop_index + 0x28;
                if ((car_is_running((int)*(short *)(&shown_cars + i * 2)) == 0) ||
                    (cars[*(short *)(&shown_cars + i * 2)].pit_lap[stop_index] == 0xff)) {
                    disable_control(control_count - 1);
                }
                the_xpos = the_xpos + 0x27;
            }
            if (i == 0) {
                the_xpos = 0x11e;
            }
            else {
                the_xpos = 0x1e2;
            }
            for (stop_index = 0; stop_index < 4; stop_index = stop_index + 1) {
                add_hotspot(i * 5 + stop_index + 0x32, the_xpos, this_consty, 0x14, 0x10);
                page_controls[control_count - 1].refresh_right = the_xpos + 0x14;
                if ((car_is_running((int)*(short *)(&shown_cars + i * 2)) == 0) ||
                    (cars[*(short *)(&shown_cars + i * 2)].pit_lap[stop_index] != 0xff)) {
                    disable_control(control_count - 1);
                }
                the_xpos = the_xpos + 0x27;
            }
        }
    }
    this_consty = 0x19c;
    the_xpos = 0xd5;
    local_15[7] = weather_button_picture();
    for (i = 0; i < 8; i = i + 1) {
        the_xpos = the_xpos + 0x1e;
        add_control(i + 0x1e, &DAT_0071c5e4, the_xpos, this_consty, 1, 0, 0, local_15[i], 0x11);
    }
    if ((network_mode != 0) || (count_human_teams() == 0)) {
        disable_control(find_control(0x1e));
    }
LAB_0052c2f7:
    this_consty = 0x146;
    for (i = 0; i < 2; i = i + 1) {
        if (*(short *)(&shown_cars + i * 2) != -1) {
            the_xpos = ((unsigned int)i < 1 ? 252 : 450) - 1;
            add_press_hotspot(i + 0x3c, the_xpos, this_consty, 0x32, 0x1e);
            add_press_hotspot(i + 0x3e, the_xpos + 0x3c, this_consty, 0x32, 0x1e);
            add_press_hotspot(i + 0x40, the_xpos + 0x78, this_consty, 0x32, 0x1e);
        }
    }
    add_hotspot(5, 0x115, 0x25, 0x140, 200);
    race_view_on = 0;
    two_cars_view_on = 1;
    show_page(0);
    store_window(0, main_window);
    set_cursor(0x7f00);
    refresh_race_pages();
    start_race_clock();
}
