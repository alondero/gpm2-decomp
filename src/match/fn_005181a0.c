// MATCH: exact
// Oracle function at virtual address 0x005181a0.

#include "window.h"

extern int network_mode;
extern char DAT_006510d0;
extern int DAT_0071be78;
int FUN_00481250();
int FUN_00517340();
void FUN_00518200();

void FUN_005181a0()
{
    if (network_mode != 0 && (windows[0].page_draw != (int)FUN_00481250 || DAT_0071be78 != 0)) {
    } else {
        if (FUN_00517340() == 0) {
            DAT_006510d0 = 1;
            FUN_00518200();
        }
    }
}
