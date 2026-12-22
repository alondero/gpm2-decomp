// MATCH: exact
// Oracle function at virtual address 0x004ac150.

extern int DAT_0053e1ac;
extern char DAT_0053e258[];
extern int network_player;
extern int network_mode;
extern int DAT_0061b264;
extern int DAT_0061b338;
extern short DAT_0061b33c;
extern char session_type[];
extern short two_cars_view_on;
extern char text_buffer[];
extern char game_folder[];
extern char title_buffer[];
extern int game_drive;
extern char ui_mode;
extern int main_window;
extern int app_instance;
extern char DAT_00718cc8[];
extern char DAT_00718fe0[];
extern char DAT_00718ff4[];
extern char DAT_00718ffc[];
extern char DAT_00719004[];
extern char DAT_00719018[];
extern char DAT_00719030[];
extern int DAT_0071b630;
extern int close_panel();
extern int FUN_004078a0();
extern int FUN_004078d0();
extern int load_team_logo();
extern int show_message();
extern int stop_race_clock();
extern int FUN_004a8720();
extern int FUN_004accc0();
extern int FUN_004ad080();
extern int ask_open_name();
extern int ask_save_name();
extern int read_save_file();
extern int write_save_file();
extern int add_gps_extension();
extern int compress_file();
extern int expand_file();
extern int close_windows();
extern int send_packet();
extern int set_cursor();
extern int FUN_0050a340();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int _chdir();
extern int _chdrive();
extern int sprintf();
extern int strcmp();
extern int strcpy();
extern int strrchr();

