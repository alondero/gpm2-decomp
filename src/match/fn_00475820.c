// MATCH: exact
// Oracle function at virtual address 0x00475820.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char DAT_0069ec10;
extern unsigned char DAT_006dace0;
extern short DAT_006dc7e0;
extern unsigned char DAT_006dd4f8;
extern unsigned char DAT_006e8a00;
extern int DAT_006e932c;
extern int DAT_006f7348;
unsigned int FUN_0044d760(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);
int FUN_00462980(void);
int FUN_00475730(void);
int FUN_00476b50(void);
int FUN_00477e70(void);

void FUN_00475820(int param_1)
{
    int iVar1;
    int iVar2;

    DAT_006dd4f8 = 0xb;
    FUN_00475730();
    switch (param_1) {
    case 0:
        FUN_00477e70();
        break;
    case 1:
        FUN_00462980();
        break;
    case 2:
        if ((unsigned char)(&DAT_0069ec10)[DAT_006dc7e0 * 0xe78] > 0) {
            LoadStringA(DAT_006f7348, 0x1ede, &DAT_006e8a00, 0xff);
            iVar1 = (int)&DAT_006e8a00;
            LoadStringA(DAT_006f7348, 0x1edd, &DAT_006dace0, 0xff);
            iVar2 = (int)&DAT_006dace0;
            FUN_0044d760(DAT_006e932c, iVar2, iVar1, 0);
        }
        else {
            FUN_00476b50();
        }
        break;
    }
}
