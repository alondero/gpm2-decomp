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
int draw_text(unsigned char *text, int x, int y, int font);
unsigned char * driver_name(int driver);
unsigned int FUN_0042ae80(int team, int role);
int find_driver(unsigned int team, unsigned int seat);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int restore_area(int x, int y, int width, int height);
int strchr();
int strcpy();

void FUN_00414700(unsigned int team, int seat, int redraw)
{
    struct {
        int title;
        int first;
        int iVar1;
        int iVar1c;
        char buf[200];
        int old_colour;
        int driver;
    } s;

    s.first = find_driver(team, seat) - 1;
    s.iVar1 = page_controls[seat + 4].right + 3;
    s.iVar1c = s.iVar1;
    s.old_colour = (int)text_colour;
    s.driver = s.first;
    if (redraw != 0) {
        restore_area(s.iVar1c, 0x192, 100, 0x10);
    }
    text_colour = 0xb;
    s.driver = 0xffffffff;
    s.driver = FUN_0042ae80(team, seat);
    if (s.driver == -1) {
        LoadStringA(app_instance, 0x21ff, &title_buffer, 0xff);
        s.title = (int)&title_buffer;
        draw_text(s.title, s.iVar1c, 0x192, 0);
    }
    else {
        if (strchr((char *)driver_name(s.driver), 0x20) == (char *)0x0) {
            strcpy(s.buf, (char *)driver_name(s.driver));
        }
        else {
            strcpy(s.buf, strchr((char *)driver_name(s.driver), 0x20) + 1);
        }
        draw_text(s.buf, s.iVar1c, 0x192, 0);
    }
    text_colour = (unsigned char)s.old_colour;
    if (redraw != 0) {
        show_area(s.iVar1c, 0x192, 100, 0x10);
    }
}
