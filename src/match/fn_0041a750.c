// MATCH: exact
// Oracle function at virtual address 0x0041a750.

extern unsigned char DAT_006adb24;
extern unsigned char DAT_006adb50;
int FUN_004417d0(unsigned int param_1, unsigned int param_2);

int FUN_0041a750(unsigned int param_1)
{
    int iVar1;
    int iVar2;
    int iVar3;
    int local_8;

    iVar1 = FUN_004417d0(param_1, 0) - 1;
    iVar2 = FUN_004417d0(param_1, 1) - 1;
    iVar3 = FUN_004417d0(param_1, 2);
    local_8 = 0;
    if ((iVar1 >= 0) && ((&DAT_006adb50)[iVar1 * 0xae] == 1)) {
        local_8 = *(int *)(&DAT_006adb24 + iVar1 * 0xae) + (unsigned int)local_8;
    }
    if ((iVar2 >= 0) && ((&DAT_006adb50)[iVar2 * 0xae] == 1)) {
        local_8 = *(int *)(&DAT_006adb24 + iVar2 * 0xae) + (unsigned int)local_8;
    }
    if ((0 < iVar3) && ((&DAT_006adb50)[(iVar3 - 1) * 0xae] == 1)) {
        local_8 = *(int *)(&DAT_006adb24 + (iVar3 - 1) * 0xae) + (unsigned int)local_8;
    }
    return local_8;
}
