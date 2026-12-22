// MATCH: exact
// Oracle function at virtual address 0x0042ace0.

#include "driver.h"

extern char DAT_00715f70[];
extern char DAT_00715f74[];
extern char DAT_00715f78[];
extern char DAT_00715f7c[];
extern int FUN_00403830();
extern int FUN_004039a0();
extern int FUN_004a61e0();

int FUN_0042ace0(int param_1, int param_2, int param_3, int param_4)
{
    if (drivers[param_1].field_30 != 0) {
        param_2 = FUN_004039a0((int)DAT_00715f70, param_2, param_3, 0);
        if (param_4 != 0) {
            param_2 = FUN_004a61e0((int)DAT_00715f74, drivers[param_1].salary, param_2, param_3, 0);
        }
        else {
            param_2 = FUN_00403830(drivers[param_1].salary, param_2, param_3, 0);
        }
        return FUN_004039a0((int)DAT_00715f78, param_2, param_3, 0);
    }
    else {
        if (param_4 != 0) {
            param_2 = FUN_004a61e0((int)DAT_00715f7c, drivers[param_1].salary, param_2, param_3, 0);
        }
        else {
            param_2 = FUN_00403830(drivers[param_1].salary, param_2, param_3, 0);
        }
        return param_2;
    }
}
