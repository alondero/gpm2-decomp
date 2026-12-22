// MATCH: exact
// Oracle function at virtual address 0x004ab590.

extern unsigned char DAT_0069eb3b;

int FUN_004ab590(int param_1, unsigned int param_2)
{
    int local_8;

    for (local_8 = 0; local_8 < 0xd; local_8 = local_8 + 1) {
        param_1 = param_1 - 1;
        if (param_1 == -1) {
            param_1 = 0xc;
        }
        if ((unsigned char)(&DAT_0069eb3b)[param_1 * 0xe78] == param_2) {
            return param_1;
        }
    }
    return -1;
}
