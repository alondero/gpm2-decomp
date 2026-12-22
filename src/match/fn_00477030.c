// MATCH: exact
// Oracle function at virtual address 0x00477030.

#include "team.h"

extern unsigned int page_choice_1[];
extern unsigned char team_names;
extern short player_team;
extern unsigned char text_colour;
extern unsigned char DAT_00717e68;
extern unsigned char *manager_names;
int draw_text(unsigned char *text, int x, int y, int font);
unsigned int FUN_00464e40(unsigned int team);
int draw_money(unsigned int prefix, unsigned int amount, unsigned int x, unsigned int y, unsigned int font);

void FUN_00477030(void)
{
    struct {
        int local_10;
        int team;
        int y;
    } s;

    for (s.team = 0, s.local_10 = 0; s.team < 0xd; s.team = s.team + 1) {
        if ((s.team != (player_team + 0)) && (teams[s.team].control != 2)) {
            if (FUN_00464e40(s.team) == 0) {
                if (s.team == page_choice_1[0] + 0) {
                    text_colour = 0xdc;
                }
                else {
                    text_colour = 0xb;
                }
                s.y = s.local_10 * 0x10 + 0x6e;
                s.local_10 = s.local_10 + 1;
                draw_text(&team_names + (unsigned int)teams[s.team].name * 0x14, 0x32, s.y,
                    0);
                draw_text((&manager_names)[teams[s.team].manager], 0xa0,
                    s.y, 0);
                draw_money(&DAT_00717e68, (6 - (unsigned int)teams[s.team].security_adviser) * 10000, 0x125,
                    s.y, 0);
            }
        }
    }
}
