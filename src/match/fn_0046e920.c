// MATCH: exact
// Oracle function at virtual address 0x0046e920.

#include "team.h"

extern char DAT_0069ced4[];
extern char DAT_0069f16c[];
extern char DAT_006b2250[];
extern char text_buffer[];
extern char title_buffer[];
extern int main_window;
extern int app_instance;
extern int FUN_00406e20();
extern int FUN_0044d760();
extern int FUN_0045bae0();
extern int FUN_0045c000();
extern int FUN_0046daa0();
extern int FUN_0046db80();
extern int FUN_0046e8c0();
extern int FUN_0046ec20();
extern int FUN_004a6370();
extern int FUN_004c9950();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void FUN_0046e920(int param_1, int param_2, int param_3, int param_4)
{
    int local_e0_i;
    int local_dc_g;
    int local_d4_h;
    int local_d8_i;
    int local_d0_h;
    int local_cc_f;
    char local_c8_h[200];

    local_d4_h = 0;
    local_d0_h = 0;
    for (local_d8_i = param_3; (local_d8_i + 0) < param_4; local_d8_i++) {
        if (FUN_0046e8c0(param_1, param_2, local_d8_i) != 0) {
            local_cc_f = FUN_004c9950(param_1, local_d8_i);
            local_d4_h += *(int *)(DAT_006b2250 + (*(unsigned char *)(DAT_0069f16c + (local_d8_i << 4) + param_1 * 0xe78 + local_cc_f) + (local_d8_i << 4)) * 6);
            local_d0_h += 0xa;
        }
    }
    if (FUN_0046db80(param_1, local_d0_h, local_d4_h) != 0) {
        LoadStringA(app_instance, 0x2719, (int)text_buffer, 0xff);
        local_dc_g = (int)text_buffer;
        sprintf((int)local_c8_h, local_dc_g, FUN_004a6370(local_d4_h));
        LoadStringA(app_instance, 0x26fa, (int)title_buffer, 0xff);
        local_e0_i = (int)title_buffer;
        if (FUN_0044d760(main_window, (int)local_c8_h, local_e0_i, 1) == 1) {
            for (local_d8_i = param_3; (local_d8_i + 0) < param_4; local_d8_i++) {
                if (FUN_0046e8c0(param_1, param_2, local_d8_i) != 0) {
                    local_cc_f = FUN_004c9950(param_1, local_d8_i);
                    if (FUN_0045bae0(param_1, param_2, local_d8_i, ((unsigned char (*)[16])(&teams[param_1].part_owned[0][local_cc_f]))[local_d8_i][0], 0) == 0 && FUN_0045c000(param_1, ((unsigned char (*)[16])(&teams[param_1].part_owned[0][local_cc_f]))[local_d8_i][0]) != 0) {
                        FUN_0045bae0(param_1, param_2, local_d8_i, teams[param_1].part_owned[local_d8_i][*(char *)(DAT_0069ced4 + local_d8_i)], 0);
                    }
                }
            }
            FUN_0046daa0(param_1, param_2);
            FUN_00406e20(4);
            FUN_0046ec20();
        }
    }
}
