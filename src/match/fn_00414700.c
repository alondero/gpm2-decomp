// MATCH: exact
// Oracle function at virtual address 0x00414700.

#define WIN32_LEAN_AND_MEAN
#define strchr strchr_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef strchr
#undef strcpy
#include "control.h"

extern char text_colour;
extern char title_buffer;
extern int app_instance;
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
unsigned char * driver_name(int param_1);
unsigned int FUN_0042ae80(int param_1, int param_2);
int find_driver(unsigned int param_1, unsigned int param_2);
int show_area(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int restore_area(int param_1, int param_2, int param_3, int param_4);
int strchr();
int strcpy();

void FUN_00414700(unsigned int param_1, int param_2, int param_3)
{
    struct {
        int ff;
        int first;
        int iVar1;
        int iVar1c;
        char buf[200];
        int local_c;
        int local_8;
    } s;

    s.first = find_driver(param_1, param_2) - 1;
    s.iVar1 = page_controls[param_2 + 4].right + 3;
    s.iVar1c = s.iVar1;
    s.local_c = (int)text_colour;
    s.local_8 = s.first;
    if (param_3 != 0) {
        restore_area(s.iVar1c, 0x192, 100, 0x10);
    }
    text_colour = 0xb;
    s.local_8 = 0xffffffff;
    s.local_8 = FUN_0042ae80(param_1, param_2);
    if (s.local_8 == -1) {
        LoadStringA(app_instance, 0x21ff, &title_buffer, 0xff);
        s.ff = (int)&title_buffer;
        draw_text(s.ff, s.iVar1c, 0x192, 0);
    }
    else {
        if (strchr((char *)driver_name(s.local_8), 0x20) == (char *)0x0) {
            strcpy(s.buf, (char *)driver_name(s.local_8));
        }
        else {
            strcpy(s.buf, strchr((char *)driver_name(s.local_8), 0x20) + 1);
        }
        draw_text(s.buf, s.iVar1c, 0x192, 0);
    }
    text_colour = (unsigned char)s.local_c;
    if (param_3 != 0) {
        show_area(s.iVar1c, 0x192, 100, 0x10);
    }
}
