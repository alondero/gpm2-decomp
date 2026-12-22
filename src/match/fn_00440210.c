// MATCH: exact
// Oracle function at virtual address 0x00440210.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "staff.h"

extern int DAT_0069c998;
extern unsigned char mechanic_names;
extern unsigned char DAT_0069def0;
extern unsigned char DAT_0069defd;
extern unsigned char engine_names;
extern unsigned char engineer_names;
extern unsigned char designer_names;
extern unsigned char commercial_manager_names;
extern unsigned char DAT_006b60d0;
extern int panel_y;
extern unsigned char text_buffer;
extern int panel_x;
extern int app_instance;
extern int panel_width;
extern unsigned int panel_flags;
extern unsigned char DAT_0071714c;
extern unsigned char DAT_00717150;
extern unsigned char DAT_00717154;
extern unsigned char DAT_00717158;
extern char s_custom_pcx_00717140[];
int FUN_00405b30(char *param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned int param_6);
int FUN_00405f00(unsigned int param_1, char *param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6 , int param_7, int param_8, unsigned int param_9);
int FUN_004066f0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);
int FUN_00406770(unsigned char param_1);
int FUN_00411d80(char *param_1, unsigned int param_2);
int FUN_00440620(void);
int FUN_00440b00(void);
int FUN_00449fb0(unsigned char param_1);
int FUN_0046f4f0(int param_1, int param_2, int param_3, int param_4, int param_5, unsigned int param_6, char *param_7, unsigned int param_8);
char * trim_name(char *param_1, char *param_2);

void FUN_00440210(int param_1)
{
    struct frame {
        int title;
        int row;
        int step;
        char text[32];
        int x;
        int height;
        int count;
        int selected;
        char *first;
        char *second;
    } f;

    f.step = 0x14;
    DAT_0069c998 = param_1;
    FUN_00411d80(s_custom_pcx_00717140, 0x14);
    if (DAT_0069c998 != 5) {
        f.x = 0x19e;
        f.selected = 0;
        f.count = 0xd;
    }
    else {
        f.x = 0;
        f.selected = 1;
        f.count = 0x10;
    }
    LoadStringA(app_instance, DAT_0069c998 + 0x11e3, &text_buffer, 0xff);
    f.title = (int)&text_buffer;
    FUN_00405b30(f.title, 0x260, f.x, f.selected, (void *)FUN_00440620, (void *)FUN_00440b00);
    if (DAT_0069c998 != 5) {
        panel_width = panel_width - 0xa4;
    }
    else {
        panel_width = panel_width - 0x40;
    }
    panel_flags = panel_flags | 0x20;
    panel_x = 0xf;
    panel_y = 0x22;
    FUN_00449fb0(2);
    if (DAT_0069c998 != 5) {
        FUN_004066f0(0, panel_x + 0xc5, 0x50, panel_x + 300, f.count * f.step + 0x4a);
    }
    for (f.row = 0; f.row < (f.count + 0); f.row = f.row + 1) {
        f.height = 0xf;
        switch(DAT_0069c998) {
        case 1:
            f.first = &designer_names + (char)designers[f.row].id * 0x14;
            break;
        case 2:
            f.first = &engineer_names + (char)engineers[f.row].id * 0x14;
            break;
        case 3:
            f.first = &mechanic_names + (char)mechanics[f.row].id * 0x14;
            break;
        case 4:
            f.first = &commercial_manager_names + (char)commercial_managers[f.row].id * 0x14;
            break;
        case 5:
            f.first = &engine_names + (char)(&DAT_0069def0)[f.row * 0x20] * 0x14;
            f.second = &DAT_006b60d0 + (char)(&DAT_0069defd)[f.row * 0x20] * 0x14;
            f.height = 0xc;
        default:
            break;
        }
        trim_name(f.first, f.text);
        FUN_0046f4f0(0x14, (f.step | 0) * f.row + 0x2c, 0xa5, (f.step | 0) * f.row + 0x3e, 0, f.height, f.text, 8);
        if (DAT_0069c998 == 5) {
            trim_name(f.second, f.text);
            FUN_0046f4f0(200, (f.step | 0) * f.row + 0x2c, 0x17c, (f.step | 0) * f.row + 0x3e, 0, f.height, f.text, 8);
        }
    }
LOOP0_DONE:
    if (DAT_0069c998 == 5) {
        for (f.row = 0; f.row < (f.count + 0); f.row = f.row + 1) {
            FUN_00405f00(1, &DAT_0071714c, 0x19a, (f.step | 0) * f.row + 0x2b, 2, 0x2d, 0xe, 0, 0x10);
            FUN_00405f00(2, &DAT_00717150, 0x1fe, (f.step | 0) * f.row + 0x2b, 2, 0x3d, 0xe, 0, 8);
        }
    LOOP1_DONE:
        ;
    }
    else {
        for (f.row = 0; f.row < (f.count + 0); f.row = f.row + 1) {
            FUN_00405f00(1, &DAT_00717154, 0x136, (f.step | 0) * f.row + 0x2b, 2, 0x2d, 0xe, 0, 0x10);
            FUN_00405f00(2, &DAT_00717158, 0x19a, (f.step | 0) * f.row + 0x2b, 2, 0x3d, 0xe, 0, 8);
        }
    }
LOOP2_DONE:
    FUN_00406770(0);
}
