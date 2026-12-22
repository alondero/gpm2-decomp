// MATCH: exact
// Oracle function at virtual address 0x004fbcc0.

#define WIN32_LEAN_AND_MEAN
#define atoi atoi_hidden
#define sprintf sprintf_hidden
#include <windows.h>
#undef atoi
#undef sprintf
#include "control.h"
#include "car.h"
#include "chassis.h"
#include "team.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_6;
extern int unused_7;
extern int DAT_0058a5f8;
extern int DAT_0058a5fc;
extern short DAT_00651596;
extern short race_view_on;
extern short DAT_0067d82c;
extern char page_text;
extern char text_buffer;
extern short player_team;
extern char title_buffer;
extern int main_window;
extern int app_instance;
extern int window_handle;
extern int control_count;
extern int current_window;
extern char DAT_0071b628;
extern unsigned char *component_names;
unsigned int show_message(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);
int draw_control(int param_1, unsigned int param_2);
int FUN_0045c0a0(int param_1);
int book_payment(unsigned int param_1, int param_2, int param_3);
int start_race_clock(void);
int FUN_00489aa0(unsigned int param_1, int param_2);
int FUN_00489dd0(unsigned int param_1, int param_2);
int store_window(int param_1, unsigned int param_2);
HCURSOR set_cursor(LPCSTR param_1);
int FUN_0050c940(int param_1, short param_2);
unsigned int FUN_005115b0(unsigned int param_1, unsigned int param_2, int param_3);
int FUN_005235a0(void);
int atoi();
int sprintf();

void FUN_004fbcc0(void)
{
    struct {
        char *repair_caption;
        char *repair_body;
        char *none_caption;
        char *none_body;
        char *low_body;
        char *low_caption;
        char *high_body;
        char *high_caption;
        int car;
        int i;
        int best_index;
        int durability;
        int best;
        char text[200];
    } f;

    f.car = (int)player_team;
    f.best = 0x65;
    f.durability = atoi(&page_text + 0x1c2);
    for (f.i = 0; f.i < 0x13; f.i = f.i + 1) {
        if (FUN_005115b0((int)player_team, DAT_0058a5fc, f.i) != 0) {
            if (chassis[player_team][DAT_0058a5fc].condition[f.i] < f.best) {
                f.best_index = f.i;
                f.best = chassis[player_team][DAT_0058a5fc].condition[f.i];
            }
        }
    }
    if (f.durability > 100) {
        LoadStringA(app_instance, 0x68, &title_buffer, 0xff);
        f.high_caption = &title_buffer;
        LoadStringA(app_instance, 0x2734, &text_buffer, 0xff);
        f.high_body = &text_buffer;
        show_message(main_window, f.high_body, f.high_caption, 0);
        f.durability = 100;
    }
    else {
        if (f.durability < 3) {
            LoadStringA(app_instance, 0x68, &title_buffer, 0xff);
            f.low_caption = &title_buffer;
            LoadStringA(app_instance, 0x2746, &text_buffer, 0xff);
            f.low_body = &text_buffer;
            show_message(main_window, f.low_body, f.low_caption, 0);
            f.durability = 3;
        }
        else {
            if (f.best == 0) {
                LoadStringA(app_instance, 0x2736, &text_buffer, 0xff);
                f.none_body = &text_buffer;
                sprintf(f.text, f.none_body, (&component_names)[f.best_index]);
                LoadStringA(app_instance, 0x68, &title_buffer, 0xff);
                f.none_caption = &title_buffer;
                show_message(main_window, f.text, f.none_caption, 0);
                return;
            }
            else {
                if (f.durability > (f.best + 0)) {
                    LoadStringA(app_instance, 0x2735, &text_buffer, 0xff);
                    f.repair_body = &text_buffer;
                    sprintf(f.text, f.repair_body, (&component_names)[f.best_index], f.durability,
                        f.best);
                    LoadStringA(app_instance, 0x68, &title_buffer, 0xff);
                    f.repair_caption = &title_buffer;
                    show_message(main_window, f.text, f.repair_caption, 0);
                    f.durability = f.best;
                }
            }
        }
    }
    sprintf(&page_text + 0x1c2, &DAT_0071b628, f.durability);
    draw_control(9, 0);
    set_cursor(0x7f02);
    for (f.i = 0; control_count > f.i; f.i = f.i + 1) {
        page_controls[f.i].flags = page_controls[f.i].flags | 3;
    }
    FUN_0045c0a0(1);
    if ((teams[f.car].chassis_test_laps < 300) &&
        (chassis[player_team][DAT_0058a5fc].season_built ==
        teams[player_team].newest_chassis)) {
        teams[f.car].chassis_test_laps =
            (short)(teams[f.car].chassis_test_laps + f.durability);
    }
    if (teams[f.car].engine_test_laps < 100) {
        teams[f.car].engine_test_laps =
            (short)(teams[f.car].engine_test_laps + f.durability);
    }
    teams[f.car].test_laps = (unsigned char)f.durability;
    book_payment(f.car, 0x15, f.durability * 2000);
    for (f.i = 0; f.i < 0x27; f.i = f.i + 1) {
        cars[f.i].status = 8;
    }
    store_window(current_window, window_handle);
    race_view_on = 0;
    cars[DAT_0058a5f8].tyre_set = 0;
    cars[DAT_0058a5f8].lap = 0;
    cars[DAT_0058a5f8].laps_since_pit = 0xffff;
    cars[DAT_0058a5f8].pit_wish = 0;
    cars[DAT_0058a5f8].status = 0;
    cars[DAT_0058a5f8].braking = 1;
    cars[DAT_0058a5f8].fuel_laps = 5;
    cars[DAT_0058a5f8].pit_lap[0] = 3;
    cars[DAT_0058a5f8].tyres[0].condition = 0x5a;
    cars[DAT_0058a5f8].tyres[0].laps = 3;
    FUN_005235a0();
    DAT_0067d82c = 0;
    DAT_00651596 = 0;
    FUN_00489aa0(DAT_0058a5fc, (int)player_team);
    FUN_00489dd0(DAT_0058a5fc, (int)player_team);
    FUN_0050c940(DAT_0058a5f8, 0x14);
    start_race_clock();
}
