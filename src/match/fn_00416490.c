// MATCH: exact
// Oracle function at virtual address 0x00416490.

extern int network_mode;
extern char DAT_00692f9c[];
extern int DAT_0069c994;
extern int DAT_0069c998;
extern unsigned char DAT_006b7575;
extern unsigned char DAT_006b7588;
extern int mouse_x;
extern char text_buffer[];
extern short player_team;
extern char DAT_006e574c[];
extern char title_buffer[];
extern int DAT_006e8b04;
extern char ui_mode;
extern int main_window;
extern int app_instance;
extern int panel_control;
extern int active_control;
extern int FUN_00406e20();
extern int FUN_00407470();
extern int FUN_00416180();
extern int FUN_00416e90();
extern int FUN_00429720();
extern int FUN_0042a220();
extern int FUN_0042aa90();
extern int FUN_0042af30();
extern int find_driver();
extern int FUN_0044d760();
extern int FUN_0044ead0();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

void FUN_00416490(void)
{
#pragma pack(push, 1)
    struct {
        int local_2c;
        int local_28;
        int local_24;
        int local_20;
        int local_1c;
        int local_18;
        int local_14;
        int local_10;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_4 = DAT_006b7588;
    switch (panel_control) {
    case 0:
        FUN_00406e20(0);
        DAT_006e8b04 = player_team;
        if (network_mode != 0) {
            FUN_0044ead0(0);
        }
        return;
    case 1:
        _f.local_10 = find_driver(DAT_006e8b04, DAT_006b7575) - 1;
        if (DAT_006b7588 == 0xd) {
        }
        else {
            DAT_006e8b04 = DAT_006b7588;
            _f.local_10 = find_driver(DAT_006e8b04, DAT_006b7575) - 1;
            _f.local_c = find_driver(player_team, DAT_0069c998) - 1;
            if (_f.local_c == -1 && _f.local_10 >= 0 && FUN_00429720(_f.local_10) == 0) {
                LoadStringA(app_instance, 0x2205, (int)title_buffer, 0xff);
                _f.local_18 = (int)title_buffer;
                LoadStringA(app_instance, 0x2204, (int)text_buffer, 0xff);
                _f.local_1c = (int)text_buffer;
                FUN_0044d760(main_window, _f.local_1c, _f.local_18, 0);
            }
            else {
                if (_f.local_10 >= 0 && FUN_0042af30(_f.local_10) == 1) {
                    LoadStringA(app_instance, 0x2205, (int)title_buffer, 0xff);
                    _f.local_20 = (int)title_buffer;
                    LoadStringA(app_instance, 0x2204, (int)text_buffer, 0xff);
                    _f.local_24 = (int)text_buffer;
                    FUN_0044d760(main_window, _f.local_24, _f.local_20, 0);
                }
                else {
                    if (_f.local_10 >= 0) {
                        FUN_00406e20(4);
                        DAT_0069c994 = _f.local_10;
                        FUN_00416e90();
                    }
                }
            }
        }
        return;
    case 2:
        FUN_00406e20(4);
        FUN_0042a220();
        return;
    case 3:
        FUN_00406e20(4);
        FUN_0042aa90();
        return;
    default:
        if (ui_mode == 0xa) {
            _f.local_14 = *(int *)(DAT_006e574c + (panel_control << 6));
        }
        else {
            _f.local_14 = *(int *)(DAT_00692f9c + (active_control << 6));
        }
        if (mouse_x < 0x12c) {
            _f.local_8 = 0;
        }
        else {
            if (mouse_x < 0x1b8) {
                _f.local_8 = 1;
            }
            else {
                _f.local_8 = 2;
            }
        }
        _f.local_c = find_driver(player_team, DAT_0069c998) - 1;
        _f.local_10 = find_driver(_f.local_14, _f.local_8);
        if (_f.local_10 != 0 || _f.local_14 == 0xd) {
            if (_f.local_10 > 0 && FUN_0042af30(_f.local_10 - 1) != 0) {
                LoadStringA(app_instance, 0x2205, (int)title_buffer, 0xff);
                _f.local_28 = (int)title_buffer;
                LoadStringA(app_instance, 0x2204, (int)text_buffer, 0xff);
                _f.local_2c = (int)text_buffer;
                FUN_0044d760(main_window, _f.local_2c, _f.local_28, 0);
            }
            else {
                DAT_006b7588 = (char)_f.local_14;
                DAT_006b7575 = (char)_f.local_8;
                FUN_00416180();
                FUN_00407470();
            }
        }
        return;
    }
}
