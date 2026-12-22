// MATCH: exact
// Oracle function at virtual address 0x004a4af0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern int page_draw;
extern unsigned char stages_to_play;
extern char text_buffer;
extern char text_colour;
extern int app_instance;
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
int show_area(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int restore_area(int param_1, int param_2, int param_3, int param_4);
int draw_race_announcement_page(void);

void FUN_004a4af0(int param_1)
{
    struct {
        char *slot2;
        char *slot1;
        char *slot0;
    } gg;
    int mm;
    int pp;
    int ww;
    int jj;

    mm = 0xd7;
    pp = mm;
    ww = 0;
    if (page_draw != (void *)draw_race_announcement_page) goto end;
    if (param_1 != 0) {
        restore_area(0x23, pp, 0x82, 100);
        restore_area(0x23, pp, 300, 0x20);
    }
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x3b4e, &text_buffer, 0xff);
    gg.slot0 = &text_buffer;
    draw_text(gg.slot0, 0x23, mm, 0);
    mm = mm + 0x14;
    text_colour = 0xb;
    for (jj = 0; jj < 5; jj = jj + 1) {
        if (((1 << jj) & (unsigned int)stages_to_play) != 0) {
            LoadStringA(app_instance, jj + 0x262, &text_buffer, 0xff);
            gg.slot1 = &text_buffer;
            draw_text(gg.slot1, 0x3c, mm, 0);
            mm = mm + 0x10;
            ww = ww + 1;
        }
    }
    if (ww == 0) {
        LoadStringA(app_instance, 0x3b4f, &text_buffer, 0xff);
        gg.slot2 = &text_buffer;
        draw_text(gg.slot2, 0x3c, mm, 0);
    }
    if (param_1 != 0) {
        show_area(0x23, pp, 0x82, 100);
        show_area(0x23, pp, 300, 0x20);
    }
end:;
}
