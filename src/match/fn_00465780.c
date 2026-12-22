// MATCH: exact
// Oracle function at virtual address 0x00465780.

#define WIN32_LEAN_AND_MEAN
#define memcpy memcpy_hidden
#include <windows.h>
#undef memcpy

extern short page_context;
extern int common_button_pictures;
extern char text_buffer;
extern int control_pictures;
extern int page_button_pictures;
extern int app_instance;
extern char DAT_00717b10;
extern char DAT_00717b14;
extern char DAT_00717b18;
extern char DAT_00717b1c;
extern char DAT_00717b20;
extern char DAT_00717b24;
extern char DAT_00717b28;
extern char DAT_00717b2c;
extern char s_testbutt_edy_00717b00[];
unsigned int load_file(LPCSTR param_1, LPVOID param_2, UINT param_3);
int no_key_action(void);
int open_page(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int add_control(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int show_page(unsigned int param_1);
int FUN_00465a70(void);
int draw_mechanics_report_page(void);
int car_report_page_action(void);
int draw_drivers_report_page(void);
int memcpy();

void show_car_report_page(int param_1)
{
    int iVar1;

    if (page_context == 7) {
        control_pictures = page_button_pictures;
    }
    else {
        control_pictures = common_button_pictures;
    }
    if (param_1 == 4) {
        if (page_context == 7) {
            open_page(draw_drivers_report_page, car_report_page_action, FUN_00465a70);
        }
        else {
            open_page(draw_drivers_report_page, car_report_page_action, no_key_action);
        }
    }
    else if (page_context == 7) {
        open_page(draw_mechanics_report_page, car_report_page_action, FUN_00465a70);
    }
    else {
        open_page(draw_mechanics_report_page, car_report_page_action, no_key_action);
    }
    if (page_context == 7) {
        control_pictures = page_button_pictures;
        load_file(s_testbutt_edy_00717b00, control_pictures, 0xce40);
        add_control(param_1, &DAT_00717b10, 0x23a, 0x199, 2, 0x400d, 0, 1, 0);
        add_control(param_1, &DAT_00717b14, 500, 0x199, 2, 0x73, 0, 0x13, 0);
        add_control(param_1, &DAT_00717b18, 0x1ae, 0x199, 2, (param_1 == 4 ? 2 : 0) + 0x4025, 0, 3, 0);
        add_control(param_1, &DAT_00717b1c, 0x168, 0x199, 2, 0x75, 0, 0x11, 0);
        add_control(param_1, &DAT_00717b20, 0x122, 0x199, 2, 0x61, 0, 0xb, 0);
        add_control(param_1, &DAT_00717b24, 0xdc, 0x199, 2, 0x65, 0, 9, 0);
        add_control(param_1, &DAT_00717b28, 0x96, 0x199, 2, 0x69, 0, 7, 0);
        if (param_1 == 4) {
            memcpy((void *)(control_pictures + 0x14a0), (void *)(common_button_pictures + 0x9060), 0x14a0);
        }
        else {
            memcpy((void *)(control_pictures + 0x14a0), (void *)(common_button_pictures + 0x7bc0), 0x14a0);
        }
        LoadStringA(app_instance, 0x1c93, &text_buffer, 0xff);
        iVar1 = (int)&text_buffer;
        add_control(0, iVar1, 0x1d2, 0x43, 2, 100, 1, 0, 0);
    }
    else {
        add_control(param_1, &DAT_00717b2c, 0x23a, 0x199, 2, 0x400d, 0, 0xb, 0);
    }
    show_page(0);
}
