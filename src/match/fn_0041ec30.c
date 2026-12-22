// MATCH: exact
// Oracle function at virtual address 0x0041ec30.

#define WIN32_LEAN_AND_MEAN
#define strcpy strcpy_hidden
#include <windows.h>
#undef strcpy
#include "staff.h"
#include "team.h"

extern int page_choice_1;
extern int page_choice_2;
extern char mechanic_names;
extern char team_names;
extern char engineer_names;
extern char designer_names;
extern char commercial_manager_names;
extern int panel_y;
extern char text_buffer;
extern short player_team;
extern int panel_x;
extern char DAT_006e9328;
extern int app_instance;
extern int panel_width;
extern char DAT_00715dfc;
extern unsigned char *PTR_s_Fair_0071cd30;
extern unsigned char *PTR_s_xxxxxxxxxx_007160f0;
int draw_panel_text(unsigned int param_1, int param_2, int param_3, unsigned int param_4, unsigned char param_5);
int FUN_0041d4d0(int param_1, unsigned int param_2);
int show_area(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int strcpy();

void FUN_0041ec30(int param_1, int param_2)
{
    struct {
        int cache;
        int rowtext;
        int row;
        char text[52];
        int value;
        int y;
        int name;
        int color;
        int x;
        int dead8;
        int y2;
    } frame;

    frame.y = 0x49;
    frame.y2 = 0x99;
    frame.x = 0xe6;
    LoadStringA(app_instance, 0x25e4, &text_buffer, 0xff);
    frame.cache = (int)&text_buffer;
    strcpy(frame.text, (char *)frame.cache);
    frame.y = frame.y + (param_1 << 4);
    if ((param_1 == -1) && (page_choice_1 == 0)) {
        LoadStringA(app_instance, 0x1942, &text_buffer, 0xff);
        frame.rowtext = (int)&text_buffer;
        frame.name = &team_names + (unsigned int)teams[player_team].name * 0x14;
        frame.value = -1;
        if (page_choice_2 == -1) {
            frame.color = 0xdc;
        }
        else {
            frame.color = 0xb;
        }
    }
    else {
        if (page_choice_1 == 0) {
            frame.dead8 = 0xf;
        }
        else {
            param_1 = param_1 + 0x10;
            frame.dead8 = 0x20;
        }
        frame.row = param_1;
        if (page_choice_2 + page_choice_1 == frame.row) {
            frame.color = 0xdc;
        }
        else {
            if (FUN_0041d4d0((int)DAT_006e9328, frame.row) != 0xe) {
                frame.color = 100;
            }
            else {
                frame.color = 0xb;
            }
        }
        switch(DAT_006e9328) {
        case 4:
            frame.rowtext = &designer_names + (char)designers[frame.row].id * 0x14;
            frame.name = &team_names +
                (unsigned int)teams[(char)designers[frame.row].team].name * 0x14;
            frame.value = (int)(char)designers[frame.row].ability;
            if (((unsigned int)teams[(char)designers[frame.row].team].control == 2) ||
                ((char)designers[frame.row].team == '\r')) {
                frame.name = frame.text;
            }
            break;
        case 5:
            frame.rowtext = &engineer_names + (char)engineers[frame.row].id * 0x14;
            frame.name = &team_names +
                (unsigned int)teams[(char)engineers[frame.row].team].name * 0x14;
            frame.value = (int)(char)engineers[frame.row].ability;
            if (((unsigned int)teams[(char)engineers[frame.row].team].control == 2) ||
                ((char)engineers[frame.row].team == '\r')) {
                frame.name = frame.text;
            }
            break;
        case 6:
            frame.rowtext = &mechanic_names + (char)mechanics[frame.row].id * 0x14;
            frame.name = &team_names +
                (unsigned int)teams[(char)mechanics[frame.row].team].name * 0x14;
            frame.value = (int)(char)mechanics[frame.row].ability;
            if (((unsigned int)teams[(char)mechanics[frame.row].team].control == 2) ||
                ((char)mechanics[frame.row].team == '\r')) {
                frame.name = frame.text;
            }
            break;
        case 7:
            frame.rowtext = &commercial_manager_names + (char)commercial_managers[frame.row].id * 0x14;
            frame.name = &team_names +
                (unsigned int)teams[(char)commercial_managers[frame.row].team].name * 0x14;
            frame.value = (int)(char)commercial_managers[frame.row].ability;
            if (((unsigned int)teams[(char)commercial_managers[frame.row].team].control == 2) ||
                ((char)commercial_managers[frame.row].team == '\r')) {
                frame.name = frame.text;
            }
            break;
        }
    }
    draw_panel_text(frame.rowtext, 0x14, frame.y, 0, frame.color);
    draw_panel_text(frame.name, frame.y2, frame.y, 0, frame.color);
    if (frame.value < 0) {
        draw_panel_text(&DAT_00715dfc, frame.x, frame.y, 0, frame.color);
    }
    else if (frame.color == 0xdc) {
        draw_panel_text((&PTR_s_xxxxxxxxxx_007160f0)[frame.value], frame.x, frame.y, 0, frame.color);
    }
    else {
        draw_panel_text((&PTR_s_Fair_0071cd30)[frame.value], frame.x, frame.y, 0, frame.color);
    }
    if (param_2 != 0) {
        show_area(panel_x, frame.y + panel_y, panel_width, 0x10);
    }
}
