// MATCH: exact
// Oracle function at virtual address 0x004ab510.

extern unsigned char DAT_0069eb3b;

int FUN_004ab510(int param_1, unsigned int param_2)
{
    int local_8;

    for (local_8 = 0; local_8 < 0xd; local_8 = local_8 + 1) {
        param_1 = param_1 + 1;
        if (param_1 == 0xd) {
            param_1 = 0;
        }
        if ((unsigned char)(&DAT_0069eb3b)[param_1 * 0xe78] == param_2) {
            return param_1;
        }
    }
    return -1;
}
