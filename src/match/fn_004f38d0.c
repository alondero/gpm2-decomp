// MATCH: exact
// Oracle function at virtual address 0x004f38d0.

#include "team.h"

extern int DAT_0069c994;
extern char DAT_0069c998[];
extern char DAT_006bec10[];
extern char text_buffer[];
extern short player_team;
extern char DAT_006dd500[];
extern char title_buffer[];
extern int main_window;
extern int app_instance;
extern char DAT_0071b304[];
extern int FUN_00406e20();
extern int change_cash();
extern int FUN_0044d760();
extern int FUN_0044ead0();
extern int FUN_004a6370();
extern int FUN_004de2e0();
extern int FUN_004f07e0();
extern int FUN_004f0f30();
extern int FUN_004f1dc0();
extern int FUN_00504890();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int atoi();
extern int atol();
extern int sprintf();
extern int strcat();
extern int strchr();

void FUN_004f38d0(void)
{
#pragma pack(push, 1)
    struct {
        int local_154;
        int local_150;
        int local_14c;
        int local_148;
        int local_144;
        int local_140;
        int local_13c;
        char local_138[300];
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_8 = 0;
    _f.local_13c = atoi((int)(DAT_006dd500 + 0xc8));
    _f.local_c = FUN_004f07e0(player_team, *(int *)DAT_0069c998, _f.local_13c);
    if (_f.local_c != 0) {
        if (teams[player_team].tyre_supplier != 5) {
            _f.local_8 = teams[DAT_0069c994].tyre_races_left * teams[DAT_0069c994].tyre_cost;
        }
        _f.local_4 = FUN_004f0f30(*(int *)DAT_0069c998, _f.local_13c);
        _f.local_140 = atol((int)(DAT_006dd500 + 0xfa));
        LoadStringA(app_instance, 0x270d, (int)text_buffer, 0xff);
        _f.local_144 = (int)text_buffer;
        sprintf((int)_f.local_138, _f.local_144, _f.local_13c, FUN_004a6370(_f.local_140));
        if (teams[player_team].tyre_supplier != 5 && _f.local_8 != 0 && teams[player_team].tyre_races_left > 0) {
            strcat((int)_f.local_138, (int)DAT_0071b304);
            LoadStringA(app_instance, 0x2711, (int)text_buffer, 0xff);
            _f.local_148 = (int)text_buffer;
            sprintf(strchr((int)_f.local_138, 0), _f.local_148, FUN_004a6370(_f.local_8), (int)(DAT_006bec10 + teams[DAT_0069c994].tyre_supplier * 0x24));
        }
        _f.local_4 = FUN_004f1dc0(_f.local_4, teams[player_team].tyre_haggle, 0x64);
        if ((unsigned int)_f.local_140 >= _f.local_4) {
            LoadStringA(app_instance, 0x2221, (int)title_buffer, 0xff);
            _f.local_14c = (int)title_buffer;
            if (FUN_0044d760(main_window, (int)_f.local_138, _f.local_14c, 1) == 1) {
                if (_f.local_8 != 0) {
                    change_cash(player_team, -_f.local_8);
                }
                teams[player_team].tyre_races = (char)_f.local_13c;
                teams[player_team].tyre_races_left = teams[player_team].tyre_races;
                teams[player_team].tyre_supplier = *(char *)DAT_0069c998;
                teams[player_team].tyre_cost = _f.local_140;
                FUN_004de2e0(player_team, 0, 0xe, 2, teams[player_team].tyre_supplier, -1);
                FUN_00504890(player_team, 1, *(int *)DAT_0069c998, _f.local_13c);
                FUN_00406e20(0);
                FUN_0044ead0(0);
            }
        }
        else {
            LoadStringA(app_instance, 0x2221, (int)title_buffer, 0xff);
            _f.local_150 = (int)title_buffer;
            LoadStringA(app_instance, 0x3aa8, (int)text_buffer, 0xff);
            _f.local_154 = (int)text_buffer;
            FUN_0044d760(main_window, _f.local_154, _f.local_150, 0);
        }
    }
}
