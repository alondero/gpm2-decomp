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

int read_save_file(int name, int mode, int param_3)
{
#pragma pack(push, 1)
    struct {
        int text;
        int title;
        int file;
        char text_2[64];
        int local_68;
        char buffer[100];
    } _f;
#pragma pack(pop)

    *(struct block_63 *)_f.text_2 = *(struct block_63 *)DAT_00719118;
    _f.local_68 = 0;
    _f.file = _lopen(name, 0x10);
    if (_f.file == -1) {
        return 1;
    }
    if (mode == 8) {
        _f.local_68 = FUN_004af1d0(_f.file);
        if (_f.local_68 == 1) {
            FUN_004af9c0(_f.file);
            _lread(_f.file, (int)_f.buffer, 3);
            if (strncmp((int)_f.buffer, (int)_f.text_2, 3) == 0) {
                session_type = 0;
            }
            _llseek(_f.file, -3, 1);
            if (session_type != 0) {
                read_race_state(_f.file);
            }
            if (param_3 != 0) {
                strcpy("none", name);
            }
        }
    }
    else {
        if (mode == 0x10) {
            _f.local_68 = FUN_004adb60(_f.file);
            if (_f.local_68 != 0 && param_3 != 0) {
                strcpy("*.gcf", name);
            }
        }
        else {
            if (mode == 0x20) {
                _f.local_68 = FUN_004b05b0(_f.file);
            }
            else {
                if (mode == 0x200) {
                    _f.local_68 = FUN_004b20e0(_f.file);
                    if (_f.local_68 != 0) {
                        strcpy((int)(teams[player_team].setup_name[page_choice_2]), name);
                    }
                }
            }
        }
    }
    if (_f.local_68 == 0) {
        _lclose(_f.file);
        return 2;
    }
    if (mode != 0x20 && mode != 0x200) {
        _lread(_f.file, (int)_f.buffer, strlen((int)_f.text_2) + 1);
        if (strcmp((int)_f.buffer, (int)_f.text_2) != 0) {
            LoadStringA(app_instance, 0x17b2, (int)title_buffer, 0xff);
            _f.title = (int)title_buffer;
            LoadStringA(app_instance, 0x17b1, (int)text_buffer, 0xff);
            _f.text = (int)text_buffer;
            show_message(main_window, _f.text, _f.title, 0);
            _lclose(_f.file);
            return 2;
        }
    }
    if (_lclose(_f.file) == -1) {
        return 2;
    }
    return 0;
}
