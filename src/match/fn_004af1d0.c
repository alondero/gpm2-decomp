// MATCH: exact
// Oracle function at virtual address 0x004af1d0.

#include "network.h"

extern int unused_0;
extern char DAT_0054ccb0[];
extern int network_player;
extern int network_players;
extern int network_mode;
extern int loading_link_game;
extern char loaded_file_header[];
extern short loaded_game_is_networked;
extern char DAT_0069d240[];
extern char mechanic_names[];
extern char DAT_0069def0[];
extern char team_names[];
extern char engine_names[];
extern char DAT_0069eb30[];
extern char DAT_006ac4e0[];
extern char engineer_names[];
extern char DAT_006ad150[];
extern char DAT_006adb20[];
extern char designer_names[];
extern char driver_names[];
extern char commercial_manager_names[];
extern char points_for_place[];
extern char DAT_006b3d30[];
extern char manufacturer_names[];
extern char text_buffer[];
extern char title_buffer[];
extern int main_window;
extern int app_instance;
extern char currency_choice[];
extern char manager_names[];
extern int set_engine_acceleration();
extern int log_players();
extern int show_message();
extern int read_names();
extern int swap_teams();
extern int send_packet();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
__declspec(dllimport) int __stdcall _lread(int, int, int);
extern int memcpy();
extern int sprintf();
extern int strcat();
extern int strcmp();
extern int strcpy();
extern int strncmp();

int read_link_game(int file)
{
    int the_text;
    int title;
    int this_title;
    int text_a;
    int text;
    int this_format;
    int the_title;
    int this_text;
    int title_a;
    short c;
    char local_278_k[16];
    char buffer_a[280];
    short local_150_l;
    char text_9[252];
    char local_50_b[16];
    short data_p;
    short size_9;
    int p;
    char local_34_b[52];

    size_9 = 0xe;
    _lread(file, (int)text_9, size_9);
    if (strncmp((int)text_9, "GPM: v2.00-XX", 5) != 0) {
        LoadStringA(app_instance, 0x17b4, (int)title_buffer, 0xff);
        title_a = (int)title_buffer;
        LoadStringA(app_instance, 0x17b3, (int)text_buffer, 0xff);
        this_text = (int)text_buffer;
        show_message(main_window, this_text, title_a, 0);
        return 0;
    }
    else {
        strcpy((int)loaded_file_header, (int)text_9);
        _lread(file, (int)&c, 2);
        _lread(file, (int)&local_150_l, 2);
        _lread(file, (int)&c, 2);
        data_p = c;
        _lread(file, (int)&size_9, 2);
        if (c != 0) {
            loaded_game_is_networked = 1;
            LoadStringA(app_instance, 0x3b1b, (int)title_buffer, 0xff);
            the_title = (int)title_buffer;
            LoadStringA(app_instance, 0x3b16, (int)text_buffer, 0xff);
            this_format = (int)text_buffer;
            sprintf((int)text_9, this_format, size_9, the_title);
            if (((&network_mode)[0] + 0) == c && (network_players + 0) == size_9) {
                LoadStringA(app_instance, 0x3b1e, (int)text_buffer, 0xff);
                text = (int)text_buffer;
                strcat((int)text_9, text);
            }
            else {
                LoadStringA(app_instance, 0x3b1f, (int)text_buffer, 0xff);
                text_a = (int)text_buffer;
                strcat((int)text_9, text_a);
                LoadStringA(app_instance, 0x3b17, (int)title_buffer, 0xff);
                this_title = (int)title_buffer;
                show_message(main_window, (int)text_9, this_title, 0);
                return 0;
            }
        }
        memcpy((int)buffer_a, (int)DAT_0054ccb0, 0x118);
        for (c = 0; c < 4; c++) {
            *(int *)(local_278_k + c * 4) = 0;
        }
        for (c = 0; c < 4; c++) {
            _lread(file, (int)local_34_b, 0x14);
            *(int *)(local_50_b + c * 4) = -1;
            for (p = 0; network_players > p; p++) {
                if (strcmp((int)local_34_b, (int)(link_machines[p].name)) == 0) {
                    *(int *)(local_50_b + c * 4) = p;
                    *(int *)(local_278_k + p * 4) = 1;
                }
            }
        }
        if (network_player == 0 && network_players >= 3) {
            if (local_150_l == 0) {
                for (c = 0; c < 4; c++) {
                    *(int *)(local_50_b + c * 4) = -1;
                    *(int *)(local_278_k + c * 4) = 0;
                }
            }
            for (c = 0; ((&network_players)[0] + 0) > c; c++) {
                if (*(int *)(local_50_b + c * 4) == -1) {
                    for (p = 0; network_players > p; p++) {
                        if (*(int *)(local_278_k + p * 4) == 0) {
                            *(int *)(local_50_b + c * 4) = p;
                            *(int *)(local_278_k + p * 4) = 1;
                            break;
                        }
                    }
                }
            }
        }
        loaded_game_is_networked = 0;
        if (network_mode != 0 && data_p == 0) {
            LoadStringA(app_instance, 0x3b17, (int)title_buffer, 0xff);
            title = (int)title_buffer;
            LoadStringA(app_instance, 0x3b1c, (int)text_buffer, 0xff);
            the_text = (int)text_buffer;
            if (show_message(main_window, the_text, title, 4) == 7) {
                return 0;
            }
            send_packet(0x73, 0, 0xfe, 0, (int)&data_p, 2);
        }
        _lread(file, (int)DAT_0069eb30, 0xca90);
        _lread(file, (int)DAT_006adb20, 0x3504);
        _lread(file, (int)currency_choice, 0xc);
        _lread(file, (int)points_for_place, 0x2c);
        _lread(file, (int)team_names, 0x118);
        _lread(file, (int)driver_names, 0x67b);
        _lread(file, (int)designer_names, 0x294);
        _lread(file, (int)engineer_names, 0x294);
        _lread(file, (int)mechanic_names, 0x294);
        _lread(file, (int)commercial_manager_names, 0x294);
        _lread(file, (int)engine_names, 0x140);
        _lread(file, (int)manufacturer_names, 0x140);
        read_names(file, (int)manager_names, 0x10);
        _lread(file, (int)DAT_006b3d30, 0x980);
        _lread(file, (int)DAT_006ac4e0, 0x980);
        _lread(file, (int)DAT_006ad150, 0x980);
        _lread(file, (int)DAT_0069d240, 0x9c0);
        _lread(file, (int)DAT_006adb20, 0x3504);
        _lread(file, (int)DAT_0069def0, 0x200);
        if (strcmp((int)loaded_file_header, "GPM: v2.00-XX") != 0) {
            set_engine_acceleration();
        }
        if (network_mode == 2 && network_player == 0) {
            for (c = 0; ((&network_players)[0] + 0) > c; c++) {
                if (*(int *)(local_50_b + c * 4) != c) {
                    for (p = 0; network_players > p; p++) {
                        if (*(int *)(local_50_b + p * 4) == c) {
                            swap_teams(p, c);
                            size_9 = *(int *)(local_50_b + c * 4);
                            *(int *)(local_50_b + c * 4) = *(int *)(local_50_b + p * 4);
                            *(int *)(local_50_b + p * 4) = size_9;
                            p = network_players;
                        }
                    }
                }
            }
            if (loading_link_game != 0) {
                log_players();
            }
        }
        return 1;
    }
}
