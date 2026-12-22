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

int write_save_file(int param_1, int param_2, int param_3)
{
#pragma pack(push, 1)
    struct {
        int local_48;
        int local_44;
        char local_40[64];
    } _f;
#pragma pack(pop)

    *(struct block_63 *)_f.local_40 = *(struct block_63 *)DAT_00719158;
    _f.local_44 = _lcreat(param_1, 0);
    if (_f.local_44 == -1) {
        return 1;
    }
    if (param_2 == 0x100) {
        _f.local_48 = FUN_004b2080(_f.local_44);
        strcpy((int)(teams[player_team].setup_name[page_choice_2]), param_1);
    }
    else {
        if (session_type == 0 && (param_2 == 1 || param_2 == 0x80 || param_2 == 4)) {
            if (FUN_004afd40(_f.local_44) != 0) {
                _f.local_48 = FUN_004b00d0(_f.local_44);
            }
            if (param_3 != 0) {
                strcpy("none", param_1);
            }
        }
        else {
            if (param_2 == 2) {
                _f.local_48 = FUN_004ae600(_f.local_44);
                if (param_3 != 0) {
                    strcpy("*.gcf", param_1);
                }
            }
            else {
                if (param_2 == 0x40) {
                    FUN_004b07a0(_f.local_44);
                }
                else {
                    if (param_2 == 0x80 || session_type != 0) {
                        _f.local_48 = 0;
                        if (FUN_004afd40(_f.local_44) != 0 && FUN_004b00d0(_f.local_44) != 0 && write_race_state(_f.local_44) != 0) {
                            if (param_3 != 0) {
                                strcpy("none", param_1);
                            }
                            _f.local_48 = 1;
                        }
                    }
                }
            }
        }
    }
    if (_f.local_48 == 0 || _lwrite(_f.local_44, (int)_f.local_40, strlen((int)_f.local_40) + 1) == -1) {
        _lclose(_f.local_44);
        return 2;
    }
    if (_lclose(_f.local_44) == -1) {
        return 2;
    }
    return 0;
}
