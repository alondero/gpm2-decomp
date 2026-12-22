// MATCH: exact
// Oracle function at virtual address 0x004087b0.

#include "driver.h"

extern char driver_names[];
extern char invented_names[];

int driver_name(int driver)
{
    char local_4;

    local_4 = drivers[driver].id;
    if (local_4 < 0) {
        local_4 = -local_4;
        local_4--;
        return (int)(invented_names + local_4 * 0x14);
    }
    else {
        if (local_4 > 0x4e) {
            local_4 = 0xff - local_4;
            return (int)(invented_names + local_4 * 0x14);
        }
        else {
            return (int)(driver_names + local_4 * 0x15);
        }
    }
}
