// MATCH: exact
// Oracle function at virtual address 0x0041e790.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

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
                    (int)*(short *)(&DAT_006b3d4c + local_8 * 2 + param_2 * 0x4c);
                *(unsigned int *)(&DAT_0053e030 + local_8 * 4) =
                    *(unsigned int *)(&DAT_006b3d56 + local_8 * 4 + param_2 * 0x4c);
            }
            else {
                *(short *)(&DAT_006b3d4c + local_8 * 2 + param_2 * 0x4c) =
                    (short)*(unsigned int *)(&DAT_0053e018 + local_8 * 4);
                *(unsigned int *)(&DAT_006b3d56 + local_8 * 4 + param_2 * 0x4c) =
                    *(unsigned int *)(&DAT_0053e030 + local_8 * 4);
            }
            break;
        case 5:
            if (param_3 == 1) {
                *(int *)(&DAT_0053e018 + local_8 * 4) =
                    (int)*(short *)(&DAT_006ac4fc + local_8 * 2 + param_2 * 0x4c);
                *(unsigned int *)(&DAT_0053e030 + local_8 * 4) =
                    *(unsigned int *)(&DAT_006ac506 + local_8 * 4 + param_2 * 0x4c);
            }
            else {
                *(short *)(&DAT_006ac4fc + local_8 * 2 + param_2 * 0x4c) =
                    (short)*(unsigned int *)(&DAT_0053e018 + local_8 * 4);
                *(unsigned int *)(&DAT_006ac506 + local_8 * 4 + param_2 * 0x4c) =
                    *(unsigned int *)(&DAT_0053e030 + local_8 * 4);
            }
            break;
        case 6:
            if (param_3 == 1) {
                *(int *)(&DAT_0053e018 + local_8 * 4) =
                    (int)*(short *)(&DAT_006ad16c + local_8 * 2 + param_2 * 0x4c);
                *(unsigned int *)(&DAT_0053e030 + local_8 * 4) =
                    *(unsigned int *)(&DAT_006ad176 + local_8 * 4 + param_2 * 0x4c);
            }
            else {
                *(short *)(&DAT_006ad16c + local_8 * 2 + param_2 * 0x4c) =
                    (short)*(unsigned int *)(&DAT_0053e018 + local_8 * 4);
                *(unsigned int *)(&DAT_006ad176 + local_8 * 4 + param_2 * 0x4c) =
                    *(unsigned int *)(&DAT_0053e030 + local_8 * 4);
            }
            break;
        case 7:
            if (param_3 == 1) {
                *(int *)(&DAT_0053e018 + local_8 * 4) =
                    (int)*(short *)(&DAT_0069d25e + local_8 * 2 + param_2 * 0x4e);
                *(unsigned int *)(&DAT_0053e030 + local_8 * 4) =
                    *(unsigned int *)(&DAT_0069d268 + local_8 * 4 + param_2 * 0x4e);
            }
            else {
                *(short *)(&DAT_0069d25e + local_8 * 2 + param_2 * 0x4e) =
                    (short)*(unsigned int *)(&DAT_0053e018 + local_8 * 4);
                *(unsigned int *)(&DAT_0069d268 + local_8 * 4 + param_2 * 0x4e) =
                    *(unsigned int *)(&DAT_0053e030 + local_8 * 4);
            }
            break;
        }
    }
}
