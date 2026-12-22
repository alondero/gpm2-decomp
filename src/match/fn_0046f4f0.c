// MATCH: exact
// Oracle function at virtual address 0x0046f4f0.

#include "control.h"

extern unsigned int DAT_0068039c;
extern unsigned int panel_y;
extern unsigned char panel_text;
extern unsigned int panel_control_count;
int add_panel_hotspot(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5);
int FUN_0046f310(int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int strcpy();

void add_panel_text_field(int param_1, int param_2, int param_3, int param_4, int param_5, unsigned int param_6,
    char *param_7, unsigned int param_8)
{
    add_panel_hotspot(0, param_1, param_2, param_3 - param_1, param_4 - param_2);
    strcpy(&panel_text + (panel_control_count - 1) * 50, param_7);
    panel_controls[panel_control_count - 1].type = 3;
    panel_controls[panel_control_count - 1].text_x = param_6;
    panel_controls[panel_control_count - 1].pressed_picture = param_8;
    if (param_5 == 0) {
        panel_controls[panel_control_count - 1].picture = param_2 + 1;
    }
    else {
        panel_controls[panel_control_count - 1].picture = param_5;
    }
    panel_controls[panel_control_count - 1].picture =
        panel_controls[panel_control_count - 1].picture + panel_y;
    FUN_0046f310(panel_control_count - 1, param_6, param_7, param_8);
    DAT_0068039c = 0;
}
