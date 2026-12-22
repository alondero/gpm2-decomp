// MATCH: exact
// Oracle function at virtual address 0x00505fb0.

#include "team.h"

extern int network_player;
extern int network_players;
extern char team_names[];
extern int main_window;
extern int DAT_0071b950;
extern int DAT_0071b954;
extern int DAT_0071b958;
extern int DAT_0071b95c;
extern int DAT_0071b960;
extern int DAT_0071b964;
extern int DAT_0071b968;
extern int DAT_0071b96c;
extern unsigned char DAT_0071b970;
extern int centre_window();
__declspec(dllimport) int __stdcall CheckDlgButton(int, int, int);
__declspec(dllimport) int __stdcall EndDialog(int, int);
__declspec(dllimport) int __stdcall GetDC(int);
__declspec(dllimport) int __stdcall GetDlgItem(int, int);
__declspec(dllimport) int __stdcall IsDlgButtonChecked(int, int);
__declspec(dllimport) int __stdcall ReleaseDC(int, int);
__declspec(dllimport) int __stdcall SetWindowTextA(int, int);

int __stdcall chat_options_dialog(int handle, int param_2, int param_3, int param_4)
{
#pragma pack(push, 1)
    struct {
        int team;
        int local_2c;
        int local_28;
        int local_24;
        int local_20;
        int local_1c;
        int local_18;
        int local_14;
        int local_10;
        int local_c;
        char local_8;
        char pad_1[3];
        int dc;
    } _f;
#pragma pack(pop)

    _f.local_2c = 0x40b;
    _f.local_28 = 0x40c;
    _f.local_24 = 0x40d;
    _f.local_20 = 0x40e;
    _f.local_1c = 0x40f;
    _f.local_18 = 0x410;
    _f.local_14 = 0x411;
    _f.local_10 = 0x3f2;
    _f.local_c = 0x3f6;
    switch (param_2) {
    case 0x110:
        centre_window(handle, main_window);
        for (_f.team = 0; _f.team < 4; _f.team++) {
            if (((&network_players)[0] + 0) <= _f.team || ((&network_player)[0] + 0) == _f.team) {
                CheckDlgButton(handle, _f.team + 0x405, 2);
            }
            else {
                if ((1 << _f.team & DAT_0071b970) != 0) {
                    CheckDlgButton(handle, _f.team + 0x405, 1);
                }
                else {
                    CheckDlgButton(handle, _f.team + 0x405, 0);
                }
            }
            if (((&network_players)[0] + 0) > _f.team) {
                SetWindowTextA(GetDlgItem(handle, _f.team + 0x405), (int)(team_names + teams[_f.team].name * 0x14));
            }
        }
        if (DAT_0071b958 != 0) {
            CheckDlgButton(handle, 0x3f3, 1);
        }
        if (DAT_0071b95c != 0) {
            CheckDlgButton(handle, 0x409, 1);
        }
        if (DAT_0071b960 != 0) {
            CheckDlgButton(handle, 0x3f4, 1);
        }
        if (DAT_0071b968 != 0) {
            CheckDlgButton(handle, 0x3f5, 1);
        }
        if (DAT_0071b964 != 0) {
            CheckDlgButton(handle, 0x40a, 1);
        }
        if (DAT_0071b96c != 0) {
            CheckDlgButton(handle, 0x3f8, 1);
        }
        for (_f.team = 0; _f.team < 9; _f.team++) {
            CheckDlgButton(handle, *(int *)((char *)&_f.local_2c + _f.team * 4), 0);
        }
        if (DAT_0071b954 != 0) {
            CheckDlgButton(handle, *(int *)((char *)(((char *)&_f - 0x1cc)) + DAT_0071b950 * 4), 1);
        }
        else {
            CheckDlgButton(handle, 0x3f6, 1);
        }
        return 1;
    case 0xf:
        _f.dc = GetDC(handle);
        ReleaseDC(handle, _f.dc);
        return 0;
    case 0x111:
        switch ((unsigned int)param_3) {
        case 0x405:
        case 0x406:
        case 0x407:
        case 0x408:
            if (((&network_player)[0] + 0) == param_3 - 0x405) {
                return 0;
            }
            if (((&network_players)[0] + 0u) <= param_3 - 0x405) {
                return 0;
            }
            CheckDlgButton(handle, param_3, IsDlgButtonChecked(handle, param_3) == 0 ? 1 : 0);
            break;
        case 1:
            _f.local_8 = 0;
            for (_f.team = 0; ((&network_players)[0] + 0) > _f.team; _f.team++) {
                if (IsDlgButtonChecked(handle, _f.team + 0x405) != 0) {
                    _f.local_8 = (unsigned char)_f.local_8 | 1 << _f.team;
                }
            }
            DAT_0071b970 = _f.local_8;
            if (IsDlgButtonChecked(handle, 0x3f3) != 0) {
                DAT_0071b958 = 1;
            }
            else {
                DAT_0071b958 = 0;
            }
            if (IsDlgButtonChecked(handle, 0x409) != 0) {
                DAT_0071b95c = 1;
            }
            else {
                DAT_0071b95c = 0;
            }
            if (IsDlgButtonChecked(handle, 0x3f4) != 0) {
                DAT_0071b960 = 1;
            }
            else {
                DAT_0071b960 = 0;
            }
            if (IsDlgButtonChecked(handle, 0x3f5) != 0) {
                DAT_0071b968 = 1;
            }
            else {
                DAT_0071b968 = 0;
            }
            if (IsDlgButtonChecked(handle, 0x40a) != 0) {
                DAT_0071b964 = 1;
            }
            else {
                DAT_0071b964 = 0;
            }
            if (IsDlgButtonChecked(handle, 0x3f8) != 0) {
                DAT_0071b96c = 1;
            }
            else {
                DAT_0071b96c = 0;
            }
            DAT_0071b954 = 1;
            for (_f.team = 0; _f.team < 9; _f.team++) {
                if (IsDlgButtonChecked(handle, *(int *)((char *)&_f.local_2c + _f.team * 4)) != 0) {
                    if (_f.team == 8) {
                        DAT_0071b954 = 0;
                    }
                    else {
                        DAT_0071b950 = _f.team + 0x74;
                    }
                    break;
                }
            }
        case 2:
            EndDialog(handle, 1);
            return 1;
        case 3:
            ;
        }
        break;
    }
    return 0;
}
