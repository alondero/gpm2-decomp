// MATCH: exact
// Oracle function at virtual address 0x00505fb0.

#include "team.h"

extern int network_player;
extern int network_players;
extern char team_names[];
extern int main_window;
extern int chat_key;
extern int chat_key_is_on;
extern int chat_to_top_on_message;
extern int chat_ping_on_message;
extern int chat_centre_on_message;
extern int chat_to_back_after_sending;
extern int chat_ping_after_sending;
extern int chat_is_centred;
extern unsigned char chat_targets;
extern int centre_window();
__declspec(dllimport) int __stdcall CheckDlgButton(int, int, int);
__declspec(dllimport) int __stdcall EndDialog(int, int);
__declspec(dllimport) int __stdcall GetDC(int);
__declspec(dllimport) int __stdcall GetDlgItem(int, int);
__declspec(dllimport) int __stdcall IsDlgButtonChecked(int, int);
__declspec(dllimport) int __stdcall ReleaseDC(int, int);
__declspec(dllimport) int __stdcall SetWindowTextA(int, int);

int __stdcall chat_options_dialog(int handle, int message, int wparam, int lparam)
{
#pragma pack(push, 1)
    struct {
        int team;
        int check_boxes[9];
        char targets;
        char pad_1[3];
        int dc;
    } _f;
#pragma pack(pop)

    _f.check_boxes[0] = 0x40b;
    _f.check_boxes[1] = 0x40c;
    _f.check_boxes[2] = 0x40d;
    _f.check_boxes[3] = 0x40e;
    _f.check_boxes[4] = 0x40f;
    _f.check_boxes[5] = 0x410;
    _f.check_boxes[6] = 0x411;
    _f.check_boxes[7] = 0x3f2;
    _f.check_boxes[8] = 0x3f6;
    switch (message) {
    case 0x110:
        centre_window(handle, main_window);
        for (_f.team = 0; _f.team < 4; _f.team++) {
            if (((&network_players)[0] + 0) <= _f.team || ((&network_player)[0] + 0) == _f.team) {
                CheckDlgButton(handle, _f.team + 0x405, 2);
            }
            else {
                if ((1 << _f.team & chat_targets) != 0) {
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
        if (chat_to_top_on_message != 0) {
            CheckDlgButton(handle, 0x3f3, 1);
        }
        if (chat_ping_on_message != 0) {
            CheckDlgButton(handle, 0x409, 1);
        }
        if (chat_centre_on_message != 0) {
            CheckDlgButton(handle, 0x3f4, 1);
        }
        if (chat_ping_after_sending != 0) {
            CheckDlgButton(handle, 0x3f5, 1);
        }
        if (chat_to_back_after_sending != 0) {
            CheckDlgButton(handle, 0x40a, 1);
        }
        if (chat_is_centred != 0) {
            CheckDlgButton(handle, 0x3f8, 1);
        }
        for (_f.team = 0; _f.team < 9; _f.team++) {
            CheckDlgButton(handle, _f.check_boxes[_f.team], 0);
        }
        if (chat_key_is_on != 0) {
            CheckDlgButton(handle, *(int *)((char *)(((char *)&_f - 0x1cc)) + chat_key * 4), 1);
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
        switch ((unsigned int)wparam) {
        case 0x405:
        case 0x406:
        case 0x407:
        case 0x408:
            if (((&network_player)[0] + 0) == wparam - 0x405) {
                return 0;
            }
            if (((&network_players)[0] + 0u) <= wparam - 0x405) {
                return 0;
            }
            CheckDlgButton(handle, wparam, IsDlgButtonChecked(handle, wparam) == 0 ? 1 : 0);
            break;
        case 1:
            _f.targets = 0;
            for (_f.team = 0; ((&network_players)[0] + 0) > _f.team; _f.team++) {
                if (IsDlgButtonChecked(handle, _f.team + 0x405) != 0) {
                    _f.targets = (unsigned char)_f.targets | 1 << _f.team;
                }
            }
            chat_targets = _f.targets;
            if (IsDlgButtonChecked(handle, 0x3f3) != 0) {
                chat_to_top_on_message = 1;
            }
            else {
                chat_to_top_on_message = 0;
            }
            if (IsDlgButtonChecked(handle, 0x409) != 0) {
                chat_ping_on_message = 1;
            }
            else {
                chat_ping_on_message = 0;
            }
            if (IsDlgButtonChecked(handle, 0x3f4) != 0) {
                chat_centre_on_message = 1;
            }
            else {
                chat_centre_on_message = 0;
            }
            if (IsDlgButtonChecked(handle, 0x3f5) != 0) {
                chat_ping_after_sending = 1;
            }
            else {
                chat_ping_after_sending = 0;
            }
            if (IsDlgButtonChecked(handle, 0x40a) != 0) {
                chat_to_back_after_sending = 1;
            }
            else {
                chat_to_back_after_sending = 0;
            }
            if (IsDlgButtonChecked(handle, 0x3f8) != 0) {
                chat_is_centred = 1;
            }
            else {
                chat_is_centred = 0;
            }
            chat_key_is_on = 1;
            for (_f.team = 0; _f.team < 9; _f.team++) {
                if (IsDlgButtonChecked(handle, _f.check_boxes[_f.team]) != 0) {
                    if (_f.team == 8) {
                        chat_key_is_on = 0;
                    }
                    else {
                        chat_key = _f.team + 0x74;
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
