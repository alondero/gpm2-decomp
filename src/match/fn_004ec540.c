// MATCH: exact
// Oracle function at virtual address 0x004ec540.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern unsigned char roll_row;
extern int roll_y;
extern unsigned char drivers_by_points;
extern int page_choice_1;
extern unsigned char DAT_0069eb33;
extern unsigned char DAT_0069eb3b;
extern unsigned char text_buffer;
extern int graphics_buffer;
extern int app_instance;
extern short current_year;
extern int active_control;
extern unsigned char DAT_0071b180;
extern unsigned char DAT_0071b184;
extern unsigned char DAT_0071b188;
unsigned char * driver_name_from_byte(int driver);
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int draw_aligned_text();
int restore_screen(void);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int draw_control(int control, unsigned int flags);
int control_under_mouse(void);
int restore_area(int x, int y, int width, int height);
int sprintf();

void scroll_drivers_roll(void)
{
    int the_text;
    int text;
    int gg;
    int ww;
    int y_3;
    char this_text[52];
    int pp;

    y_3 = roll_y;
    gg = (int)(unsigned char)roll_row;
    pp = 0;
    restore_screen();
    while (y_3 < 0x168 && (page_choice_1 + 0) > gg) {
        sprintf(this_text, &DAT_0071b180, *(unsigned char *)(*(int *)(&drivers_by_points + gg * 4) + 0x38) + 1);
        draw_aligned_text(this_text, 0x34, y_3 + 5, 10, 0, 0);
        draw_aligned_text(this_text, 0x32, y_3 + 3, 0xdc, 0, 0);
        if ((*(unsigned char *)(*(int *)(&drivers_by_points + gg * 4) + 1) < 0xd) &&
            ((&DAT_0069eb3b)[(unsigned int)*(unsigned char *)(*(int *)(&drivers_by_points + gg * 4) + 1) * 0xe78] !=
            2)) {
            draw_picture((&DAT_0069eb33)
                [(unsigned int)*(unsigned char *)(*(int *)(&drivers_by_points + gg * 4) + 1) * 0xe78], 100,
                y_3, 0x80, 0x1e, graphics_buffer);
        }
        y_3 = y_3 + 3;
        draw_aligned_text(driver_name_from_byte((int)**(signed char **)(&drivers_by_points + gg * 4)), 0xf2, y_3 + 2, 10, 0, 0);
        if ((&DAT_0069eb3b)[(unsigned int)*(unsigned char *)(*(int *)(&drivers_by_points + gg * 4) + 1) * 0xe78] ==
            1) {
            draw_aligned_text(driver_name_from_byte((int)**(signed char **)(&drivers_by_points + gg * 4)), 0xf0, y_3, 0xe0, 0, 0);
        }
        else {
            draw_aligned_text(driver_name_from_byte((int)**(signed char **)(&drivers_by_points + gg * 4)), 0xf0, y_3, 0xdc, 0, 0);
        }
        sprintf(this_text, &DAT_0071b184, (unsigned int)*(unsigned short *)(*(int *)(&drivers_by_points + gg * 4) + 0x3a));
        draw_aligned_text(this_text, 0x21e, y_3 + 2, 10, 0, 0);
        draw_aligned_text(this_text, 0x21c, y_3, 0xdc, 0, 0);
        y_3 = y_3 + 0x20;
        gg = gg + 1;
    }
LAB_004ec7bd:
    roll_y = roll_y - 4;
    if (roll_y < 0x28) {
        roll_y = roll_y + 0x23;
        roll_row++;
        if ((int)(unsigned char)roll_row == page_choice_1) {
            roll_y = 0x168;
            roll_row = 0;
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
    LoadStringA(app_instance, 0x22fc, &text_buffer, 0xff);
    text = (int)&text_buffer;
    draw_aligned_text(text, 0x16, 0x1b, 10, 0, 0);
    LoadStringA(app_instance, 0x22fc, &text_buffer, 0xff);
    the_text = (int)&text_buffer;
    ww = draw_aligned_text(the_text, 0x13, 0x18, 0xdc, 0, 0);
    sprintf(this_text, &DAT_0071b188, (int)current_year);
    draw_aligned_text(this_text, ww + 9, 0x1b, 10, 0, 0);
    draw_aligned_text(this_text, ww + 6, 0x18, 0xe0, 0, 0);
    show_area(0x13, 0x14, 0x24e, 0x1e);
    show_area(0x32, 0x3c, 0x24e, 300);
}
