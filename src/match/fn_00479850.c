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
int load_backdrop(char *name, unsigned int flags);
int FUN_0047a060(int team, int seat, int param_3, unsigned int param_4, int redraw);
int sign_sponsor(int sponsor, int team, int slot, int amount, unsigned int races);
int sprintf();

void FUN_00479850(void)
{
    int j;
    char name [200];

    if ((DAT_006ba644 != 0) && (0x61 <= pressed_key) && (pressed_key <= 0x7a)) {
        j = 0;
        load_backdrop(s_spondeal_pcx_007184b0, 0x34);
        sprintf(name, s_cars_carovr_d_pcx_007184c0, (unsigned int)teams[player_team].livery)
            ;
        load_backdrop(name, 0x34);
        sprintf(name, s_cars_suitcl_d_pcx_007184d4, (unsigned int)teams[player_team].livery)
            ;
        load_backdrop(name, 0x74);
        for (; j < 0x16; j = j + 1) {
            sign_sponsor(pressed_key - 0x61, (int)player_team, j, 20000, 2);
            FUN_0047a060(0, 0, j, 0xffffffff, 1);
        }
    }
    else {
        FUN_00409c40(pressed_key);
    }
    pressed_key = 0;
}
