// MATCH: exact
// Oracle function at virtual address 0x0044eaf0.

typedef int code();

extern unsigned char page_has_icon_bar;
extern int (*page_draw)();
extern int (*page_after_draw)();
extern int page_is_opening;
extern int control_count;
int run_page_timer(unsigned int param_1);
int refresh_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int draw_control(int control, unsigned int flags);
int FUN_00451140(void);

void draw_page(int flags)
{
    int control;

    control = 0;
    (*page_draw)();
    if (page_has_icon_bar != 0) {
        FUN_00451140();
    }
    for (; control < control_count; control = control + 1) {
        draw_control(control, 4);
    }
    run_page_timer(4);
    if (page_after_draw != (code *)0x0) {
        (*page_after_draw)();
    }
    if ((flags & 4) == 0) {
        refresh_area(0, 0, 0x280, 0x1cb);
    }
    page_is_opening = 0;
}
