// MATCH: exact
// Oracle function at virtual address 0x00474f00.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "driver.h"
#include "team.h"

extern char DAT_0069ec14;
extern char DAT_0069ec18;
extern char DAT_0069ec1c;
extern char DAT_0069ec20;
extern char DAT_0069ec2c;
extern char DAT_006adb21;
extern char DAT_006adb22;
extern char DAT_006adb24;
extern char DAT_006adb34;

void FUN_00474f00(unsigned int param_1)
{
    struct {
        int adjusted;
        int index;
        int unused;
        int factor;
    } local;

    local.index = 0;
    local.unused = 0;
    teams[param_1].insurance_premium[0] = 0;
    teams[param_1].insurance_premium[1] = 0;
    teams[param_1].insurance_premium[2] = 0;
    for (; local.index < 0x4e; local.index = local.index + 1) {
        if (drivers[local.index].team == param_1) {
            local.factor = 0;
            teams[(unsigned int)drivers[local.index].team].insurance_premium[(unsigned int)drivers[local.index].seat] = 0;
            if (((&DAT_0069ec20)
                [(unsigned int)drivers[local.index].seat * 4 +
                (unsigned int)drivers[local.index].team * 0xe78] & 4) == 4) {
                local.factor = 0x1b - (char)drivers[local.index].experience * 2;
                local.adjusted = (drivers[local.index].salary * local.factor) / 100 / 16;
                if (local.adjusted < 10000) {
                    local.adjusted = 10000;
                }
                teams[(unsigned int)drivers[local.index].team].insurance_premium[(unsigned int)drivers[local.index].seat] =
                    teams[(unsigned int)drivers[local.index].team].insurance_premium[(unsigned int)drivers[local.index].seat] + local.adjusted;
            }
            if (((&DAT_0069ec20)
                [(unsigned int)drivers[local.index].seat * 4 +
                (unsigned int)drivers[local.index].team * 0xe78] & 2) == 2) {
                local.factor = 7 - (char)drivers[local.index].experience;
                local.adjusted = (drivers[local.index].salary * local.factor) / 100 / 16;
                if (local.adjusted < 5000) {
                    local.adjusted = 5000;
                }
                teams[(unsigned int)drivers[local.index].team].insurance_premium[(unsigned int)drivers[local.index].seat] =
                    teams[(unsigned int)drivers[local.index].team].insurance_premium[(unsigned int)drivers[local.index].seat] + local.adjusted;
            }
        }
    }
    teams[param_1].insurance_cost =
        (teams[param_1].insurance_premium[1] * 1) + (teams[param_1].insurance_premium[0] * 1) +
        teams[param_1].insurance_premium[2] + 0x3d09;
}
