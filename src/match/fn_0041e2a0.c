// MATCH: exact
// Oracle function at virtual address 0x0041e2a0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "staff.h"
#include "team.h"

extern char DAT_0069d241;
extern char DAT_0069d244;
extern char DAT_0069d248;
extern char DAT_0069d254;
extern char DAT_0069d256;
extern char DAT_0069d25a;
extern char DAT_0069d25e;
extern char DAT_0069d268;
extern char DAT_006ac4e4;
extern char DAT_006ac4e8;
extern char DAT_006ac4f4;
extern char DAT_006ac4f8;
extern char DAT_006ac4fc;
extern char DAT_006ac506;
extern char DAT_006ad154;
extern char DAT_006ad158;
extern char DAT_006ad164;
extern char DAT_006ad168;
extern char DAT_006ad16c;
extern char DAT_006ad176;
extern char DAT_006b3d34;
extern char DAT_006b3d38;
extern char DAT_006b3d44;
extern char DAT_006b3d48;
extern char DAT_006b3d4c;
extern char DAT_006b3d56;
extern int DAT_006b7430;
extern char DAT_006e9328;

void FUN_0041e2a0(void)
{
    struct frame {
        int max2;
        int inner;
        int tyre;
        int value;
        int value2;
        int outer;
        int min2;
        int min1;
        int out;
        int max1;
    } f;

    f.out = 0;
    for (f.outer = 0; f.outer < 7; f.outer = f.outer + 1) {
        f.min1 = 999999;
        f.min2 = 0x7f;
        f.max1 = 0;
        f.max2 = 0;
        for (f.inner = 0; f.inner < 0x20; f.inner = f.inner + 1) {
            switch(DAT_006e9328) {
            case 4:
                if (f.outer < 5) {
                    f.value = designers[f.inner].assistant_salary[f.outer];
                    f.value2 = (int)designers[f.inner].assistants[f.outer];
                }
                else if (f.outer == 5) {
                    f.value = designers[f.inner].salary;
                    f.value2 = designers[f.inner].race_bonus;
                }
                else {
                    f.value = designers[f.inner].contract_length;
                    f.value2 = designers[f.inner].championship_bonus;
                }
                break;
            case 5:
                if (f.outer < 5) {
                    f.value = engineers[f.inner].assistant_salary[f.outer];
                    f.value2 = (int)engineers[f.inner].assistants[f.outer];
                }
                else if (f.outer == 5) {
                    f.value = engineers[f.inner].salary;
                    f.value2 = engineers[f.inner].race_bonus;
                }
                else {
                    f.value = engineers[f.inner].contract_length;
                    f.value2 = engineers[f.inner].championship_bonus;
                }
                break;
            case 6:
                if (f.outer < 5) {
                    f.value = mechanics[f.inner].assistant_salary[f.outer];
                    f.value2 = (int)mechanics[f.inner].assistants[f.outer];
                }
                else if (f.outer == 5) {
                    f.value = mechanics[f.inner].salary;
                    f.value2 = mechanics[f.inner].race_bonus;
                }
                else {
                    f.value = mechanics[f.inner].contract_length;
                    f.value2 = mechanics[f.inner].championship_bonus;
                }
                break;
            case 7:
                f.tyre = (int)(char)commercial_managers[f.inner].team;
                if (f.outer < 5) {
                    f.value = commercial_managers[f.inner].assistant_salary[f.outer];
                    f.value2 = (int)commercial_managers[f.inner].assistants[f.outer];
                }
                else if ((f.outer == 5) && (f.tyre < 0xd)) {
                    f.value = commercial_managers[f.inner].salary;
                    commercial_managers[f.inner].race_bonus =
                        ((unsigned int)commercial_managers[f.inner].field_14 *
                        teams[f.tyre].sponsor_income) / 100;
                    f.value2 = commercial_managers[f.inner].race_bonus;
                }
                else if (f.tyre < 0xd) {
                    f.value = commercial_managers[f.inner].contract_length;
                    commercial_managers[f.inner].championship_bonus =
                        ((unsigned int)commercial_managers[f.inner].field_14 *
                        teams[f.tyre].sponsor_income) / 100;
                    f.value2 = commercial_managers[f.inner].championship_bonus;
                }
            default:
                break;
            }
            if (f.value < f.min1) {
                f.min1 = f.value;
            }
            if (f.max1 < f.value) {
                f.max1 = f.value;
            }
            if (f.value2 < f.min2) {
                f.min2 = f.value2;
            }
            if ((f.max2 + 0) < f.value2) {
                f.max2 = f.value2;
            }
        }
        (&DAT_006b7430)[f.out] = f.min1;
        f.out++;
        (&DAT_006b7430)[f.out] = f.max1;
        f.out++;
        (&DAT_006b7430)[f.out] = f.max1 - f.min1;
        f.out++;
        (&DAT_006b7430)[f.out] = f.min2;
        f.out++;
        (&DAT_006b7430)[f.out] = f.max2;
        f.out++;
        (&DAT_006b7430)[f.out] = f.max2 - f.min2;
        f.out++;
    }
}
