// MATCH: exact
// Oracle function at virtual address 0x004c1b80.

extern unsigned char DAT_0069eeb4;
extern unsigned char DAT_0069f14a;
extern unsigned char DAT_0069f14e;

void FUN_004c1b80(int param_1, int param_2, int param_3)
{
    int iVar1;

    iVar1 = (param_2 + 1) * param_3 * 0x14;
    *(int *)(&DAT_0069f14a + param_1 * 0xe78) =
        *(int *)(&DAT_0069f14a + param_1 * 0xe78) -
        (*(short *)(&DAT_0069eeb4 + param_1 * 0xe78) * iVar1) / 100;
    *(int *)(&DAT_0069f14e + param_1 * 0xe78) =
        *(int *)(&DAT_0069f14e + param_1 * 0xe78) -
        ((100 - *(short *)(&DAT_0069eeb4 + param_1 * 0xe78)) * iVar1) / 100;
    if (*(int *)(&DAT_0069f14a + param_1 * 0xe78) < 0) {
        *(unsigned int *)(&DAT_0069f14a + param_1 * 0xe78) = 0;
    }
    if (*(int *)(&DAT_0069f14e + param_1 * 0xe78) < 0) {
        *(unsigned int *)(&DAT_0069f14e + param_1 * 0xe78) = 0;
    }
}
