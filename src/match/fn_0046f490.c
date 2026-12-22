// MATCH: exact
// Oracle function at virtual address 0x0046f490.

#include "control.h"

extern unsigned int DAT_006803c4;
extern unsigned char DAT_00690a10;
extern unsigned int active_control;
extern unsigned int DAT_00717ca4;
int FUN_0046f290(int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);

void FUN_0046f490(int param_1)
{
    DAT_006803c4 = 0;
    DAT_00717ca4 = active_control;
    FUN_0046f290(param_1, page_controls[param_1].text_x,
        &DAT_00690a10 + param_1 * 0x32, DAT_006803c4 | 2);
}