int save_or_load(int param_1, int param_2)
{
#pragma pack(push, 1)
    struct {
        int local_1d0;
        int local_1cc;
        int local_1c8;
        int local_1c4;
        int local_1c0;
        int local_1bc;
        int local_1b8;
        int local_1b4;
        int local_1b0;
        int local_1ac;
        int local_1a8;
        int local_1a4;
        char local_1a0[200];
        int local_d8;
        char local_d4[200];
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_d8 = 4;
    _f.local_c = 0;
    _f.local_8 = *(unsigned char *)session_type;
    _f.local_4 = 1;
    FUN_004078a0();
    if (*(unsigned char *)session_type != 0 && param_1 == 1) {
        param_1 = 0x80;
    }
    if (param_1 == 9 || param_1 == 0x400) {
        _f.local_4 = 0;
        param_1 = 8;
    }
    add_gps_extension("none");
    if (strcmp("none", (int)DAT_00718fe0) == 0) {
        sprintf((int)_f.local_1a0, "%s\\savegame", (int)game_folder);
    }
    else {
        strcpy((int)_f.local_1a0, "none");
        if (strrchr((int)_f.local_1a0, 0x5c) != 0) {
            _f.local_1a4 = strrchr((int)_f.local_1a0, 0x5c);
            *(char *)(_f.local_1a4) = 0;
        }
    }
    _chdir((int)_f.local_1a0);
    _chdrive(DAT_0061b264);
    if (param_2 == 0 || *(char *)(param_2) == 0) {
        _f.local_c = 1;
        switch (param_1) {
        case 1:
        case 4:
        case 8:
        case 0x20:
        case 0x40:
        case 0x80:
            _chdrive(DAT_0061b264);
            _chdir("none");
            if (strcmp("none", (int)DAT_00718ff4) == 0) {
                strcpy((int)DAT_00718cc8, (int)DAT_00718ffc);
                _chdir((int)DAT_00719004);
            }
            else {
                strcpy((int)DAT_00718cc8, "none");
            }
            break;
        case 2:
        case 0x10:
            _chdrive(DAT_0061b338);
            _chdir("*.gcf");
            strcpy((int)DAT_00718cc8, "*.gcf");
            break;
        case 0x100:
        case 0x200:
            strcpy((int)DAT_00718cc8, "*.csu");
            break;
        }
    }
    else {
        strcpy((int)DAT_00718cc8, param_2);
    }
    if (param_1 == 4) {
        if (strcmp("none", (int)DAT_00719018) != 0) {
            _f.local_c = 0;
        }
        else {
            _f.local_c = 1;
        }
    }
    FUN_004ad080(main_window, param_1);
    if (_f.local_c == 1) {
        switch (param_1) {
        case 1:
        case 2:
        case 4:
        case 0x40:
        case 0x80:
        case 0x100:
            if (ask_save_name(main_window, (int)DAT_00718cc8, (int)DAT_0053e258) == 0) {
                param_1 = 0;
            }
            else {
                strcpy((int)DAT_00718cc8, DAT_0053e1ac);
            }
            break;
        case 8:
        case 0x10:
        case 0x20:
        case 0x200:
            if (ask_open_name(main_window, (int)DAT_00718cc8, (int)DAT_0053e258) == 0) {
                param_1 = 0;
            }
            else {
                strcpy((int)DAT_00718cc8, DAT_0053e1ac);
            }
            break;
        }
    }
    switch (param_1) {
    case 1:
    case 4:
    case 0x80:
        sprintf((int)_f.local_d4, "%s\\squash.sss", (int)game_folder);
        _f.local_d8 = write_save_file((int)_f.local_d4, param_1, _f.local_c);
        if (_f.local_d8 == 0) {
            if (compress_file((int)_f.local_d4, (int)DAT_00718cc8) == 0) {
                _f.local_d8 = 1;
            }
            else {
                _f.local_d8 = 0;
            }
        }
        if (_f.local_d8 == 0 && _f.local_c != 0) {
            strcpy("none", (int)DAT_00718cc8);
        }
        if (_f.local_c == 1 || param_1 == 4) {
            if (_f.local_d8 == 0) {
                LoadStringA(app_instance, 0x1175, (int)title_buffer, 0xff);
                _f.local_1a8 = (int)title_buffer;
                LoadStringA(app_instance, 0x2409, (int)text_buffer, 0xff);
                _f.local_1ac = (int)text_buffer;
                show_message(main_window, _f.local_1ac, _f.local_1a8, 0);
            }
            else {
                LoadStringA(app_instance, 0x1175, (int)title_buffer, 0xff);
                _f.local_1b0 = (int)title_buffer;
                LoadStringA(app_instance, 0x240a, (int)text_buffer, 0xff);
                _f.local_1b4 = (int)text_buffer;
                show_message(main_window, _f.local_1b4, _f.local_1b0, 0);
            }
            if (param_1 == 4) {
                param_1 = 1;
            }
        }
        break;
    case 2:
    case 0x40:
    case 0x100:
        _f.local_d8 = write_save_file((int)DAT_00718cc8, param_1, _f.local_c);
        if (_f.local_c == 1 || param_1 == 4) {
            if (_f.local_d8 == 0) {
                LoadStringA(app_instance, 0x1175, (int)title_buffer, 0xff);
                _f.local_1b8 = (int)title_buffer;
                LoadStringA(app_instance, 0x2409, (int)text_buffer, 0xff);
                _f.local_1bc = (int)text_buffer;
                show_message(main_window, _f.local_1bc, _f.local_1b8, 0);
            }
            else {
                LoadStringA(app_instance, 0x1175, (int)title_buffer, 0xff);
                _f.local_1c0 = (int)title_buffer;
                LoadStringA(app_instance, 0x240a, (int)text_buffer, 0xff);
                _f.local_1c4 = (int)text_buffer;
                show_message(main_window, _f.local_1c4, _f.local_1c0, 0);
            }
            if (param_1 == 4) {
                param_1 = 1;
            }
        }
        break;
    case 8:
        sprintf((int)_f.local_d4, (int)DAT_00719030, (int)game_folder);
        _f.local_d8 = expand_file((int)DAT_00718cc8, (int)_f.local_d4);
        if (_f.local_d8 != 0) {
            _f.local_d8 = read_save_file((int)_f.local_d4, param_1, _f.local_c);
            if (_f.local_d8 == 0) {
                if (ui_mode == 0xa) {
                    close_panel(4);
                }
                if (_f.local_c != 0) {
                    strcpy("none", (int)DAT_00718cc8);
                }
            }
            else {
                if ((DAT_0061b33c == 0 && network_mode == 0) || (DAT_0061b33c == 1 && network_mode != 0)) {
                    LoadStringA(app_instance, 0x17b4, (int)title_buffer, 0xff);
                    _f.local_1c8 = (int)title_buffer;
                    LoadStringA(app_instance, 0x17b3, (int)text_buffer, 0xff);
                    _f.local_1cc = (int)text_buffer;
                    show_message(main_window, _f.local_1cc, _f.local_1c8, 0);
                }
            }
        }
        break;
    case 0x10:
    case 0x20:
    case 0x200:
        _f.local_d8 = read_save_file((int)DAT_00718cc8, param_1, _f.local_c);
        break;
    }
    _chdrive(game_drive);
    _chdir((int)game_folder);
    if (param_1 == 8) {
        load_team_logo();
    }
    if (_f.local_d8 == 0 && param_1 == 8 && _f.local_4 != 0) {
        close_windows();
        set_cursor(0x7f00);
        if (*(unsigned char *)session_type != 0) {
            FUN_004a8720();
        }
        if (network_mode != 0 && network_player == 0) {
            send_packet(0x76, 0, 0xfe, 0, (int)session_type, 1);
        }
        FUN_004accc0();
        if (network_mode != 0 && network_mode == 2 && *(unsigned char *)session_type != 0 && two_cars_view_on != 0) {
            stop_race_clock();
        }
        if (network_mode == 0) {
            LoadStringA(app_instance, 0x3b86, (int)text_buffer, 0xff);
            _f.local_1d0 = (int)text_buffer;
            show_message(main_window, _f.local_1d0, "Grand Prix Manager 2", 0);
        }
    }
    if (param_1 == 1 || param_1 == 4 || param_1 == 0x80 || param_1 == 0) {
        if (network_mode != 0 && network_player == 0 && network_mode == 2 && _f.local_d8 == 0 && _f.local_c != 0) {
            FUN_0050a340(0xfe, 1, 0, 0);
        }
        FUN_004078d0();
    }
    DAT_0071b630 = 0;
    _chdrive(DAT_0061b264);
    _chdir((int)game_folder);
    return _f.local_d8;
}
