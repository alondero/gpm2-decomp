// MATCH: exact
// Oracle function at virtual address 0x004105b0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern int control_pictures;
extern short player_team;
extern int page_button_pictures;
extern char DAT_00715c04;
extern char s_contcanc_edy_00715bf4[];
unsigned int load_file(LPCSTR param_1, LPVOID param_2, UINT param_3);
int no_key_action(void);
int FUN_00410640(void);
int FUN_00410830(void);
int open_page(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int add_control(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int show_page(unsigned int param_1);
int FUN_004b3d40(int param_1);

void FUN_004105b0(void)
{
    control_pictures = page_button_pictures;
    FUN_004b3d40((int)player_team);
    load_file(s_contcanc_edy_00715bf4, control_pictures, 0x14a0);
    open_page(FUN_00410640, FUN_00410830, no_key_action);
    add_control(2, &DAT_00715c04, 0x23a, 0x199, 2, 0x400d, 1, 1, 0);
    show_page(0);
}
