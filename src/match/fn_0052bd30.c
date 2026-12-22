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
extern short DAT_0061b262;
extern short race_team;
extern short race_view_on;
extern char DAT_0067d9d0;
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
int FUN_0044e980(unsigned int value, unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int show_page(unsigned int flags);
int find_control(int value);
int disable_control(int control);
int add_text_field(int left, int top, int right, int bottom, int text_y, unsigned int text_x, char *text, unsigned int length);
int start_race_clock(void);
int fade_to_black(code *callback);
int FUN_004ab610(void);
int stop_movie(int run_callback);
int close_windows(void);
int store_window(int window, unsigned int handle);
HCURSOR set_cursor(LPCSTR cursor_id);
int FUN_0050abc0(void);
unsigned int car_is_running(int car);
int FUN_00526e60(void);
int draw_two_cars_page(void);
int FUN_0052c4f0(void);
int two_cars_page_action(void);
int sprintf();

void show_two_cars_page(void)
{
    struct frame {
        int i;
        int stop;
        int consty;
        int xpos;
        unsigned int local_34 [9];
        char text [12];
    } f;

    f.local_34[0] = 7;
    f.local_34[1] = 0x19;
    f.local_34[2] = 0x1b;
    f.local_34[3] = 0x31;
    f.local_34[4] = 0x2d;
    f.local_34[5] = 0x1d;
    f.local_34[6] = 0x2b;
    f.local_34[7] = 0x2f;
    f.local_34[8] = 0;
    FUN_00526e60();
    DAT_0071be78 = 0;
    for (f.i = 0; f.i < 3; f.i = f.i + 1) {
        player_team = race_team;
        *(short *)(&DAT_0067d9d0 + f.i * 2) =
            (short)teams[player_team].race_driver[f.i];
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
    DAT_0061b262 = 7;
    open_page((void *)draw_two_cars_page, (void *)two_cars_page_action, (void *)no_key_action);
    add_control(1, &DAT_0071c5c4, 0x23a, 0x199, 2, 0x400d, 0, 1, 0);
    add_control(2, &DAT_0071c5c8, 500, 0x199, 2, 0x400d, 0, 3, 0);
    if ((network_mode != 0) && (network_player != 0)) {
        disable_control(control_count - 1);
    }
    f.consty = 0x177;
    for (f.i = 0; f.i < 2; f.i = f.i + 1) {
        if (f.i == 0) {
            f.xpos = 0xf6;
        }
        else {
            f.xpos = 0x1b9;
        }
        f.xpos = f.xpos + 0x1e;
        add_control(f.i + 10, &DAT_0071c5cc, f.xpos, f.consty, 1, 0, 0, 1, 0x11);
        f.xpos = f.xpos + 0x1e;
        add_control(f.i + 0xc, &DAT_0071c5d0, f.xpos, f.consty, 1, 0, 0, 3, 0x11);
        f.xpos = f.xpos + 0x1e;
        add_control(f.i + 0xe, &DAT_0071c5d4, f.xpos, f.consty, 1, f.i + 0x31, 0, 0x1f, 0x11);
        f.xpos = f.xpos + 0x1e;
        add_control(f.i + 0x10, &DAT_0071c5d8, f.xpos, f.consty, 1, f.i + 0x31, 0, 0x21, 0x11);
        f.xpos = f.xpos + 0x1e;
        add_control(f.i + 0x12, &DAT_0071c5dc, f.xpos, f.consty, 1, f.i + 0x31, 0, 0x23, 0x11);
    }
    f.consty = 0x164;
    for (f.i = 0; f.i < 2; f.i = f.i + 1) {
        if (*(short *)(&DAT_0067d9d0 + f.i * 2) != -1) {
            if (f.i == 0) {
                f.xpos = 0x11e;
            }
            else {
                f.xpos = 0x1e2;
            }
            for (f.stop = 0; f.stop < 4; f.stop = f.stop + 1) {
                sprintf(f.text, &DAT_0071c5e0,
                    (unsigned int)cars[*(short *)(&DAT_0067d9d0 + f.i * 2)].pit_lap[f.stop]);
                add_text_field(f.xpos, f.consty, f.xpos + 0x19, f.consty + 0x10, f.consty, 2, f.text, 0x580);
                page_controls[control_count - 1].value = f.i * 5 + f.stop + 0x28;
                if ((car_is_running((int)*(short *)(&DAT_0067d9d0 + f.i * 2)) == 0) ||
                    (cars[*(short *)(&DAT_0067d9d0 + f.i * 2)].pit_lap[f.stop] == 0xff)) {
                    disable_control(control_count - 1);
                }
                f.xpos = f.xpos + 0x27;
            }
            if (f.i == 0) {
                f.xpos = 0x11e;
            }
            else {
                f.xpos = 0x1e2;
            }
            for (f.stop = 0; f.stop < 4; f.stop = f.stop + 1) {
                add_hotspot(f.i * 5 + f.stop + 0x32, f.xpos, f.consty, 0x14, 0x10);
                page_controls[control_count - 1].field_38 = f.xpos + 0x14;
                if ((car_is_running((int)*(short *)(&DAT_0067d9d0 + f.i * 2)) == 0) ||
                    (cars[*(short *)(&DAT_0067d9d0 + f.i * 2)].pit_lap[f.stop] != 0xff)) {
                    disable_control(control_count - 1);
                }
                f.xpos = f.xpos + 0x27;
            }
        }
    }
    f.consty = 0x19c;
    f.xpos = 0xd5;
    f.local_34[7] = FUN_0052c4f0();
    for (f.i = 0; f.i < 8; f.i = f.i + 1) {
        f.xpos = f.xpos + 0x1e;
        add_control(f.i + 0x1e, &DAT_0071c5e4, f.xpos, f.consty, 1, 0, 0, f.local_34[f.i], 0x11);
    }
    if ((network_mode != 0) || (FUN_004ab610() == 0)) {
        disable_control(find_control(0x1e));
    }
LAB_0052c2f7:
    f.consty = 0x146;
    for (f.i = 0; f.i < 2; f.i = f.i + 1) {
        if (*(short *)(&DAT_0067d9d0 + f.i * 2) != -1) {
            f.xpos = ((unsigned int)f.i < 1 ? 252 : 450) - 1;
            FUN_0044e980(f.i + 0x3c, f.xpos, f.consty, 0x32, 0x1e);
            FUN_0044e980(f.i + 0x3e, f.xpos + 0x3c, f.consty, 0x32, 0x1e);
            FUN_0044e980(f.i + 0x40, f.xpos + 0x78, f.consty, 0x32, 0x1e);
        }
    }
    add_hotspot(5, 0x115, 0x25, 0x140, 200);
    race_view_on = 0;
    two_cars_view_on = 1;
    show_page(0);
    store_window(0, main_window);
    set_cursor(0x7f00);
    FUN_0050abc0();
    start_race_clock();
}
