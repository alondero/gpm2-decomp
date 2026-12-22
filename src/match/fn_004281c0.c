// MATCH: exact
// Oracle function at virtual address 0x004281c0.

#include "staff.h"
#include "driver.h"

extern char DAT_00428990[];
extern char DAT_004289f0[];
extern char DAT_00428a40[];
extern char DAT_00429170[];
extern int DAT_0069c920;
extern int page_choice_1;
extern int page_choice_3;
extern char DAT_0069d24e[];
extern char mechanic_names[];
extern char DAT_006ac4ee[];
extern char engineer_names[];
extern char DAT_006ad15e[];
extern char designer_names[];
extern char commercial_manager_names[];
extern char DAT_006b3d3e[];
extern int DAT_006b7414;
extern int DAT_006b7424;
extern int DAT_006b7568;
extern char DAT_006b7574;
extern char text_buffer[];
extern short player_team;
extern char title_buffer[];
extern int page_subject;
extern char staff_kind;
extern int main_window;
extern int app_instance;
extern int open_panel();
extern int add_panel_buttons();
extern int add_panel_control();
extern int show_panel();
extern int driver_name();
extern int load_team_drivers_page();
extern int contract_value();
extern int FUN_004290b0();
extern int FUN_00429720();
extern int FUN_004297a0();
extern int FUN_00429910();
extern int find_driver();
extern int show_message();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void FUN_004281c0(void)
{
#pragma pack(push, 1)
    struct {
        int local_18c;
        int local_188;
        int local_184;
        int local_180;
        int local_17c;
        int local_178;
        int local_174;
        int local_170;
        int local_16c;
        int local_168;
        int local_164;
        char local_160[352];
    } _f;
#pragma pack(pop)

    switch (staff_kind) {
    case 4:
        DAT_0069c920 = (int)(designer_names + (char)designers[page_choice_1].id * 0x14);
        DAT_006b7414 = designers[page_choice_1].salary;
        _f.local_168 = designers[page_choice_1].contract_left;
        DAT_006b7574 = *(char *)(DAT_006b3d3e + page_choice_1 * 0x4c);
        break;
    case 5:
        DAT_0069c920 = (int)(engineer_names + (char)engineers[page_choice_1].id * 0x14);
        DAT_006b7414 = engineers[page_choice_1].salary;
        _f.local_168 = engineers[page_choice_1].contract_left;
        DAT_006b7574 = *(char *)(DAT_006ac4ee + page_choice_1 * 0x4c);
        break;
    case 6:
        DAT_0069c920 = (int)(mechanic_names + (char)mechanics[page_choice_1].id * 0x14);
        DAT_006b7414 = mechanics[page_choice_1].salary;
        _f.local_168 = mechanics[page_choice_1].contract_left;
        DAT_006b7574 = *(char *)(DAT_006ad15e + page_choice_1 * 0x4c);
        break;
    case 7:
        DAT_0069c920 = (int)(commercial_manager_names + (char)commercial_managers[page_choice_1].id * 0x14);
        DAT_006b7414 = commercial_managers[page_choice_1].salary;
        _f.local_168 = commercial_managers[page_choice_1].contract_left;
        DAT_006b7574 = *(char *)(DAT_0069d24e + page_choice_1 * 0x4e);
        break;
    }
    if (staff_kind == 8) {
        DAT_006b7424 = page_choice_1;
        DAT_006b7568 = find_driver(player_team, page_choice_3) - 1;
        if (DAT_006b7568 >= 0) {
            DAT_0069c920 = driver_name(DAT_006b7568);
        }
        if (DAT_006b7568 >= 0 && drivers[DAT_006b7424].contract_races_left <= 0 && drivers[DAT_006b7568].contract_races_left <= 0) {
            FUN_00429910();
            load_team_drivers_page();
        }
        else {
            if (DAT_006b7568 >= 0) {
                if (drivers[DAT_006b7568].team == player_team) {
                    DAT_006b7414 = 0;
                    if (drivers[DAT_006b7568].contract_races > 0) {
                        DAT_006b7414 = contract_value(DAT_006b7568);
                    }
                    if (drivers[DAT_006b7424].team != 0xe && drivers[DAT_006b7424].contract_races > 0) {
                        DAT_006b7414 = (unsigned int)drivers[DAT_006b7424].salary / drivers[DAT_006b7424].contract_races * drivers[DAT_006b7424].contract_races_left + DAT_006b7414;
                    }
                    DAT_006b7414 = DAT_006b7414 / 0x3e8 * 0x3e8;
                }
                else {
                    DAT_006b7414 = 0;
                }
            }
            else {
                DAT_006b7414 = 0;
                DAT_0069c920 = 0;
            }
            if (DAT_006b7568 == -1 && FUN_00429720(DAT_006b7424) == 1) {
                LoadStringA(app_instance, 0x198d, (int)text_buffer, 0xff);
                _f.local_16c = (int)text_buffer;
                open_panel(_f.local_16c, 0x140, 0xc0, 0, (int)DAT_00428990, (int)DAT_004289f0);
                add_panel_buttons(0x10);
                show_panel(0);
            }
            else {
                if (DAT_006b7568 != DAT_006b7424) {
                    LoadStringA(app_instance, 0x198d, (int)text_buffer, 0xff);
                    _f.local_170 = (int)text_buffer;
                    open_panel(_f.local_170, 0x140, 0xe0, 0, (int)DAT_00428a40, (int)DAT_00429170);
                    _f.local_164 = FUN_004290b0(DAT_006b7568);
                    if (page_subject != 0xe && FUN_00429720(DAT_006b7424) == 1) {
                        LoadStringA(app_instance, 0x12f4, (int)text_buffer, 0xff);
                        _f.local_174 = (int)text_buffer;
                        add_panel_control(0, _f.local_174, 0, 0, 2, 0x79, 1, 0, 0x6000);
                        LoadStringA(app_instance, 0x12f5, (int)text_buffer, 0xff);
                        _f.local_178 = (int)text_buffer;
                        add_panel_control(0, _f.local_178, 0, 0, 2, 0x6e, 1, 0, 0x5000);
                        LoadStringA(app_instance, 0x12f1, (int)text_buffer, 0xff);
                        _f.local_17c = (int)text_buffer;
                        add_panel_control(0, _f.local_17c, 0, 0, 2, 0x63, 1, 0, 0x4100);
                    }
                    else {
                        LoadStringA(app_instance, 0x12f4, (int)text_buffer, 0xff);
                        _f.local_180 = (int)text_buffer;
                        add_panel_control(0, _f.local_180, 0, 0, 2, 0x79, 1, 0, 0x5000);
                        LoadStringA(app_instance, 0x12f5, (int)text_buffer, 0xff);
                        _f.local_184 = (int)text_buffer;
                        add_panel_control(0, _f.local_184, 0, 0, 2, 0x6e, 1, 0, 0x4100);
                    }
                    show_panel(0);
                }
                else {
                    LoadStringA(app_instance, 0x238e, (int)text_buffer, 0xff);
                    _f.local_188 = (int)text_buffer;
                    sprintf((int)_f.local_160, _f.local_188, driver_name(DAT_006b7424));
                    LoadStringA(app_instance, 0x1b6c, (int)title_buffer, 0xff);
                    _f.local_18c = (int)title_buffer;
                    show_message(main_window, (int)_f.local_160, _f.local_18c, 0);
                    FUN_004297a0();
                    load_team_drivers_page();
                }
            }
        }
    }
    else {
        FUN_00429910();
    }
}
