// MATCH: exact
// Oracle function at virtual address 0x004c17b0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char DAT_0069f136;
extern unsigned char DAT_0069f156;
extern unsigned char DAT_006ad162;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006e8a00;
extern unsigned int DAT_006e932c;
extern int DAT_006f7348;
int FUN_00441710(int param_1);
unsigned int FUN_0044d760(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);
int FUN_004c1760(int param_1, int param_2);

unsigned int FUN_004c17b0(int param_1, int param_2)
{
    char *pcVar3;
    char *pcVar4;

    if (FUN_004c1760(param_1, param_2) == 0) {
        LoadStringA(DAT_006f7348, 0x1aff, &DAT_006e8a00, 0xff);
        pcVar3 = &DAT_006e8a00;
        LoadStringA(DAT_006f7348, 0x1afe, &DAT_006dace0, 0xff);
        pcVar4 = &DAT_006dace0;
        FUN_0044d760(DAT_006e932c, pcVar4, pcVar3, 0);
        (&DAT_0069f156)[param_1 * 0xe78]++;

        if ((&DAT_0069f156)[param_1 * 0xe78] == 25) {
            if (0 < *(short *)(&DAT_006ad162 + FUN_00441710(param_1) * 0x4c)) {
                (*(short *)(&DAT_006ad162 + FUN_00441710(param_1) * 0x4c))--;
            }
        }
        return 0;
    }
    else {
        *(int *)(&DAT_0069f136 + param_1 * 0xe78) = *(int *)(&DAT_0069f136 + param_1 * 0xe78) - param_2;
    }
    return 1;
}
