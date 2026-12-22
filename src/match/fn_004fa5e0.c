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

extern int DAT_00589fdc;
extern int DAT_00589fe0;
extern int DAT_0058a5f8;
extern int DAT_0058a5fc;
extern int DAT_0058a600;
extern short page_context;
extern char page_text;
extern int page_choice_1;
extern int page_choice_2;
extern int page_choice_3;
extern unsigned char DAT_006ba644;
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
int show_drop_down_panel(int control, unsigned char param_2, unsigned int param_3);
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int show_page(int flags);
int draw_control(int control, unsigned int flags);
int show_car_report_page(int value);
int load_car_setup_page(void);
int FUN_004f9db0(int param_1);
int FUN_004faa90(void);
int FUN_004fae40(void);
int FUN_004faf00(void);
int FUN_004faff0();
int FUN_004fb070();
int show_test_report_page();
int FUN_004fbcc0(void);
int atoi();
int memcpy();
int rand();
int sprintf();

void testing_page_action(void)
{
    int the_title;
    int text;
    struct {
        int iVar3;
        int sVar1;
        unsigned int entered;
    } s;

    page_context = 7;
    if ((active_control >= 1) && (active_control <= 4)) {
        page_choice_1 = DAT_0058a600;
        page_choice_2 = DAT_0058a5fc;
        page_choice_3 = DAT_0058a5f8;
    }
    switch(active_control) {
    case 0:
        break;
    case 4:
        DAT_00589fdc = 1;
        load_car_setup_page();
        break;
    case 5:
        page_choice_2 = DAT_0058a5fc;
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
            FUN_004fbcc0();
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
        s.iVar3 = FUN_004f9db0(DAT_0058a5fc);
        if ((s.iVar3 + 0) != DAT_0058a5fc) {
            _DAT_00589fe4 = (int)cars[DAT_0058a5f8].driver;
            DAT_0058a5fc = s.iVar3;
            DAT_0058a5f8 = player_team * 3 + s.iVar3;
            if (DAT_006ba644 != 0) {
                DAT_00589fe0 = 0;
                s.sVar1 = cars[DAT_0058a5f8].driver;
                memcpy((void *)((int)scratch_buffer + 0x1000), scratch_buffer, 0x1000);
                load_helmet((int)s.sVar1);
                s.sVar1 = (rand() * 3) / 0x7fff;
                switch (s.sVar1) {
                case 1:
                    start_page_timer((void *)FUN_004faf00, 10);
                    break;
                case 2:
                    start_page_timer((void *)FUN_004fae40, 10);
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
        s.entered = atoi(&page_text + 0x1c2);
        break;
    case 10:
        s.entered = atoi(&page_text + 0x1c2);
        sprintf(&page_text + 0x1c2, &DAT_0071b5f8, s.entered + 1);
        draw_control(9, 0);
        break;
    case 0xb:
        s.entered = atoi(&page_text + 0x1c2);
        if (1 < (int)s.entered) {
            sprintf(&page_text + 0x1c2, &DAT_0071b5fc, s.entered - 1);
            draw_control(9, 0);
        }
        break;
    case 0xc:
        s.sVar1 = page_controls[active_control].right;
        page_controls[active_control].right = 0x104;
        show_drop_down_panel(active_control, 0x15, (void *)FUN_004fb070);
        page_controls[active_control].right = s.sVar1;
        break;
    case 0xd:
        s.sVar1 = page_controls[active_control].right;
        page_controls[active_control].right = 0x104;
        show_drop_down_panel(active_control, 0x14, (void *)FUN_004faff0);
        page_controls[active_control].right = s.sVar1;
        break;
    }
}
