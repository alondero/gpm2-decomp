// MATCH: exact
// Oracle function at virtual address 0x0040f100.

extern char DAT_00692f90[];
extern char DAT_00692f94[];
extern char DAT_00692f9c[];
extern int page_choice_1;
extern char DAT_006b4748[];
extern char DAT_006b4757;
extern int DAT_006ba648;
extern char DAT_006ba680[];
extern char DAT_006ba681[];
extern unsigned char DAT_006ba6f1;
extern int mouse_y;
extern char text_buffer[];
extern char DAT_006e574c[];
extern char title_buffer[];
extern char ui_mode;
extern int main_window;
extern int app_instance;
extern int panel_control;
extern char DAT_0071540c;
extern char DAT_007159b4[];
extern int active_control;
extern int load_file();
extern int show_main_page();
extern int FUN_0040eec0();
extern int FUN_0040f060();
extern int show_message();
extern int show_page_busy();
extern int draw_control();
extern int toggle_control();
extern int set_controls_on();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int memset();

void toolbar_options_page_action(void)
{
#pragma pack(push, 1)
    struct {
        int local_c0;
        int local_bc;
        int local_b8;
        char local_b4[87];
        char local_5d;
        char pad_1[32];
        int local_3c;
        char local_38[48];
        unsigned char local_8;
        char pad_2[3];
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_3c = 0;
    if (ui_mode == 0xa) {
        _f.local_b8 = *(int *)(DAT_006e574c + (panel_control << 6));
    }
    else {
        _f.local_b8 = *(int *)(DAT_00692f9c + (active_control << 6));
    }
    switch (_f.local_b8) {
    case 0xa:
        show_main_page();
        return;
    case 0xb:
        load_file((int)DAT_007159b4, (int)_f.local_b4, 0x76);
        DAT_006ba6f1 = 0;
        for (_f.local_3c = 0; _f.local_3c < 0x30; _f.local_3c++) {
            *(char *)(DAT_006ba681 + _f.local_3c * 2) = 0;
        }
        memset((int)_f.local_38, 0, 0x30);
        DAT_006ba6f1 = 0;
        _f.local_4 = 0;
        for (_f.local_3c = 0; _f.local_3c < 0x30; _f.local_3c++) {
            if (*(unsigned char *)(_f.local_38 + _f.local_3c) == 0) {
                set_controls_on(_f.local_4 + DAT_006ba648, _f.local_4 + DAT_006ba648, 0, 0);
                *(char *)(DAT_006ba681 + _f.local_4 * 2) = 0;
                _f.local_4++;
            }
        }
        DAT_0071540c = _f.local_5d;
        show_page_busy(0);
        return;
    case 2:
        if (page_choice_1 == -1) {
            return;
        }
        if (page_choice_1 > 0) {
            FUN_0040f060(-1);
            FUN_0040eec0(page_choice_1, 1);
            FUN_0040eec0(page_choice_1 + 1, 1);
            _f.local_3c = *(int *)(DAT_00692f90 + (page_choice_1 + 0xb << 6));
            *(int *)(DAT_00692f90 + (page_choice_1 + 0xb << 6)) = *(int *)(DAT_00692f90 + (page_choice_1 + 0xa << 6));
            *(int *)(DAT_00692f90 + (page_choice_1 + 0xa << 6)) = _f.local_3c;
            _f.local_3c = *(int *)(DAT_00692f94 + (page_choice_1 + 0xb << 6));
            *(int *)(DAT_00692f94 + (page_choice_1 + 0xb << 6)) = *(int *)(DAT_00692f94 + (page_choice_1 + 0xa << 6));
            *(int *)(DAT_00692f94 + (page_choice_1 + 0xa << 6)) = _f.local_3c;
            draw_control(page_choice_1 + 0xb, 0);
            draw_control(page_choice_1 + 0xa, 0);
        }
        return;
    case 3:
        if (page_choice_1 == -1) {
            return;
        }
        if (page_choice_1 < 0x29) {
            FUN_0040f060(1);
            FUN_0040eec0(page_choice_1, 1);
            FUN_0040eec0(page_choice_1 - 1, 1);
            _f.local_3c = *(int *)(DAT_00692f90 + (page_choice_1 + 0xa << 6));
            *(int *)(DAT_00692f90 + (page_choice_1 + 0xa << 6)) = *(int *)(DAT_00692f90 + (page_choice_1 + 9 << 6));
            *(int *)(DAT_00692f90 + (page_choice_1 + 9 << 6)) = _f.local_3c;
            _f.local_3c = *(int *)(DAT_00692f94 + (page_choice_1 + 0xa << 6));
            *(int *)(DAT_00692f94 + (page_choice_1 + 0xa << 6)) = *(int *)(DAT_00692f94 + (page_choice_1 + 9 << 6));
            *(int *)(DAT_00692f94 + (page_choice_1 + 9 << 6)) = _f.local_3c;
            draw_control(page_choice_1 + 0xa, 0);
            draw_control(page_choice_1 + 9, 0);
        }
        return;
    case 1:
        _f.local_8 = 0;
        for (_f.local_3c = 0; _f.local_3c < 0x30; _f.local_3c++) {
            if (*(unsigned char *)(DAT_006ba681 + _f.local_3c * 2) != 0) {
                *(char *)(DAT_006b4748 + _f.local_8) = *(char *)(DAT_006ba680 + _f.local_3c * 2);
                _f.local_8++;
            }
        }
        for (_f.local_3c = _f.local_8; _f.local_3c < 0xc; _f.local_3c++) {
            *(char *)(DAT_006b4748 + _f.local_3c) = 0xfa;
        }
        DAT_006b4757 = DAT_0071540c;
        show_main_page();
        return;
    case 4:
        _f.local_8 = (mouse_y - 0x42) / 0x14;
        _f.local_8 = _f.local_8 * 1 + (active_control - 7) * 0xe;
        if (_f.local_8 < 0x2a && _f.local_8 != page_choice_1) {
            _f.local_3c = page_choice_1;
            page_choice_1 = -1;
            FUN_0040eec0(_f.local_3c, 1);
            page_choice_1 = _f.local_8;
            FUN_0040eec0(page_choice_1, 1);
        }
        return;
    case 5:
        _f.local_8 = active_control - 0xa;
        if (_f.local_8 < 0x2a) {
            if (*(unsigned char *)(DAT_006ba681 + _f.local_8 * 2) != 0) {
                *(char *)(DAT_006ba681 + _f.local_8 * 2) = *(unsigned char *)(DAT_006ba681 + _f.local_8 * 2) ^ 1;
                DAT_006ba6f1--;
                toggle_control(active_control, 0);
                draw_control(active_control, 0);
            }
            else {
                if (DAT_006ba6f1 < 0xa) {
                    *(char *)(DAT_006ba681 + _f.local_8 * 2) = *(unsigned char *)(DAT_006ba681 + _f.local_8 * 2) ^ 1;
                    DAT_006ba6f1++;
                    toggle_control(active_control, 0);
                    draw_control(active_control, 0);
                }
                else {
                    LoadStringA(app_instance, 0x21fb, (int)title_buffer, 0xff);
                    _f.local_bc = (int)title_buffer;
                    LoadStringA(app_instance, 0x21fa, (int)text_buffer, 0xff);
                    _f.local_c0 = (int)text_buffer;
                    show_message(main_window, _f.local_c0, _f.local_bc, 0);
                    return;
                }
            }
        }
        return;
    case 6:
        DAT_0071540c = (unsigned char)DAT_0071540c ^ 1;
        toggle_control(active_control, 0);
        draw_control(active_control, 0);
        return;
    }
}
