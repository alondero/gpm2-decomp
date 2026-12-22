// MATCH: exact
// Oracle function at virtual address 0x0044eaf0.

typedef int code();

extern unsigned char DAT_00690a04;
extern int (*page_draw)();
extern int (*page_after_draw)();
extern int DAT_00717608;
extern int control_count;
int FUN_004079d0(unsigned int param_1);
int refresh_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int draw_control(int control, unsigned int flags);
int FUN_00451140(void);

void draw_page(int flags)
{
    int control;

    control = 0;
    (*page_draw)();
    if (DAT_00690a04 != 0) {
        FUN_00451140();
    }
    for (; control < control_count; control = control + 1) {
        draw_control(control, 4);
    }
    FUN_004079d0(4);
    if (page_after_draw != (code *)0x0) {
        (*page_after_draw)();
    }
    if ((flags & 4) == 0) {
        refresh_area(0, 0, 0x280, 0x1cb);
    }
    DAT_00717608 = 0;
}
