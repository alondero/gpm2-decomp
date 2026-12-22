// MATCH: exact
// Oracle function at virtual address 0x004f9f40.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "team.h"

extern char text_buffer;
extern short player_team;
extern unsigned int app_instance;
extern int control_count;
extern char DAT_0071b59c;
extern char DAT_0071b5a0;
extern char DAT_0071b5a4;
extern char DAT_0071b5a8;
extern char DAT_0071b5ac;
extern char DAT_0071b5b0;
extern char DAT_0071b5b4;
extern char DAT_0071b5b8;
extern char DAT_0071b5bc;
extern char DAT_0071b5c0;
extern char DAT_0071b5c4;
extern char DAT_0071b5c8;
int open_page(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int add_control(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int show_page(unsigned int param_1);
int disable_control(int param_1);
int add_text_field(int param_1, int param_2, int param_3, int param_4, int param_5, unsigned int param_6, char *param_7, unsigned int param_8);
int FUN_004fa1c0(void);
int draw_testing_page(void);
int testing_page_action(void);
int sprintf();

void show_testing_page(void)
{
    int iVar1;

    char local_18 [20];

    open_page(draw_testing_page, testing_page_action, FUN_004fa1c0);
    add_control(0, &DAT_0071b59c, 0x23a, 0xd1, 0, 0x69, 0, 7, 0);
    add_control(0, &DAT_0071b5a0, 0x23a, 0x103, 0, 0x65, 0, 9, 0);
    add_control(0, &DAT_0071b5a4, 0x23a, 0x135, 0, 0x61, 0, 0xb, 0);
    add_control(0, &DAT_0071b5a8, 0x23a, 0x167, 0, 99, 0, 0x11, 0);
    disable_control(control_count - 2);
    disable_control(control_count - 3);
    disable_control(control_count - 4);
    add_control(0, &DAT_0071b5ac, 0x23a, 0x199, 0, 0x400d, 0, 1, 0);
    add_control(0, &DAT_0071b5b0, 500, 0x199, 0, 0x72, 0, 5, 0);
    add_control(0, &DAT_0071b5b4, 0x1ae, 0x199, 0, 0x73, 0, 0x13, 0);
    LoadStringA(app_instance, 0x1c93, &text_buffer, 0xff);
    iVar1 = (int)&text_buffer;
    add_control(0, iVar1, 0x113, 0x90, 2, 100, 1, 0, 0);
    sprintf(local_18, &DAT_0071b5b8, (unsigned int)teams[player_team].test_laps);
    add_text_field(0x83, 100, 0xab, 0x78, 0, 3, local_18, 0);
    add_control(0, &DAT_0071b5bc, 0xc0, 100, 2, 0, 0, 0, 8);
    add_control(0, &DAT_0071b5c0, 0xac, 100, 2, 0, 0, 0, 0x10);
    add_control(0, &DAT_0071b5c4, 0x82, 0x80, 2, 0, 0, 0, 0x20);
    add_control(0, &DAT_0071b5c8, 0x82, 0x96, 2, 0, 0, 0, 0x20);
    show_page(0);
}
