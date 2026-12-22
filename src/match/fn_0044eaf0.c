// MATCH: exact
// Oracle function at virtual address 0x0044eaf0.

typedef int code();

extern unsigned char DAT_00690a04;
extern int (*page_draw)();
extern int (*page_after_draw)();
extern int DAT_00717608;
extern int control_count;
int FUN_004079d0(unsigned int param_1);
int refresh_area(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int draw_control(int param_1, unsigned int param_2);
int FUN_00451140(void);

void draw_page(int param_1)
{
    int local_8;

    local_8 = 0;
    (*page_draw)();
    if (DAT_00690a04 != 0) {
        FUN_00451140();
    }
    for (; local_8 < control_count; local_8 = local_8 + 1) {
        draw_control(local_8, 4);
    }
    FUN_004079d0(4);
    if (page_after_draw != (code *)0x0) {
        (*page_after_draw)();
    }
    if ((param_1 & 4) == 0) {
        refresh_area(0, 0, 0x280, 0x1cb);
    }
    DAT_00717608 = 0;
}
