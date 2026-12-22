// MATCH: exact
// Oracle function at virtual address 0x004278d0.

#include "driver.h"

int FUN_004279b0(void);
int FUN_004417d0(unsigned int param_1, unsigned int param_2);

int FUN_004278d0(int param_1)
{
    struct {
        int second;
        int first;
        int uVar1;
        int iVar2;
        int result;
    } s;

    s.iVar2 = FUN_004279b0();
    s.uVar1 = drivers[s.iVar2].team;
    s.first = FUN_004417d0(s.uVar1, 1);
    drivers[s.first - 1].seat = 2;
    s.second = FUN_004417d0(s.uVar1, 0);
    drivers[s.second - 1].seat = 1;
    drivers[param_1].team = s.uVar1;
    drivers[param_1].seat = 0;
    s.result = s.iVar2;
    if (s.result >= 0) {
    }
    return s.result;
}
