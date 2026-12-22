// MATCH: exact
// Oracle function at virtual address 0x0044bad0.

extern int DAT_00548778;
extern char DAT_005487c0[];
extern int DAT_0054e6c0;
extern int DAT_0054e7f2;
extern int DAT_0054e7f6;
extern char DAT_00692f9c[];
extern int DAT_006973dc;
extern char DAT_0069c8d0[];
extern int page_choice_1;
extern char DAT_0069c9b0[];
extern int panel_y;
extern char text_buffer[];
extern char DAT_006e5724[];
extern char DAT_006e574c[];
extern char ui_mode;
extern int main_window;
extern int app_instance;
extern int panel_control;
extern char DAT_00717480[];
extern int active_control;
struct block_16 { char bytes[16]; };
extern int close_panel();
extern int show_career_options_page();
extern int FUN_00446c30();
extern int FUN_0044c8e0();
extern int show_message();
extern int FUN_004fce80();
extern int set_cursor();
extern int FUN_0050ab10();
extern int FUN_0050ab30();
extern int FUN_00538320();
extern int FUN_005386a0();
extern int FUN_00538730();
extern int FUN_005387b0();
__declspec(dllimport) int __stdcall GetComputerNameA(int, int);
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int _strnicmp();
extern int free();
extern int strchr();
extern int strcpy();
extern int strlen();
extern int strstr();

void link_play_panel_action(void)
{
    int local_e4_h;
    int local_e0_h;
    int local_dc_f;
    int local_d8_h;
    int local_d4_h;
    char local_d0_h[200];
    int local_8;
    int local_4_l;

    if (ui_mode == 0xa) {
        local_dc_f = *(int *)(DAT_006e574c + (panel_control << 6));
    }
    else {
        local_dc_f = *(int *)(DAT_00692f9c + (active_control << 6));
    }
    if (local_dc_f == 0xa) {
        local_d4_h = page_choice_1;
        local_d4_h++;
        if ((local_d4_h + 0) >= DAT_006973dc) {
            local_d4_h = 0;
        }
        panel_control = local_d4_h + 5;
        link_play_panel_action();
        page_choice_1 = local_d4_h;
    }
    else {
        if (panel_control >= 0 && panel_control <= 2) {
            if (panel_control != 0 && *(int *)(DAT_0069c8d0 + page_choice_1 * 4) != 0) {
                *(struct block_16 *)DAT_005487c0 = *(struct block_16 *)(*(int *)(DAT_0069c8d0 + page_choice_1 * 4));
                DAT_00548778 = (int)DAT_005487c0;
                DAT_0054e6c0 = page_choice_1;
                if (_strnicmp((int)(DAT_0069c9b0 + page_choice_1 * 0x32), "Modem", 3) == 0) {
                    DAT_0054e7f2 = 0;
                }
                else {
                    if (_strnicmp((int)(DAT_0069c9b0 + page_choice_1 * 0x32), "Serial", 3) == 0) {
                        DAT_0054e7f2 = 1;
                    }
                    else {
                        if (_strnicmp((int)(DAT_0069c9b0 + page_choice_1 * 0x32), "IPX", 3) == 0) {
                            DAT_0054e7f2 = 2;
                        }
                        else {
                            if (strstr((int)(DAT_0069c9b0 + page_choice_1 * 0x32), "TCP", 3) != 0) {
                                DAT_0054e7f2 = 3;
                            }
                        }
                    }
                }
                DAT_0054e7f6 = 0x7530;
            }
            for (local_d4_h = 0; (local_d4_h + 0) < DAT_006973dc; local_d4_h++) {
                free(*(int *)(DAT_0069c8d0 + local_d4_h * 4));
            }
        }
        switch (panel_control) {
        case 0:
            close_panel(4);
            show_career_options_page();
            return;
        case 1:
            local_d4_h = 0;
            set_cursor(0x7f02);
            FUN_0050ab10();
            if (FUN_005386a0() != 0) {
                local_d8_h = FUN_00538320();
                local_d8_h -= 0x12;
                local_d8_h -= 0xa;
                if ((unsigned int)DAT_0054e7f6 > local_d8_h) {
                    DAT_0054e7f6 = local_d8_h;
                }
                set_cursor(0x7f02);
                if (FUN_005387b0((int)DAT_00717480, 0) != 0) {
                    FUN_004fce80();
                    local_d4_h = 1;
                }
                else {
                    FUN_00538730();
                    FUN_0050ab30();
                    set_cursor(0x7f00);
                }
            }
            else {
                FUN_0050ab30();
                FUN_00538730();
                close_panel(4);
                show_career_options_page();
            }
            if (local_d4_h == 0) {
                LoadStringA(app_instance, 0x3e99, (int)text_buffer, 0xff);
                local_e0_h = (int)text_buffer;
                show_message(main_window, local_e0_h, "Grand Prix Manager 2", 0);
            }
            return;
        case 2:
            local_d4_h = 0;
            strcpy((int)local_d0_h, "GPM2 - ");
            local_4_l = 0xc8 - strlen((int)local_d0_h);
            GetComputerNameA(strchr((int)local_d0_h, 0), (int)&local_4_l);
            if (FUN_005386a0() != 0) {
                local_d8_h = FUN_00538320();
                local_d8_h -= 0x12;
                local_d8_h -= 0xa;
                if ((unsigned int)DAT_0054e7f6 > local_d8_h) {
                    DAT_0054e7f6 = local_d8_h;
                }
                if (FUN_005387b0((int)local_d0_h, 1) != 0) {
                    FUN_004fce80();
                    FUN_0044c8e0();
                    local_d4_h = 1;
                }
            }
            else {
                close_panel(4);
                show_career_options_page();
            }
            if (local_d4_h == 0) {
                LoadStringA(app_instance, 0x3e99, (int)text_buffer, 0xff);
                local_e4_h = (int)text_buffer;
                show_message(main_window, local_e4_h, "Grand Prix Manager 2", 0);
                FUN_00538730();
            }
            return;
        default:
            if (panel_control - 5 != page_choice_1) {
                local_8 = page_choice_1;
                page_choice_1 = panel_control - 5;
                FUN_00446c30(*(int *)(DAT_006e5724 + (local_8 + 5 << 6)), local_8 * 0x1e + panel_y + 0x20, 5, 0, 0x3a9a, local_8, 1);
                FUN_00446c30(*(int *)(DAT_006e5724 + (page_choice_1 + 5 << 6)), page_choice_1 * 0x1e + panel_y + 0x20, 5, 1, 0x3a9a, page_choice_1, 1);
            }
            return;
        }
    }
}
