// MATCH: exact
// Oracle function at virtual address 0x0047a7f0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern char DAT_005c80e0;
extern short DAT_00645d02;
extern unsigned char DAT_0067dc07;
extern unsigned int DAT_0067dc08;
extern unsigned char DAT_00680394;
extern unsigned char DAT_00680395;
extern int DAT_0069c99c;
extern char DAT_0069edf2;
extern unsigned char DAT_006dace0;
extern short DAT_006dc7e0;
extern unsigned char DAT_006e8a00;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int DAT_00717610;
int FUN_00409dc0(char param_1);
unsigned int FUN_0044d760(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);
int FUN_0047b0f0(int param_1, int param_2, int param_3, int param_4, unsigned int param_5);
int FUN_004d7f60(void);
unsigned int FUN_004de2e0(int param_1, unsigned int param_2, unsigned short param_3);
int FUN_004de790(int param_1, unsigned int param_2);

void FUN_0047a7f0(void)
{
    int iVar1;
    int ff;
    int uVar1;

    switch (DAT_00717610) {
    case 0:
        FUN_00409dc0(0);
        break;
    case 1:
        LoadStringA(DAT_006f7348, 0x69, &DAT_006e8a00, 0xff);
        iVar1 = (int)&DAT_006e8a00;
        LoadStringA(DAT_006f7348, 0x241a, &DAT_006dace0, 0xff);
        ff = (int)&DAT_006dace0;
        if (FUN_0044d760(DAT_006e932c, ff, iVar1, 4) == 6) {
            uVar1 = *(short *)(&DAT_005c80e0 + DAT_006dc7e0 * 2);
            *(short *)(&DAT_005c80e0 + DAT_006dc7e0 * 2) = (short)DAT_0069c99c;
            FUN_0047b0f0(DAT_0067dc07, (int)DAT_006dc7e0, DAT_00680395, DAT_0067dc08, DAT_00680394);
            *(unsigned short *)(&DAT_005c80e0 + DAT_006dc7e0 * 2) = uVar1;
            ((char (*)[0xe78])&DAT_0069edf2)[DAT_006dc7e0][DAT_00680395] = 1;
            if (DAT_00645d02 == 10) {
                FUN_004d7f60();
            }
            else {
                FUN_004de790((int)DAT_006dc7e0, DAT_0069c99c);
            }
        }
        break;
    case 2:
        uVar1 = *(short *)(&DAT_005c80e0 + DAT_006dc7e0 * 2);
        *(short *)(&DAT_005c80e0 + DAT_006dc7e0 * 2) = (short)DAT_0069c99c;
        FUN_004de2e0((int)DAT_006dc7e0, 0, 4, 1, 0, 0xffffffff);
        *(unsigned short *)(&DAT_005c80e0 + DAT_006dc7e0 * 2) = uVar1;
        if (DAT_00645d02 == 10) {
            FUN_004d7f60();
        }
        else {
            FUN_004de790((int)DAT_006dc7e0, DAT_0069c99c);
        }
        break;
    }
}
