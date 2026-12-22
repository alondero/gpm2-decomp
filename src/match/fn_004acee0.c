// MATCH: exact
// Oracle function at virtual address 0x004acee0.

#define WIN32_LEAN_AND_MEAN
#define _chdir _chdir_hidden
#define _chdrive _chdrive_hidden
#define strcmp strcmp_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef _chdir
#undef _chdrive
#undef strcmp
#undef strcpy

extern unsigned char DAT_0053e258;
extern unsigned char DAT_006dd3f0;
extern unsigned int DAT_006e8ee8;
extern unsigned int DAT_006e932c;
extern unsigned char DAT_00718dd0;
extern unsigned char DAT_007190a0;
extern char s___gcf_00718ed8[];
extern char s___gps_00718cc8[];
extern char s___gps_007190a8[];
extern char s_tmp_back_zzz_007190b0[];
extern char s_tmp_back_zzz_007190c0[];
int FUN_004ad080(unsigned int param_1, int param_2);
int FUN_004ad420(unsigned int param_1, unsigned int param_2, unsigned int param_3);
unsigned int FUN_004ad4e0(LPCSTR param_1, int param_2, int param_3);
unsigned int FUN_004ad7e0(LPCSTR param_1, int param_2, int param_3);
int _chdir();
int _chdrive();
int strcmp();
int strcpy();

int FUN_004acee0(int param_1)
{
    int local_8;

    local_8 = 4;
    if (param_1 == 8) {
        if (strcmp(&DAT_00718dd0, &DAT_007190a0) != 0) {
            strcpy(s___gps_00718cc8, &DAT_00718dd0);
        }
        else {
            strcpy(s___gps_00718cc8, s___gps_007190a8);
        }
    }
    else {
        strcpy(s___gps_00718cc8, s___gcf_00718ed8);
    }
    if (param_1 != 2) {
        _chdrive(DAT_006e8ee8);
        _chdir(&DAT_00718dd0);
    }
    else {
        _chdrive(DAT_006e8ee8);
        _chdir(s___gcf_00718ed8);
    }
    FUN_004ad080(DAT_006e932c, param_1);
    if (FUN_004ad420(DAT_006e932c, s___gps_00718cc8, &DAT_0053e258) != 0) {
        FUN_004ad7e0(s_tmp_back_zzz_007190b0, 1, 0);
        local_8 = FUN_004ad4e0(s___gps_00718cc8, param_1, 0);
        if (local_8 != 0) {
            _chdrive(DAT_006e8ee8);
            _chdir(&DAT_006dd3f0);
            local_8 = FUN_004ad4e0(s_tmp_back_zzz_007190c0, 8, 0);
            if (local_8 != 0) {
                MessageBeep(0);
            }
        }
    }
    else {
        local_8 = 2;
    }
    _chdrive(DAT_006e8ee8);
    _chdir(&DAT_006dd3f0);
    return local_8;
}
