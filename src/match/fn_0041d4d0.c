// MATCH: exact
// Oracle function at virtual address 0x0041d4d0.

extern unsigned char DAT_0069eee4;

int FUN_0041d4d0(int param_1, unsigned int param_2)
{
    int local_8;

    for (local_8 = 0; local_8 < 0xd; local_8 = local_8 + 1) {
        if ((unsigned char)(&DAT_0069eee4)[(param_1 - 4) * 0x34 + local_8 * 0xe78] == param_2) {
            return local_8;
        }
    }
    return 0xe;
}
