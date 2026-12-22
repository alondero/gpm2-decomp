// MATCH: exact
// Oracle function at virtual address 0x004ecb70.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern int unused_0;
extern unsigned char DAT_005b0ab0;
extern unsigned char DAT_005b0ae0;
extern int DAT_005b0b04;
extern int DAT_005b0bd0[];
extern unsigned int page_choice_1;
extern unsigned char team_names;
extern unsigned char season_number;
extern unsigned char text_buffer;
extern unsigned int graphics_buffer;
extern unsigned int app_instance;
extern short current_year;
extern unsigned int active_control;
extern unsigned char DAT_0071b1a0;
extern unsigned char DAT_0071b1a4;
extern unsigned char DAT_0071b1a8;
int draw_picture(int param_1, int param_2, int param_3, int param_4, int param_5, char *param_6);
int draw_aligned_text(unsigned int param_1, int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned char param_6);
int FUN_004111c0(int param_1, int param_2);
int restore_screen(void);
int show_area(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int draw_control(int param_1, unsigned int param_2);
int control_under_mouse(void);
int restore_area(int param_1, int param_2, int param_3, int param_4);
int sprintf();

void FUN_004ecb70(void)
{
    struct frame {
        int textptr2;
        int textptr1;
        int index;
        int xwidth;
        int ypos;
        char text [52];
        int unused;
    } f;

    f.ypos = DAT_005b0b04;
    f.index = (unsigned int)DAT_005b0ae0;
    f.unused = 0;
    restore_screen();
    while ((f.ypos < 0x168) && ((int)f.index < ((int)page_choice_1 + 0))) {
        if ((unsigned int)*(unsigned char *)(DAT_005b0bd0[f.index] + 0xb) == 2) {
            f.text[0] = 0;
        }
        else {
            sprintf(f.text, &DAT_0071b1a0,
                *(short *)(DAT_005b0bd0[f.index] + 0x8b2 + (unsigned int)season_number * 0x1c) + 1);
        }
        draw_aligned_text(f.text, 0x34, f.ypos + 5, 10, 0, 0);
        draw_aligned_text(f.text, 0x32, f.ypos + 3, 0xdc, 0, 0);
        draw_picture((unsigned int)*(unsigned char *)(DAT_005b0bd0[f.index] + 3), 0x64, f.ypos, 0x80, 0x1e,
            graphics_buffer);
        f.ypos = f.ypos + 3;
        draw_aligned_text(&team_names + (unsigned int)*(unsigned char *)DAT_005b0bd0[f.index] * 0x14, 0xf2,
            f.ypos + 2, 10, 0, 0);
        if ((unsigned int)*(unsigned char *)(DAT_005b0bd0[f.index] + 0xb) == 1) {
            draw_aligned_text(&team_names + (unsigned int)*(unsigned char *)DAT_005b0bd0[f.index] * 0x14, 0xf0, f.ypos,
                0xe0, 0, 0);
        }
        else {
            draw_aligned_text(&team_names + (unsigned int)*(unsigned char *)DAT_005b0bd0[f.index] * 0x14, 0xf0, f.ypos,
                0xdc, 0, 0);
        }
        if ((unsigned int)*(unsigned char *)(DAT_005b0bd0[f.index] + 0xb) == 2) {
            f.text[0] = 0;
        }
        else {
            sprintf(f.text, &DAT_0071b1a4,
                FUN_004111c0((unsigned int)(&DAT_005b0ab0)[f.index], (unsigned int)season_number));
        }
        draw_aligned_text(f.text, 0x21e, f.ypos + 2, 10, 0, 0);
        draw_aligned_text(f.text, 0x21c, f.ypos, 0xdc, 0, 0);
        f.ypos = f.ypos + 0x20;
        f.index = f.index + 1;
    }
LAB_004ecdd8:
    DAT_005b0b04 = DAT_005b0b04 - 4;
    if (DAT_005b0b04 < 0x28) {
        DAT_005b0b04 = DAT_005b0b04 + 0x23;
        DAT_005b0ae0++;
        if ((unsigned int)DAT_005b0ae0 == page_choice_1) {
            DAT_005b0b04 = 0x168;
            DAT_005b0ae0 = 0;
        }
    }
    restore_area(0x32, 0x28, 0x244, 0x1e);
    restore_area(0x32, 0x168, 0x244, 0x1a);
    if ((control_under_mouse() == 1) && (active_control == 1)) {
        draw_control(1, 0x40);
    }
    else {
        draw_control(1, 0);
    }
    f.xwidth = 0x16;
    LoadStringA(app_instance, 0x22fd, &text_buffer, 0xff);
    f.textptr1 = (int)&text_buffer;
    draw_aligned_text(f.textptr1, f.xwidth, 0x1b, 10, 0, 0);
    LoadStringA(app_instance, 0x22fd, &text_buffer, 0xff);
    f.textptr2 = (int)&text_buffer;
    f.xwidth = draw_aligned_text(f.textptr2, f.xwidth - 3, 0x18, 0xdc, 0, 0);
    sprintf(f.text, &DAT_0071b1a8, (int)current_year);
    draw_aligned_text(f.text, f.xwidth + 9, 0x1b, 10, 0, 0);
    draw_aligned_text(f.text, f.xwidth + 6, 0x18, 0xe0, 0, 0);
    show_area(0x13, 0x14, 0x24e, 0x1e);
    show_area(0x32, 0x3c, 0x24e, 300);
}
