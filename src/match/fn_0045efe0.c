// MATCH: exact
// Oracle function at virtual address 0x0045efe0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "control.h"
#include "team.h"

extern int DAT_0068040c;
extern int page_draw;
extern int page_choice_1;
extern char text_buffer;
extern short player_team;
extern char title_buffer;
extern int main_window;
extern int app_instance;
extern int panel_control;
int close_panel(unsigned char flags);
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int show_page_busy(unsigned int flags);
int shade_control(int control, int redraw);
int enable_control(int control, int redraw);
int FUN_00453a20(void);
int FUN_00453b20(void);
int draw_internals_page(void);
int draw_externals_page(void);
int FUN_0045ee00(int param_1, int redraw);

void other_car_designs_panel_action(void)
{
    struct {
        int text;
        int title;
        int previous;
    } frame;

    switch (panel_control) {
    case 1:
        page_choice_1 = DAT_0068040c;
        close_panel(0);
        break;
    case 0:
        if (teams[panel_controls[page_choice_1 + 2].value].control == 2) {
            LoadStringA(app_instance, 0x1ac5, &title_buffer, 0xff);
            frame.title = (int)&title_buffer;
            LoadStringA(app_instance, 0x8ac, &text_buffer, 0xff);
            frame.text = (int)&text_buffer;
            show_message(main_window, frame.text, frame.title, 0);
        }
        else {
            page_choice_1 = panel_controls[page_choice_1 + 2].value;
            close_panel(0);
            if ((&DAT_0068040c)[0] != page_choice_1) {
                if (page_draw == draw_internals_page) {
                    FUN_00453b20();
                    if (player_team == page_choice_1) {
                        enable_control(0x15, 0);
                        enable_control(0x14, 0);
                    }
                    else {
                        shade_control(0x14, 0);
                        shade_control(0x15, 0);
                    }
                }
                else if (page_draw == draw_externals_page) {
                    FUN_00453a20();
                    if (player_team == page_choice_1) {
                        enable_control(0x13, 0);
                        enable_control(0x18, 0);
                    }
                    else {
                        shade_control(0x13, 0);
                        shade_control(0x18, 0);
                    }
                }
                show_page_busy(0);
            }
        }
        break;
    default:
        if (panel_control - 2 != page_choice_1) {
            frame.previous = page_choice_1;
            page_choice_1 = 0xffffffff;
            FUN_0045ee00(frame.previous, 1);
            page_choice_1 = panel_control - 2;
            FUN_0045ee00(page_choice_1, 1);
        }
        break;
    }
}
