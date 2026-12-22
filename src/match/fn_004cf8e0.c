// MATCH: exact
// Oracle function at virtual address 0x004cf8e0.

#include "staff.h"
#include "driver.h"
#include "team.h"

extern char DAT_004cfb80[];
extern char DAT_004cfe70[];
extern unsigned char DAT_005ca094;
extern char DAT_005ca180[];
extern char DAT_005ca188[];
extern char text_buffer[];
extern short player_team;
extern int app_instance;
extern int open_panel();
extern int add_panel_buttons();
extern int show_panel();
extern int find_designer();
extern int find_engineer();
extern int find_mechanic();
extern int find_commercial_manager();
extern int find_driver();
extern int FUN_004c3df0();
extern int FUN_004cf3d0();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

void FUN_004cf8e0(void)
{
#pragma pack(push, 1)
    struct {
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    switch (*(unsigned char *)(DAT_005ca180 + DAT_005ca094 * 0x2c)) {
    case 0xd:
        if (designers[find_designer(player_team)].contract_left == 1 && teams[player_team].contracts[0].person != 0x20) {
            FUN_004cf3d0();
        }
        return;
    case 0xe:
        if (engineers[find_engineer(player_team)].contract_left == 1 && teams[player_team].contracts[1].person != 0x20) {
            FUN_004cf3d0();
        }
        return;
    case 0xf:
        if (mechanics[find_mechanic(player_team)].contract_left == 1 && teams[player_team].contracts[2].person != 0x20) {
            FUN_004cf3d0();
        }
        return;
    case 0x10:
        if (commercial_managers[find_commercial_manager(player_team)].contract_left == 1 && teams[player_team].contracts[3].person != 0x20) {
            FUN_004cf3d0();
        }
        return;
    case 0x11:
        _f.local_4 = *(int *)(DAT_005ca188 + DAT_005ca094 * 0x2c);
        if (drivers[find_driver(player_team, _f.local_4) - 1].contract_races_left == 0) {
            LoadStringA(app_instance, 0x1b6c, (int)text_buffer, 0xff);
            _f.local_8 = (int)text_buffer;
            open_panel(_f.local_8, 0x1e0, 0x100, 0, (int)DAT_004cfb80, (int)DAT_004cfe70);
            add_panel_buttons(0x10);
            show_panel(0);
        }
        else {
            FUN_004c3df0();
        }
        return;
    }
}
