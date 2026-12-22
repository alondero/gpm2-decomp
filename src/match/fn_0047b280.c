// MATCH: exact
// Oracle function at virtual address 0x0047b280.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "control.h"
#include "team.h"

extern char DAT_0067dc10;
extern char DAT_0067dc25;
extern unsigned char DAT_0067dc30;
extern char DAT_0067dc40;
extern int page_choice_3;
extern char DAT_006b2e40;
extern char text_buffer;
extern short player_team;
extern char title_buffer;
extern int main_window;
extern int app_instance;
extern int panel_width;
extern int panel_control_count;
extern char DAT_00717ec8;
extern char DAT_00717f90;
extern char DAT_00717fe8;
extern char DAT_00718040;
extern char DAT_00718098;
int open_panel(char *param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned int param_6);
int add_panel_buttons(unsigned char param_1);
int add_panel_hotspot(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5);
int show_panel(unsigned char param_1);
int show_area(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
unsigned int show_message(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);
int find_control(int param_1);
int disable_control(int param_1);
int draw_sponsor_offers_panel(void);
int sponsor_offers_panel_action(void);
unsigned int FUN_0047e350(int param_1, unsigned int param_2);
unsigned int FUN_0047e590(int param_1, int param_2, int param_3);
int restore_area(int param_1, int param_2, int param_3, int param_4);

void show_sponsor_offers_panel(void)
{
    struct frame {
        int ss;
        int ff;
        unsigned int vv;
        int local_50;
        unsigned int local_4c [16];
        int local_c;
        int local_8;
    } f;

    f.local_50 = 0;
    f.local_8 = 0;
    f.local_4c[0] = 0x31;
    f.local_4c[1] = 0x32;
    f.local_4c[2] = 0x33;
    f.local_4c[3] = 0x34;
    f.local_4c[4] = 0x35;
    f.local_4c[5] = 0x36;
    f.local_4c[6] = 0x37;
    f.local_4c[7] = 0x38;
    f.local_4c[8] = 0x71;
    f.local_4c[9] = 0x77;
    f.local_4c[10] = 0x65;
    f.local_4c[0xb] = 0x72;
    f.local_4c[0xc] = 0x74;
    f.local_4c[0xd] = 0x79;
    f.local_4c[0xe] = 0x75;
    f.local_4c[0xf] = 0x69;
    for (f.local_50 = 0; f.local_50 < 10; f.local_50 = f.local_50 + 1) {
        (&DAT_0067dc30)[f.local_50] = 0xff;
    }
    for (f.local_50 = 0; f.local_50 < 0x1a; f.local_50 = f.local_50 + 1) {
        if (FUN_0047e350((int)player_team, f.local_50, 1) == 1) {
            *(unsigned int *)(&DAT_0067dc40 + f.local_8 * 4) =
                FUN_0047e590((int)player_team, f.local_50, page_choice_3);
            if (*(int *)(&DAT_00717ec8 + *(short *)(&DAT_006b2e40 + f.local_50 * 0x1a) * 4) == 0) {
                f.local_c = 4;
            }
            else {
                f.local_c = (int)((unsigned int)teams[player_team].sponsor_interest[f.local_50] << 4)
                    / *(int *)(&DAT_00717ec8 + *(short *)(&DAT_006b2e40 + f.local_50 * 0x1a) * 4);
            }
            if (f.local_c < 4) {
                f.local_c = 4;
            }
            else if (0x10 < f.local_c) {
                f.local_c = 0x10;
            }
            f.local_c >>= 1;
            f.local_c <<= 1;
            f.local_c = 0x14 - f.local_c;
            (&DAT_0067dc10)[f.local_8] = (unsigned char)f.local_c;
            *(int *)(&DAT_0067dc40 + f.local_8 * 4) = *(int *)(&DAT_0067dc40 + f.local_8 * 4) * f.local_c;
            *(unsigned int *)(&DAT_0067dc40 + f.local_8 * 4) = *(unsigned int *)(&DAT_0067dc40 + f.local_8 * 4) >> 4;
            if (1000 < *(unsigned int *)(&DAT_0067dc40 + f.local_8 * 4)) {
                (&DAT_0067dc30)[f.local_8] = (unsigned char)f.local_50;
                f.local_8 = f.local_8 + 1;
                if (f.local_8 == 10) break;
            }
        }
    }
    if (f.local_8 == 0) {
        LoadStringA(app_instance, 0x1ef1, &title_buffer, 0xff);
        f.vv = (int)&title_buffer;
        LoadStringA(app_instance, 0x1f72, &text_buffer, 0xff);
        f.ff = (int)&text_buffer;
        show_message(main_window, f.ff, f.vv, 0);
        disable_control(find_control(page_choice_3));
        restore_area(*(unsigned int *)(&DAT_00717f90 + page_choice_3 * 4),
            *(unsigned int *)(&DAT_00717fe8 + page_choice_3 * 4),
            *(unsigned int *)(&DAT_00718040 + page_choice_3 * 4),
            *(unsigned int *)(&DAT_00718098 + page_choice_3 * 4));
        show_area(*(unsigned int *)(&DAT_00717f90 + page_choice_3 * 4),
            *(unsigned int *)(&DAT_00717fe8 + page_choice_3 * 4),
            *(unsigned int *)(&DAT_00718040 + page_choice_3 * 4),
            *(unsigned int *)(&DAT_00718098 + page_choice_3 * 4));
    }
    else {
        DAT_0067dc25 = 0;
        LoadStringA(app_instance, 0x18a6, &text_buffer, 0xff);
        f.ss = (int)&text_buffer;
        open_panel(f.ss, 0x140, 0x180, 4, draw_sponsor_offers_panel, sponsor_offers_panel_action);
        add_panel_buttons(2);
        for (f.local_50 = 0; f.local_50 < 10; f.local_50 = f.local_50 + 1) {
            add_panel_hotspot((&DAT_0067dc30)[f.local_50], 0x12, f.local_50 * 0x12 + 0x32, panel_width - 0x24, 0x12);
            panel_controls[panel_control_count - 1].key = f.local_4c[f.local_50];
        }
        show_panel(0);
    }
}
