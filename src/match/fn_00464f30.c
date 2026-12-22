// MATCH: exact
// Oracle function at virtual address 0x00464f30.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int DAT_00680408;
extern unsigned char text_buffer;
extern unsigned int app_instance;
extern unsigned char DAT_00717ae8;
extern unsigned char DAT_00717aec;
int open_panel(char *param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned int param_6);
int add_panel_buttons(unsigned char param_1);
int add_panel_control(unsigned int param_1, char *param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6 , int param_7, int param_8, unsigned int param_9);
int show_panel(unsigned char param_1);
int FUN_004073e0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);
int draw_staff_time_panel(void);
int staff_time_panel_action(void);

void show_staff_time_panel(int param_1)
{
    int pp;
    int mm;
    int jj;
    DAT_00680408 = param_1;
    if (DAT_00680408 == 0) {
        LoadStringA(app_instance, 0x26ca, &text_buffer, 0xff);
        pp = (int)&text_buffer;
        open_panel(pp, 0x140, 0x8c, 0, draw_staff_time_panel, staff_time_panel_action);
    }
    else if (DAT_00680408 == 2) {
        LoadStringA(app_instance, 0x222f, &text_buffer, 0xff);
        mm = (int)&text_buffer;
        open_panel(mm, 0x140, 0x8c, 0, draw_staff_time_panel, staff_time_panel_action);
    }
    else if (DAT_00680408 == 1) {
        LoadStringA(app_instance, 0x2775, &text_buffer, 0xff);
        jj = (int)&text_buffer;
        open_panel(jj, 0x140, 0x8c, 0, draw_staff_time_panel, staff_time_panel_action);
    }
    add_panel_buttons(1);
    FUN_004073e0(0, 0xf, 0x46, 0x6e, 0x14);
    add_panel_control(0, &DAT_00717ae8, 0xaa, 0x46, 0, 0x3d, 0, 0, 8);
    add_panel_control(0, &DAT_00717aec, 0x96, 0x46, 0, 0x2d, 0, 0, 0x10);
    show_panel(0);
}
