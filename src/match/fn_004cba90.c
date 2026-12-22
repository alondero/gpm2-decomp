// MATCH: exact
// Oracle function at virtual address 0x004cba90.

#include "team.h"

extern int unused_0;
extern unsigned int network_player;
extern unsigned int network_mode;
extern unsigned char team_names;
extern unsigned char DAT_00719908;
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int strcat();
int strcpy();

void show_message_to_team(int team, unsigned int handle, unsigned int text, char *text_2, unsigned int flags
    )
{
    char title [200];
    int local_8;

    local_8 = 0;
    if (teams[team].control == 1) {
        strcpy(title, text_2);
        strcat(title, &DAT_00719908);
        strcat(title, &team_names + (unsigned int)teams[team].name * 0x14);
        if (network_mode != 0) {
            if (network_player == team) {
                local_8 = 1;
            }
            else {
            }
        }
        else {
            local_8 = 1;
        }
        if (local_8 != 0) {
            show_message(handle, text, title, flags);
        }
    }
}
