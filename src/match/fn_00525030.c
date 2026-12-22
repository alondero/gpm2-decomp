// MATCH: exact
// Oracle function at virtual address 0x00525030.

#include "course.h"

extern int DAT_0054dfac;
extern int DAT_0054dfc8;
extern char page_text[];
extern int window_handle;
void push_window();
int sprintf();
void show_page();
void store_window();
void pop_window();

void FUN_00525030()
{
    push_window(1);
    sprintf((char *)((int)&page_text[0] + 0x32), "%d", course.points[DAT_0054dfac].speed);
    sprintf((char *)((int)&page_text[0] + 0x64), "%d", course.points[DAT_0054dfc8].speed);
    show_page(0);
    store_window(1, window_handle);
    pop_window();
}
