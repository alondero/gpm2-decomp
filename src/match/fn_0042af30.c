// MATCH: exact
// Oracle function at virtual address 0x0042af30.

extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_0069eee4;
extern unsigned char DAT_0069ef14;

unsigned int FUN_0042af30(unsigned int param_1)
{
    int local_c;
    int local_8;

    for (local_c = 0, local_8 = 0; local_c < 0xd; local_c = local_c + 1) {
        if ((&DAT_0069eb3b)[local_c * 0xe78] != 2) {
            for (local_8 = 0; local_8 < 3; local_8 = local_8 + 1) {
                if (((&DAT_0069ef14)[(local_8 + 4) * 0x34 + local_c * 0xe78] != 0) &&
                    ((unsigned char)(&DAT_0069eee4)[(local_8 + 4) * 0x34 + local_c * 0xe78] == param_1)) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
