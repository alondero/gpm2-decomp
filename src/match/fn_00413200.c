// MATCH: exact
// Oracle function at virtual address 0x00413200.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern int network_player;
extern int network_mode;
extern int control_pictures;
extern short player_team;
extern int page_subject;
extern int page_button_pictures;
extern int graphics_buffer;
extern int _DAT_006b7570;
extern char s_flagpics_edy_00715ce0[];
extern char s_persbutt_edy_00715cd0[];
unsigned int load_file(LPCSTR param_1, LPVOID param_2, UINT param_3);
int show_team_drivers_page(void);

void load_team_drivers_page(void)
{
    if (network_mode != 0) {
        page_subject = network_player;
    }
    else {
        page_subject = (int)player_team;
    }
    _DAT_006b7570 = 0;
    control_pictures = page_button_pictures;
    load_file(s_persbutt_edy_00715cd0, control_pictures, 0x5280);
    load_file(s_flagpics_edy_00715ce0, graphics_buffer, 0xc004);
    show_team_drivers_page();
}
