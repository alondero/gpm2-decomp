// MATCH: exact
// Oracle function at virtual address 0x00477030.

#include "team.h"

extern unsigned int DAT_0069c994[];
extern unsigned char team_names;
extern short player_team;
extern unsigned char text_colour;
extern unsigned char DAT_00717e68;
extern unsigned char *manager_names;
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
unsigned int FUN_00464e40(unsigned int param_1);
int FUN_004a61e0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);

void FUN_00477030(void)
{
    struct {
        int local_10;
        int local_c;
        int iVar1;
    } s;

    for (s.local_c = 0, s.local_10 = 0; s.local_c < 0xd; s.local_c = s.local_c + 1) {
        if ((s.local_c != (player_team + 0)) && (teams[s.local_c].control != 2)) {
            if (FUN_00464e40(s.local_c) == 0) {
                if (s.local_c == DAT_0069c994[0] + 0) {
                    text_colour = 0xdc;
                }
                else {
                    text_colour = 0xb;
                }
                s.iVar1 = s.local_10 * 0x10 + 0x6e;
                s.local_10 = s.local_10 + 1;
                draw_text(&team_names + (unsigned int)teams[s.local_c].name * 0x14, 0x32, s.iVar1,
                    0);
                draw_text((&manager_names)[teams[s.local_c].manager], 0xa0,
                    s.iVar1, 0);
                FUN_004a61e0(&DAT_00717e68, (6 - (unsigned int)teams[s.local_c].security_adviser) * 10000, 0x125,
                    s.iVar1, 0);
            }
        }
    }
}
