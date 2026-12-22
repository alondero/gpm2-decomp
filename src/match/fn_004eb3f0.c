// MATCH: exact
// Oracle function at virtual address 0x004eb3f0.

#define WIN32_LEAN_AND_MEAN
#define strcpy strcpy_hidden
#include <windows.h>
#undef strcpy
#include "result.h"
#include "team.h"

extern unsigned char roll_row;
extern unsigned char DAT_005b0af0;
extern int roll_y;
extern unsigned char team_names;
extern unsigned char text_buffer;
extern int graphics_buffer;
extern int app_instance;
extern int scratch_buffer;
extern int active_control;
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

void FUN_004eb3f0(void)
{
    struct {
        int text;
        int text_2;
        int picture;
        unsigned int name;
        int width;
        int team;
        int y;
        char text_3[52];
        int driver;
    } s;

    s.y = roll_y;
    s.picture = (unsigned int)roll_row;
    restore_screen();
    strcpy(s.text_3, &DAT_005b0af0);
    upper_case(s.text_3);
    for (; s.y < 0x168 && s.picture < 0x1a;) {
        s.driver = (int)race_results[s.picture].driver;
        s.team = (int)race_results[s.picture].team;
        if (race_results[s.picture].team != -1) {
            s.name = last_name(driver_name(s.driver));
            draw_picture(s.picture, 0x32, s.y - 3, 0x21, 0x21, scratch_buffer);
            draw_picture(teams[s.team].livery, 0x1c2 - s.y, s.y, 0x80, 0x1e, graphics_buffer);
            if (teams[s.team].control == 1) {
                draw_aligned_text(s.name, 0x82, s.y, 0xe0, 0, 0);
            }
            else {
                draw_aligned_text(s.name, 0x82, s.y, 0xdc, 0, 0);
            }
            draw_aligned_text(&team_names + (unsigned int)teams[s.team].name * 0x14, 0x186, s.y,
                0xe0, 0, 0);
        }
        s.y = s.y + 0x23;
        s.picture = s.picture + 1;
    }
    roll_y = roll_y - 4;
    if (roll_y < 0x28) {
        roll_y = roll_y + 0x23;
        roll_row++;

        if (roll_row == 0x1a) {
            roll_y = 0x168;
            roll_row = 0;
        }
    }
    restore_area(0x32, 0x1e, 0x244, 0x28);
    restore_area(0x32, 0x168, 0x244, 0x1a);
    if ((control_under_mouse() == 1) && (active_control == 1)) {
        draw_control(1, 0x40);
    }
    else {
        draw_control(1, 0);
    }
    LoadStringA(app_instance, 0x7d2, &text_buffer, 0xff);
    s.text_2 = (int)&text_buffer;
    s.width = draw_aligned_text(s.text_2, 0x15, 0x1b, 10, 0, 0);
    draw_aligned_text(s.text_3, s.width, 0x1b, 10, 0, 0);
    LoadStringA(app_instance, 0x7d2, &text_buffer, 0xff);
    s.text = (int)&text_buffer;
    s.width = draw_aligned_text(s.text, 0x13, 0x19, 0xdc, 0, 0);
    draw_aligned_text(s.text_3, s.width, 0x19, 0xe0, 0, 0);
    show_area(0x13, 0x19, 0x24e, 0x1e);
    show_area(0x32, 0x3c, 0x24e, 300);
}
