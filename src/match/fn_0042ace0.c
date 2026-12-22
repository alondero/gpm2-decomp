// MATCH: exact
// Oracle function at virtual address 0x0042ace0.

#include "driver.h"

extern char DAT_00715f70[];
extern char DAT_00715f74[];
extern char DAT_00715f78[];
extern char DAT_00715f7c[];
extern int draw_grouped_number();
extern int draw_text();
extern int draw_money();

int draw_driver_salary(int driver, int x, int y, int param_4)
{
    if (drivers[driver].pays_to_drive != 0) {
        x = draw_text((int)DAT_00715f70, x, y, 0);
        if (param_4 != 0) {
            x = draw_money((int)DAT_00715f74, drivers[driver].salary, x, y, 0);
        }
        else {
            x = draw_grouped_number(drivers[driver].salary, x, y, 0);
        }
        return draw_text((int)DAT_00715f78, x, y, 0);
    }
    else {
        if (param_4 != 0) {
            x = draw_money((int)DAT_00715f7c, drivers[driver].salary, x, y, 0);
        }
        else {
            x = draw_grouped_number(drivers[driver].salary, x, y, 0);
        }
        return x;
    }
}
