// MATCH: exact
// Oracle function at virtual address 0x004fa5e0.

#define WIN32_LEAN_AND_MEAN
#define atoi atoi_hidden
#define memcpy memcpy_hidden
#define rand rand_hidden
#define sprintf sprintf_hidden
#include <windows.h>
#undef atoi
#undef memcpy
#undef rand
#undef sprintf
#include "control.h"
#include "car.h"
#include "team.h"

extern int setup_is_for_testing;
extern int weather_picture_step;
extern int testing_car;
extern int test_seat;
extern int test_team;
extern short page_context;
extern char page_text;
extern int page_choice_1;
extern int page_choice_2;
extern int page_choice_3;
extern unsigned char cheats_on;
extern unsigned char text_buffer;
extern short player_team;
extern unsigned char title_buffer;
extern int main_window;
extern int app_instance;
extern int scratch_buffer;
extern int active_control;
extern char DAT_0071b5f8;
extern char DAT_0071b5fc;
extern int _DAT_00589fe4;
int start_page_timer(int callback, int rate);
int load_helmet(int driver);
int show_drop_down_panel(int control, unsigned char menu, unsigned int param_3);
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int show_page(int flags);
int draw_control(int control, unsigned int flags);
int show_car_report_page(int value);
int load_car_setup_page(void);
int next_seat_with_car(int seat);
int FUN_004faa90(void);
int dissolve_weather_picture(void);
int slide_weather_picture(void);
int training_area_chosen();
int test_tyres_chosen();
int show_test_report_page();
int start_test_run(void);
int atoi();
int memcpy();
int rand();
int sprintf();

void testing_page_action(void)
{
    int the_title;
    int text;
    unsigned int the_entered;
    int seat_7;
    int sVar1;

    page_context = 7;
    if ((active_control >= 1) && (active_control <= 4)) {
        page_choice_1 = test_team;
        page_choice_2 = test_seat;
        page_choice_3 = testing_car;
    }
    switch(active_control) {
    case 0:
        break;
    case 4:
        setup_is_for_testing = 1;
        load_car_setup_page();
        break;
    case 5:
        page_choice_2 = test_seat;
        teams[player_team].test_laps = (char)atoi(&page_text + 0x1c2);
        show_car_report_page(4);
        break;
    case 6:
        teams[player_team].test_laps = (char)atoi(&page_text + 0x1c2);
        show_test_report_page();
        break;
    case 7:
        teams[player_team].test_laps = (char)atoi(&page_text + 0x1c2);
        if (teams[player_team].test_count < 0xc) {
            start_test_run();
        }
        else {
            LoadStringA(app_instance, 0x2733, &title_buffer, 0xff);
            the_title = (int)&title_buffer;
            LoadStringA(app_instance, 0x2732, &text_buffer, 0xff);
            text = (int)&text_buffer;
            show_message(main_window, text, the_title, 0);
        }
        break;
    case 8:
        seat_7 = next_seat_with_car(test_seat);
        if ((seat_7 + 0) != test_seat) {
            _DAT_00589fe4 = (int)cars[testing_car].driver;
            test_seat = seat_7;
            testing_car = player_team * 3 + seat_7;
            if (cheats_on != 0) {
                weather_picture_step = 0;
                sVar1 = cars[testing_car].driver;
                memcpy((void *)((int)scratch_buffer + 0x1000), scratch_buffer, 0x1000);
                load_helmet((int)sVar1);
                sVar1 = (rand() * 3) / 0x7fff;
                switch (sVar1) {
                case 1:
                    start_page_timer((void *)slide_weather_picture, 10);
                    break;
                case 2:
                    start_page_timer((void *)dissolve_weather_picture, 10);
                    break;
                default:
                    start_page_timer((void *)FUN_004faa90, 10);
                    break;
                }
            }
            else {
                show_page(0);
            }
        }
        break;
    case 9:
        the_entered = atoi(&page_text + 0x1c2);
        break;
    case 10:
        the_entered = atoi(&page_text + 0x1c2);
        sprintf(&page_text + 0x1c2, &DAT_0071b5f8, the_entered + 1);
        draw_control(9, 0);
        break;
    case 0xb:
        the_entered = atoi(&page_text + 0x1c2);
        if (1 < (int)the_entered) {
            sprintf(&page_text + 0x1c2, &DAT_0071b5fc, the_entered - 1);
            draw_control(9, 0);
        }
        break;
    case 0xc:
        sVar1 = page_controls[active_control].right;
        page_controls[active_control].right = 0x104;
        show_drop_down_panel(active_control, 0x15, (void *)test_tyres_chosen);
        page_controls[active_control].right = sVar1;
        break;
    case 0xd:
        sVar1 = page_controls[active_control].right;
        page_controls[active_control].right = 0x104;
        show_drop_down_panel(active_control, 0x14, (void *)training_area_chosen);
        page_controls[active_control].right = sVar1;
        break;
    }
}
