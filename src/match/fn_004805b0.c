// MATCH: exact
// Oracle function at virtual address 0x004805b0.

#define WIN32_LEAN_AND_MEAN
#define rand rand_hidden
#define sprintf sprintf_hidden
#include <windows.h>
#undef rand
#undef sprintf
#include "control.h"
#include "car.h"

extern int network_player;
extern int network_mode;
extern int current_music;
extern int restart_sound;
extern short race_screen;
extern unsigned int DAT_00638ba8;
extern short focus_car;
extern char DAT_00645d10;
extern char DAT_00645d11;
extern char DAT_00645d12;
extern char DAT_0066d1cd;
extern short helicopter_view_on;
extern char target_weather;
extern unsigned char session_type;
extern short race_flags;
extern char race_page_open;
extern char session_started;
extern int page_right_click;
extern short race_index;
extern unsigned char season_number;
extern short game_options;
extern int main_window;
extern int control_count;
extern short track_number;
extern char DAT_007187a0;
extern char DAT_007187a4;
extern char DAT_007187a8;
extern char DAT_007187ac;
extern char DAT_007187b0;
extern char DAT_007187b4;
extern char DAT_007187b8;
extern char DAT_007187bc;
extern char DAT_007187c0;
extern char DAT_007187c4;
extern char DAT_007187c8;
extern char DAT_007187cc;
extern int DAT_0071be78;
extern short _DAT_0061b26e;
int open_page(unsigned int draw, unsigned int handler, unsigned int key_handler);
int add_control(unsigned int value, unsigned int label, unsigned int x, int y, int tiles, unsigned int key, unsigned int key_position, unsigned int picture, unsigned int flags);
int add_hotspot_key(unsigned int value, unsigned int x, unsigned int y, unsigned int width, unsigned int height, unsigned int key);
int add_hotspot(unsigned int value, unsigned int x, unsigned int y, int width, int height);
int add_press_hotspot(unsigned int value, unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int show_page(unsigned int flags);
int disable_control(int control);
int add_text_field(int left, int top, int right, int bottom, int text_y, unsigned int text_x, char *text, unsigned int length);
int race_page_key(void);
int follow_music_options(void);
int draw_race_page(void);
int FUN_00481810(int redraw);
int race_page_action(void);
int refresh_windows(void);
int count_human_teams(void);
int play_commentary(int kind, unsigned int flags, int param_3, int param_4, int param_5, int param_6, int param_7);
int close_windows_of_kind(int kind);
int show_windows(void);
int open_helicopter_view(void);
int store_window(int window, unsigned int handle);
int allow_windows(void);
HCURSOR set_cursor(LPCSTR cursor_id);
int refresh_race_pages(void);
int stop_waiting_cursor(void);
int show_hint_under_mouse(void);
unsigned int car_is_running(int car);
int rand();
int sprintf();

void show_race_page(void)
{
    int the_right;
    int e;
    char the_text[8];
    int this_loop;
    int f;
    int rowloop_2;

    f = 400;
    the_right = f + 0x1d;
    race_page_open = 1;
    DAT_0071be78 = 0;
    race_screen = 2;
    if ((((unsigned int)(unsigned short)game_options & 0x100) == 0) || (current_music != 8)) {
        restart_sound = 0;
        current_music = 0;
    }
    for (this_loop = 0; this_loop < 0x27; this_loop = this_loop + 1) {
        (&DAT_00645d10)[this_loop * 4] = *(unsigned char *)(this_loop * 0x606 + DAT_00638ba8);
        (&DAT_00645d11)[this_loop * 4] = *(unsigned char *)(this_loop * 0x606 + 2 + DAT_00638ba8);
        (&DAT_00645d12)[this_loop * 4] = *(unsigned char *)(this_loop * 0x606 + 10 + DAT_00638ba8);
    }
    follow_music_options();
    open_page(draw_race_page, race_page_action, race_page_key);
    page_right_click = show_hint_under_mouse;
    e = 0x167;
    add_control(0x19, &DAT_007187a0, e, f, 1, 0x70, 0, 1, 0x11);
    add_control(0x1c, &DAT_007187a4, e, the_right, 1, 0x6f, 0, 3, 0x11);
    e = 0x189;
    add_control(0x46, &DAT_007187a8, e, the_right, 1, 0x3d, 0, 5, 0x11);
    e = 0x18c;
    e = e + 0x1e;
    add_control(0x2a, &DAT_007187ac, e, the_right, 1, 0x31, 0, 0x19, 0x11);
    e = e + 0x1e;
    add_control(0x29, &DAT_007187b0, e, the_right, 1, 0x32, 0, 0x1b, 0x11);
    e = e + 0x1e;
    add_control(0x2b, &DAT_007187b4, e, the_right, 1, 0x33, 0, 0x1d, 0x11);
    e = e + 0x1e;
    add_control(0x30, &DAT_007187b8, e, the_right, 1, 0x34, 0, 0x31, 0x11);
    e = e + 0x1e;
    add_control(0x2c, &DAT_007187bc, e, the_right, 1, 0x35, 0, 0x2d, 0x11);
    FUN_00481810(0);
    add_press_hotspot(7, 0x244, f, 0x36, 0x1e);
    add_press_hotspot(0x26, 0xb3, the_right, 0x30, 0x1e);
    add_press_hotspot(0x27, 0xef, the_right, 0x30, 0x1e);
    add_press_hotspot(0x28, 299, the_right, 0x30, 0x1e);
    add_hotspot_key(6, 0x1e, f, 0x91, 0x1e, 0x20);
    add_hotspot_key(0x36, 0, f, 0x1e, 0x1e, 0x60);
    if (((unsigned int)(unsigned short)race_flags & 8) == 0) {
        add_control(5, &DAT_007187c0, 0, the_right, 1, 0x4009, 0, 7, 0x11);
    }
    if ((count_human_teams() == 1) || (network_mode != 0)) {
        disable_control(control_count - 1);
    }
    add_hotspot_key(0x1d, 0x244, the_right, 0x1e, 0x1e, 0x400d);
    add_control(0x16, &DAT_007187c4, 0x261, the_right, 1, 0x401b, 0, 9, 0x11);
    if ((network_mode != 0) && (network_player != 0)) {
        disable_control(control_count - 2);
        disable_control(control_count - 1);
    }
    add_control(0x1f, &DAT_007187c8, 0x261, 0, 1, 0x77, 0, target_weather * 2 + 0x33, 0x11);
    for (rowloop_2 = 0, f = 0x193; rowloop_2 < 4; rowloop_2 = rowloop_2 + 1) {
        if (focus_car == -1) {
            the_text[0] = 0;
        }
        else {
            sprintf(the_text, &DAT_007187cc,
                (unsigned int)cars[focus_car].pit_lap[rowloop_2]);
        }
        add_text_field(rowloop_2 * 0x28 + 0x1a4, f + 5, rowloop_2 * 0x28 + 0x1c1, f + 0x19, 0, 2,
            the_text, 0x580);
        page_controls[control_count - 1].value = rowloop_2 + 0x37;
        if (((focus_car == -1) ||
            (cars[focus_car].pit_lap[rowloop_2] == 0xff)) ||
            (car_is_running((int)focus_car) == 0)) {
            disable_control(control_count - 1);
        }
    }
    for (rowloop_2 = 0; rowloop_2 < 4; rowloop_2 = rowloop_2 + 1) {
        add_hotspot(rowloop_2 + 0x50, rowloop_2 * 0x28 + 0x1a4, f + 5, 0x14, 0x14);
        if (!(((focus_car != -1) &&
            (cars[focus_car].pit_lap[rowloop_2] != 0xff)) &&
            (car_is_running((int)focus_car) != 0))) {
        }
        else {
            disable_control(control_count - 1);
        }
    }
    show_page(0);
    store_window(0, main_window);
    set_cursor(0x7f00);
    stop_waiting_cursor();
    refresh_race_pages();
    allow_windows();
    if (helicopter_view_on != 0) {
        open_helicopter_view();
    }
    else {
        close_windows_of_kind(1);
    }
    show_windows();
    refresh_windows();
    _DAT_0061b26e = 1;
    if (((session_type == 5) && (DAT_0066d1cd == 0)) && (session_started == 0)) {
        if (race_index == 0) {
            if ((rand() * 2) / 0x7fff == 0) {
                play_commentary(0x4b, 0, 1, 0, 0, 0, 0);
            }
            else {
                play_commentary(0x4b, 0, 2, (unsigned int)(unsigned char)season_number, 0, 0, 0);
            }
        }
        else {
            if ((rand() * 2) / 0x7fff == 0) {
                if (0 < race_index) {
                    play_commentary(0x4d, 0, 1, (int)race_index, 0, 0, 0);
                }
                else {
                    play_commentary(0x4d, 0, 2, 0, 0, 0, 0);
                }
            }
            else if (target_weather == 0) {
                play_commentary(0x4d, 0, 4, (int)track_number, 0, 0, 0);
            }
            else if (target_weather == 1) {
                play_commentary(0x4d, 0, 6, (int)track_number, 0, 0, 0);
            }
            else {
                play_commentary(0x4d, 0, 5, (int)track_number, 0, 0, 0);
            }
        }
        DAT_0066d1cd = 1;
    }
}
