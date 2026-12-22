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

int save_or_load(int mode, int name)
{
#pragma pack(push, 1)
    struct {
        int text;
        int text_2;
        int title;
        int text_3;
        int title_2;
        int text_4;
        int title_3;
        int text_5;
        int title_4;
        int text_6;
        int title_5;
        int local_1a4;
        char text_7[200];
        int result;
        char text_8[200];
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.result = 4;
    _f.local_c = 0;
    _f.local_8 = *(unsigned char *)session_type;
    _f.local_4 = 1;
    FUN_004078a0();
    if (*(unsigned char *)session_type != 0 && mode == 1) {
        mode = 0x80;
    }
    if (mode == 9 || mode == 0x400) {
        _f.local_4 = 0;
        mode = 8;
    }
    add_gps_extension("none");
    if (strcmp("none", (int)DAT_00718fe0) == 0) {
        sprintf((int)_f.text_7, "%s\\savegame", (int)game_folder);
    }
    else {
        strcpy((int)_f.text_7, "none");
        if (strrchr((int)_f.text_7, 0x5c) != 0) {
            _f.local_1a4 = strrchr((int)_f.text_7, 0x5c);
            *(char *)(_f.local_1a4) = 0;
        }
    }
    _chdir((int)_f.text_7);
    _chdrive(DAT_0061b264);
    if (name == 0 || *(char *)(name) == 0) {
        _f.local_c = 1;
        switch (mode) {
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
        strcpy((int)DAT_00718cc8, name);
    }
    if (mode == 4) {
        if (strcmp("none", (int)DAT_00719018) != 0) {
            _f.local_c = 0;
        }
        else {
            _f.local_c = 1;
        }
    }
    FUN_004ad080(main_window, mode);
    if (_f.local_c == 1) {
        switch (mode) {
        case 1:
        case 2:
        case 4:
        case 0x40:
        case 0x80:
        case 0x100:
            if (ask_save_name(main_window, (int)DAT_00718cc8, (int)DAT_0053e258) == 0) {
                mode = 0;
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
                mode = 0;
            }
            else {
                strcpy((int)DAT_00718cc8, DAT_0053e1ac);
            }
            break;
        }
    }
    switch (mode) {
    case 1:
    case 4:
    case 0x80:
        sprintf((int)_f.text_8, "%s\\squash.sss", (int)game_folder);
        _f.result = write_save_file((int)_f.text_8, mode, _f.local_c);
        if (_f.result == 0) {
            if (compress_file((int)_f.text_8, (int)DAT_00718cc8) == 0) {
                _f.result = 1;
            }
            else {
                _f.result = 0;
            }
        }
        if (_f.result == 0 && _f.local_c != 0) {
            strcpy("none", (int)DAT_00718cc8);
        }
        if (_f.local_c == 1 || mode == 4) {
            if (_f.result == 0) {
                LoadStringA(app_instance, 0x1175, (int)title_buffer, 0xff);
                _f.title_5 = (int)title_buffer;
                LoadStringA(app_instance, 0x2409, (int)text_buffer, 0xff);
                _f.text_6 = (int)text_buffer;
                show_message(main_window, _f.text_6, _f.title_5, 0);
            }
            else {
                LoadStringA(app_instance, 0x1175, (int)title_buffer, 0xff);
                _f.title_4 = (int)title_buffer;
                LoadStringA(app_instance, 0x240a, (int)text_buffer, 0xff);
                _f.text_5 = (int)text_buffer;
                show_message(main_window, _f.text_5, _f.title_4, 0);
            }
            if (mode == 4) {
                mode = 1;
            }
        }
        break;
    case 2:
    case 0x40:
    case 0x100:
        _f.result = write_save_file((int)DAT_00718cc8, mode, _f.local_c);
        if (_f.local_c == 1 || mode == 4) {
            if (_f.result == 0) {
                LoadStringA(app_instance, 0x1175, (int)title_buffer, 0xff);
                _f.title_3 = (int)title_buffer;
                LoadStringA(app_instance, 0x2409, (int)text_buffer, 0xff);
                _f.text_4 = (int)text_buffer;
                show_message(main_window, _f.text_4, _f.title_3, 0);
            }
            else {
                LoadStringA(app_instance, 0x1175, (int)title_buffer, 0xff);
                _f.title_2 = (int)title_buffer;
                LoadStringA(app_instance, 0x240a, (int)text_buffer, 0xff);
                _f.text_3 = (int)text_buffer;
                show_message(main_window, _f.text_3, _f.title_2, 0);
            }
            if (mode == 4) {
                mode = 1;
            }
        }
        break;
    case 8:
        sprintf((int)_f.text_8, (int)DAT_00719030, (int)game_folder);
        _f.result = expand_file((int)DAT_00718cc8, (int)_f.text_8);
        if (_f.result != 0) {
            _f.result = read_save_file((int)_f.text_8, mode, _f.local_c);
            if (_f.result == 0) {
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
                    _f.title = (int)title_buffer;
                    LoadStringA(app_instance, 0x17b3, (int)text_buffer, 0xff);
                    _f.text_2 = (int)text_buffer;
                    show_message(main_window, _f.text_2, _f.title, 0);
                }
            }
        }
        break;
    case 0x10:
    case 0x20:
    case 0x200:
        _f.result = read_save_file((int)DAT_00718cc8, mode, _f.local_c);
        break;
    }
    _chdrive(game_drive);
    _chdir((int)game_folder);
    if (mode == 8) {
        load_team_logo();
    }
    if (_f.result == 0 && mode == 8 && _f.local_4 != 0) {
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
            _f.text = (int)text_buffer;
            show_message(main_window, _f.text, "Grand Prix Manager 2", 0);
        }
    }
    if (mode == 1 || mode == 4 || mode == 0x80 || mode == 0) {
        if (network_mode != 0 && network_player == 0 && network_mode == 2 && _f.result == 0 && _f.local_c != 0) {
            FUN_0050a340(0xfe, 1, 0, 0);
        }
        FUN_004078d0();
    }
    DAT_0071b630 = 0;
    _chdrive(DAT_0061b264);
    _chdir((int)game_folder);
    return _f.result;
}
