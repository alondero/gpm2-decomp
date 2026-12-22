// MATCH: exact
// Oracle function at virtual address 0x004e9040.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern short DAT_00645d02;
extern int page_choice_2;
extern int page_choice_3;
extern int control_pictures;
extern char DAT_0071b060;
extern char DAT_0071b064;
extern char DAT_0071b068;
extern char s_continue_edy_0071b050[];
extern char s_general_edy_0071b044[];
unsigned int load_file(LPCSTR param_1, LPVOID param_2, UINT param_3);
int no_key_action(void);
int open_page(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int add_control(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int show_page(unsigned int param_1);
int FUN_0044fe20(int param_1, int param_2);
int add_icon_bar(void);
int FUN_004e8e20(void);
int FUN_004e9160(void);
int FUN_004e9dd0(void);

void FUN_004e9040(void)
{
    load_file(s_general_edy_0071b044, control_pictures, 0x3de0);
    if (DAT_00645d02 == 10) {
        load_file(s_continue_edy_0071b050, control_pictures, 0x14a0);
    }
    page_choice_3 = FUN_004e9dd0();
    page_choice_2 = 0;
    open_page(FUN_004e9160, FUN_004e8e20, no_key_action);
    add_control(2, &DAT_0071b060, 0x23a, 0x199, 2, 0x400d, 1, 1, 0);
    add_control(2, &DAT_0071b064, 500, 0x199, 2, 0x4027, 0, 5, 0);
    add_control(2, &DAT_0071b068, 0x1ae, 0x199, 2, 0x4025, 0, 3, 0);
    FUN_0044fe20(3, 0);
    if (DAT_00645d02 != 10) {
        add_icon_bar();
    }
    show_page(0);
}
