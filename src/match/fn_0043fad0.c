// MATCH: exact
// Oracle function at virtual address 0x0043fad0.

#include "driver.h"

extern unsigned int DAT_0069c998;
extern unsigned char DAT_006dd500;
extern unsigned int DAT_00713cf0;
extern unsigned int panel_control;
int FUN_0043e580(void);
int FUN_0046f700(int param_1, int param_2);
int atol();

void FUN_0043fad0(void)
{
    struct {
        int local_c;
        long lVar1;
    } s;

    s.local_c = 0;
    if (panel_control == -1) {
        FUN_0046f700(2, 4);
    }
    else if (panel_control == 0) {
        for (; s.local_c < 3; s.local_c = s.local_c + 1) {
            s.lVar1 = atol(&DAT_006dd500 + (s.local_c + 2) * 50);
            switch (s.local_c) {
            case 0:
                drivers[DAT_0069c998].salary = s.lVar1;
                drivers[DAT_0069c998].field_2c =
                    drivers[DAT_0069c998].salary;
                *(unsigned int *)(DAT_00713cf0 + 0x2c) = drivers[DAT_0069c998].field_2c;
                *(unsigned int *)(DAT_00713cf0 + 4) = drivers[DAT_0069c998].salary;
                break;
            case 1:
                drivers[DAT_0069c998].race_bonus = s.lVar1;
                *(long *)(DAT_00713cf0 + 0x18) = s.lVar1;
                break;
            case 2:
                drivers[DAT_0069c998].championship_bonus = s.lVar1;
                *(long *)(DAT_00713cf0 + 0x1c) = s.lVar1;
                break;
            }
        }
    }
    if ((panel_control == 0) || (panel_control == 1)) {
        FUN_0043e580();
    }
}
