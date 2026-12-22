// MATCH: exact
// Oracle function at virtual address 0x0040d500.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern char text_buffer;
extern char text_colour;
extern unsigned int app_instance;
extern char DAT_00715920;
extern char DAT_00715928;
extern char DAT_00715930;
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_00411d00(void);
int sprintf();

void FUN_0040d500(void)
{
    int iVar1;
    int ff;
    int ss;

    char local_d0 [200];
    int local_8;

    local_8 = (int)text_colour;
    FUN_00411d00();
    text_colour = 10;
    LoadStringA(app_instance, 0x2522, &text_buffer, 0xff);
    iVar1 = (int)&text_buffer;
    sprintf(local_d0, &DAT_00715920, iVar1);
    draw_text(local_d0, 10, 4, 7);
    LoadStringA(app_instance, 0x2523, &text_buffer, 0xff);
    ff = (int)&text_buffer;
    sprintf(local_d0, &DAT_00715928, ff);
    draw_text(local_d0, 0x32, 4, 7);
    LoadStringA(app_instance, 0x2524, &text_buffer, 0xff);
    ss = (int)&text_buffer;
    sprintf(local_d0, &DAT_00715930, ss);
    draw_text(local_d0, 0x73, 4, 7);
    text_colour = (unsigned char)local_8;
}
