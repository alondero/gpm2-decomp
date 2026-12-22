// MATCH: exact
// Oracle function at virtual address 0x00479850.

#include "team.h"

extern unsigned char DAT_006ba644;
extern short player_team;
extern unsigned int pressed_key;
extern char s_cars_carovr_d_pcx_007184c0[];
extern char s_cars_suitcl_d_pcx_007184d4[];
extern char s_spondeal_pcx_007184b0[];
int FUN_00409c40(void);
int load_backdrop(char *param_1, unsigned int param_2);
int FUN_0047a060(int param_1, int param_2, int param_3, unsigned int param_4, int param_5);
int FUN_0047b0f0(int param_1, int param_2, int param_3, int param_4, unsigned int param_5);
int sprintf();

void FUN_00479850(void)
{
    int local_d0;
    char local_cc [200];

    if ((DAT_006ba644 != 0) && (0x61 <= pressed_key) && (pressed_key <= 0x7a)) {
        local_d0 = 0;
        load_backdrop(s_spondeal_pcx_007184b0, 0x34);
        sprintf(local_cc, s_cars_carovr_d_pcx_007184c0, (unsigned int)teams[player_team].livery)
            ;
        load_backdrop(local_cc, 0x34);
        sprintf(local_cc, s_cars_suitcl_d_pcx_007184d4, (unsigned int)teams[player_team].livery)
            ;
        load_backdrop(local_cc, 0x74);
        for (; local_d0 < 0x16; local_d0 = local_d0 + 1) {
            FUN_0047b0f0(pressed_key - 0x61, (int)player_team, local_d0, 20000, 2);
            FUN_0047a060(0, 0, local_d0, 0xffffffff, 1);
        }
    }
    else {
        FUN_00409c40(pressed_key);
    }
    pressed_key = 0;
}
