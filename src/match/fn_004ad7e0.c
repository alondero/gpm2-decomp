// MATCH: exact
// Oracle function at virtual address 0x004ad7e0.

#include "team.h"

extern unsigned char session_type;
extern int page_choice_2;
extern short player_team;
extern char DAT_00719158[];
extern int FUN_004ae600();
extern int FUN_004afd40();
extern int FUN_004b00d0();
extern int FUN_004b07a0();
extern int write_race_state();
extern int FUN_004b2080();
__declspec(dllimport) int __stdcall _lclose(int);
__declspec(dllimport) int __stdcall _lcreat(int, int);
__declspec(dllimport) int __stdcall _lwrite(int, int, int);
extern int strcpy();
extern int strlen();
struct block_63 { char bytes[63]; };

int write_save_file(int name, int mode, int param_3)
{
#pragma pack(push, 1)
    struct {
        int local_48;
        int file;
        char local_40[64];
    } _f;
#pragma pack(pop)

    *(struct block_63 *)_f.local_40 = *(struct block_63 *)DAT_00719158;
    _f.file = _lcreat(name, 0);
    if (_f.file == -1) {
        return 1;
    }
    if (mode == 0x100) {
        _f.local_48 = FUN_004b2080(_f.file);
        strcpy((int)(teams[player_team].setup_name[page_choice_2]), name);
    }
    else {
        if (session_type == 0 && (mode == 1 || mode == 0x80 || mode == 4)) {
            if (FUN_004afd40(_f.file) != 0) {
                _f.local_48 = FUN_004b00d0(_f.file);
            }
            if (param_3 != 0) {
                strcpy("none", name);
            }
        }
        else {
            if (mode == 2) {
                _f.local_48 = FUN_004ae600(_f.file);
                if (param_3 != 0) {
                    strcpy("*.gcf", name);
                }
            }
            else {
                if (mode == 0x40) {
                    FUN_004b07a0(_f.file);
                }
                else {
                    if (mode == 0x80 || session_type != 0) {
                        _f.local_48 = 0;
                        if (FUN_004afd40(_f.file) != 0 && FUN_004b00d0(_f.file) != 0 && write_race_state(_f.file) != 0) {
                            if (param_3 != 0) {
                                strcpy("none", name);
                            }
                            _f.local_48 = 1;
                        }
                    }
                }
            }
        }
    }
    if (_f.local_48 == 0 || _lwrite(_f.file, (int)_f.local_40, strlen((int)_f.local_40) + 1) == -1) {
        _lclose(_f.file);
        return 2;
    }
    if (_lclose(_f.file) == -1) {
        return 2;
    }
    return 0;
}
