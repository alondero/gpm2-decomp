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
extern unsigned char game_folder;
extern unsigned int game_drive;
extern unsigned int main_window;
extern unsigned char DAT_00718dd0;
extern unsigned char DAT_007190a0;
extern char s___gcf_00718ed8[];
extern char s___gps_00718cc8[];
extern char s___gps_007190a8[];
extern char s_tmp_back_zzz_007190b0[];
extern char s_tmp_back_zzz_007190c0[];
int set_file_filters(unsigned int handle, int mode);
int ask_open_name(unsigned int handle, unsigned int param_2, unsigned int param_3);
unsigned int read_save_file(LPCSTR name, int mode, int param_3);
unsigned int write_save_file(LPCSTR name, int mode, int param_3);
int _chdir();
int _chdrive();
int strcmp();
int strcpy();

int choose_file(int mode)
{
    int result;

    result = 4;
    if (mode == 8) {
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
    if (mode != 2) {
        _chdrive(game_drive);
        _chdir(&DAT_00718dd0);
    }
    else {
        _chdrive(game_drive);
        _chdir(s___gcf_00718ed8);
    }
    set_file_filters(main_window, mode);
    if (ask_open_name(main_window, s___gps_00718cc8, &DAT_0053e258) != 0) {
        write_save_file(s_tmp_back_zzz_007190b0, 1, 0);
        result = read_save_file(s___gps_00718cc8, mode, 0);
        if (result != 0) {
            _chdrive(game_drive);
            _chdir(&game_folder);
            result = read_save_file(s_tmp_back_zzz_007190c0, 8, 0);
            if (result != 0) {
                MessageBeep(0);
            }
        }
    }
    else {
        result = 2;
    }
    _chdrive(game_drive);
    _chdir(&game_folder);
    return result;
}
