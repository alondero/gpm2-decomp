// MATCH: exact
// Oracle function at virtual address 0x0040dad0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char stages_to_play;
extern unsigned char DAT_006b9560;
extern int common_button_pictures;
extern unsigned char text_buffer;
extern int control_pictures;
extern int app_instance;
extern unsigned char DAT_00715958;
extern char s_tickcros_edy_00715948[];
unsigned int load_file(LPCSTR param_1, LPVOID param_2, UINT param_3);
int open_panel(char *param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned int param_6);
int add_panel_buttons(unsigned char param_1);
int add_panel_control(unsigned int param_1, char *param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6 , int param_7, int param_8, unsigned int param_9);
int show_panel(unsigned char param_1);
int draw_race_stages_panel(void);
int race_stages_panel_action(void);
int disable_race_menus(void);
int hide_race_windows(void);

void show_race_stages_panel(void)
{
    unsigned int iVar1;

    int local_8;

    local_8 = 0;
    disable_race_menus();
    hide_race_windows();
    control_pictures = common_button_pictures;
    load_file(s_tickcros_edy_00715948, &DAT_006b9560, 0xdc0);
    LoadStringA(app_instance, 0x12a2, &text_buffer, 0xff);
    iVar1 = (int)&text_buffer;
    open_panel(iVar1, 0x1c0, 0x140, 0, draw_race_stages_panel, race_stages_panel_action);
    add_panel_buttons(1);
    for (; local_8 < 5; local_8 = local_8 + 1) {
        add_panel_control(0, &DAT_00715958, 0xb4, local_8 * 0x30 + 0x1e, 0x3c, 0x6d, 0,
            (((int)(unsigned int)stages_to_play >> (unsigned char)local_8 & 1U) != 0 ? 3 : 1), 0);
    }
    show_panel(0);
}
