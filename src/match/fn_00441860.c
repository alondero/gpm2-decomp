// MATCH: exact
// Oracle function at virtual address 0x00441860.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern int DAT_0069c998;
extern int DAT_0069c99c;
extern unsigned char DAT_0069d250;
extern unsigned char DAT_0069df01;
extern unsigned char DAT_006ac4f0;
extern unsigned char DAT_006ad160;
extern unsigned char DAT_006b3d40;
extern int DAT_006be744;
extern unsigned char DAT_006dace0;
extern int DAT_006e8eec;
extern int DAT_006f7348;
extern int DAT_006f734c;
extern int _DAT_00697430;
int FUN_00405b30(char *param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned int param_6);
int FUN_004066f0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);
int FUN_00406770(unsigned char param_1);
int FUN_00441a10(void);
int FUN_00441b60(void);
int FUN_00449fb0(unsigned char param_1);

void FUN_00441860(void)
{
    int iVar1;

    int local_8;

    local_8 = 0;
    switch(DAT_0069c998) {
    case 1:
        _DAT_00697430 = (int)(char)(&DAT_006b3d40)[DAT_0069c99c * 0x4c];
        break;
    case 2:
        _DAT_00697430 = (int)(char)(&DAT_006ac4f0)[DAT_0069c99c * 0x4c];
        break;
    case 3:
        _DAT_00697430 = (int)(char)(&DAT_006ad160)[DAT_0069c99c * 0x4c];
        break;
    case 4:
        _DAT_00697430 = (int)(char)(&DAT_0069d250)[DAT_0069c99c * 0x4e];
        break;
    case 5:
        _DAT_00697430 = (int)(char)(&DAT_0069df01)[DAT_0069c99c * 0x20];
        break;
    }
    LoadStringA(DAT_006f7348, 0x1202, &DAT_006dace0, 0xff);
    iVar1 = (int)&DAT_006dace0;
    FUN_00405b30(iVar1, 0x120, 0x120, 8, FUN_00441a10, FUN_00441b60);
    DAT_006e8eec = 0xf;
    DAT_006be744 = 0x22;
    FUN_00449fb0(2);
    for (; local_8 < 10; local_8 = local_8 + 1) {
        FUN_004066f0(local_8, DAT_006e8eec + 0x12, local_8 * 0x12 + 100,
            (&DAT_006e8eec)[0] + DAT_006f734c - 0x12, local_8 * 0x12 + 0x76);
    }
    FUN_00406770(0);
}
