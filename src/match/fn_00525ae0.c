// MATCH: exact
// Oracle function at virtual address 0x00525ae0.

#include "team.h"

extern char no_key_action[];
extern char draw_tv_coverage_page[];
extern char tv_coverage_page_action[];
extern unsigned short view_follows_focus;
extern unsigned short DAT_00645fe4;
extern short helicopter_view_on;
extern char coverage_flags[];
extern char text_buffer[];
extern int control_pictures;
extern int page_button_pictures;
extern int graphics_buffer;
extern int app_instance;
extern int control_count;
extern char DAT_0071c4b0[];
extern char DAT_0071c4cc[];
extern char DAT_0071c4d8[];
extern char DAT_0071c4dc[];
extern char DAT_0071c4e0[];
extern char DAT_0071c4e4[];
extern char DAT_0071c4e8[];
extern char DAT_0071c4ec[];
extern int load_file();
extern int palette_is_black();
extern int load_backdrop();
extern int open_page();
extern int add_control();
extern int show_page();
extern int disable_control();
extern int hide_and_fade();
extern int lower_windows_count();
extern int stop_waiting_cursor();
extern int choose_race_drivers();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

void show_tv_coverage_page(void)
{
    int other_team;
    int race_driver_9;
    int local_1;
    int count_2;
    int local_6;
    int i;
    int label_n;
    int count_3;
    int h;
    int local_5;
    int the_picture;

    stop_waiting_cursor();
    choose_race_drivers();
    control_pictures = page_button_pictures;
    load_file((int)DAT_0071c4b0, graphics_buffer, 0xa000);
    load_file("tv_key.edy", graphics_buffer + 0xa000, 0x4b0);
    if (palette_is_black() != 0) {
        hide_and_fade((int)no_key_action, 0);
        load_backdrop((int)DAT_0071c4cc, 0x104);
    }
    lower_windows_count();
    open_page((int)draw_tv_coverage_page, (int)tv_coverage_page_action, (int)no_key_action);
    add_control(2, (int)DAT_0071c4d8, 0x23a, 0x199, 0, 0x400d, 0, 1, 0);
    add_control(-1, (int)DAT_0071c4dc, 0xaa, 0x188, 1, 0, 0, (helicopter_view_on == 0 ? 0 : 2) + 0xb, 0x8000);
    disable_control(control_count - 1);
    add_control(-2, (int)DAT_0071c4e0, 0xaa, 0x1a6, 1, 0, 0, (view_follows_focus == 0 ? 0 : 2) + 0xb, 0x8000);
    add_control(-3, (int)DAT_0071c4e4, 0x10e, 0x1a6, 1, 0, 0, view_follows_focus == 0 ? 0xd : 0xb, 0x8000);
    LoadStringA(app_instance, 0x2684, (int)text_buffer, 0xff);
    label_n = (int)text_buffer;
    add_control(-4, label_n, 0x168, 0x1a4, 2, 1, 1, 0, 0);
    add_control(-5, (int)DAT_0071c4e8, 0xaa, 0x16a, 1, 0, 0, (DAT_00645fe4 == 0 ? 0 : 2) + 0xb, 0x8000);
    disable_control(control_count - 1);
    local_5 = 0xd;
    count_3 = 0;
    count_2 = 0;
    for (other_team = 0; other_team < 0xd; other_team++) {
        if (teams[other_team].control != 2) {
            if (teams[other_team].race_driver[0] >= 0) {
                count_2++;
            }
            if (teams[other_team].race_driver[1] >= 0) {
                count_2++;
            }
        }
    }
    count_2 = local_5 & -2;
    for (other_team = 0; local_5 * 2 > other_team; other_team++) {
        if (teams[other_team >> 1].control != 2) {
            race_driver_9 = teams[other_team >> 1].race_driver[other_team & 1];
            if (race_driver_9 >= 0) {
                local_1 = 0;
                for (h = 0; h < 4; h++) {
                    i = (count_3 < count_2 ? 0x14 : 0x14a) + h * 0x14 + 0x82;
                    if (h == 3) {
                        i += 0xa;
                        the_picture = 0x63 - (local_1 == 0 ? 2 : 0);
                    }
                    else {
                        the_picture = 0xb;
                        if ((1 << h & *(unsigned char *)(coverage_flags + race_driver_9)) != 0) {
                            the_picture += 2;
                            local_1 = 1;
                        }
                    }
                    if (count_3 >= count_2) {
                        local_6 = (count_3 - count_2) * 0x14;
                    }
                    else {
                        local_6 = count_3 * 0x14;
                    }
                    add_control((race_driver_9 << 8) + h, (int)DAT_0071c4ec, i, local_6 + 0x57, 1, 0, 0, the_picture, 0x8000);
                }
                count_3++;
            }
        }
    }
    show_page(0);
}
