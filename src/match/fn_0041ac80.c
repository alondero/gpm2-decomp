// MATCH: exact
// Oracle function at virtual address 0x0041ac80.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "driver.h"
#include "team.h"

extern unsigned int page_choice_1;
extern unsigned int page_choice_2;
extern unsigned char team_names;
extern unsigned int DAT_006b7430;
extern unsigned char text_buffer;
extern unsigned int app_instance;
int draw_number(int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
int draw_panel_text();
unsigned char * driver_name();
int show_area(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int restore_area(int param_1, int param_2, int param_3, int param_4);

void FUN_0041ac80(int param_1, int param_2)
{
    struct {
        int ff;
        int ii;
        int vv;
        int row;
        int y;
        int x;
        int end;
    } frame;

    frame.row = page_choice_1;
    frame.y = 0x55;
    frame.end = page_choice_2;
    frame.x = 0x154;
    if (param_1 != 0) {
        restore_area(0x1e, 100, 0x176, 0xcd);
    }
    if (frame.row + 10 < frame.end) {
        frame.end = frame.row + 10;
    }
    for (; (frame.row + 0) < frame.end; frame.row = frame.row + 1) {
        frame.y = frame.y + 0x14;
        draw_panel_text(driver_name((&DAT_006b7430)[frame.row]), 0x23, frame.y, 0, 0xb);
        draw_panel_text(&team_names +
            (unsigned int)teams[(unsigned int)drivers[(&DAT_006b7430)[frame.row]].team].name
            * 0x14, 0x9b, frame.y, 0, 0xb);
        if (drivers[(&DAT_006b7430)[frame.row]].absence_cause == 0) {
            LoadStringA(app_instance, 0x23b3, &text_buffer, 0xff);
            frame.vv = (int)&text_buffer;
            draw_panel_text(frame.vv, 0xfa, frame.y, 0, 0xb);
        }
        else {
            LoadStringA(app_instance, 0x235e, &text_buffer, 0xff);
            frame.ii = (int)&text_buffer;
            draw_panel_text(frame.ii, 0xfa, frame.y, 0, 0xb);
        }
        if (drivers[(&DAT_006b7430)[frame.row]].absence_cause == 'd') {
            LoadStringA(app_instance, 0xc85, &text_buffer, 0xff);
            frame.ff = (int)&text_buffer;
            draw_text(frame.ff, frame.x, frame.y, 0);
        }
        else {
            draw_number((int)(char)drivers[(&DAT_006b7430)[frame.row]].absence_races, frame.x, frame.y, 0);
        }
    }
    if (param_2 != 0) {
        show_area(0x1e, 100, 0x176, 0xcd);
    }
}
