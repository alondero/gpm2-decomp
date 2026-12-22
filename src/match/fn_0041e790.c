// MATCH: exact
// Oracle function at virtual address 0x0041e790.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "staff.h"

extern unsigned char DAT_0053e018;
extern unsigned char DAT_0053e030;
extern unsigned char DAT_0069d25e;
extern unsigned char DAT_0069d268;
extern unsigned char DAT_006ac4fc;
extern unsigned char DAT_006ac506;
extern unsigned char DAT_006ad16c;
extern unsigned char DAT_006ad176;
extern unsigned char DAT_006b3d4c;
extern unsigned char DAT_006b3d56;

void FUN_0041e790(unsigned int param_1, int param_2, int param_3)
{
    int local_8;

    for (local_8 = 0; local_8 < 5; local_8 = local_8 + 1) {
        switch(param_1) {
        case 4:
            if (param_3 == 1) {
                *(int *)(&DAT_0053e018 + local_8 * 4) =
                    (int)designers[param_2].assistants[local_8];
                *(unsigned int *)(&DAT_0053e030 + local_8 * 4) =
                    designers[param_2].assistant_salary[local_8];
            }
            else {
                designers[param_2].assistants[local_8] =
                    (short)*(unsigned int *)(&DAT_0053e018 + local_8 * 4);
                designers[param_2].assistant_salary[local_8] =
                    *(unsigned int *)(&DAT_0053e030 + local_8 * 4);
            }
            break;
        case 5:
            if (param_3 == 1) {
                *(int *)(&DAT_0053e018 + local_8 * 4) =
                    (int)engineers[param_2].assistants[local_8];
                *(unsigned int *)(&DAT_0053e030 + local_8 * 4) =
                    engineers[param_2].assistant_salary[local_8];
            }
            else {
                engineers[param_2].assistants[local_8] =
                    (short)*(unsigned int *)(&DAT_0053e018 + local_8 * 4);
                engineers[param_2].assistant_salary[local_8] =
                    *(unsigned int *)(&DAT_0053e030 + local_8 * 4);
            }
            break;
        case 6:
            if (param_3 == 1) {
                *(int *)(&DAT_0053e018 + local_8 * 4) =
                    (int)mechanics[param_2].assistants[local_8];
                *(unsigned int *)(&DAT_0053e030 + local_8 * 4) =
                    mechanics[param_2].assistant_salary[local_8];
            }
            else {
                mechanics[param_2].assistants[local_8] =
                    (short)*(unsigned int *)(&DAT_0053e018 + local_8 * 4);
                mechanics[param_2].assistant_salary[local_8] =
                    *(unsigned int *)(&DAT_0053e030 + local_8 * 4);
            }
            break;
        case 7:
            if (param_3 == 1) {
                *(int *)(&DAT_0053e018 + local_8 * 4) =
                    (int)commercial_managers[param_2].assistants[local_8];
                *(unsigned int *)(&DAT_0053e030 + local_8 * 4) =
                    commercial_managers[param_2].assistant_salary[local_8];
            }
            else {
                commercial_managers[param_2].assistants[local_8] =
                    (short)*(unsigned int *)(&DAT_0053e018 + local_8 * 4);
                commercial_managers[param_2].assistant_salary[local_8] =
                    *(unsigned int *)(&DAT_0053e030 + local_8 * 4);
            }
            break;
        }
    }
}
