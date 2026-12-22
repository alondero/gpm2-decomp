// MATCH: exact
// Oracle function at virtual address 0x004af1d0.

extern char DAT_0054ccb0[];
extern int network_player;
extern int network_players;
extern int network_mode;
extern int DAT_00589fa8;
extern char DAT_0061b270[];
extern short DAT_0061b33c;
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
extern char DAT_00716250[];
extern char DAT_007191b8[];
extern char DAT_007191c8[];
extern char manager_names[];
extern int FUN_00430c60();
extern int FUN_0044c070();
extern int show_message();
extern int FUN_004ada40();
extern int FUN_005032e0();
extern int send_packet();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
__declspec(dllimport) int __stdcall _lread(int, int, int);
extern int memcpy();
extern int sprintf();
extern int strcat();
extern int strcmp();
extern int strcpy();
extern int strncmp();

int FUN_004af1d0(int param_1)
{
    int local_2a0_b;
    int local_29c_i;
    int local_298_j;
    int local_294;
    int local_290_k;
    int local_28c_i;
    int local_288;
    int local_284_k;
    int local_280_k;
    short local_27c_i;
    char local_278_k[16];
    char local_268_k[280];
    short local_150_l;
    char local_14c_j[252];
    char local_50_b[16];
    short local_40_b;
    short local_3c_p;
    int local_38_b;
    char local_34_b[52];

    local_3c_p = 0xe;
    _lread(param_1, (int)local_14c_j, local_3c_p);
    if (strncmp((int)local_14c_j, (int)DAT_007191b8, 5) != 0) {
        LoadStringA(app_instance, 0x17b4, (int)title_buffer, 0xff);
        local_280_k = (int)title_buffer;
        LoadStringA(app_instance, 0x17b3, (int)text_buffer, 0xff);
        local_284_k = (int)text_buffer;
        show_message(main_window, local_284_k, local_280_k, 0);
        return 0;
    }
    else {
        strcpy((int)DAT_0061b270, (int)local_14c_j);
        _lread(param_1, (int)&local_27c_i, 2);
        _lread(param_1, (int)&local_150_l, 2);
        _lread(param_1, (int)&local_27c_i, 2);
        local_40_b = local_27c_i;
        _lread(param_1, (int)&local_3c_p, 2);
        if (local_27c_i != 0) {
            DAT_0061b33c = 1;
            LoadStringA(app_instance, 0x3b1b, (int)title_buffer, 0xff);
            local_288 = (int)title_buffer;
            LoadStringA(app_instance, 0x3b16, (int)text_buffer, 0xff);
            local_28c_i = (int)text_buffer;
            sprintf((int)local_14c_j, local_28c_i, local_3c_p, local_288);
            if (((&network_mode)[0] + 0) == local_27c_i && (network_players + 0) == local_3c_p) {
                LoadStringA(app_instance, 0x3b1e, (int)text_buffer, 0xff);
                local_290_k = (int)text_buffer;
                strcat((int)local_14c_j, local_290_k);
            }
            else {
                LoadStringA(app_instance, 0x3b1f, (int)text_buffer, 0xff);
                local_294 = (int)text_buffer;
                strcat((int)local_14c_j, local_294);
                LoadStringA(app_instance, 0x3b17, (int)title_buffer, 0xff);
                local_298_j = (int)title_buffer;
                show_message(main_window, (int)local_14c_j, local_298_j, 0);
                return 0;
            }
        }
        memcpy((int)local_268_k, (int)DAT_0054ccb0, 0x118);
        for (local_27c_i = 0; local_27c_i < 4; local_27c_i++) {
            *(int *)(local_278_k + local_27c_i * 4) = 0;
        }
        for (local_27c_i = 0; local_27c_i < 4; local_27c_i++) {
            _lread(param_1, (int)local_34_b, 0x14);
            *(int *)(local_50_b + local_27c_i * 4) = -1;
            for (local_38_b = 0; network_players > local_38_b; local_38_b++) {
                if (strcmp((int)local_34_b, (int)(DAT_0054ccb0 + local_38_b * 0x46)) == 0) {
                    *(int *)(local_50_b + local_27c_i * 4) = local_38_b;
                    *(int *)(local_278_k + local_38_b * 4) = 1;
                }
            }
        }
        if (network_player == 0 && network_players >= 3) {
            if (local_150_l == 0) {
                for (local_27c_i = 0; local_27c_i < 4; local_27c_i++) {
                    *(int *)(local_50_b + local_27c_i * 4) = -1;
                    *(int *)(local_278_k + local_27c_i * 4) = 0;
                }
            }
            for (local_27c_i = 0; ((&network_players)[0] + 0) > local_27c_i; local_27c_i++) {
                if (*(int *)(local_50_b + local_27c_i * 4) == -1) {
                    for (local_38_b = 0; network_players > local_38_b; local_38_b++) {
                        if (*(int *)(local_278_k + local_38_b * 4) == 0) {
                            *(int *)(local_50_b + local_27c_i * 4) = local_38_b;
                            *(int *)(local_278_k + local_38_b * 4) = 1;
                            break;
                        }
                    }
                }
            }
        }
        DAT_0061b33c = 0;
        if (network_mode != 0 && local_40_b == 0) {
            LoadStringA(app_instance, 0x3b17, (int)title_buffer, 0xff);
            local_29c_i = (int)title_buffer;
            LoadStringA(app_instance, 0x3b1c, (int)text_buffer, 0xff);
            local_2a0_b = (int)text_buffer;
            if (show_message(main_window, local_2a0_b, local_29c_i, 4) == 7) {
                return 0;
            }
            send_packet(0x73, 0, 0xfe, 0, (int)&local_40_b, 2);
        }
        _lread(param_1, (int)DAT_0069eb30, 0xca90);
        _lread(param_1, (int)DAT_006adb20, 0x3504);
        _lread(param_1, (int)DAT_00716250, 0xc);
        _lread(param_1, (int)points_for_place, 0x2c);
        _lread(param_1, (int)team_names, 0x118);
        _lread(param_1, (int)driver_names, 0x67b);
        _lread(param_1, (int)designer_names, 0x294);
        _lread(param_1, (int)engineer_names, 0x294);
        _lread(param_1, (int)mechanic_names, 0x294);
        _lread(param_1, (int)commercial_manager_names, 0x294);
        _lread(param_1, (int)engine_names, 0x140);
        _lread(param_1, (int)manufacturer_names, 0x140);
        FUN_004ada40(param_1, (int)manager_names, 0x10);
        _lread(param_1, (int)DAT_006b3d30, 0x980);
        _lread(param_1, (int)DAT_006ac4e0, 0x980);
        _lread(param_1, (int)DAT_006ad150, 0x980);
        _lread(param_1, (int)DAT_0069d240, 0x9c0);
        _lread(param_1, (int)DAT_006adb20, 0x3504);
        _lread(param_1, (int)DAT_0069def0, 0x200);
        if (strcmp((int)DAT_0061b270, (int)DAT_007191c8) != 0) {
            FUN_00430c60();
        }
        if (network_mode == 2 && network_player == 0) {
            for (local_27c_i = 0; ((&network_players)[0] + 0) > local_27c_i; local_27c_i++) {
                if (*(int *)(local_50_b + local_27c_i * 4) != local_27c_i) {
                    for (local_38_b = 0; network_players > local_38_b; local_38_b++) {
                        if (*(int *)(local_50_b + local_38_b * 4) == local_27c_i) {
                            FUN_005032e0(local_38_b, local_27c_i);
                            local_3c_p = *(int *)(local_50_b + local_27c_i * 4);
                            *(int *)(local_50_b + local_27c_i * 4) = *(int *)(local_50_b + local_38_b * 4);
                            *(int *)(local_50_b + local_38_b * 4) = local_3c_p;
                            local_38_b = network_players;
                        }
                    }
                }
            }
            if (DAT_00589fa8 != 0) {
                FUN_0044c070();
            }
        }
        return 1;
    }
}
