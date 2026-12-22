// MATCH: exact
// Oracle function at virtual address 0x0045a3c0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "team.h"

extern unsigned int DAT_0068040c;
extern unsigned int DAT_006909e0;
extern unsigned int page_choice_1;
extern unsigned int page_choice_2;
extern unsigned int page_choice_3;
extern unsigned char DAT_0069f16c;
extern unsigned char DAT_006b2250;
extern unsigned int panel_y;
extern unsigned char text_buffer;
extern short player_team;
extern unsigned int panel_x;
extern unsigned int app_instance;
extern int DAT_007176c8[];
extern unsigned char *PTR_s_Electrical_System_0071d330;
int open_panel(char *param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned int param_6);
int add_panel_control(unsigned int param_1, char *param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6 , int param_7, int param_8, unsigned int param_9);
int show_panel(unsigned char param_1);
int FUN_00407420(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);
int fitted_part(int param_1, int param_2, unsigned int param_3, unsigned char param_4, int param_5);
int FUN_0045a680(void);
int FUN_0045ad50(void);

void FUN_0045a3c0(void)
{
    struct {
        int cc;
        int ss;
        int ff;
        int scan;
        int second;
    } frame;

    frame.second = 0;
    open_panel((&PTR_s_Electrical_System_0071d330)[page_choice_3], 0x140, 0x180, 0, FUN_0045a680,
        FUN_0045ad50);
    panel_y = panel_y - 8;
    LoadStringA(app_instance, 0x12f0, &text_buffer, 0xff);
    frame.ff = (int)&text_buffer;
    add_panel_control(0, frame.ff, 0, 0x156, 2, 0x6f, 1, 0, 0x100);
    LoadStringA(app_instance, 0x12f1, &text_buffer, 0xff);
    frame.ss = (int)&text_buffer;
    add_panel_control(0, frame.ss, 0, 0x156, 2, 99, 1, 0, 0x1000);
    LoadStringA(app_instance, 0x1ef3, &text_buffer, 0xff);
    frame.cc = (int)&text_buffer;
    add_panel_control(0, frame.cc, 0, 0x156, 2, 0x6c, 1, 0, 0x2000);
    DAT_006909e0 = fitted_part(page_choice_1, page_choice_2, page_choice_3, 0, 2);
    for (frame.scan = 0; frame.scan < 0x10; frame.scan++) {
        if ((unsigned char)(&DAT_0069f16c)[page_choice_3 * 0x10 + page_choice_1 * 0xe78 + frame.scan] == DAT_006909e0) {
            break;
        }
    }
    DAT_006909e0 = frame.scan;
    for (; frame.second < 0x10; frame.second = frame.second + 1) {
        if ((*(int *)(&DAT_006b2250 + (page_choice_3 * 0x10 + frame.second) * 6) >= 0) &&
            (teams[player_team].part_owned[page_choice_3][frame.second] != 16)) {
            FUN_00407420(teams[player_team].part_owned[page_choice_3][frame.second],
                ((frame.second & 3) * 0x45 + 0xb6) - panel_x,
                DAT_007176c8[frame.second >> 2] - panel_y, 0x42, 0x44);
        }
        else {
        }
    }
    DAT_0068040c = fitted_part(page_choice_1, page_choice_2, page_choice_3, 0, 2);
    show_panel(0);
}
