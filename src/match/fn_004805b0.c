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
extern int DAT_0061b258;
extern short DAT_0061b262;
extern unsigned int DAT_00638ba8;
extern short focus_car;
extern char DAT_00645d10;
extern char DAT_00645d11;
extern char DAT_00645d12;
extern char DAT_0066d1cd;
extern short DAT_0066d264;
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
int open_page(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int add_control(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int add_hotspot_key(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5, unsigned int param_6);
int add_hotspot(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5);
int FUN_0044e980(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);
int show_page(unsigned int param_1);
int disable_control(int param_1);
int add_text_field(int param_1, int param_2, int param_3, int param_4, int param_5, unsigned int param_6, char *param_7, unsigned int param_8);
int FUN_00480d60(void);
int FUN_00481050(void);
int draw_race_page(void);
int FUN_00481810(int param_1);
int race_page_action(void);
int FUN_004a1850(void);
int FUN_004ab610(void);
int play_commentary(int param_1, unsigned int param_2, int param_3, int param_4, int param_5, int param_6, int param_7);
int FUN_004f4b70(int param_1);
int show_windows(void);
int FUN_004f6310(void);
int store_window(int param_1, unsigned int param_2);
int FUN_004f8c70(void);
HCURSOR set_cursor(LPCSTR param_1);
int FUN_0050abc0(void);
int FUN_0050ac70(void);
int FUN_00517140(void);
unsigned int car_is_running(int param_1);
int rand();
int sprintf();

void show_race_page(void)
{
    struct {
        int rowloop;
        char text[8];
        int loop;
        int x;
        int y;
        int right;
    } frame;

    frame.x = 400;
    frame.right = frame.x + 0x1d;
    race_page_open = 1;
    DAT_0071be78 = 0;
    DAT_0061b262 = 2;
    if ((((unsigned int)(unsigned short)game_options & 0x100) == 0) || (current_music != 8)) {
        DAT_0061b258 = 0;
        current_music = 0;
    }
    for (frame.loop = 0; frame.loop < 0x27; frame.loop = frame.loop + 1) {
        (&DAT_00645d10)[frame.loop * 4] = *(unsigned char *)(frame.loop * 0x606 + DAT_00638ba8);
        (&DAT_00645d11)[frame.loop * 4] = *(unsigned char *)(frame.loop * 0x606 + 2 + DAT_00638ba8);
        (&DAT_00645d12)[frame.loop * 4] = *(unsigned char *)(frame.loop * 0x606 + 10 + DAT_00638ba8);
    }
    FUN_00481050();
    open_page(draw_race_page, race_page_action, FUN_00480d60);
    page_right_click = FUN_00517140;
    frame.y = 0x167;
    add_control(0x19, &DAT_007187a0, frame.y, frame.x, 1, 0x70, 0, 1, 0x11);
    add_control(0x1c, &DAT_007187a4, frame.y, frame.right, 1, 0x6f, 0, 3, 0x11);
    frame.y = 0x189;
    add_control(0x46, &DAT_007187a8, frame.y, frame.right, 1, 0x3d, 0, 5, 0x11);
    frame.y = 0x18c;
    frame.y = frame.y + 0x1e;
    add_control(0x2a, &DAT_007187ac, frame.y, frame.right, 1, 0x31, 0, 0x19, 0x11);
    frame.y = frame.y + 0x1e;
    add_control(0x29, &DAT_007187b0, frame.y, frame.right, 1, 0x32, 0, 0x1b, 0x11);
    frame.y = frame.y + 0x1e;
    add_control(0x2b, &DAT_007187b4, frame.y, frame.right, 1, 0x33, 0, 0x1d, 0x11);
    frame.y = frame.y + 0x1e;
    add_control(0x30, &DAT_007187b8, frame.y, frame.right, 1, 0x34, 0, 0x31, 0x11);
    frame.y = frame.y + 0x1e;
    add_control(0x2c, &DAT_007187bc, frame.y, frame.right, 1, 0x35, 0, 0x2d, 0x11);
    FUN_00481810(0);
    FUN_0044e980(7, 0x244, frame.x, 0x36, 0x1e);
    FUN_0044e980(0x26, 0xb3, frame.right, 0x30, 0x1e);
    FUN_0044e980(0x27, 0xef, frame.right, 0x30, 0x1e);
    FUN_0044e980(0x28, 299, frame.right, 0x30, 0x1e);
    add_hotspot_key(6, 0x1e, frame.x, 0x91, 0x1e, 0x20);
    add_hotspot_key(0x36, 0, frame.x, 0x1e, 0x1e, 0x60);
    if (((unsigned int)(unsigned short)race_flags & 8) == 0) {
        add_control(5, &DAT_007187c0, 0, frame.right, 1, 0x4009, 0, 7, 0x11);
    }
    if ((FUN_004ab610() == 1) || (network_mode != 0)) {
        disable_control(control_count - 1);
    }
    add_hotspot_key(0x1d, 0x244, frame.right, 0x1e, 0x1e, 0x400d);
    add_control(0x16, &DAT_007187c4, 0x261, frame.right, 1, 0x401b, 0, 9, 0x11);
    if ((network_mode != 0) && (network_player != 0)) {
        disable_control(control_count - 2);
        disable_control(control_count - 1);
    }
    add_control(0x1f, &DAT_007187c8, 0x261, 0, 1, 0x77, 0, target_weather * 2 + 0x33, 0x11);
    for (frame.rowloop = 0, frame.x = 0x193; frame.rowloop < 4; frame.rowloop = frame.rowloop + 1) {
        if (focus_car == -1) {
            frame.text[0] = 0;
        }
        else {
            sprintf(frame.text, &DAT_007187cc,
                (unsigned int)cars[focus_car].pit_lap[frame.rowloop]);
        }
        add_text_field(frame.rowloop * 0x28 + 0x1a4, frame.x + 5, frame.rowloop * 0x28 + 0x1c1, frame.x + 0x19, 0, 2,
            frame.text, 0x580);
        page_controls[control_count - 1].value = frame.rowloop + 0x37;
        if (((focus_car == -1) ||
            (cars[focus_car].pit_lap[frame.rowloop] == 0xff)) ||
            (car_is_running((int)focus_car) == 0)) {
            disable_control(control_count - 1);
        }
    }
    for (frame.rowloop = 0; frame.rowloop < 4; frame.rowloop = frame.rowloop + 1) {
        add_hotspot(frame.rowloop + 0x50, frame.rowloop * 0x28 + 0x1a4, frame.x + 5, 0x14, 0x14);
        if (!(((focus_car != -1) &&
            (cars[focus_car].pit_lap[frame.rowloop] != 0xff)) &&
            (car_is_running((int)focus_car) != 0))) {
        }
        else {
            disable_control(control_count - 1);
        }
    }
    show_page(0);
    store_window(0, main_window);
    set_cursor(0x7f00);
    FUN_0050ac70();
    FUN_0050abc0();
    FUN_004f8c70();
    if (DAT_0066d264 != 0) {
        FUN_004f6310();
    }
    else {
        FUN_004f4b70(1);
    }
    show_windows();
    FUN_004a1850();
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
