// MATCH: exact
// Oracle function at virtual address 0x00407a50.

extern unsigned char DAT_0069f4ec;

unsigned int FUN_00407a50(int param_1, int param_2)
{
    if ((0 < param_2) &&
        ((unsigned int)(*(int *)(&DAT_0069f4ec + param_1 * 0xe78) + param_2) <
        *(unsigned int *)(&DAT_0069f4ec + param_1 * 0xe78))) {
        *(unsigned int *)(&DAT_0069f4ec + param_1 * 0xe78) = 0xffffffff;
        return 2;
    }
    if ((param_2 < 0) && (*(unsigned int *)(&DAT_0069f4ec + param_1 * 0xe78) < (unsigned int)-param_2)) {
        *(unsigned int *)(&DAT_0069f4ec + param_1 * 0xe78) = 0;
        return 3;
    }
    if (param_2 != 0) {
        *(int *)(&DAT_0069f4ec + param_1 * 0xe78) =
            *(int *)(&DAT_0069f4ec + param_1 * 0xe78) + param_2;
    }
    else {
        return 3;
    }
    if (*(unsigned int *)(&DAT_0069f4ec + param_1 * 0xe78) <= 0) {
        *(unsigned int *)(&DAT_0069f4ec + param_1 * 0xe78) = 0;
        return 3;
    }
    return 0;
}
