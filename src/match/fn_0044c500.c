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
int show_panel(unsigned char flags);
int close_panel(unsigned char flags);
int show_career_options_page(void);
int FUN_0044c620();
int save_or_load(int mode, char *name);
unsigned int tell_players_leaving(void);
int send_file(unsigned int param_1, LPCSTR name, unsigned char param_3);
int start_network_transfer(unsigned int target, unsigned int flags, unsigned int *header, int mode);
int show_waiting_notice(void);
int sprintf();

void link_team_selection_panel_action(void)
{
    char this_text[100];
    int values_7[4];
    unsigned int the_command;
    int unused_1;

    switch (panel_control) {
    case 0:
        show_waiting_notice();
        the_command = 2;
        values_7[0] = page_choice_1;
        start_network_transfer(0xfc, 0, values_7, (void *)FUN_0044c620);
        break;
    case 1:
        close_panel(4);
        tell_players_leaving();
        show_career_options_page();
        break;
    case 2:
        if (((save_or_load(8, &DAT_00717490) == 0) && (network_mode != 0)) && (network_player == 0)) {
            sprintf(this_text, s__s_SaveGame_GPS_00717494, &game_folder);
            save_or_load(1, this_text);
            send_file(0xfe, this_text, 0x20);
        }
        break;
    default:
        page_choice_1 = panel_control - 3;
        show_panel(0);
        break;
    }
}
