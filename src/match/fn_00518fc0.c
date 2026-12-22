// MATCH: exact
// Oracle function at virtual address 0x00518fc0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "team.h"

extern char DAT_0066d3e1;
extern int page_choice_1;
extern int page_choice_2;
extern char DAT_006ba645;
extern char text_buffer;
extern short player_team;
extern char title_buffer;
extern int main_window;
extern int app_instance;
extern char DAT_006f7390;
extern int active_control;
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int show_main_page(void);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int restore_area(int x, int y, int width, int height);
int FUN_005270f0(void);

void FUN_00518fc0(void)
{
    struct {
        int text;
        int title;
        int bit;
        int state;
    } frame;

    frame.state = -1;
    switch (active_control) {
    case 0:
        break;
    case 1:
        (&DAT_0066d3e1)[player_team * 10] = (unsigned char)page_choice_1;
        teams[player_team].field_0df = 0;
        teams[player_team].tests_today++;
        DAT_006ba645 = 1;
        FUN_005270f0();
        break;
    case 2:
        show_main_page();
        break;
    default:
        frame.bit = active_control - 3;
        if (((page_choice_1 & 1 << frame.bit) == 0) && (page_choice_2 < 2)) {
            frame.state = 1;
            page_choice_2 = page_choice_2 + 1;
        }
        else if ((page_choice_1 & 1 << frame.bit) != 0) {
            frame.state = 0;
            page_choice_2 = page_choice_2 - 1;
        }
        if (frame.state == -1) {
            LoadStringA(app_instance, 0x1d9c, &title_buffer, 0xff);
            frame.title = (int)&title_buffer;
            LoadStringA(app_instance, 0x1d9d, &text_buffer, 0xff);
            frame.text = (int)&text_buffer;
            show_message(main_window, frame.text, frame.title, 0);
        }
        else {
            page_choice_1 = page_choice_1 ^ 1 << frame.bit;
            restore_area(200, frame.bit * 0x19 + 0x96, 0x14, 0x14);
            draw_picture(frame.state, 200, frame.bit * 0x19 + 0x96, 0x14, 0x14, &DAT_006f7390);
            show_area(200, frame.bit * 0x19 + 0x96, 0x14, 0x14);
        }
        break;
    }
}
