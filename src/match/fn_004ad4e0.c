// MATCH: exact
// Oracle function at virtual address 0x004ad4e0.

#include "team.h"

extern unsigned char session_type;
extern int page_choice_2;
extern char text_buffer[];
extern short player_team;
extern char title_buffer[];
extern int main_window;
extern int app_instance;
extern char DAT_00719118[];
extern int show_message();
extern int FUN_004adb60();
extern int FUN_004af1d0();
extern int FUN_004af9c0();
extern int FUN_004b05b0();
extern int read_race_state();
extern int FUN_004b20e0();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
__declspec(dllimport) int __stdcall _lclose(int);
__declspec(dllimport) int __stdcall _llseek(int, int, int);
__declspec(dllimport) int __stdcall _lopen(int, int);
__declspec(dllimport) int __stdcall _lread(int, int, int);
extern int strcmp();
extern int strcpy();
extern int strlen();
extern int strncmp();
struct block_63 { char bytes[63]; };

int read_save_file(int param_1, int param_2, int param_3)
{
#pragma pack(push, 1)
    struct {
        int local_b4;
        int local_b0;
        int local_ac;
        char local_a8[64];
        int local_68;
        char local_64[100];
    } _f;
#pragma pack(pop)

    *(struct block_63 *)_f.local_a8 = *(struct block_63 *)DAT_00719118;
    _f.local_68 = 0;
    _f.local_ac = _lopen(param_1, 0x10);
    if (_f.local_ac == -1) {
        return 1;
    }
    if (param_2 == 8) {
        _f.local_68 = FUN_004af1d0(_f.local_ac);
        if (_f.local_68 == 1) {
            FUN_004af9c0(_f.local_ac);
            _lread(_f.local_ac, (int)_f.local_64, 3);
            if (strncmp((int)_f.local_64, (int)_f.local_a8, 3) == 0) {
                session_type = 0;
            }
            _llseek(_f.local_ac, -3, 1);
            if (session_type != 0) {
                read_race_state(_f.local_ac);
            }
            if (param_3 != 0) {
                strcpy("none", param_1);
            }
        }
    }
    else {
        if (param_2 == 0x10) {
            _f.local_68 = FUN_004adb60(_f.local_ac);
            if (_f.local_68 != 0 && param_3 != 0) {
                strcpy("*.gcf", param_1);
            }
        }
        else {
            if (param_2 == 0x20) {
                _f.local_68 = FUN_004b05b0(_f.local_ac);
            }
            else {
                if (param_2 == 0x200) {
                    _f.local_68 = FUN_004b20e0(_f.local_ac);
                    if (_f.local_68 != 0) {
                        strcpy((int)(teams[player_team].setup_name[page_choice_2]), param_1);
                    }
                }
            }
        }
    }
    if (_f.local_68 == 0) {
        _lclose(_f.local_ac);
        return 2;
    }
    if (param_2 != 0x20 && param_2 != 0x200) {
        _lread(_f.local_ac, (int)_f.local_64, strlen((int)_f.local_a8) + 1);
        if (strcmp((int)_f.local_64, (int)_f.local_a8) != 0) {
            LoadStringA(app_instance, 0x17b2, (int)title_buffer, 0xff);
            _f.local_b0 = (int)title_buffer;
            LoadStringA(app_instance, 0x17b1, (int)text_buffer, 0xff);
            _f.local_b4 = (int)text_buffer;
            show_message(main_window, _f.local_b4, _f.local_b0, 0);
            _lclose(_f.local_ac);
            return 2;
        }
    }
    if (_lclose(_f.local_ac) == -1) {
        return 2;
    }
    return 0;
}
