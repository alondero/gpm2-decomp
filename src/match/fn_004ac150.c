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
extern int restart_timers();
extern int load_team_logo();
extern int show_message();
extern int stop_race_clock();
extern int choose_track();
extern int resume_saved_session();
extern int set_file_filters();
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
extern int send_save_choice();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int _chdir();
extern int _chdrive();
extern int sprintf();
extern int strcmp();
extern int strcpy();
extern int strrchr();

int save_or_load(int mode, int name)
{
    int text_5;
    int text_4;
    int title_9;
    int text_3;
    int title_8;
    int text_2;
    int title_7;
    int the_text;
    int title;
    int text_a;
    int title_5;
    int local_18;
    char text[200];
    int the_result;
    char this_text[200];
    int local_9;
    int local_8;
    int local_12;

    the_result = 4;
    local_9 = 0;
    local_8 = *(unsigned char *)session_type;
    local_12 = 1;
    FUN_004078a0();
    if (*(unsigned char *)session_type != 0 && mode == 1) {
        mode = 0x80;
    }
    if (mode == 9 || mode == 0x400) {
        local_12 = 0;
        mode = 8;
    }
    add_gps_extension("none");
    if (strcmp("none", (int)DAT_00718fe0) == 0) {
        sprintf((int)text, "%s\\savegame", (int)game_folder);
    }
    else {
        strcpy((int)text, "none");
        if (strrchr((int)text, 0x5c) != 0) {
            local_18 = strrchr((int)text, 0x5c);
            *(char *)(local_18) = 0;
        }
    }
    _chdir((int)text);
    _chdrive(DAT_0061b264);
    if (name == 0 || *(char *)(name) == 0) {
        local_9 = 1;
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
            local_9 = 0;
        }
        else {
            local_9 = 1;
        }
    }
    set_file_filters(main_window, mode);
    if (local_9 == 1) {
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
        sprintf((int)this_text, "%s\\squash.sss", (int)game_folder);
        the_result = write_save_file((int)this_text, mode, local_9);
        if (the_result == 0) {
            if (compress_file((int)this_text, (int)DAT_00718cc8) == 0) {
                the_result = 1;
            }
            else {
                the_result = 0;
            }
        }
        if (the_result == 0 && local_9 != 0) {
            strcpy("none", (int)DAT_00718cc8);
        }
        if (local_9 == 1 || mode == 4) {
            if (the_result == 0) {
                LoadStringA(app_instance, 0x1175, (int)title_buffer, 0xff);
                title_5 = (int)title_buffer;
                LoadStringA(app_instance, 0x2409, (int)text_buffer, 0xff);
                text_a = (int)text_buffer;
                show_message(main_window, text_a, title_5, 0);
            }
            else {
                LoadStringA(app_instance, 0x1175, (int)title_buffer, 0xff);
                title = (int)title_buffer;
                LoadStringA(app_instance, 0x240a, (int)text_buffer, 0xff);
                the_text = (int)text_buffer;
                show_message(main_window, the_text, title, 0);
            }
            if (mode == 4) {
                mode = 1;
            }
        }
        break;
    case 2:
    case 0x40:
    case 0x100:
        the_result = write_save_file((int)DAT_00718cc8, mode, local_9);
        if (local_9 == 1 || mode == 4) {
            if (the_result == 0) {
                LoadStringA(app_instance, 0x1175, (int)title_buffer, 0xff);
                title_7 = (int)title_buffer;
                LoadStringA(app_instance, 0x2409, (int)text_buffer, 0xff);
                text_2 = (int)text_buffer;
                show_message(main_window, text_2, title_7, 0);
            }
            else {
                LoadStringA(app_instance, 0x1175, (int)title_buffer, 0xff);
                title_8 = (int)title_buffer;
                LoadStringA(app_instance, 0x240a, (int)text_buffer, 0xff);
                text_3 = (int)text_buffer;
                show_message(main_window, text_3, title_8, 0);
            }
            if (mode == 4) {
                mode = 1;
            }
        }
        break;
    case 8:
        sprintf((int)this_text, (int)DAT_00719030, (int)game_folder);
        the_result = expand_file((int)DAT_00718cc8, (int)this_text);
        if (the_result != 0) {
            the_result = read_save_file((int)this_text, mode, local_9);
            if (the_result == 0) {
                if (ui_mode == 0xa) {
                    close_panel(4);
                }
                if (local_9 != 0) {
                    strcpy("none", (int)DAT_00718cc8);
                }
            }
            else {
                if ((DAT_0061b33c == 0 && network_mode == 0) || (DAT_0061b33c == 1 && network_mode != 0)) {
                    LoadStringA(app_instance, 0x17b4, (int)title_buffer, 0xff);
                    title_9 = (int)title_buffer;
                    LoadStringA(app_instance, 0x17b3, (int)text_buffer, 0xff);
                    text_4 = (int)text_buffer;
                    show_message(main_window, text_4, title_9, 0);
                }
            }
        }
        break;
    case 0x10:
    case 0x20:
    case 0x200:
        the_result = read_save_file((int)DAT_00718cc8, mode, local_9);
        break;
    }
    _chdrive(game_drive);
    _chdir((int)game_folder);
    if (mode == 8) {
        load_team_logo();
    }
    if (the_result == 0 && mode == 8 && local_12 != 0) {
        close_windows();
        set_cursor(0x7f00);
        if (*(unsigned char *)session_type != 0) {
            choose_track();
        }
        if (network_mode != 0 && network_player == 0) {
            send_packet(0x76, 0, 0xfe, 0, (int)session_type, 1);
        }
        resume_saved_session();
        if (network_mode != 0 && network_mode == 2 && *(unsigned char *)session_type != 0 && two_cars_view_on != 0) {
            stop_race_clock();
        }
        if (network_mode == 0) {
            LoadStringA(app_instance, 0x3b86, (int)text_buffer, 0xff);
            text_5 = (int)text_buffer;
            show_message(main_window, text_5, "Grand Prix Manager 2", 0);
        }
    }
    if (mode == 1 || mode == 4 || mode == 0x80 || mode == 0) {
        if (network_mode != 0 && network_player == 0 && network_mode == 2 && the_result == 0 && local_9 != 0) {
            send_save_choice(0xfe, 1, 0, 0);
        }
        restart_timers();
    }
    DAT_0071b630 = 0;
    _chdrive(DAT_0061b264);
    _chdir((int)game_folder);
    return the_result;
}
