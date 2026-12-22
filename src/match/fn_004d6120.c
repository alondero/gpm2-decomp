// MATCH: exact
// Oracle function at virtual address 0x004d6120.

#include "team.h"

extern short DAT_006dc7e0;
int FUN_004ce500(void);

void FUN_004d6120(int param_1)
{
    switch(param_1) {
    case 0:
        FUN_004ce500();
        break;
    case 1:
        teams[(int)(short)DAT_006dc7e0].cash = 0;
        break;
    }
}
