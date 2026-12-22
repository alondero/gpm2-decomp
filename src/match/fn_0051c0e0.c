// MATCH: exact
// Oracle function at virtual address 0x0051c0e0.

#define WIN32_LEAN_AND_MEAN
#define strcpy strcpy_hidden
#include <windows.h>
#undef strcpy
#include "result.h"
#include "team.h"

extern unsigned char roll_row;
extern unsigned char DAT_005b0af0;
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
unsigned char * driver_name(int param_1);
int draw_picture(int param_1, int param_2, int param_3, int param_4, int param_5, char *param_6);
int draw_aligned_text(unsigned int param_1, int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned char param_6);
int upper_case(unsigned char *param_1);
int restore_screen(void);
int show_area(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int draw_control(int param_1, unsigned int param_2);
int control_under_mouse(void);
int restore_area(int param_1, int param_2, int param_3, int param_4);
char * last_name(char *param_1);
int strcpy();

void FUN_0051c0e0(void)
{
    struct {
        int cache2;
        int cache1;
        int row;
        int textptr;
        int width;
        int driver;
        int y;
        char text[52];
        int temp;
    } f;

    f.y = roll_y;
    f.row = (unsigned int)roll_row;
    restore_screen();
    if (0x1a < roll_length) {
        roll_length = 0x1a;
    }
    roll_length = (char)(((int)(short)qualifying_count * 1) < (int)(unsigned int)(unsigned char)roll_length ?
        ((int)(short)qualifying_count * 1) : (int)(unsigned int)(unsigned char)roll_length);
    while (f.y < 0x168 && f.row < (int)(unsigned int)roll_length) {
        f.temp = (int)qualifying_times[f.row].driver;
        f.driver = (int)qualifying_times[f.row].team;
        f.textptr = (int)last_name(driver_name(f.temp));
        draw_picture(f.row, 0x32, f.y - 3, 0x21, 0x21, scratch_buffer);
        draw_picture(teams[f.driver].livery, 0x1c2 - f.y, f.y, 0x80, 0x1e, graphics_buffer);
        f.y = f.y + 3;
        if (teams[f.driver].control == 1) {
            draw_aligned_text(f.textptr, 0x82, f.y, 0xe0, 0, 0);
        }
        else {
            draw_aligned_text(f.textptr, 0x82, f.y, 0xdc, 0, 0);
        }
        draw_aligned_text(&team_names + (unsigned int)teams[f.driver].name * 0x14, 0x186, f.y, 0xe0, 0, 0);
        f.y = f.y + 0x20;
        f.row = f.row + 1;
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
    strcpy(f.text, &DAT_005b0af0);
    upper_case(f.text);
    LoadStringA(app_instance, 0x233a, &text_buffer, 0xff);
    f.cache1 = (int)&text_buffer;
    f.width = draw_aligned_text(f.cache1, 0x15, 0x1b, 10, 0, 0);
    draw_aligned_text(f.text, f.width, 0x1b, 10, 0, 0);
    LoadStringA(app_instance, 0x233a, &text_buffer, 0xff);
    f.cache2 = (int)&text_buffer;
    f.width = draw_aligned_text(f.cache2, 0x13, 0x19, 0xdc, 0, 0);
    draw_aligned_text(f.text, f.width, 0x19, 0xe0, 0, 0);
    show_area(0x13, 0x19, 0x24e, 0x1e);
    show_area(0x32, 0x3c, 0x24e, 300);
}
