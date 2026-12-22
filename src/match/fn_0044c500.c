// MATCH: exact
// Oracle function at virtual address 0x0044c500.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern unsigned int network_player;
extern unsigned int network_mode;
extern unsigned int page_choice_1;
extern unsigned char game_folder;
extern unsigned int panel_control;
extern unsigned char DAT_00717490;
extern char s__s_SaveGame_GPS_00717494[];
int show_panel(unsigned char param_1);
int close_panel(unsigned char param_1);
int show_career_options_page(void);
int FUN_0044c620();
int save_or_load(int param_1, char *param_2);
unsigned int FUN_00504ca0(void);
int send_file(unsigned int param_1, LPCSTR param_2, unsigned char param_3);
int FUN_00506b90(unsigned int param_1, unsigned int param_2, unsigned int *param_3, int param_4);
int show_waiting_notice(void);
int sprintf();

void link_team_selection_panel_action(void)
{
    struct frame {
        int values[4];
        unsigned int command;
        int unused;
        char text[100];
    } f;

    switch (panel_control) {
    case 0:
        show_waiting_notice();
        f.command = 2;
        f.values[0] = page_choice_1;
        FUN_00506b90(0xfc, 0, f.values, (void *)FUN_0044c620);
        break;
    case 1:
        close_panel(4);
        FUN_00504ca0();
        show_career_options_page();
        break;
    case 2:
        if (((save_or_load(8, &DAT_00717490) == 0) && (network_mode != 0)) && (network_player == 0)) {
            sprintf(f.text, s__s_SaveGame_GPS_00717494, &game_folder);
            save_or_load(1, f.text);
            send_file(0xfe, f.text, 0x20);
        }
        break;
    default:
        page_choice_1 = panel_control - 3;
        show_panel(0);
        break;
    }
}
