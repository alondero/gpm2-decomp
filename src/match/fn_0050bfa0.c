// MATCH: exact
// Oracle function at virtual address 0x0050bfa0.

extern char DAT_006ac4f2;
extern char DAT_006ad162;
extern char DAT_006adb36;
extern char DAT_006b3d42;
extern short DAT_006dc7e0;
int FUN_00441650(int param_1);
int FUN_004416b0(int param_1);
int FUN_00441710(int param_1);
int FUN_004417d0(unsigned int param_1, unsigned int param_2);
int rand();

void FUN_0050bfa0(void)
{
    int iVar1;
    int iVar2;

    if ((rand() * 2) / 0x7fff == 0) {
        iVar2 = FUN_00441650((int)DAT_006dc7e0);
        if (*(short *)(&DAT_006b3d42 + iVar2 * 0x4c) < 4) {
            (*(short *)(&DAT_006b3d42 + iVar2 * 0x4c))++;
        }
        iVar1 = FUN_00441710((int)DAT_006dc7e0);
        if (*(short *)(&DAT_006ad162 + iVar1 * 0x4c) < 4) {
            (*(short *)(&DAT_006ad162 + iVar1 * 0x4c))++;
        }
        iVar1 = FUN_004416b0((int)DAT_006dc7e0);
        if (*(short *)(&DAT_006ac4f2 + iVar1 * 0x4c) < 4) {
            (*(short *)(&DAT_006ac4f2 + iVar1 * 0x4c))++;
        }
        iVar1 = FUN_004417d0((int)DAT_006dc7e0, 0) - 1;
        if ((char)(&DAT_006adb36)[iVar1 * 0xae] < 4) {
            (&DAT_006adb36)[iVar1 * 0xae]++;
        }
        iVar1 = FUN_004417d0((int)DAT_006dc7e0, 1) - 1;
        if ((char)(&DAT_006adb36)[iVar1 * 0xae] < 4) {
            (&DAT_006adb36)[iVar1 * 0xae]++;
        }
        iVar1 = FUN_004417d0((int)DAT_006dc7e0, 2) - 1;
        if ((iVar1 >= 0) && ((char)(&DAT_006adb36)[iVar1 * 0xae] < 4)) {
            (&DAT_006adb36)[iVar1 * 0xae]++;
        }
    }
}
