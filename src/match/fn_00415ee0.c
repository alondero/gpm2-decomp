// MATCH: exact
// Oracle function at virtual address 0x00415ee0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "team.h"

extern char page_choice_2;
extern unsigned char DAT_006b7575;
extern unsigned char DAT_006b7588;
extern int panel_y;
extern unsigned char text_buffer;
extern short player_team;
extern int app_instance;
int open_panel(char *param_1, unsigned int param_2, unsigned int param_3, int param_4, unsigned int param_5, unsigned int param_6);
int add_panel_control(unsigned int param_1, char *param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6 , int param_7, int param_8, unsigned int param_9);
int add_panel_hotspot(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5);
int show_panel(int param_1);
int draw_pick_driver_to_hire_panel(void);
int pick_driver_to_hire_panel_action(void);
unsigned int driver_has_next_contract(unsigned int param_1);
int find_driver(unsigned int param_1, unsigned int param_2);

void show_pick_driver_to_hire_panel(void)
{
    struct frame {
        char *text4;
        char *text3;
        char *text2;
        char *text1;
        char *text0;
        int local_14;
        int bVar1;
        int local_c;
        int iVar2;
    } f;

    f.local_14 = 0;
    f.bVar1 = 0;
    DAT_006b7588 = player_team == 0;
    DAT_006b7575 = (char)page_choice_2;
    do {
        f.iVar2 = find_driver(DAT_006b7588, DAT_006b7575);
        if ((f.iVar2 != 0) && (driver_has_next_contract(f.iVar2) == 0)) {
            f.bVar1 = 1;
        }
        if (!f.bVar1) {
            DAT_006b7575++;
            if (DAT_006b7575 == 3) {
                DAT_006b7575 = 0;
                DAT_006b7588++;
                if (DAT_006b7588 >= 13) {
                    DAT_006b7588 = 0;
                }
            }
        }
    } while (!f.bVar1);
    LoadStringA(app_instance, 0x1914, &text_buffer, 0xff);
    f.text0 = &text_buffer;
    open_panel(f.text0, 0, 0, 1, (void *)draw_pick_driver_to_hire_panel, (void *)pick_driver_to_hire_panel_action);
    LoadStringA(app_instance, 0x12f0, &text_buffer, 0xff);
    f.text1 = &text_buffer;
    add_panel_control(0, f.text1, 0, 0, 2, 0x6f, 1, 0, 0x4100);
    LoadStringA(app_instance, 0x1ef1, &text_buffer, 0xff);
    f.text2 = &text_buffer;
    add_panel_control(0, f.text2, 0, 0, 2, 0x66, 2, 0, 0x5000);
    LoadStringA(app_instance, 0x200b, &text_buffer, 0xff);
    f.text3 = &text_buffer;
    add_panel_control(0, f.text3, 0, 0, 2, 0x72, 1, 0, 0x6000);
    LoadStringA(app_instance, 0x2738, &text_buffer, 0xff);
    f.text4 = &text_buffer;
    add_panel_control(0, f.text4, 0x10e, 0, 3, 0x65, 1, 0, 0x4000);
    f.local_c = panel_y + 0x1c;
    for (; f.local_14 < 0xd; f.local_14 = f.local_14 + 1) {
        if (((player_team + 0) != f.local_14) && (teams[f.local_14].control != 2)) {
            add_panel_hotspot(f.local_14, 0xb0, f.local_c, 400, 0x10);
            f.local_c = f.local_c + 0x10;
        }
    }
    show_panel(0);
}
