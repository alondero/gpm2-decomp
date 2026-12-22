// MATCH: exact
// Oracle function at virtual address 0x0047cfa0.

#include "team.h"

extern int DAT_0058ac00;
extern int DAT_0058ac04;
extern int DAT_0058ac08;
extern int DAT_0067dc3c;
extern int DAT_00690a00;
extern char DAT_00692f9c[];
extern int DAT_006973c0;
extern int DAT_0069c99c;
extern char DAT_006b3d28;
extern char text_buffer[];
extern short player_team;
extern char text_colour;
extern char DAT_006e574c[];
extern char title_buffer[];
extern char ui_mode;
extern int main_window;
extern int app_instance;
extern int panel_flags;
extern int panel_control;
extern int DAT_00715094;
extern int active_control;
extern char DAT_00718240[];
extern int FUN_00407920();
extern int FUN_00409dc0();
extern int FUN_0040b0a0();
extern int FUN_0044d760();
extern int FUN_0044fce0();
extern int FUN_00450ad0();
extern int FUN_0047c780();
extern int FUN_0047c8c0();
extern int FUN_0047cad0();
extern int FUN_0047ccf0();
extern int FUN_0047d350();
extern int FUN_0047d490();
extern int FUN_0047da40(int, int, int, char);
extern int FUN_0047e7d0();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
__declspec(dllimport) int __stdcall ReleaseCapture(void);

void FUN_0047cfa0(void)
{
#pragma pack(push, 1)
    struct {
        int local_24;
        int local_20;
        int local_1c;
        int local_18;
        int local_14;
        int local_10;
        char local_c;
        char pad_1[3];
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    switch (active_control) {
    case 0:
        FUN_00409dc0(0);
        return;
    case 1:
        FUN_00407920();
        if (DAT_0067dc3c == 1) {
            FUN_0047e7d0();
        }
        else {
            FUN_0040b0a0();
        }
        return;
    default:
        if (ui_mode == 0xa) {
            _f.local_10 = *(int *)(DAT_006e574c + (panel_control << 6));
        }
        else {
            _f.local_10 = *(int *)(DAT_00692f9c + (active_control << 6));
        }
        if (_f.local_10 >= 0x64) {
            FUN_00450ad0();
            return;
        }
        text_colour = 0xb;
        if (ui_mode == 0xa) {
            if (DAT_00715094 == 3) {
                _f.local_14 = 1;
            }
            else {
                _f.local_14 = 0;
            }
        }
        else {
            if (DAT_006973c0 == 3) {
                _f.local_14 = 1;
            }
            else {
                _f.local_14 = 0;
            }
        }
        if (_f.local_14 != 0) {
        }
        else {
            if (ui_mode == 0xa) {
                if (DAT_00715094 == 1) {
                    _f.local_18 = 1;
                }
                else {
                    _f.local_18 = 0;
                }
            }
            else {
                if (DAT_006973c0 == 1) {
                    _f.local_18 = 1;
                }
                else {
                    _f.local_18 = 0;
                }
            }
            if (_f.local_18 != 0) {
                _f.local_4 = DAT_0069c99c;
                if (ui_mode == 0xa) {
                    DAT_0069c99c = *(int *)(DAT_006e574c + (panel_control << 6));
                }
                else {
                    DAT_0069c99c = *(int *)(DAT_00692f9c + (active_control << 6));
                }
                FUN_0047ccf0(_f.local_4, 0, 1);
                FUN_0047ccf0(DAT_0069c99c, 1, 1);
            }
            else {
                if (ui_mode == 0xa) {
                    _f.local_1c = panel_flags & 1;
                }
                else {
                    _f.local_1c = DAT_00690a00 & 1;
                }
                if (_f.local_1c != 0) {
                    DAT_00690a00 &= -2;
                    DAT_0058ac04 = DAT_00690a00;
                    DAT_00690a00 &= -5;
                    DAT_0058ac04 = DAT_00690a00;
                    ReleaseCapture();
                    if (teams[player_team].goods_state[DAT_0069c99c] != 0xff) {
                        FUN_0047d490(1);
                        LoadStringA(app_instance, 0x18c8, (int)title_buffer, 0xff);
                        _f.local_20 = (int)title_buffer;
                        LoadStringA(app_instance, 0x18c7, (int)text_buffer, 0xff);
                        _f.local_24 = (int)text_buffer;
                        FUN_0044d760(main_window, _f.local_24, _f.local_20, 0);
                    }
                    else {
                        _f.local_c = *(char *)(DAT_00718240 + DAT_0069c99c);
                        _f.local_8 = FUN_0047d350(player_team, DAT_0069c99c, (unsigned char)_f.local_c);
                        if (FUN_0047da40(player_team, DAT_0069c99c, _f.local_8, _f.local_c) != 0) {
                            DAT_006b3d28 = 1;
                            FUN_0047ccf0(DAT_0069c99c, 1, 1);
                            FUN_0047c780();
                            FUN_0047c8c0(1);
                            FUN_0047cad0(1);
                        }
                    }
                    active_control = FUN_0044fce0();
                    DAT_0058ac00 = active_control;
                    if (active_control != 0x270f) {
                        DAT_006973c0 = 1;
                        DAT_0058ac08 = DAT_006973c0;
                        FUN_0047cfa0();
                    }
                }
            }
        }
        return;
    }
}
