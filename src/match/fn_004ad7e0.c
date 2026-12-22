// MATCH: exact
// Oracle function at virtual address 0x004ad7e0.

#include "team.h"

extern char last_custom_file_name[];
extern char last_file_name[];
extern unsigned char session_type;
extern int page_choice_2;
extern short player_team;
extern int write_game();
extern int write_link_game();
extern int write_game_data();
extern int FUN_004b07a0();
extern int write_race_state();
extern int write_car_setup();
__declspec(dllimport) int __stdcall _lclose(int);
__declspec(dllimport) int __stdcall _lcreat(int, int);
__declspec(dllimport) int __stdcall _lwrite(int, int, int);
extern int strcpy();
extern int strlen();
struct block_63 { char bytes[63]; };

int write_save_file(int name, int mode, int show_errors)
{
    char local_40[64];
    int local_6;
    int this_file;

    *(struct block_63 *)local_40 = *(struct block_63 *)"GPM: Written by Steven Goodwin - (C) 1995 Edcom Ltd/Microprose";
    this_file = _lcreat(name, 0);
    if (this_file == -1) {
        return 1;
    }
    if (mode == 0x100) {
        local_6 = write_car_setup(this_file);
        strcpy((int)(teams[player_team].setup_name[page_choice_2]), name);
    }
    else {
        if (session_type == 0 && (mode == 1 || mode == 0x80 || mode == 4)) {
            if (write_link_game(this_file) != 0) {
                local_6 = write_game_data(this_file);
            }
            if (show_errors != 0) {
                strcpy(last_file_name, name);
            }
        }
        else {
            if (mode == 2) {
                local_6 = write_game(this_file);
                if (show_errors != 0) {
                    strcpy(last_custom_file_name, name);
                }
            }
            else {
                if (mode == 0x40) {
                    FUN_004b07a0(this_file);
                }
                else {
                    if (mode == 0x80 || session_type != 0) {
                        local_6 = 0;
                        if (write_link_game(this_file) != 0 && write_game_data(this_file) != 0 && write_race_state(this_file) != 0) {
                            if (show_errors != 0) {
                                strcpy(last_file_name, name);
                            }
                            local_6 = 1;
                        }
                    }
                }
            }
        }
    }
    if (local_6 == 0 || _lwrite(this_file, (int)local_40, strlen((int)local_40) + 1) == -1) {
        _lclose(this_file);
        return 2;
    }
    if (_lclose(this_file) == -1) {
        return 2;
    }
    return 0;
}
