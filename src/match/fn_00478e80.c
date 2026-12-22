// MATCH: exact
// Oracle function at virtual address 0x00478e80.

#include "team.h"

extern char DAT_00692f74[];
extern int DAT_0069c998;
extern char DAT_0069eea0[];
extern char DAT_006b3d28;
extern int mouse_x;
extern char text_buffer[];
extern short player_team;
extern char title_buffer[];
extern int main_window;
extern int app_instance;
extern int active_control;
extern int FUN_00409dc0();
extern int FUN_0044d760();
extern int FUN_0044ead0();
extern int FUN_00450770();
extern int FUN_00450ad0();
extern int FUN_00475ec0();
extern int FUN_00476390();
extern int FUN_00476ab0();
extern int FUN_00477ea0();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

void FUN_00478e80(void)
{
    int local_3c_p;
    int local_38_b;
    int local_34_b;
    int local_30_b;
    int local_2c_p;
    int local_28_b;
    int local_24_b;
    int local_20_b;
    int local_1c_a;
    int local_18_b;
    int local_14_b;
    int local_10_f;
    int local_c_g;
    int local_8;
    int local_4_l;

    switch (active_control) {
    case 0:
        FUN_00409dc0(0);
        return;
    case 1:
        FUN_00477ea0();
        return;
    case 2:
        local_20_b = DAT_0069c998;
        DAT_0069c998--;
        if (local_20_b == 0) {
            DAT_0069c998 = 8;
        }
        FUN_0044ead0(0);
        return;
    case 3:
        local_24_b = DAT_0069c998;
        DAT_0069c998++;
        if (local_24_b == 8) {
            DAT_0069c998 = 0;
        }
        FUN_0044ead0(0);
        return;
    case 4:
    case 7:
    case 0xa:
        if (teams[player_team].line_progress[DAT_0069c998] == 0x64) {
            FUN_00450770();
            LoadStringA(app_instance, 0x67, (int)title_buffer, 0xff);
            local_28_b = (int)title_buffer;
            LoadStringA(app_instance, 0x1f2c, (int)text_buffer, 0xff);
            local_2c_p = (int)text_buffer;
            FUN_0044d760(main_window, local_2c_p, local_28_b, 0);
        }
        else {
            local_4_l = (active_control - 4) / 3;
            if (*(short *)(DAT_0069eea0 + DAT_0069c998 * 2 + player_team * 0xe78 + local_4_l * 0x18) < 0x64 && FUN_00476ab0(player_team, local_4_l) > 0) {
                (teams[player_team].line_share[local_4_l].line[DAT_0069c998])++;
            }
            DAT_006b3d28 = 1;
            FUN_00475ec0(DAT_0069c998, local_4_l, 2);
            FUN_00476390(local_4_l, 1);
        }
        return;
    case 5:
    case 8:
    case 0xb:
        if (teams[player_team].line_progress[DAT_0069c998] == 0x64) {
            FUN_00450770();
            LoadStringA(app_instance, 0x67, (int)title_buffer, 0xff);
            local_30_b = (int)title_buffer;
            LoadStringA(app_instance, 0x1f2c, (int)text_buffer, 0xff);
            local_34_b = (int)text_buffer;
            FUN_0044d760(main_window, local_34_b, local_30_b, 0);
        }
        else {
            local_4_l = (active_control - 5) / 3;
            if (*(short *)(DAT_0069eea0 + DAT_0069c998 * 2 + player_team * 0xe78 + local_4_l * 0x18) > 0) {
                (teams[player_team].line_share[local_4_l].line[DAT_0069c998])--;
            }
            DAT_006b3d28 = 1;
            FUN_00475ec0(DAT_0069c998, local_4_l, 2);
            FUN_00476390(local_4_l, 1);
        }
        return;
    case 6:
    case 9:
    case 0xc:
        if (teams[player_team].line_progress[DAT_0069c998] == 0x64) {
            FUN_00450770();
            LoadStringA(app_instance, 0x67, (int)title_buffer, 0xff);
            local_38_b = (int)title_buffer;
            LoadStringA(app_instance, 0x1f2c, (int)text_buffer, 0xff);
            local_3c_p = (int)text_buffer;
            FUN_0044d760(main_window, local_3c_p, local_38_b, 0);
            return;
        }
        local_4_l = (active_control - 6) / 3;
        local_1c_a = mouse_x - (*(int *)(DAT_00692f74 + (active_control << 6)) + 4);
        local_14_b = FUN_00476ab0(player_team, local_4_l);
        local_10_f = *(short *)(DAT_0069eea0 + DAT_0069c998 * 2 + player_team * 0xe78 + local_4_l * 0x18);
        local_18_b = (active_control - 6) / 3;
        local_c_g = 0x82;
        local_8 = local_18_b * 0x14 + 0x82;
        local_1c_a = local_1c_a > 0 ? local_1c_a : 0;
        if (local_1c_a - local_10_f > local_14_b) {
            local_1c_a = local_10_f + local_14_b;
        }
        *(short *)(DAT_0069eea0 + DAT_0069c998 * 2 + player_team * 0xe78 + local_4_l * 0x18) = local_1c_a;
        FUN_00475ec0(DAT_0069c998, local_4_l, 2);
        FUN_00476390(local_4_l, 1);
        DAT_006b3d28 = 1;
        return;
        break;
    default:
        FUN_00450ad0();
        return;
    }
}
