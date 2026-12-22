// MATCH: exact
// Oracle function at virtual address 0x004f7540.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char session_type;
extern unsigned char text_buffer;
extern unsigned char text_colour;
extern int app_instance;
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
int text_width(int param_1, unsigned int param_2);
int restore_area(int param_1, int param_2, int param_3, int param_4);
int FUN_0049d8e0(void);
int FUN_0049daa0(void);
int FUN_0049de50(void);
int FUN_004a1450(void);

void FUN_004f7540(void)
{
    int iVar1;
    int ff;
    int ss;

    restore_area(0, 0, 0x13a, 0xe2);
    FUN_004a1450();
    if (((session_type == 1) || (session_type == 3)) || (session_type == 4)) {
        LoadStringA(app_instance, session_type + 0x261, &text_buffer, 0xff);
        ff = (int)&text_buffer;
        iVar1 = text_width(ff, 10);
        text_colour = 10;
        LoadStringA(app_instance, session_type + 0x261, &text_buffer, 0xff);
        ss = (int)&text_buffer;
        draw_text(ss, 0x9d - iVar1 / 2, 0x5a, 10);
    }
    else {
        FUN_0049d8e0();
        if ((&session_type)[0] == 2) {
            FUN_0049daa0();
        }
        else {
            FUN_0049de50();
        }
    }
}
