// MATCH: exact
// Oracle function at virtual address 0x004e9f30.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern short page_context;
extern int page_choice_1;
extern int page_choice_2;
extern int page_choice_3;
extern int control_pictures;
extern char DAT_0071b0b8;
extern char DAT_0071b0bc;
extern char DAT_0071b0c0;
extern char DAT_0071b0c4;
extern char s_general_edy_0071b0a0[];
extern char s_ptspos_edy_0071b0ac[];
unsigned int load_file(LPCSTR param_1, LPVOID param_2, UINT param_3);
int no_key_action(void);
int open_page(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int add_control(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int show_page(unsigned int param_1);
int dim_control(int param_1, int param_2);
int add_icon_bar(void);
int FUN_004e9dd0(void);
int draw_drivers_points_page(void);
int drivers_points_page_action(void);

void show_drivers_points_page(void)
{
    page_choice_3 = FUN_004e9dd0();
    page_choice_1 = 0;
    page_choice_2 = 0;
    load_file(s_general_edy_0071b0a0, control_pictures, 0xce40);
    load_file(s_ptspos_edy_0071b0ac, control_pictures + 0x7bc0, 0x2940);
    open_page(draw_drivers_points_page, drivers_points_page_action, no_key_action);
    add_control(2, &DAT_0071b0b8, 0x23a, 0x199, 2, 0x400d, 0, 1, 0);
    add_control(2, &DAT_0071b0bc, 0x168, 0x199, 2, 0x70, 0, 0xd, 0);
    add_control(2, &DAT_0071b0c0, 500, 0x199, 2, 0x4027, 0, 5, 0);
    add_control(2, &DAT_0071b0c4, 0x1ae, 0x199, 2, 0x4025, 0, 3, 0);
    dim_control(4, 0);
    if (page_context != 10) {
        add_icon_bar();
    }
    show_page(0);
}
