// MATCH: exact
// Oracle function at virtual address 0x004449a0.

extern unsigned char DAT_0069eb3b;

int FUN_004449a0(int param_1)
{
    do {
        param_1 = param_1 + 1;
        if ((&DAT_0069eb3b)[param_1 * 0xe78] == 1) {
            return param_1;
        }
    } while (param_1 < 0xd);
    return 0;
}
