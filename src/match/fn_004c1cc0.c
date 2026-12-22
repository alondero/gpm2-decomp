// MATCH: exact
// Oracle function at virtual address 0x004c1cc0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char DAT_0069f14e;
extern unsigned char DAT_0069f158;
extern unsigned char DAT_006ac4f2;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006e8a00;
extern unsigned int DAT_006e932c;
extern int DAT_006f7348;
int FUN_004416b0(int param_1);
unsigned int FUN_0044d760(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);

unsigned int FUN_004c1cc0(int param_1, int param_2)
{
    char *pcVar3;
    char *pcVar4;

    if (param_2 < *(int *)(&DAT_0069f14e + param_1 * 0xe78)) {
        *(int *)(&DAT_0069f14e + param_1 * 0xe78) = *(int *)(&DAT_0069f14e + param_1 * 0xe78) - param_2;
    }
    else {
        LoadStringA(DAT_006f7348, 0x1b03, &DAT_006e8a00, 0xff);
        pcVar3 = &DAT_006e8a00;
        LoadStringA(DAT_006f7348, 0x1b02, &DAT_006dace0, 0xff);
        pcVar4 = &DAT_006dace0;
        FUN_0044d760(DAT_006e932c, pcVar4, pcVar3, 0);
        (&DAT_0069f158)[param_1 * 0xe78]++;

        if ((&DAT_0069f158)[param_1 * 0xe78] == 25) {
            if (0 < *(short *)(&DAT_006ac4f2 + FUN_004416b0(param_1) * 0x4c)) {
                (*(short *)(&DAT_006ac4f2 + FUN_004416b0(param_1) * 0x4c))--;
            }
        }
        return 0;
    }
    return 1;
}
