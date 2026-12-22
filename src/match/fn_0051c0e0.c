// MATCH: exact
// Oracle function at virtual address 0x0051c0e0.

#define WIN32_LEAN_AND_MEAN
#define strcpy strcpy_hidden
#include <windows.h>
#undef strcpy
#include "result.h"
#include "team.h"

extern unsigned char roll_row;
extern unsigned char last_grand_prix;
extern int roll_y;
extern unsigned char roll_length;
extern unsigned char team_names;
extern unsigned short DAT_006b1ca2;
extern unsigned char DAT_006b1ca4;
extern unsigned short qualifying_count;
extern unsigned char text_buffer;
extern unsigned int graphics_buffer;
extern unsigned int app_instance;
extern unsigned int scratch_buffer;
extern unsigned int active_control;
unsigned char * driver_name(int driver);
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int draw_aligned_text(unsigned int text, int x, unsigned int y, unsigned char colour, unsigned int width, unsigned char flags);
int upper_case(unsigned char *text);
int restore_screen(void);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int draw_control(int control, unsigned int flags);
int control_under_mouse(void);
int restore_area(int x, int y, int width, int height);
char * last_name(char *name);
int strcpy();

void scroll_qualifying_times(void)
{
    char this_text[52];
    int this_row;
    int this_textptr;
    int this_temp;
    int g;
    int width_a;
    int text_2;
    int the_text;
    int the_driver;

    g = roll_y;
    this_row = (unsigned int)roll_row;
    restore_screen();
    if (0x1a < roll_length) {
        roll_length = 0x1a;
    }
    roll_length = (char)(((int)(short)qualifying_count * 1) < (int)(unsigned int)(unsigned char)roll_length ?
        ((int)(short)qualifying_count * 1) : (int)(unsigned int)(unsigned char)roll_length);
    while (g < 0x168 && this_row < (int)(unsigned int)roll_length) {
        this_temp = (int)qualifying_times[this_row].driver;
        the_driver = (int)qualifying_times[this_row].team;
        this_textptr = (int)last_name(driver_name(this_temp));
        draw_picture(this_row, 0x32, g - 3, 0x21, 0x21, scratch_buffer);
        draw_picture(teams[the_driver].livery, 0x1c2 - g, g, 0x80, 0x1e, graphics_buffer);
        g = g + 3;
        if (teams[the_driver].control == 1) {
            draw_aligned_text(this_textptr, 0x82, g, 0xe0, 0, 0);
        }
        else {
            draw_aligned_text(this_textptr, 0x82, g, 0xdc, 0, 0);
        }
        draw_aligned_text(&team_names + (unsigned int)teams[the_driver].name * 0x14, 0x186, g, 0xe0, 0, 0);
        g = g + 0x20;
        this_row = this_row + 1;
    }
    roll_y = roll_y - 4;
    if (roll_y < 0x28) {
        roll_y = roll_y + 0x23;
        ++roll_row;
        if (roll_length == roll_row) {
            roll_y = 0x168;
            roll_row = 0;
        }
    }
    restore_area(0x32, 0x23, 0x244, 0x23);
    restore_area(0x32, 0x168, 0x244, 0x1a);
    if ((control_under_mouse() == 1) && (active_control == 1)) {
        draw_control(1, 0x40);
    }
    else {
        draw_control(1, 0);
    }
    strcpy(this_text, &last_grand_prix);
    upper_case(this_text);
    LoadStringA(app_instance, 0x233a, &text_buffer, 0xff);
    the_text = (int)&text_buffer;
    width_a = draw_aligned_text(the_text, 0x15, 0x1b, 10, 0, 0);
    draw_aligned_text(this_text, width_a, 0x1b, 10, 0, 0);
    LoadStringA(app_instance, 0x233a, &text_buffer, 0xff);
    text_2 = (int)&text_buffer;
    width_a = draw_aligned_text(text_2, 0x13, 0x19, 0xdc, 0, 0);
    draw_aligned_text(this_text, width_a, 0x19, 0xe0, 0, 0);
    show_area(0x13, 0x19, 0x24e, 0x1e);
    show_area(0x32, 0x3c, 0x24e, 300);
}
