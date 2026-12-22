// MATCH: exact
// Oracle function at virtual address 0x00413200.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern int network_player;
extern int network_mode;
extern int control_pictures;
extern short player_team;
extern int DAT_006e8b04;
extern int page_button_pictures;
extern int graphics_buffer;
extern int _DAT_006b7570;
extern char s_flagpics_edy_00715ce0[];
extern char s_persbutt_edy_00715cd0[];
unsigned int load_file(LPCSTR param_1, LPVOID param_2, UINT param_3);
int FUN_00413280(void);

void FUN_00413200(void)
{
    if (network_mode != 0) {
        DAT_006e8b04 = network_player;
    }
    else {
        DAT_006e8b04 = (int)player_team;
    }
    _DAT_006b7570 = 0;
    control_pictures = page_button_pictures;
    load_file(s_persbutt_edy_00715cd0, control_pictures, 0x5280);
    load_file(s_flagpics_edy_00715ce0, graphics_buffer, 0xc004);
    FUN_00413280();
}
