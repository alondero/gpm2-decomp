// MATCH: exact
// Oracle function at virtual address 0x0050bfa0.

#include "staff.h"
#include "driver.h"

extern short player_team;
int find_designer(int param_1);
int find_engineer(int param_1);
int find_mechanic(int param_1);
int find_driver(unsigned int param_1, unsigned int param_2);
int rand();

void FUN_0050bfa0(void)
{
    int iVar1;
    int iVar2;

    if ((rand() * 2) / 0x7fff == 0) {
        iVar2 = find_designer((int)player_team);
        if (designers[iVar2].morale < 4) {
            (designers[iVar2].morale)++;
        }
        iVar1 = find_mechanic((int)player_team);
        if (mechanics[iVar1].morale < 4) {
            (mechanics[iVar1].morale)++;
        }
        iVar1 = find_engineer((int)player_team);
        if (engineers[iVar1].morale < 4) {
            (engineers[iVar1].morale)++;
        }
        iVar1 = find_driver((int)player_team, 0) - 1;
        if ((char)drivers[iVar1].morale < 4) {
            drivers[iVar1].morale++;
        }
        iVar1 = find_driver((int)player_team, 1) - 1;
        if ((char)drivers[iVar1].morale < 4) {
            drivers[iVar1].morale++;
        }
        iVar1 = find_driver((int)player_team, 2) - 1;
        if ((iVar1 >= 0) && ((char)drivers[iVar1].morale < 4)) {
            drivers[iVar1].morale++;
        }
    }
}
