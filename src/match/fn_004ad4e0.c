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
    int local_9;
    char the_buffer[100];
    int this_title;
    int the_text;
    int the_file;
    char text[64];

    *(struct block_63 *)text = *(struct block_63 *)DAT_00719118;
    local_9 = 0;
    the_file = _lopen(name, 0x10);
    if (the_file == -1) {
        return 1;
    }
    if (mode == 8) {
        local_9 = FUN_004af1d0(the_file);
        if (local_9 == 1) {
            FUN_004af9c0(the_file);
            _lread(the_file, (int)the_buffer, 3);
            if (strncmp((int)the_buffer, (int)text, 3) == 0) {
                session_type = 0;
            }
            _llseek(the_file, -3, 1);
            if (session_type != 0) {
                read_race_state(the_file);
            }
            if (param_3 != 0) {
                strcpy("none", name);
            }
        }
    }
    else {
        if (mode == 0x10) {
            local_9 = FUN_004adb60(the_file);
            if (local_9 != 0 && param_3 != 0) {
                strcpy("*.gcf", name);
            }
        }
        else {
            if (mode == 0x20) {
                local_9 = FUN_004b05b0(the_file);
            }
            else {
                if (mode == 0x200) {
                    local_9 = FUN_004b20e0(the_file);
                    if (local_9 != 0) {
                        strcpy((int)(teams[player_team].setup_name[page_choice_2]), name);
                    }
                }
            }
        }
    }
    if (local_9 == 0) {
        _lclose(the_file);
        return 2;
    }
    if (mode != 0x20 && mode != 0x200) {
        _lread(the_file, (int)the_buffer, strlen((int)text) + 1);
        if (strcmp((int)the_buffer, (int)text) != 0) {
            LoadStringA(app_instance, 0x17b2, (int)title_buffer, 0xff);
            this_title = (int)title_buffer;
            LoadStringA(app_instance, 0x17b1, (int)text_buffer, 0xff);
            the_text = (int)text_buffer;
            show_message(main_window, the_text, this_title, 0);
            _lclose(the_file);
            return 2;
        }
    }
    if (_lclose(the_file) == -1) {
        return 2;
    }
    return 0;
}
