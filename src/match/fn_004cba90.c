// MATCH: exact
// Oracle function at virtual address 0x004cba90.

#include "team.h"

extern int unused_0;
extern unsigned int network_player;
extern unsigned int network_mode;
extern unsigned char team_names;
extern unsigned char DAT_00719908;
unsigned int show_message(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);
int strcat();
int strcpy();

void FUN_004cba90(int param_1, unsigned int param_2, unsigned int param_3, char *param_4, unsigned int param_5
    )
{
    char local_d0 [200];
    int local_8;

    local_8 = 0;
    if (teams[param_1].control == 1) {
        strcpy(local_d0, param_4);
        strcat(local_d0, &DAT_00719908);
        strcat(local_d0, &team_names + (unsigned int)teams[param_1].name * 0x14);
        if (network_mode != 0) {
            if (network_player == param_1) {
                local_8 = 1;
            }
            else {
            }
        }
        else {
            local_8 = 1;
        }
        if (local_8 != 0) {
            show_message(param_2, param_3, local_d0, param_5);
        }
    }
}
