// MATCH: exact
// Oracle function at virtual address 0x00441060.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern int DAT_0069c998;
extern unsigned int DAT_0069c99c;
extern unsigned char DAT_0069d241;
extern unsigned char DAT_006ac4e1;
extern unsigned char DAT_006ad151;
extern unsigned char DAT_006b3d31;
extern unsigned int DAT_006be744;
extern unsigned char DAT_006dace0;
extern unsigned int DAT_006e8eec;
extern unsigned int DAT_006f7348;
extern unsigned int _DAT_00697430;
int FUN_00405b30(char *param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned int param_6);
int FUN_004066f0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);
int FUN_00406770(unsigned char param_1);
int FUN_004411f0(void);
int FUN_00441380(void);
int FUN_00449fb0(unsigned char param_1);

void FUN_00441060(void)
{
    int iVar1;

    int local_8;

    local_8 = 0;
    switch(DAT_0069c998) {
    case 1:
        _DAT_00697430 = (int)(char)(&DAT_006b3d31)[DAT_0069c99c * 0x4c];
        break;
    case 2:
        _DAT_00697430 = (int)(char)(&DAT_006ac4e1)[DAT_0069c99c * 0x4c];
        break;
    case 3:
        _DAT_00697430 = (int)(char)(&DAT_006ad151)[DAT_0069c99c * 0x4c];
        break;
    case 4:
        _DAT_00697430 = (int)(char)(&DAT_0069d241)[DAT_0069c99c * 0x4e];
        break;
    }
    LoadStringA(DAT_006f7348, 0x11f8, &DAT_006dace0, 0xff);
    iVar1 = (int)&DAT_006dace0;
    FUN_00405b30(iVar1, 0xfc, 0x168, 8, FUN_004411f0, FUN_00441380);
    DAT_006e8eec = 0xf;
    DAT_006be744 = 0x22;
    FUN_00449fb0(2);
    for (; local_8 < 0xd; local_8 = local_8 + 1) {
        FUN_004066f0(local_8, DAT_006e8eec + 0x14, local_8 * 0x12 + 100, DAT_006e8eec + 0x96,
            local_8 * 0x12 + 0x74);
    }
    FUN_00406770(0);
}
