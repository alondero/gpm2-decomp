// MATCH: exact
// Oracle function at virtual address 0x00462980.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int control_pictures;
extern unsigned int page_button_pictures;
extern unsigned char DAT_00717ac0;
extern unsigned char DAT_00717ac4;
extern unsigned char DAT_00717ac8;
extern char s_des_ad_edy_00717ab4[];
extern char s_general_edy_00717aa8[];
unsigned int load_file(LPCSTR param_1, LPVOID param_2, UINT param_3);
int ignore_key(void);
int open_page(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int add_control(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int FUN_0044e980(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);
int show_page(unsigned int param_1);
int add_icon_bar(void);
int draw_car_design_page(void);
int car_design_page_action(void);
int show_advice_panel(int param_1);

void show_car_design_page(void)
{
    control_pictures = page_button_pictures;
    load_file(s_general_edy_00717aa8, control_pictures, 0x14a0);
    load_file(s_des_ad_edy_00717ab4, control_pictures + 0x14a0, 0x14a0);
    open_page(draw_car_design_page, car_design_page_action, ignore_key);
    add_control(0, &DAT_00717ac0, 0x23a, 0x199, 5, 0x400d, 0, 1, 0);
    add_control(0, &DAT_00717ac4, 0x9b, 0x7a, 0, 0x3d, 0, 0, 8);
    add_control(0, &DAT_00717ac8, 0x87, 0x7a, 0, 0x2d, 0, 0, 0x10);
    FUN_0044e980(0, 0xf, 0x7c, 0x6e, 0x10);
    add_icon_bar();
    show_page(0);
    show_advice_panel(0x28);
}
