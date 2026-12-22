// MATCH: exact
// Oracle function at virtual address 0x0041f5c0.

#include "control.h"

extern char DAT_00502670[];
extern int network_mode;
extern short page_context;
extern int page_choice_1;
extern int page_choice_2;
extern char text_buffer[];
extern char panel_text[];
extern char title_buffer[];
extern char staff_kind;
extern int main_window;
extern int app_instance;
extern int panel_control;
extern short current_year;
extern int show_panel();
extern int close_panel();
extern int FUN_0041d4d0();
extern int FUN_0041ec30();
extern int FUN_0041fa00();
extern int show_staff_offer_page();
extern int show_message();
extern int show_vacancy_panel();
extern int FUN_00506b90();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();
extern int strcpy();

void recruitment_panel_action(void)
{
#pragma pack(push, 1)
    struct {
        int local_f8;
        int local_f4;
        int local_f0;
        int local_ec;
        int local_e8;
        char pad_1[4];
        int local_e0;
        char pad_2[4];
        int local_d8;
        char pad_3[4];
        char local_d0[200];
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    switch (panel_control) {
    case 0:
        close_panel(0);
        if (page_context == 0xa) {
            show_vacancy_panel();
        }
        return;
    case 1:
        panel_controls[1].key = 0x70;
        if (page_choice_1 == 0) {
            LoadStringA(app_instance, 0x23fa, (int)text_buffer, 0xff);
            _f.local_ec = (int)text_buffer;
            strcpy((int)(panel_text + 0x32), _f.local_ec);
            panel_controls[1].field_30 = 7;
            panel_controls[1].field_34 = 0;
        }
        else {
            LoadStringA(app_instance, 0x12f3, (int)text_buffer, 0xff);
            _f.local_f0 = (int)text_buffer;
            strcpy((int)(panel_text + 0x32), _f.local_f0);
            panel_controls[1].key = 0x6e;
            panel_controls[1].field_30 = 7;
            panel_controls[1].field_34 = 0;
        }
        page_choice_1 = 0x10 - page_choice_1;
        if (page_choice_1 != 0) {
            page_choice_2 = -1;
        }
        else {
            page_choice_2 = 0;
        }
        show_panel(0);
        return;
    case 2:
        if (page_choice_2 == -1 && page_choice_1 == 0) {
            FUN_0041fa00();
            _f.local_8 = 0x20;
        }
        else {
            _f.local_8 = page_choice_2 + page_choice_1;
        }
        if (FUN_0041d4d0(staff_kind, _f.local_8) != 0xe) {
            _f.local_8 = current_year;
            if (page_context != 0xa) {
                _f.local_8++;
            }
            LoadStringA(app_instance, 0x2009, (int)text_buffer, 0xff);
            _f.local_f4 = (int)text_buffer;
            sprintf((int)_f.local_d0, _f.local_f4, _f.local_8);
            LoadStringA(app_instance, 0x850, (int)title_buffer, 0xff);
            _f.local_f8 = (int)title_buffer;
            show_message(main_window, (int)_f.local_d0, _f.local_f8, 0);
            return;
        }
        if (network_mode != 0 && _f.local_8 < 0x20) {
            _f.local_d8 = 0x47;
            _f.local_e8 = staff_kind;
            _f.local_e0 = _f.local_8;
            FUN_00506b90(0xfe, 0, (int)&_f.local_e8, (int)DAT_00502670);
            return;
        }
        if (_f.local_8 <= 0x20) {
            page_choice_1 = _f.local_8;
            close_panel(4);
            show_staff_offer_page();
        }
        return;
    default:
        _f.local_4 = page_choice_2 - page_choice_1;
        _f.local_4 = page_choice_2;
        page_choice_2 = panel_control - 4 + page_choice_1;
        page_choice_2 = panel_control - 4;
        if (((&page_choice_2)[0] + 0) != _f.local_4) {
            FUN_0041ec30(_f.local_4, 1);
            FUN_0041ec30(page_choice_2, 1);
        }
        return;
    }
}
